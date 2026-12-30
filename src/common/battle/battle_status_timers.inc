// Speed, status timers and the handlers for gaining or losing a status

void BattleUnitCalcSpeed(s32 unitSlot) {
    s32 status = g_BattleState.combatant[unitSlot].status;
    s32 varSpeed = 0;
    s16 constSpeed = 0;
    s32 atbIncrement;

    if (status & STATUS_IMPRISONED) {
        switch (g_BattleWork.imprisonedType) {
        case IMPRISONED_STOP:
        case IMPRISONED_STOP_POSE:
            status |= STATUS_STOP;
            break;
        case IMPRISONED_DRAIN:
            status |= STATUS_PARALYSIS;
            break;
        }
    }

    if (!(status & (STATUS_STOP | STATUS_DEATH))) {
        varSpeed = g_BattleWork.battleSpeed;
        constSpeed = BATTLE_CONST_SPEED_NORMAL / 2; // Slow

        if (!(status & STATUS_SLOW)) {
            varSpeed *= 2;
            constSpeed = BATTLE_CONST_SPEED_NORMAL; // Normal
            if (status & STATUS_HASTE) {
                varSpeed *= 2;
                constSpeed = BATTLE_CONST_SPEED_NORMAL * 2; // Haste
            }
        }
    }

    if (unitSlot < NUM_PARTY) {
        s32 totalDex =
            BattleApplyStatMult(unitSlot, g_BattleState.combatant[unitSlot].dexterity, STAT_MULT_DEXTERITY) + 50;
        atbIncrement = varSpeed * totalDex / g_BattleWork.avgPartyDexterity;
    } else {
        atbIncrement = (varSpeed * g_BattleState.combatant[unitSlot].dexterity) / g_BattleWork.avgPartyDexterity;
    }

    if (status & (STATUS_PARALYSIS | STATUS_PETRIFY | STATUS_SLEEP)) {
        atbIncrement = 0;
    }

    g_BattleWork.turn[unitSlot].varSpeed = varSpeed;
    g_BattleWork.turn[unitSlot].atbIncrement = atbIncrement;
    g_BattleWork.turn[unitSlot].constSpeed = constSpeed;
}

// The last two are not used
const u8 g_StatusTimerInitValues[18] = {30, 20, 60, 30, 127, 127, 10, 100, 127, 127, 64, 64, 0, 0, 0, 0, 0x8B, 0x0D};

static s32 BattleStatusBitToTimerIndex(s32 statusBit);
static void BattleRollCriticalHit(void);
static void BattleRollLevelHit(void);

void BattleUnitInitStatusTimer(s32 unitSlot, s32 statusBit, s32 gained) {
    s32 index = BattleStatusBitToTimerIndex(statusBit);
    if (index >= 0) {
        g_BattleWork.turn[unitSlot].statusTimers[index] = g_StatusTimerInitValues[index];
    }
}

// The status of each timer, 0xFF if none
const u8 g_StatusBitTable[16] = {10, 25, 21, 13, 16, 17, 3, 2, 15, 27, 20, 24, 0xFF, 0xFF, 0xFF, 0xFF};

// Indexed by HitRollOpcode, not the high nibble of the formula byte.
const BattleFormula g_BattleHitFormulaJmpTbl[8] = {
    /* 0 */ BattleRollPhysicalHit,
    /* 1 */ BattleRollMagicalHit,
    /* 2 */ BattleRollCriticalHit,
    /* 3 */ BattleUpperFunc03,
    /* 4 */ BattleUpperFunc03,
    /* 5 */ BattleUpperFunc03,
    /* 6 */ BattleRollManipulateHit,
    /* 7 */ BattleRollLevelHit,
};

void BattleUnitClearStatusTimer(s32 unitSlot, s32 statusBit, s32 gained) {
    // The statuses whose end the model shows at once
    const s32 shownTimers = 1 << TIMER_STOP | 1 << TIMER_PARALYSIS | 1 << TIMER_SLOW_NUMB | 1 << TIMER_SLEEP |
                            1 << TIMER_REGEN | 1 << TIMER_SHIELD | 1 << TIMER_PEERLESS;
    s32 index = BattleStatusBitToTimerIndex(statusBit);
    if (index >= 0) {
        g_BattleWork.turn[unitSlot].statusTimers[index] = 0;
        if ((shownTimers >> index) & 1) {
            BattleQueueShowStatus(unitSlot);
        }
    }
}

