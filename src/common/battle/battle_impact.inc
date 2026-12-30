// Affinities and the results of one hit

void BattleResolveAffinityPreDamage(void) {
    s32 curedStatuses;

    // Absorb reverses status changes too. Revive becomes instant death,
    // and an attack that inflicts Death becomes a full cure.
    if (g_CurrentAction->affinityFlags & AFFINITY_ABSORB) {
        curedStatuses = g_CurrentAction->targetStatusChanges[STATUS_CURE];
        g_CurrentAction->targetStatusChanges[STATUS_CURE] = g_CurrentAction->targetStatusChanges[STATUS_INFLICT];
        g_CurrentAction->targetStatusChanges[STATUS_INFLICT] = curedStatuses;

        if (curedStatuses & STATUS_DEATH) {
            g_CurrentAction->targetStatusChanges[STATUS_INFLICT] = curedStatuses & ~STATUS_DEATH;
            g_CurrentAction->affinityFlags = AFFINITY_DEATH;
        }
        if (g_CurrentAction->targetStatusChanges[STATUS_CURE] & STATUS_DEATH) {
            g_CurrentAction->targetStatusChanges[STATUS_CURE] &= ~STATUS_DEATH;
            g_CurrentAction->affinityFlags = AFFINITY_FULL_CURE;
        }
    }

    if (g_CurrentAction->affinityFlags & AFFINITY_DEATH) {
        switch (g_CurrentAction->dmgFormulaId) {
        case DMG_FORMULA_CURRENT_PERCENT:
        case DMG_FORMULA_MAX_PERCENT:
            if ((u8)SysGetRandomByteRange(32) >= g_CurrentAction->power) {
                g_CurrentAction->affinityFlags = (g_CurrentAction->affinityFlags & ~AFFINITY_DEATH) | AFFINITY_NULLIFY;
            }
            break;
        }
    }

    // A status-only attack scales its success rate instead of a damage amount.
    if (g_CurrentAction->power == 0) {
        if (g_CurrentAction->affinityFlags & AFFINITY_DOUBLE) {
            g_CurrentAction->targetAttackPercent *= 2;
        }
        if (g_CurrentAction->affinityFlags & AFFINITY_HALF) {
            g_CurrentAction->targetAttackPercent >>= 1;
        }
    }
}

void BattleResolveAffinityPostDamage(void) {
    if (g_CurrentAction->affinityFlags & AFFINITY_ABSORB) {
        g_CurrentAction->damageFlags ^= DAMAGE_HEAL;
    } else {
        if (g_CurrentAction->affinityFlags & AFFINITY_DOUBLE) {
            g_CurrentAction->damage *= 2;
        }
        if (g_CurrentAction->affinityFlags & AFFINITY_HALF) {
            // Half damage rounds up, including a one-point hit.
            g_CurrentAction->damage++;
            g_CurrentAction->damage >>= 1;
        }
    }

    if (g_CurrentAction->affinityFlags & AFFINITY_DEATH) {
        if (g_CurrentAction->targetStatus & STATUS_DEATH) {
            g_CurrentAction->hitFlags |= ACTION_MISS | ACTION_NO_DAMAGE;
            BattleClearHitResult();
        } else {
            g_CurrentAction->displayDamage = DAMAGE_TEXT_DEATH;
            g_CurrentAction->targetStatusChanges[STATUS_INFLICT] |= STATUS_DEATH;
            g_CurrentAction->targetStatusChanges[STATUS_CURE] &= ~STATUS_DEATH;
            g_CurrentAction->hitFlags &= ~ACTION_NO_DAMAGE;
            g_CurrentAction->damageFlags &= ~DAMAGE_HEAL;
        }
    } else if (g_CurrentAction->affinityFlags & AFFINITY_FULL_CURE) {
        g_BattleState.combatant[g_CurrentAction->targetSlot].curHP =
            g_BattleState.combatant[g_CurrentAction->targetSlot].maxHP;
        g_BattleState.combatant[g_CurrentAction->targetSlot].curMP =
            g_BattleState.combatant[g_CurrentAction->targetSlot].maxMP;

        g_CurrentAction->damageFlags = DAMAGE_HEAL;
        g_CurrentAction->displayDamage = DAMAGE_TEXT_RECOVERY;
        g_CurrentAction->hitFlags &= ~ACTION_NO_DAMAGE;
        g_CurrentAction->targetStatusChanges[STATUS_INFLICT] &= ~STATUS_DEATH;
    } else if (g_CurrentAction->affinityFlags & AFFINITY_NULLIFY) {
        if ((g_CurrentAction->targetStatusChangeMask != 0) || (g_CurrentAction->elements & ELEMENT_EARTH)) {
            g_CurrentAction->hitFlags |= ACTION_MISS;
        }
        BattleClearHitResult();
    }
}

#define DISTANT_ROW 16 // enemies from this row on are out of reach for melee attacks