void BattlePostChangeSpeed(s32 unitSlot, s32 statusBit, s32 gained) { BattleUnitCalcSpeed(unitSlot); }

void BattlePostAddDeath(s32 unitSlot, s32 statusBit, s32 gained) {
    u16 stolenGil;
    u16 stolenItem;
    s32 manipulatedSlot;
    s32 i;

    if (unitSlot >= NUM_PARTY) {
        g_BattleState.combatant[unitSlot].stateFlags &= ~(UNIT_TARGETABLE | UNIT_AI_CONTROLLED);
    } else {
        g_BattleWork.party[unitSlot].limitBar = 0;
        if (g_BattleWork.turn[unitSlot].miscFlags & BATTLE_MISC_TRANSFORMED) {
            g_BattleWork.turn[unitSlot].miscFlags &= ~BATTLE_MISC_TRANSFORMED;
            g_BattleState.combatant[unitSlot].stateFlags &= ~UNIT_AI_CONTROLLED;
            BattleQueueEffect(unitSlot, ANIM_STEP_FORWARD, 0, 0, 0, 0, 0);
        }
        g_BattleState.combatant[unitSlot].maxHP = g_BattleWork.party[unitSlot].maxHP;
        BattleQueueEvent(EVENT_QUEUE_MAIN, unitSlot, MAIN_EVENT_MAX_HP_MP, 0);
    }

    // For an enemy the original reads past the end of party[].
    manipulatedSlot = unitSlot < NUM_PARTY ? g_BattleWork.party[unitSlot].manipulatedSlot : -1;
    if (manipulatedSlot >= START_ENEMY) {
        g_BattleState.combatant[manipulatedSlot].status &= ~STATUS_MANIPULATE;
    }

    g_BattleState.combatant[unitSlot].curHP = 0;
    BattlePostChangeSpeed(unitSlot, statusBit, gained);

    g_BattleWork.turn[unitSlot].hpChangeRate = 0;
    g_BattleWork.delayedActions[unitSlot].priority = PRIORITY_EMPTY;
    BattleReleaseUnitReservedItems(unitSlot);

    for (i = 0; i < NUM_STATUS_TIMERS; i++) {
        g_BattleWork.turn[unitSlot].statusTimers[i] = 0;
    }

    for (i = 0; i < NUM_STAT_MULTS; i++) {
        g_BattleWork.turn[unitSlot].statMults[i] = 0;
    }

    if (!((g_BattleWork.escapedUnitMask >> unitSlot) & 1)) {
        stolenGil = g_BattleState.combatant[unitSlot].stolenGil;
        if (stolenGil != 0) {
            u16 strArg = stolenGil;
            g_BattleState.combatant[unitSlot].stolenGil = 0;
            Savemap.gil += stolenGil;
            BattleAddStringToDisplay(BATTLE_UNIT_NONE, BATTLE_TEXT_RECEIVED_GIL, 1, &strArg);
        }

        stolenItem = g_BattleState.combatant[unitSlot].stolenItem;
        if (stolenItem != ITEM_NONE) {
            u16 strArg = stolenItem;
            g_BattleState.combatant[unitSlot].stolenItem = ITEM_NONE;
            BattleQueueEvent(EVENT_QUEUE_VSYNC, g_CurrentAction->actorSlot, VSYNC_EVENT_RECEIVE_ITEM, stolenItem);
            BattleAddStringToDisplay(BATTLE_UNIT_NONE, BATTLE_TEXT_RECEIVED_ITEM, 1, &strArg);
        }
    }

    BattleQueueEvent(EVENT_QUEUE_VSYNC, unitSlot, VSYNC_EVENT_RESET_TURN, 0);
    BattleQueueShowStatus(unitSlot);
    BattleCancelQueuedActions(unitSlot, PRIORITY_COUNTER);
}

void BattlePostRemoveDeath(s32 unitSlot, s32 statusBit, s32 gained) {
    if (g_BattleState.combatant[unitSlot].curHP == 0) {
        g_BattleState.combatant[unitSlot].curHP = g_BattleState.combatant[unitSlot].maxHP;
    }

    if (unitSlot >= NUM_PARTY) {
        g_BattleState.combatant[unitSlot].stateFlags |= UNIT_TARGETABLE | UNIT_AI_CONTROLLED;
    }

    g_BattleState.combatant[unitSlot].stateFlags &= ~UNIT_KO_PROCESSED;
    g_BattleData.actors[unitSlot].deathType = g_BattleWork.turn[unitSlot].savedDeathType;

    BattlePostChangeSpeed(unitSlot, statusBit, gained);

    if (g_BattleState.combatant[unitSlot].status & STATUS_D_SENTENCE) {
        BattleUnitInitStatusTimer(unitSlot, STATUS_BIT_D_SENTENCE, 1);
    }

    if (g_BattleState.combatant[unitSlot].status & STATUS_BERSERK) {
        BattleQueueEvent(EVENT_QUEUE_VSYNC, unitSlot, VSYNC_EVENT_ADD_BERSERK, 0);
    }

    g_BattleWork.ejectedUnitMask &= ~(1 << unitSlot);
}

void BattleRestoreBattleActionIfCan(s32 unitSlot, s32 statusBit, s32 gained) {
    if (!(g_BattleState.combatant[unitSlot].status &
          (STATUS_SLEEP | STATUS_CONFUSE | STATUS_STOP | STATUS_PETRIFY | STATUS_BERSERK | STATUS_PARALYSIS))) {
        BattleQueueEvent(EVENT_QUEUE_VSYNC, unitSlot, VSYNC_EVENT_CHECK_TURN, 0);
    }
    if (!(g_BattleState.combatant[unitSlot].status &
          (STATUS_SLEEP | STATUS_STOP | STATUS_PETRIFY | STATUS_PARALYSIS))) {
        if ((g_BattleWork.turnReadyUnitMask >> unitSlot) & 1) {
            if (g_BattleWork.delayedActions[unitSlot].priority != PRIORITY_EMPTY) {
                BattleScheduleAction(&g_BattleWork.delayedActions[unitSlot]);
                g_BattleWork.delayedActions[unitSlot].priority = PRIORITY_EMPTY;
            }
        }
    }
}

void BattlePostAddConfuseBerserk(s32 unitSlot, s32 statusBit, s32 gained) {
    BattleQueueEvent(EVENT_QUEUE_VSYNC, unitSlot, VSYNC_EVENT_ADD_BERSERK, 0);
}

// Both statuses take the control away, so wait until neither is left
void BattlePostRemoveConfuseBerserk(s32 unitSlot, s32 statusBit, s32 gained) {
    if (!(g_BattleState.combatant[unitSlot].status & (STATUS_BERSERK | STATUS_CONFUSE))) {
        BattleQueueEvent(EVENT_QUEUE_VSYNC, unitSlot, VSYNC_EVENT_REMOVE_BERSERK, 0);
        BattleRestoreBattleActionIfCan(unitSlot, statusBit, gained);
    }
}

void BattlePostAddIncapacity(s32 unitSlot, s32 statusBit, s32 gained) {
    s32 status;

    BattlePostChangeSpeed(unitSlot, statusBit, gained);
    BattleUnitInitStatusTimer(unitSlot, statusBit, gained);
    BattleQueueEvent(EVENT_QUEUE_VSYNC, unitSlot, VSYNC_EVENT_CLOSE_MENU, 0);

    status = g_BattleState.combatant[unitSlot].status & ~STATUS_MANIPULATE;
    g_BattleState.combatant[unitSlot].status = status;

    if (statusBit == STATUS_BIT_PETRIFY) {
        g_BattleState.combatant[unitSlot].status =
            status & ~(STATUS_SLEEP | STATUS_POISON | STATUS_CONFUSE | STATUS_REGEN | STATUS_DUAL_DRAIN);
    }
}