static void BattleDropUnreachableTargets(void) {
    s32 mask;
    s32 i;

    if (!(g_CurrentAction->actionFlags & ACTION_LONG_REACH) && g_CurrentAction->actorSlot < NUM_PARTY &&
        ((g_CurrentAction->elements & ELEMENTS_MELEE) || g_CurrentAction->cmdIndex == CMD_STEAL)) {
        mask = g_CurrentAction->allowedTargetsMask;
        for (i = START_ENEMY; i < NUM_BATTLE_ACTOR; i++) {
            if (g_BattleState.combatant[i].formationRow >= DISTANT_ROW) {
                mask &= ~(1 << i);
            }
        }
        if (mask != g_CurrentAction->allowedTargetsMask) {
            if (g_ActiveCharacters[g_CurrentAction->actorSlot].characterFlags & CHARFLAG_LONG_RANGE) {
                g_CurrentAction->actionFlags |= ACTION_MULTI_TARGET_ANIM;
            } else {
                g_CurrentAction->allowedTargetsMask = mask;
                if (mask == 0) {
                    g_CurrentAction->failReasonTextId = BATTLE_TEXT_CANNOT_REACH;
                }
            }
        }
    }
}

static void BattleLearnEnemySkill(void) {
    u16 id;
    s32 bit = 1 << (g_CurrentAction->absoluteActionIndex - ENEMY_SKILL_START);

    if (!(g_BattleData.flags & EVENT_BATTLE_SQUARE)) {
        if (!(g_CurrentAction->partyWork->enemySkillMateriaData & bit)) {
            g_CurrentAction->partyWork->enemySkillMateriaData |= bit;
            id = g_CurrentAction->absoluteActionIndex;
            BattleAddStringToDisplay(g_CurrentAction->targetSlot, BATTLE_TEXT_LEARNED_ENEMY_SKILL, 1, &id);
            BattleQueueEvent(EVENT_QUEUE_MAIN, g_CurrentAction->targetSlot, MAIN_EVENT_ENEMY_SKILL, id);
            g_CurrentAction->hurtAnimId = ANIM_REFLECT;
        }
    }
}

static s32 BattleIsDamageNullified(s32 unitSlot);
static void BattleQueueUnassignedResultDisplay(BattleQueueTargetEntry* entry);
static void BattleApplyDefaultAbsorbEffect(void);
static s32 BattleApplyStatMult(s32 unitSlot, s32 value, s32 statIndex);

void BattleResolvePendingAbsorb(s32 targetSlot, s32 isMp) {
    BattleQueueTargetEntry* entry;
    s32 damage;
    u16 flags = TARGET_ENTRY_HIT;

    if (isMp != 0) {
        damage = g_BattleWork.turn[targetSlot].pendingMpAbsorb;
        g_BattleWork.turn[targetSlot].pendingMpAbsorb = 0;
    } else {
        damage = g_BattleWork.turn[targetSlot].pendingHpAbsorb;
        g_BattleWork.turn[targetSlot].pendingHpAbsorb = 0;
    }

    g_CurrentAction->targetSlot = targetSlot;
    g_CurrentAction->damageFlags = isMp != 0 ? DAMAGE_MP : 0;

    if (damage < 0) {
        damage = -damage;
        g_CurrentAction->damageFlags |= DAMAGE_HEAL;
    }

    if (BattleIsDamageNullified(targetSlot) != 0) {
        damage = 0;
    }

    g_CurrentAction->damage = damage;
    BattleApplyDamageAndChargeLimitGauge();

    if (g_BattleState.combatant[targetSlot].status & STATUS_DEATH) {
        flags |= TARGET_ENTRY_KILL;
        g_CurrentAction->killedMask |= 1 << targetSlot;
    }

    entry = BattleQueueTargetAlloc();
    entry->targetSlot = targetSlot;
    entry->sourceSlot = targetSlot;
    entry->hurtAnimId = ANIM_ABSORB;
    entry->flags = flags;
    entry->targetStatus = g_BattleState.combatant[targetSlot].status;
    BattleCreateImpactData(entry, g_CurrentAction->damage, g_CurrentAction->damageFlags, -1, -1);
}

static void BattleApplyPendingAbsorb(s32 unitSlot, s32 isMp) {
    BattleActionQueueEntry* entry;

    if (!(g_BattleState.combatant[unitSlot].status & STATUS_DEATH)) {
        entry = BattleActionQueueAlloc();
        entry->type = QUEUE_ENTRY_ACTION;
        entry->animId = ANIM_ABSORB;
        entry->actorSlot = unitSlot;
        entry->cmdIndex = 0;
        entry->attackEffectId = 0;
        entry->cameraId = CAM_SCRIPT_IDLE;
        entry->param = 0;
        entry->reserved4 = 0;
        BattleResolvePendingAbsorb(unitSlot, isMp);
        BattleEndQueueTargets();
    }
}

void BattleCreateImpactData(BattleQueueTargetEntry* entry, s16 damage, u16 damageFlags, s16 impactSfxId,
                            s16 impactEffectId) {
    s32 targetSlot = entry->targetSlot;

    BattleImpactData* impactData = BattleAllocImpactData(entry);
    impactData->damage = damage;
    impactData->damageFlags = damageFlags;
    impactData->impactSfxId = impactSfxId;
    impactData->impactEffectId = impactEffectId;
    impactData->currentHp = g_BattleState.combatant[targetSlot].curHP;
    impactData->currentMp = g_BattleState.combatant[targetSlot].curMP;
}

enum { STATUS_PAIR_SPEED, STATUS_PAIR_MOOD, NUM_STATUS_PAIRS };
enum { IMPACT_NORMAL, IMPACT_CRITICAL, IMPACT_MISS };
#define STEAL_HITS_REMAINING 8