void BattlePostRemoveIncapacity(s32 unitSlot, s32 statusBit, s32 gained) {
    BattlePostChangeSpeed(unitSlot, statusBit, gained);
    BattleUnitClearStatusTimer(unitSlot, statusBit, gained);
    BattleRestoreBattleActionIfCan(unitSlot, statusBit, gained);
}

void BattlePostRefreshMenus(s32 unitSlot, s32 statusBit, s32 gained) {
    BattleQueueEvent(EVENT_QUEUE_MAIN, unitSlot, MAIN_EVENT_MENU_LIST_FLAGS, MENU_LIST_DIRTY_ALL);
}

void BattleUnitSetHpChangeRate(s32 unitSlot, s32 statusBit, s32 gained) {
    s32 amount;
    s32 status;
    s32 step;

    amount = 0;
    step = g_BattleState.combatant[unitSlot].maxHP >> 5;
    status = g_BattleState.combatant[unitSlot].status;
    if (status & STATUS_IMPRISONED) {
        if (g_BattleWork.imprisonedType == IMPRISONED_DRAIN) {
            status |= STATUS_DUAL_DRAIN;
        }
    }
    if (status & STATUS_REGEN) {
        amount += step;
    }
    if (status & STATUS_DUAL_DRAIN) {
        amount -= step;
    }
    g_BattleWork.turn[unitSlot].hpChangeRate = amount;
    if (gained != 0) {
        BattleUnitInitStatusTimer(unitSlot, statusBit, gained);
    } else {
        BattleUnitClearStatusTimer(unitSlot, statusBit, 0);
    }
}

// The fourth reflection takes the status away
void BattlePostAddReflect(s32 unitSlot, s32 statusBit, s32 gained) { g_BattleWork.turn[unitSlot].reflectsLeft = 3; }

void BattlePostChangeImprisoned(s32 unitSlot, s32 statusBit, s32 gained) {
    switch (g_BattleWork.imprisonedType) {
    case IMPRISONED_DRAIN:
        BattleUnitSetHpChangeRate(unitSlot, statusBit, gained);
        /* fallthrough */
    case IMPRISONED_STOP:
    case IMPRISONED_STOP_POSE:
        if (gained != 0) {
            BattlePostAddIncapacity(unitSlot, statusBit, gained);
        } else {
            BattlePostRemoveIncapacity(unitSlot, statusBit, 0);
        }
        break;
    }

    if (g_BattleWork.imprisonedType == IMPRISONED_STOP_POSE) {
        g_BattleState.combatant[unitSlot].idleActionOverride = gained ? IDLE_IMPRISONED : 0;
    }
}

void BattlePostChangeManipulate(s32 unitSlot, s32 statusBit, s32 gained) {
    s32 i;

    BattleQueueEvent(EVENT_QUEUE_VSYNC, unitSlot, VSYNC_EVENT_MANIPULATE, gained);
    if (gained != 0) {
        BattleClearFocusedActor(unitSlot);
        return;
    }
    for (i = 0; i < LEN(g_BattleWork.party); i++) {
        if (g_BattleWork.party[i].manipulatedSlot == unitSlot) {
            g_BattleWork.party[i].manipulatedSlot = 0;
            BattleQueueEvent(EVENT_QUEUE_VSYNC, i, VSYNC_EVENT_CHECK_TURN, 0);
        }
    }
    BattleQueueShowStatus(unitSlot);
}

void BattlePostShowStatus(s32 unitSlot, s32 statusBit, s32 gained) { BattleQueueShowStatus(unitSlot); }