const s32 g_BattleOpposedStatuses[NUM_STATUS_PAIRS][2] = {
    {STATUS_SLOW, STATUS_HASTE},
    {STATUS_SADNESS, STATUS_FURY},
};

// Kinds of BattleAddPendingAbsorb
#define ABSORB_MP 1
#define ABSORB_HP 2

// Resolve one source/target pair. Cover can replace the target before the
// formula runs. Reflect instead queues another source for the next pass.
static void BattleMainDmgCalculation(s32 sourceSlot, s32 targetSlot) {
    BattleQueueTargetEntry* target;
    s32 damageCap;
    s32 mpCap;
    s32 oldStatus;
    s32 newStatus;
    s32 changeableStatuses;
    s32 hitFlags;
    s32 reflectedTarget;
    s32 pair;
    s32 side;
    s32 isReflected;
    BattleTurnWork* reflector;

    target = BattleQueueTargetAlloc();
    target->targetSlot = targetSlot;
    target->sourceSlot = sourceSlot;
    target->flags = 0;
    g_BattleState.combatant[targetSlot].coverTargetId = 0xFF;
    BattleResolveCover(target);
    BattleCalcTargStats(target->targetSlot);
    if (target->targetSlot != targetSlot) {
        // someone covered the target
        BattleClearLastEntryCamera();
        g_CurrentAction->hitFlags |= ACTION_COVERED;
    }

    targetSlot = g_CurrentAction->targetSlot;
    BattleCalcAffinityFlags();
    BattleResolveAffinityPreDamage();
    if (g_CurrentAction->elements & ELEMENT_RESTORATIVE) {
        g_CurrentAction->damageFlags |= DAMAGE_HEAL;
    }
    if (!(g_CurrentAction->attackFlags & ATTACK_DAMAGES_HP)) {
        g_CurrentAction->damageFlags |= DAMAGE_MP;
    }
    if (g_BattleState.combatant[targetSlot].stateFlags & UNIT_AUTO_EVADE) {
        g_CurrentAction->hitFlags |= ACTION_MISS;
    }
    if (!(g_CurrentAction->hitFlags & ACTION_MISS)) {
        BattleDmgFormulaRun();
    }
    BattleApplyActionEffect(EFFECT_PHASE_AFTER_DAMAGE);
    if (g_CurrentAction->power == 0) {
        g_CurrentAction->hitFlags |= ACTION_NO_DAMAGE;
    }
    if (BattleUnitIsImmuneToAttack(targetSlot) != 0) {
        g_CurrentAction->affinityFlags = AFFINITY_NULLIFY;
    }

    isReflected = 0;
    BattleResolveAffinityPostDamage();
    if (!(g_CurrentAction->attackFlags & ATTACK_NO_REFLECT) && !((g_BattleReflectedMask >> targetSlot) & 1)) {
        isReflected = (g_CurrentAction->targetStatus >> 18) & 1; // STATUS_REFLECT
    }
    if (!(g_CurrentAction->attackFlags & ATTACK_HITS_LIVING) && !isReflected &&
        !(g_CurrentAction->targetStatus & STATUS_DEATH) &&
        !(g_CurrentAction->affinityFlags & (AFFINITY_DEATH | AFFINITY_ABSORB | AFFINITY_FULL_CURE))) {
        g_CurrentAction->hitFlags |= ACTION_MISS;
    }

    if (!(g_CurrentAction->hitFlags & ACTION_MISS)) {
        g_CurrentAction->landedHitCount++;
        target->flags |= TARGET_ENTRY_HIT;
        BattleApplyActionEffect(EFFECT_PHASE_LANDED_HIT);
        if (g_CurrentAction->actorSlot != targetSlot) {
            g_CurrentAction->hitMask |= 1 << targetSlot;
        }
#ifdef STEAL_ON_EVERY_HIT
        if (g_CurrentAction->hitFlags & ACTION_STEAL) {
#else
        if ((g_CurrentAction->hitFlags & ACTION_STEAL) && (g_CurrentAction->multiHitsLeft <= STEAL_HITS_REMAINING)) {
#endif
            BattleAttemptStealFromEnemy();
        }
        if (isReflected) {
            // Return an enemy spell to its source. For friendly fire, reuse the first opponent
            // rolled for this reflector until the next attack in the sequence.
            if (BattleIsOpposingTeams(sourceSlot, targetSlot) != 0) {
                reflectedTarget = sourceSlot;
            } else {
                if (g_BattleReflectTargets[targetSlot] == -1) {
                    g_BattleReflectTargets[targetSlot] = SysGetHighestBitNumber(BattleGetRndOpponentBit(targetSlot));
                }
                reflectedTarget = g_BattleReflectTargets[targetSlot];
            }
            g_BattlePassFlags |= PASS_REFLECTED;
            g_BattleNextPassTargetMasks[targetSlot] |= 1 << reflectedTarget;
            BattleClearHitResult();
            reflector = g_CurrentAction->turnWork;
            // Permanent Reflect works once per attack. A temporary charge at zero
            // still bounces this hit, then queues removal of the status.
            if (reflector->statusProtectionMask & STATUS_REFLECT) {
                g_BattleReflectedMask |= 1 << targetSlot;
            } else if (reflector->reflectsLeft != 0) {
                reflector->reflectsLeft--;
            } else {
                g_CurrentAction->targetStatusChanges[STATUS_CURE] |= STATUS_REFLECT;
            }
            g_CurrentAction->hitFlags |= ACTION_NO_DAMAGE;
            target->flags |= TARGET_ENTRY_REFLECT;
            if (targetSlot < NUM_PARTY) {
                g_CurrentAction->hurtAnimId = ANIM_REFLECT;
            }
        }
        if (g_CurrentAction->hitFlags & ACTION_BARRIER) {
            target->flags |= TARGET_ENTRY_BARRIER;
        }
        if (g_CurrentAction->hitFlags & ACTION_M_BARRIER) {
            target->flags |= TARGET_ENTRY_M_BARRIER;
        }
    } else {
        BattleClearHitResult();
    }

    if (targetSlot < NUM_PARTY) {
        damageCap = g_BattleWork.party[targetSlot].capHP;
        mpCap = g_BattleWork.party[targetSlot].capMP;
    } else {
        damageCap = MAX_HP;
        mpCap = MAX_MP;
    }
    if (g_CurrentAction->damageFlags & DAMAGE_MP) {
        damageCap = mpCap;
    }
    if (damageCap < g_CurrentAction->damage) {
        g_CurrentAction->damage = damageCap;
    }
    if (BattleIsDamageNullified(targetSlot) != 0) {
        g_CurrentAction->damage = 0;
    }
    if (g_CurrentAction->damage != 0) {
        // All Lucky 7s uses the actor's HP before the action, even on a reflected hit.
        damageCap = g_BattleWork.turn[g_CurrentAction->actorSlot].prevHP;
        if (damageCap == LUCKY_7777) {
            g_CurrentAction->damage = damageCap;
        }
    }

    // What to show for this hit
    hitFlags = g_CurrentAction->hitFlags;
    if (!(hitFlags & (ACTION_MISS | ACTION_NO_DAMAGE))) {
        if (!(g_CurrentAction->damageFlags & DAMAGE_HEAL) && (g_CurrentAction->actorSlot != targetSlot)) {
            g_CurrentAction->provokedMask |= 1 << targetSlot;
        }
        if (g_CurrentAction->displayDamage == DAMAGE_TEXT_MISS) {
            g_CurrentAction->displayDamage = g_CurrentAction->damage;
        }
        g_CurrentAction->targetImpactEffectId = g_CurrentAction->impactEffectId;
        if (g_CurrentAction->damageFlags & DAMAGE_CRITICAL) {
            g_CurrentAction->targetImpactSfxId = g_CurrentAction->impactSfxIds[IMPACT_CRITICAL];
        } else {
            g_CurrentAction->targetImpactSfxId = g_CurrentAction->impactSfxIds[IMPACT_NORMAL];
        }
        if ((g_CurrentAction->damageFlags & DAMAGE_HEAL) || (g_CurrentAction->displayDamage == 0)) {
            g_CurrentAction->hurtAnimId = ANIM_NO_REACTION;
        } else {
            BattleSelectHurtAnim(0);
        }
    } else if (hitFlags & ACTION_MISS) {
        g_CurrentAction->targetImpactSfxId = g_CurrentAction->impactSfxIds[IMPACT_MISS];
    } else {
        g_CurrentAction->targetImpactSfxId = g_CurrentAction->impactSfxIds[IMPACT_NORMAL];
        if (g_CurrentAction->affinityFlags & AFFINITY_DEATH) {
            BattleSelectHurtAnim(0);
        }
    }

    if (!(g_CurrentAction->hitFlags & ACTION_MISS)) {
        // Change the statuses that the target isn't protected against. Slow and Haste replace each
        // other, Sadness and Fury cancel each other
        changeableStatuses = ~g_CurrentAction->targetProtectionStatus;
        oldStatus = g_CurrentAction->targetStatus;
        newStatus = oldStatus;
        for (pair = 0; pair < LEN(g_BattleOpposedStatuses); pair++) {
            for (side = 0; side < LEN(g_BattleOpposedStatuses[pair]); side++) {
                if (g_CurrentAction->targetStatusChanges[STATUS_INFLICT] & g_BattleOpposedStatuses[pair][side]) {
                    if ((pair == STATUS_PAIR_MOOD) &&
                        (newStatus & g_BattleOpposedStatuses[STATUS_PAIR_MOOD][side ^ 1])) {
                        g_CurrentAction->targetStatusChanges[STATUS_INFLICT] &=
                            ~g_BattleOpposedStatuses[STATUS_PAIR_MOOD][side];
                    }
                    g_CurrentAction->targetStatusChanges[STATUS_CURE] |= g_BattleOpposedStatuses[pair][side ^ 1];
                }
            }
        }
        if (g_CurrentAction->displayDamage == DAMAGE_TEXT_DEATH) {
            changeableStatuses |= STATUS_DEATH;
        }
        // Apply in order. A cure wins over a simultaneous infliction, then toggles run last.
        newStatus |= g_CurrentAction->targetStatusChanges[STATUS_INFLICT] & changeableStatuses;
        newStatus &= ~(g_CurrentAction->targetStatusChanges[STATUS_CURE] & changeableStatuses);
        newStatus ^= g_CurrentAction->targetStatusChanges[STATUS_TOGGLE] & changeableStatuses;
        g_CurrentAction->targetStatus = newStatus;
        g_BattleState.combatant[targetSlot].status = newStatus;
        if (oldStatus != newStatus) {
            if (newStatus & g_CurrentAction->targetStatusChangeMask) {
                if (g_CurrentAction->actorSlot != targetSlot) {
                    g_CurrentAction->provokedMask |= 1 << targetSlot;
                }
            }
            if ((oldStatus ^ newStatus) & STATUS_DEATH) {
                BattleSelectHurtAnim(oldStatus & STATUS_DEATH);
            } else {
                target->flags |= TARGET_ENTRY_STATUS;
            }
        } else {
            g_CurrentAction->hitFlags |= ACTION_STATUS_UNCHANGED;
        }
    } else {
        g_CurrentAction->hitFlags |= ACTION_STATUS_UNCHANGED;
    }

    BattleApplyDamageAndChargeLimitGauge();
    if ((g_CurrentAction->hitFlags & (ACTION_MISS | ACTION_SHOW_MISS)) == (ACTION_MISS | ACTION_SHOW_MISS)) {
        g_CurrentAction->hitFlags &= ~ACTION_NO_DAMAGE;
    }
    if (!(g_CurrentAction->hitFlags & ACTION_NO_DAMAGE)) {
        BattleCreateImpactData(target, g_CurrentAction->displayDamage, g_CurrentAction->damageFlags,
                               g_CurrentAction->targetImpactSfxId, g_CurrentAction->targetImpactEffectId);
    } else if (g_CurrentAction->hitFlags & ACTION_STATUS_UNCHANGED) {
        BattleQueueUnassignedResultDisplay(target);
    }
    if (!(g_CurrentAction->attackFlags & ATTACK_NO_DRAIN)) {
        BattleApplyDefaultAbsorbEffect();
    }
    if (g_CurrentAction->actionFlags & ACTION_MP_ABSORB) {
        BattleAddPendingAbsorb(g_CurrentAction->sourceSlot, g_CurrentAction->targetSlot, g_CurrentAction->damage / 100,
                               ABSORB_MP);
    }
    if (g_CurrentAction->actionFlags & ACTION_HP_ABSORB) {
        BattleAddPendingAbsorb(g_CurrentAction->sourceSlot, g_CurrentAction->targetSlot, g_CurrentAction->damage / 10,
                               ABSORB_HP);
    }
    if (targetSlot < NUM_PARTY && g_CurrentAction->actorSlot >= START_ENEMY) {
        if (g_CurrentAction->partyWork->enemySkillMateriaData && (g_CurrentAction->cmdIndex == CMD_ENEMY_SKILL)) {
            BattleLearnEnemySkill();
        }
    }

    target->targetStatus = g_BattleState.combatant[targetSlot].status;
    target->hurtAnimId = g_CurrentAction->hurtAnimId;
    if (g_CurrentAction->hitFlags & ACTION_COVERED) {
        target->hurtAnimId = ANIM_COVER;
    }
    if (g_BattleState.combatant[targetSlot].status & STATUS_DEATH) {
        target->flags = (target->flags | TARGET_ENTRY_KILL) & ~TARGET_ENTRY_STATUS;
        g_CurrentAction->killedMask |= 1 << targetSlot;
        if (g_CurrentAction->cmdIndex == CMD_FLASH) {
            if (g_BattleData.actors[targetSlot].deathType < DEATH_BOSS) {
                g_BattleData.actors[targetSlot].deathType = DEATH_RISE;
            }
            BattleCreateImpactData(target, DAMAGE_TEXT_DEATH, 0, g_CurrentAction->targetImpactSfxId,
                                   g_CurrentAction->impactEffectId);
        }
    }
}

void BattleSelectHurtAnim(s32 isRevived) {
    if (isRevived) {
        if (g_CurrentAction->targetSlot >= START_ENEMY) {
            g_CurrentAction->hurtAnimId = ANIM_APPEAR;
        }
    } else {
        if (g_CurrentAction->targetStatus & STATUS_STOP) {
            g_CurrentAction->hurtAnimId = ANIM_HURT_TURN;
        } else if (g_CurrentAction->targetStatus & STATUS_FROG) {
            g_CurrentAction->hurtAnimId = ANIM_HURT_FROG;
        } else {
            g_CurrentAction->hurtAnimId = BattleGetHurtAnimScript();
        }
    }
}

void BattleCalcTargStats(s32 targetSlot) {
    s32 i;

    g_CurrentAction->targetSlot = targetSlot;
    g_CurrentAction->targetEnemyTypeIndex = -1;
    g_CurrentAction->reserved = 0;
    g_CurrentAction->damageFlags = 0;
    g_CurrentAction->targetDefense = 0;
    g_CurrentAction->damage = 0;
    g_CurrentAction->facingFlags = 0;
    g_CurrentAction->hitFlags = g_CurrentAction->actionFlags;
    g_CurrentAction->targetAttackPercent = g_CurrentAction->attackPercent;
    g_CurrentAction->hurtAnimId = g_BattleState.combatant[targetSlot].evadeActionId;
    g_CurrentAction->targetStatus = g_BattleState.combatant[targetSlot].status;
    g_CurrentAction->targetLevel = g_BattleState.combatant[targetSlot].level;
    g_CurrentAction->targetHP = g_BattleState.combatant[targetSlot].curHP;
    g_CurrentAction->targetMP = g_BattleState.combatant[targetSlot].curMP;
    g_CurrentAction->turnWork = &g_BattleWork.turn[targetSlot];

    if (targetSlot < NUM_PARTY) {
        g_CurrentAction->partyWork = &g_BattleWork.party[targetSlot];
    } else {
        g_CurrentAction->partyWork = (BattlePartyWork*)-1;
    }

    g_CurrentAction->targetImpactSfxId = -1;
    g_CurrentAction->targetImpactEffectId = -1;
    g_CurrentAction->displayDamage = DAMAGE_TEXT_MISS;

    BattleClearHitResult();

    if (g_CurrentAction->power == 0) {
        g_CurrentAction->hurtAnimId = ANIM_NO_REACTION;
    }

    if (BattleRollStatusHit()) {
        g_CurrentAction->targetStatusChangeMask = 0;
        for (i = 0; i < LEN(g_CurrentAction->statusChanges); i++) {
            g_CurrentAction->targetStatusChanges[i] = g_CurrentAction->statusChanges[i];
            if (i == STATUS_INFLICT && (g_CurrentAction->targetStatus & STATUS_PETRIFY)) {
                g_CurrentAction->targetStatusChanges[i] = 0;
            }
            g_CurrentAction->targetStatusChangeMask |= g_CurrentAction->targetStatusChanges[i];
        }
    } else if (g_CurrentAction->power == 0) {
        g_CurrentAction->hitFlags |= ACTION_MISS;
    }

    g_CurrentAction->targetProtectionStatus = BattleGetStatusProtectionMask(
        g_CurrentAction->targetSlot, 1, g_CurrentAction->targetStatusChanges[STATUS_CURE] & STATUS_DEATH);
    if (g_CurrentAction->attackFlags & ATTACK_USE_DEFENCE) {
        if (!(g_CurrentAction->attackFlags & ATTACK_MAGICAL)) {
            g_CurrentAction->targetDefense = BattleApplyStatMult(
                targetSlot, g_BattleState.combatant[targetSlot].physDefence, STAT_MULT_PHYS_DEFENCE);
        } else {
            g_CurrentAction->targetDefense =
                BattleApplyStatMult(targetSlot, g_BattleState.combatant[targetSlot].magDefence, STAT_MULT_MAG_DEFENCE);
        }
    }

    if (g_CurrentAction->targetDefense > MAX_DEFENCE) {
        g_CurrentAction->targetDefense = MAX_DEFENCE;
    }

    if (targetSlot >= START_ENEMY) {
        g_CurrentAction->targetEnemyTypeIndex =
            g_BattleData.activeEncounter.formation[targetSlot - START_ENEMY].enemyTypeIndex;
    }
}

void BattleClearHitResult(void) {
    g_CurrentAction->targetStatusChanges[STATUS_INFLICT] = 0;
    g_CurrentAction->targetStatusChanges[STATUS_CURE] = 0;
    g_CurrentAction->targetStatusChanges[STATUS_TOGGLE] = 0;
    g_CurrentAction->targetStatusChangeMask = 0;
    g_CurrentAction->affinityFlags = 0;
    g_CurrentAction->damage = 0;
}

void BattleQueueFailedAction(s32 textId) {
#ifdef NAME_ENEMY_IN_FAILURE_MESSAGE
    u16 msgArgs[2];
    s32 animId = ANIM_STEP_FORWARD;
    u8 letterIndex; // of the letter behind an enemy's name
#else
    s32 animId = ANIM_STEP_FORWARD;
#endif

    // The magic commands and Limits have their own animation; the others step forward and back
    switch (g_CurrentAction->cmdIndex) {
    case CMD_MAGIC:
        animId = ANIM_CAST_MAGIC;
        break;
    case CMD_SUMMON:
        animId = ANIM_CAST_SUMMON;
        break;
    case CMD_ENEMY_SKILL:
        animId = ANIM_CAST_ENEMY_SKILL;
        break;
    case CMD_LIMIT:
        animId = ANIM_EFFECT_WAIT;
        break;
    }

    if (g_CurrentAction->actorSlot < NUM_PARTY) {
        BattleQueueActorAnim(animId);
        if (textId != -1) {
            BattleQueueMessage(textId);
            BattleQueueActorAnim(ANIM_IDLE);
        }
        if (animId == ANIM_STEP_FORWARD) {
            BattleQueueActorAnim(ANIM_STEP_BACK);
        }
    } else if (textId != -1) {
#ifdef NAME_ENEMY_IN_FAILURE_MESSAGE
        msgArgs[0] = g_CurrentAction->actorSlot;
        msgArgs[1] = -1;
        letterIndex = g_BattleWork.turn[g_CurrentAction->actorSlot].nameLetterIndex;
        if (letterIndex != 0xFF) {
            msgArgs[1] = letterIndex;
        }
        BattleAddStringToDisplay(g_CurrentAction->actorSlot, textId, 1, msgArgs);
#else
        BattleQueueMessage(textId);
#endif
    }
}

// Check the status snapshot, then charge live MP once. A skipped check
// also waives payment. Every path clears the cost, including failures.
s32 BattleCheckActionBlocked(void) {
    s32 statusBlocksCast;
    s32 failed;
    s32 failureText;

    failed = 0;
    if (!(g_BattleState.combatant[g_CurrentAction->actorSlot].stateFlags & UNIT_SKIP_ACTION_CHECKS) &&
        (g_CurrentAction->animId != ANIM_SELF_EFFECT)) {
        statusBlocksCast = 0;

        if (g_CurrentAction->attackerStatus & STATUS_SILENCE) {
            switch (g_CurrentAction->cmdIndex) {
            case CMD_MAGIC:
            case CMD_SUMMON:
            case CMD_ENEMY_SKILL:
            case CMD_W_MAGIC:
            case CMD_W_SUMMON:
                statusBlocksCast = 1;
                break;
            case CMD_ENEMY_ATTACK:
                if (g_CurrentAction->mpCost != 0) {
                    statusBlocksCast = 1;
                }
                break;
            }
        }

        if (g_CurrentAction->attackerStatus & STATUS_FROG) {
            switch (g_CurrentAction->cmdIndex) {
            case CMD_ATTACK:
            case CMD_ITEM:
                break;
            case CMD_MAGIC:
            case CMD_W_MAGIC:
                // Toad can still be cast while a frog
                if (g_CurrentAction->absoluteActionIndex != ATTACK_ID_TOAD) {
                    statusBlocksCast = 1;
                }
                break;
            case CMD_ENEMY_ATTACK:
                if (g_CurrentAction->mpCost != 0) {
                    statusBlocksCast = 1;
                }
                break;
            default:
                statusBlocksCast = 1;
                break;
            }
        }

        failureText = -1;
        if (statusBlocksCast == 0) {
            if (g_BattleState.combatant[g_CurrentAction->actorSlot].curMP >= g_CurrentAction->mpCost) {
                g_BattleState.combatant[g_CurrentAction->actorSlot].curMP -= g_CurrentAction->mpCost;
            } else {
                failureText = (g_CurrentAction->actorSlot < NUM_PARTY) ? BATTLE_TEXT_NOT_ENOUGH_MP
                                                                       : BATTLE_TEXT_SKILL_POWER_USED_UP;
                BattleQueueFailedAction(failureText);
                failed = 1;
            }
        } else {
            BattleQueueFailedAction(failureText);
            failed = 1;
        }
    }
    g_CurrentAction->mpCost = 0;
    return failed;
}

s32 BattleUnitIsImmuneToAttack(s32 unitSlot) {
    s32 result;
    s32 flags;

    result = 0;
    if (g_CurrentAction->attackFlags & ATTACK_MAGICAL) {
        flags = g_BattleState.combatant[unitSlot].stateFlags & UNIT_IMMUNE_MAGICAL;
        result = flags != 0;
    } else if (g_BattleState.combatant[unitSlot].stateFlags & UNIT_IMMUNE_PHYSICAL) {
        result = 1;
    }

    return result;
}

static s32 BattleIsDamageNullified(s32 unitSlot) {
    return BattleUnitIsImmuneToAttack(unitSlot) != 0 ||
           (g_BattleState.combatant[unitSlot].status & (STATUS_PEERLESS | STATUS_PETRIFY)) != 0;
}

#define STATUS_CHANCE_CERTAIN 252 // the highest chance attack data can give (63 * 4); no roll from here on

// Decides whether the current action's status changes land on the current target.
// Returns 1 if they do, 0 otherwise. Some cases skip the roll entirely.
// Bug: the roll of 1 to 100 has to be below the chance, so a chance of 100 can still fail.
s32 BattleRollStatusHit(void) {
    s32 chance;
    s32 levelDiff;
    s32 statDiff;
    s32 mask;
    s32 result;

    chance = g_CurrentAction->statusChangeChance;

    // The differences end up unused
    levelDiff = g_CurrentAction->characterLevel - g_CurrentAction->targetLevel;
    statDiff = g_BattleState.combatant[g_CurrentAction->actorSlot].magAttack -
               g_BattleState.combatant[g_CurrentAction->targetSlot].magDefence;

    mask = g_CurrentAction->statusChanges[STATUS_INFLICT] | g_CurrentAction->statusChanges[STATUS_CURE] |
           g_CurrentAction->statusChanges[STATUS_TOGGLE];
    result = 1;

    if (g_CurrentAction->characterLevel < g_CurrentAction->targetLevel) {
        levelDiff *= 2;
        statDiff /= 16;
    } else {
        levelDiff /= 2;
        statDiff /= 8;
    }

    if ((g_CurrentAction->targetStatus & STATUS_FROG) == mask) {
        chance = STATUS_CHANCE_CERTAIN;
    }

    if ((g_CurrentAction->targetStatus & STATUS_SMALL) == mask) {
        chance = STATUS_CHANCE_CERTAIN;
    }

    if (g_CurrentAction->targetSlot < NUM_PARTY && (mask & (STATUS_HASTE | STATUS_SHIELD | STATUS_BERSERK))) {
        chance = STATUS_CHANCE_CERTAIN;
    }

    if (chance < STATUS_CHANCE_CERTAIN) {
        const s32 multiTargetFlags = TARGET_MULTIPLE_DEFAULT | TARGET_TOGGLE_MULTIPLE;

        chance += chance * g_CurrentAction->powerBonusPercent / 100;

        if (((g_CurrentAction->targetFlags & multiTargetFlags) != TARGET_MULTIPLE_DEFAULT) &&
            (g_CurrentAction->targetCount >= 2)) {
            chance = (chance * 2) / 3;
        }

        if (g_CurrentAction->quadraHitsLeft != 0) {
            chance >>= 1;
        }

        if ((u8)SysGetRandomByteRange(100) + 1 >= chance) {
            result = 0;
        }
    }

    if ((mask & STATUS_DEATH) && ((g_BattleWork.escapedUnitMask >> g_CurrentAction->targetSlot) & 1)) {
        result = 0;
    }

    return result;
}

// Shows a miss when none of the action's statuses changed anything on a target that isn't immune
static void BattleQueueUnassignedResultDisplay(BattleQueueTargetEntry* entry) {
    s8 impactIndex;

    if ((g_CurrentAction->statusChanges[STATUS_INFLICT] | g_CurrentAction->statusChanges[STATUS_CURE] |
         g_CurrentAction->statusChanges[STATUS_TOGGLE]) &
        ~g_CurrentAction->targetProtectionStatus) {
        impactIndex = entry->impactIndex;
        if (impactIndex == -1) {
            BattleCreateImpactData(entry, DAMAGE_TEXT_MISS, 0, -1, impactIndex); // no effect either: also -1
        }
    }
}

void BattleApplyDamageAndChargeLimitGauge(void) {
    BattleUnit* target = &g_BattleState.combatant[g_CurrentAction->targetSlot];
    s32 isHeal = g_CurrentAction->damageFlags & DAMAGE_HEAL;
    u32 oldValue;
    u32 baseCharge;
    s32 mult;
    s32 limitBar;

    if (g_CurrentAction->damage == 0) {
        return;
    }

    if (g_CurrentAction->damageFlags & DAMAGE_MP) {
        oldValue = target->curMP;
        target->curMP = SysAddSubWithMaxMinBound(oldValue, g_CurrentAction->damage, target->maxMP, isHeal);
        return;
    }

    oldValue = target->curHP;
    target->curHP = SysAddSubWithMaxMinBound(oldValue, g_CurrentAction->damage, target->maxHP, isHeal);
    if (target->curHP == 0 && oldValue != 0) {
        target->status |= STATUS_DEATH;

        if (g_CurrentAction->actionFlags & ACTION_MORPH) {
            BattleMorphEnemy();
        }
    }

    // only party members charge their limit gauge, and only from enemy attacks
    if (g_CurrentAction->targetSlot >= NUM_PARTY || g_CurrentAction->actorSlot < START_ENEMY || isHeal) {
        return;
    }

    if (g_CurrentAction->partyWork->limitLevel >= 4 ||
        g_BattleWork.turn[g_CurrentAction->targetSlot].miscFlags & BATTLE_MISC_TRANSFORMED) {
        return;
    }

    mult = 256;
    limitBar = g_CurrentAction->partyWork->limitBar;
    if (g_CurrentAction->partyWork->limitBreakHPDivisor == 0) {
        SysSetEngineErrorCode(BATTLE_ERROR_LIMIT_DIVISOR, g_CurrentAction->partyWork, limitBar);
        return;
    }

    // charge = damage * 300 / maxHP * 256 / limitBreakHPDivisor, doubled under
    // Fury and halved under Sadness, capped at a full gauge (255)
    baseCharge = g_CurrentAction->damage * 300 / target->maxHP;
    if (g_CurrentAction->targetStatus & STATUS_FURY) {
        mult = 512;
    } else if (g_CurrentAction->targetStatus & STATUS_SADNESS) {
        mult = 128;
    }
    limitBar += baseCharge * mult / g_CurrentAction->partyWork->limitBreakHPDivisor;
    if (limitBar > LIMIT_GAUGE_FULL) {
        limitBar = LIMIT_GAUGE_FULL;
    }

    g_CurrentAction->partyWork->limitBar = limitBar;
}

// BattleActionExecute settles the totals after the hits of each pass.
// With both bits set, HP reuses the amount already capped to MP. On a
// healing hit the MP branch also negates it before HP negates it again.
void BattleAddPendingAbsorb(s32 sourceSlot, s32 targetSlot, s32 amount, s32 kinds) {
    s32 isHeal = g_CurrentAction->damageFlags & DAMAGE_HEAL;

    if (kinds & ABSORB_MP) {
        if (targetSlot == g_CurrentAction->targetSlot) {
            if (g_CurrentAction->targetMP < amount) {
                amount = g_CurrentAction->targetMP;
            }
        }
        if (isHeal) {
            amount = -amount;
        }
        g_BattleWork.turn[sourceSlot].pendingMpAbsorb -= amount;
    }
    if (kinds & ABSORB_HP) {
        if (targetSlot == g_CurrentAction->targetSlot) {
            if (g_CurrentAction->targetHP < amount) {
                amount = g_CurrentAction->targetHP;
            }
        }
        if (isHeal) {
            amount = -amount;
        }
        g_BattleWork.turn[sourceSlot].pendingHpAbsorb -= amount;
    }
}

static void BattleApplyDefaultAbsorbEffect(void) {
    s32 damagedKind = ABSORB_HP;
    s32 kinds;

    if (g_CurrentAction->damageFlags & DAMAGE_MP) {
        damagedKind = ABSORB_MP;
    }
    kinds = g_CurrentAction->attackFlags & ATTACK_DRAIN_SAME ? 0 : ABSORB_MP | ABSORB_HP;

    BattleAddPendingAbsorb(g_CurrentAction->sourceSlot, g_CurrentAction->targetSlot, g_CurrentAction->damage,
                           damagedKind | kinds);
}