// Runs the gain/loss handler for each status bit that changed since the last call, after
// stripping a dead unit's statuses. Returns 1 if a handler changed a unit's status again
s32 BattleProcessStatusChanges(void) {
    const s32 keepOnDeath = STATUS_DEATH | STATUS_FROG | STATUS_SMALL | STATUS_IMPRISONED;
    s32 changed = 0;
    s32 i;
    s32 j;

    // A dead unit loses every status except these and the ones in its statusProtectionMask
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        if (g_BattleState.combatant[i].status & STATUS_DEATH) {
            g_BattleState.combatant[i].status &= g_BattleWork.turn[i].statusProtectionMask | keepOnDeath;
        }
    }

    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        s32 status = g_BattleState.combatant[i].status;
        s32 prevStatus = g_BattleState.combatant[i].prevStatus;
        s32 handlersRun = 0;

        g_BattleState.combatant[i].prevStatus = status;
        if (g_BattleState.combatant[i].actorId == -1) {
            continue;
        }

        if (prevStatus != status) {
            s32 bit = 1;
            s32 diff = prevStatus ^ status;

            for (j = 0; j < LEN(g_BattleStatusGainHandlerIds); j++, bit <<= 1) {
                if (bit & diff) {
                    s32 gained = (bit & status) != 0;
                    u8 handler = gained ? g_BattleStatusGainHandlerIds[j] : g_BattleStatusLossHandlerIds[j];
                    if (handler != NO_STATUS_HANDLER) {
                        // Each changed status has its own timer, even when two use the same handler.
                        s32 handlerBit = (1 << handler) & ~(1 << ON_STATUS_START_TIMER | 1 << ON_STATUS_CLEAR_TIMER);

                        if (!(handlersRun & handlerBit)) {
                            handlersRun |= handlerBit;
                            g_BattleStatusChangeHandlers[handler](i, j, gained);
                        }
                    }
                }
            }
        }

        if (g_BattleState.combatant[i].prevStatus != g_BattleState.combatant[i].status) {
            changed = 1;
        }
    }

    return changed;
}

static s32 BattleStatusBitToTimerIndex(s32 statusBit) {
    s32 result;
    s32 i;

    result = -1;
    for (i = 0; i < LEN(g_StatusBitTable); i++) {
        if (g_StatusBitTable[i] == statusBit) {
            result = i;
        }
    }
    return result;
}

// Returns the statuses that the unit is protected against now, none for an action without ATTACK_USE_AFFINITY
// inAction: Resist and Death Force count too; isRevive: the action cures Death
s32 BattleGetStatusProtectionMask(s32 unitSlot, s32 inAction, s32 isRevive) {
    s32 statusProtectionMask;

    statusProtectionMask = g_BattleWork.turn[unitSlot].statusProtectionMask;
    if (g_BattleWork.turn[unitSlot].miscFlags & BATTLE_MISC_TRANSFORMED) {
        statusProtectionMask |= (STATUS_BERSERK | STATUS_FROG | STATUS_CONFUSE);
    }

    if (inAction != 0) {
        if (g_BattleState.combatant[unitSlot].status & STATUS_RESIST) {
            statusProtectionMask |= ~(STATUS_RESIST | STATUS_IMPRISONED);
        }
        if (g_BattleState.combatant[unitSlot].status & STATUS_DEATH_FORCE) {
            statusProtectionMask |= STATUS_DEATH;
        }
    }

    if (g_BattleState.combatant[unitSlot].status & STATUS_PEERLESS) {
        statusProtectionMask |= ~STATUS_IMPRISONED;
    }

    // Haste and Slow replace each other, so locking one locks both
    if (statusProtectionMask & (STATUS_HASTE | STATUS_SLOW)) {
        statusProtectionMask |= (STATUS_HASTE | STATUS_SLOW);
    }

    if ((unitSlot < NUM_PARTY) && (isRevive != 0)) {
        statusProtectionMask &= ~STATUS_DEATH;
    }

    if (g_BattleState.combatant[unitSlot].stateFlags & UNIT_DEATH_IMMUNE) {
        statusProtectionMask |= STATUS_DEATH;
    }

    // Protection against death is also protection against D.Sentence
    if (statusProtectionMask & STATUS_DEATH) {
        statusProtectionMask |= STATUS_D_SENTENCE;
    }

    if (!(g_CurrentAction->attackFlags & ATTACK_USE_AFFINITY)) {
        statusProtectionMask = 0;
    }

    return statusProtectionMask;
}

// Target selection. An action can lose targets to range or formation and pick replacements.

void BattleSelectTargets(void) {
    const u8 invalidSlot = -1;
    const s32 livingOnlyFlags = ATTACK_HITS_LIVING | ATTACK_NO_DEAD_TARGETS;
    const s32 noMultiTargetFlags = ACTION_MULTI_TARGET | ACTION_ALL_USED_UP;
    s32 targetFlags = g_CurrentAction->targetFlags;
    s32 validTargets = g_BattleData.unitPresentMask;
    s32 invalidTargets;
    s32 targetMultiple;
    s32 i;

    if (!(g_CurrentAction->actionFlags & ACTION_TARGET_DEPARTED)) {
        validTargets &= g_BattleData.targetableMask;
        if ((g_CurrentAction->attackFlags & livingOnlyFlags) != livingOnlyFlags) {
            validTargets |= g_BattleData.downedActors & ~g_BattleWork.escapedUnitMask;
        }
    } else {
        validTargets |= g_BattleData.downedActors;
    }

    invalidTargets = (g_CurrentAction->allowedTargetsMask ^ validTargets) & g_CurrentAction->allowedTargetsMask;
    if (invalidTargets != 0) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if (((invalidTargets >> i) & 1) && g_BattleWork.turn[i].successorSlot != invalidSlot) {
                g_CurrentAction->allowedTargetsMask |= (1 << g_BattleWork.turn[i].successorSlot);
            }
        }
    }

    if (targetFlags == 0) {
        g_CurrentAction->allowedTargetsMask = 1 << g_CurrentAction->actorSlot;
    } else {
        targetMultiple = 0;
        if (targetFlags & TARGET_ALL_ROWS) {
            g_CurrentAction->allowedTargetsMask = g_BattleData.targetableMask & ~g_BattleData.downedActors;
        } else {
            s32 isConfused = 0;
            s32 startEnemyRow = targetFlags & TARGET_START_ENEMY_ROW;
            s32 targetTeamMask;
            s32 targetParty;

            targetParty = startEnemyRow != 0;
            if (g_CurrentAction->actorSlot < START_ENEMY) {
                targetParty ^= 1;
            }

            if (g_CurrentAction->cmdIndex != CMD_SUMMON && g_CurrentAction->cmdIndex != CMD_LIMIT) {
                if (g_BattleState.combatant[g_CurrentAction->actorSlot].status & (STATUS_CONFUSE | STATUS_MANIPULATE)) {
                    targetParty ^= 1;
                }

                if (g_BattleState.combatant[g_CurrentAction->actorSlot].status & STATUS_CONFUSE) {
                    isConfused = 1;
                }
            }

            if ((targetFlags & (TARGET_MULTIPLE_DEFAULT | TARGET_TOGGLE_MULTIPLE)) == TARGET_MULTIPLE_DEFAULT) {
                targetMultiple = 1;
            }

            if (g_CurrentAction->quadraHitsLeft != 0) {
                targetMultiple = 1;
                targetFlags |= TARGET_MULTIPLE_DEFAULT;
            }

            targetTeamMask = targetParty ? ALLY_TEAM_MASK : ENEMY_TEAM_MASK;

            if (isConfused) {
                g_CurrentAction->allowedTargetsMask = targetTeamMask;
                if (!(g_CurrentAction->actionFlags & ACTION_MULTI_TARGET)) {
                    g_CurrentAction->allowedTargetsMask = SysSelectRandomBit(targetTeamMask);
                }
            }

            if (targetFlags & TARGET_ONE_ROW_ONLY) {
                validTargets &= targetTeamMask;
            } else if (targetFlags & TARGET_SHORT_RANGE) {
                validTargets &= g_BattleData.shortRangeTargetMask;
            }

            g_CurrentAction->allowedTargetsMask &= validTargets;
            targetTeamMask &= validTargets;

            if (!(g_CurrentAction->actionFlags & ACTION_FIXED_TARGETS)) {
                if ((g_CurrentAction->allowedTargetsMask &&
                     (SysCountActiveBits(g_CurrentAction->initialTargetMask) >= 2)) ||
                    targetMultiple) {
                    if (g_CurrentAction->allowedTargetsMask & ALLY_TEAM_MASK) {
                        validTargets &= ALLY_TEAM_MASK;
                    } else {
                        validTargets &= ENEMY_TEAM_MASK;
                    }

                    if (!(g_CurrentAction->allowedTargetsMask & g_BattleData.unitZoneMask[0])) {
                        validTargets &= ~g_BattleData.unitZoneMask[0];
                    }
                    if (!(g_CurrentAction->allowedTargetsMask & g_BattleData.unitZoneMask[2])) {
                        validTargets &= ~g_BattleData.unitZoneMask[2];
                    }
                    g_CurrentAction->allowedTargetsMask = validTargets;
                }

                if (g_CurrentAction->allowedTargetsMask == 0) {
                    if (targetFlags & TARGET_MULTIPLE_DEFAULT) {
                        if ((targetFlags & TARGET_TOGGLE_MULTIPLE) &&
                            !(g_CurrentAction->actionFlags & ACTION_MULTI_TARGET)) {
                            targetTeamMask = SysSelectRandomBit(targetTeamMask);
                        }
                    }
                    g_CurrentAction->allowedTargetsMask = targetTeamMask;
                }

                if (!(targetFlags & TARGET_MULTIPLE_DEFAULT) ||
                    ((g_CurrentAction->actionFlags & noMultiTargetFlags) == noMultiTargetFlags)) {
                    g_CurrentAction->allowedTargetsMask = SysSelectRandomBit(g_CurrentAction->allowedTargetsMask);
                }
            }

            // Restrict targets to either side in the case of a pincer/side attack
            if ((g_CurrentAction->allowedTargetsMask & g_BattleData.unitZoneMask[0]) &&
                (g_CurrentAction->allowedTargetsMask & g_BattleData.unitZoneMask[2])) {
                s32 zoneIndex = SysGetRandomByteFromTable() & 2; // 0 or 2
                g_CurrentAction->allowedTargetsMask &= g_BattleData.unitZoneMask[zoneIndex];
                g_CurrentAction->sequenceTargetsMask &= g_BattleData.unitZoneMask[zoneIndex];
            }
        }
    }

    if (g_CurrentAction->initialTargetMask == 0) {
        g_CurrentAction->initialTargetMask = g_CurrentAction->allowedTargetsMask;
    }
}

// Timer updates. VSync accumulates fractions in one buffer while the main loop consumes the other.
static s32 BattleUnitGetPendingConstTicks(s32 unitSlot) {
    return BATTLE_CONST_TICKS(g_BattleConstTimerAccum[g_BattleTimerBufferIndex][unitSlot]);
}

// Called from BATTLE_Main; consumes the set filled by BattleAdvanceTimers
void BattleProcessTimers(void) {
    s32* varTimerAccum;
    s32* constTimerAccum;
    s32 bufferIndex = g_BattleTimerBufferIndex;
    s32 globalTicks;
    s32 i;
    s32 k;

    constTimerAccum = g_BattleConstTimerAccum[bufferIndex];
    varTimerAccum = g_BattleVarTimerAccum[bufferIndex];

    g_BattleTimerBufferIndex ^= 1;
    globalTicks = BATTLE_TICKS(g_BattleGlobalTimerAccum[bufferIndex]);
    g_BattleGlobalTimerAccum[bufferIndex] = BATTLE_TIMER_FRAC(g_BattleGlobalTimerAccum[bufferIndex]);

    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        s32 hpChangeRate = g_BattleWork.turn[i].hpChangeRate;
        s32 varTimerInc = varTimerAccum[i];
        s32 constTimerInc = constTimerAccum[i];
        s32 varTicks;
        s32 constTicks;
        s32 hpChange;
        s32 deltaHP;
        s32 varTimer;
        s32 constTimer;

        varTimer = g_BattleVarTimerFrac[i] + varTimerInc;
        g_BattleVarTimerFrac[i] = BATTLE_TIMER_FRAC(varTimer);

        constTimer = g_BattleConstTimerFrac[i] + constTimerInc;
        g_BattleConstTimerFrac[i] = BATTLE_CONST_FRAC(constTimer);

        hpChange = g_BattleHpChangeFrac[i] + varTimerInc * hpChangeRate;
        g_BattleHpChangeFrac[i] = BATTLE_HP_FRAC(hpChange);

        varTimerAccum[i] = 0;
        constTimerAccum[i] = 0;

        varTicks = BATTLE_TICKS(varTimer);
        constTicks = BATTLE_CONST_TICKS(constTimer);
        deltaHP = BATTLE_HP_DELTA(hpChange);

        if (!(g_BattleState.combatant[i].status & STATUS_DEATH)) {
            s32 maxHP = g_BattleState.combatant[i].maxHP;
            s32 newHP = g_BattleState.combatant[i].curHP + deltaHP;
            // Bug: a unit that gets to exactly 0 HP lives on until the next loss
            if (newHP < 0) {
                g_BattleState.combatant[i].status |= STATUS_DEATH;
                BattleProcessUnitKilled(i, i, 1);
                BattleExecFormationAIScripts();
                newHP = 0;
            } else if (maxHP < newHP) {
                newHP = maxHP;
            }
            g_BattleState.combatant[i].curHP = newHP;
        }

        for (k = 0; k < NUM_STATUS_TIMERS; k++) {
            s32 timer = g_BattleWork.turn[i].statusTimers[k];
            s32 delta;

            if (timer) {
                switch (k) {
                case TIMER_STOP:
                    delta = globalTicks;
                    break;

                case TIMER_D_SENTENCE:
                case TIMER_SLOW_NUMB:
                    delta = constTicks;
                    break;

                default:
                    delta = varTicks;
                    break;
                }

                timer -= delta;

                if (timer < 0) {
                    timer = 0;
                }
                if (timer == 0) {
                    BattleQueueEvent(EVENT_QUEUE_MAIN, i, k, k);
                }

                g_BattleWork.turn[i].statusTimers[k] = timer;
            }
        }
    }
}

// Called from the VSync callback, but not while BattleIsTimeStopped
void BattleAdvanceTimers(void) {
    s32* varTimerAccum = g_BattleVarTimerAccum[g_BattleTimerBufferIndex];
    s32* constTimerAccum = g_BattleConstTimerAccum[g_BattleTimerBufferIndex];
    s32 i;

    g_BattleGlobalTimerAccum[g_BattleTimerBufferIndex] += g_BattleWork.battleSpeed;

    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        varTimerAccum[i] += g_BattleWork.turn[i].varSpeed;
        constTimerAccum[i] += g_BattleWork.turn[i].constSpeed;
    }
}

// Copies party HP/MP and Barrier/M-Barrier timers, adjusted
// by the pending var ticks, into g_ActiveCharacters
void BattleUpdatePartyGauges(void) {
    s32* varTimerAccum = g_BattleVarTimerAccum[g_BattleTimerBufferIndex];
    s32 i;

    for (i = 0; i < NUM_PARTY; i++) {
        s32 hpChangeRate = g_BattleWork.turn[i].hpChangeRate;
        s32 varTimerInc = varTimerAccum[i];
        s32 prevMP = g_BattleWork.turn[i].prevMP;
        s32 newHP = g_BattleWork.turn[i].prevHP;
        s32 barrierTimer = g_BattleWork.turn[i].statusTimers[TIMER_BARRIER];
        s32 mbarrierTimer = g_BattleWork.turn[i].statusTimers[TIMER_M_BARRIER];

        newHP += BATTLE_HP_DELTA(hpChangeRate * varTimerInc);

        if (newHP < 0) {
            newHP = 0;
        } else if (g_BattleState.combatant[i].maxHP < newHP) {
            newHP = g_BattleState.combatant[i].maxHP;
        }

        barrierTimer -= BATTLE_TICKS(varTimerInc);
        mbarrierTimer -= BATTLE_TICKS(varTimerInc);
        if (barrierTimer < 0) {
            barrierTimer = 0;
        }
        if (mbarrierTimer < 0) {
            mbarrierTimer = 0;
        }

        if (!(g_BattleState.setupFlags & BATTLE_MODE_PAUSED)) {
            g_ActiveCharacters[i].hp = newHP;
            g_ActiveCharacters[i].mp = prevMP;
        }

        g_ActiveCharacters[i].barrierGauge = barrierTimer * 2;
        g_ActiveCharacters[i].mBarrierGauge = mbarrierTimer * 2;
    }
}
