static void BattleDropUnreachableTargets(void);
static void BattleApplyPendingAbsorb(s32 unitSlot, s32 isMp);
static void BattleMainDmgCalculation(s32 sourceSlot, s32 targetSlot);

// Action resolution
//
// A command can have several attacks in sequence (Tifa's reels, 4x-Cut).
// Each attack can take several passes (Reflect, Quadra Magic). Within a pass,
// each source has a set of targets and can roll several hits against that set.
void BattleActionExecute(void) {
    s32 i;

    g_BattlePassFlags = 0;

    if (g_CurrentAction->animId == -1) {
        return;
    }

    if (g_CurrentAction->failReasonTextId != -1) {
        BattleQueueFailedAction(g_CurrentAction->failReasonTextId);
        return;
    }

    if (g_CurrentAction->cmdIndex <= CMD_ENEMY_ATTACK && BattleCheckActionBlocked()) {
        return;
    }

    if (g_CurrentAction->materiaEffects) {
        BattleApplyMateriaEffects(g_CurrentAction->materiaEffects);
    }

    g_CurrentAction->sequenceTargetsMask = g_CurrentAction->allowedTargetsMask;
#ifdef SCALED_WEAPON_POWER
    g_CurrentAction->basePower = g_CurrentAction->power;
#endif
    g_CurrentAction->sequenceLength--;

    while (g_CurrentAction->sequenceLength != -1) {
        for (i = 0; i < LEN(g_CurrentAction->sequenceActions); i++) {
            s32 action = g_CurrentAction->sequenceActions[i];
            if (action == SEQUENCE_ACTION_EMPTY) {
                continue;
            }

            g_CurrentAction->sequenceActions[i] = SEQUENCE_ACTION_EMPTY;
            g_CurrentAction->absoluteActionIndex = action & ~SEQUENCE_ACTION_CRITICAL;
            g_CurrentAction->displayActionIndex = action & ~SEQUENCE_ACTION_CRITICAL;
            g_CurrentAction->targetFlags = TARGET_FLAGS_UNSET;

            BattleReloadAttackData();
            if (action & SEQUENCE_ACTION_CRITICAL) {
                g_CurrentAction->attackFlags &= ~ATTACK_NO_SURE_CRITICAL;
            }
            break;
        }

        g_BattleReflectedMask = 0;

        g_CurrentAction->allowedTargetsMask = g_CurrentAction->sequenceTargetsMask;
        g_CurrentAction->multiHitCount = g_CurrentAction->multiHitsLeft;

        BattleSelectTargets();
        BattleDropUnreachableTargets();

        if (g_CurrentAction->actionFlags & ACTION_SKIP_DEAD_TARGETS) {
            for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                if (((g_CurrentAction->allowedTargetsMask >> i) & 1) &&
                    (g_BattleState.combatant[i].status & STATUS_DEATH)) {
                    g_CurrentAction->allowedTargetsMask = g_CurrentAction->allowedTargetsMask & ~(1 << i);
                }
            }
            if (!g_CurrentAction->allowedTargetsMask) {
                BattleQueueActorAnim(g_CurrentAction->animId);
                break;
            }
        } else if (!g_CurrentAction->allowedTargetsMask) {
            BattleQueueFailedAction(g_CurrentAction->failReasonTextId);
            break;
        }

        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            g_BattleNextPassTargetMasks[i] = 0;
            g_BattleReflectTargets[i] = -1;
        }

        BattleSetFormulaAndAttackStat();

        g_BattlePassFlags |= PASS_PENDING | PASS_FIRST;
        // A reflected spell keeps the original actor but changes the source.
        // The first pass starts with only the actor's row populated.
        g_BattleNextPassTargetMasks[g_CurrentAction->actorSlot] = g_CurrentAction->allowedTargetsMask;

        while (g_BattlePassFlags & PASS_PENDING) {
            if (g_BattlePassFlags & (PASS_REFLECTED | PASS_QUADRA)) {
                g_BattlePassFlags &= ~PASS_REFLECTED;

                if (g_CurrentAction->cmdIndex != CMD_SUMMON) {
                    g_CurrentAction->queueEntryType = QUEUE_ENTRY_EFFECT_ONLY;
                }
            }

            // Take a snapshot before resolving hits. Even an earlier slot reflecting
            // onto a later slot must wait for the next pass.
            for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                g_BattlePassTargetMasks[i] = g_BattleNextPassTargetMasks[i];
                g_BattleNextPassTargetMasks[i] = 0;
            }

            for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                s32 sourceTargets = g_BattlePassTargetMasks[i];

                if (!sourceTargets) {
                    continue;
                }

                g_CurrentAction->sourceSlot = i;
                g_CurrentAction->landedHitCount = 0;
                g_CurrentAction->multiHitsLeft = g_CurrentAction->multiHitCount;

                BattleSaveActionQueuePos();
                BattleQueueCurrentAction(sourceTargets);

                // An ordinary attack uses zero as its repeat count but still runs once.
                while (1) {
                    const s32 multiTargetFlags = TARGET_TOGGLE_MULTIPLE | TARGET_MULTIPLE_DEFAULT;
                    s32 pickRandomTarget = g_CurrentAction->multiHitsLeft != 0;
                    s32 targetSlot;

                    g_CurrentAction->allowedTargetsMask = sourceTargets;
                    if (g_CurrentAction->quadraHitsLeft &&
                        (g_CurrentAction->targetFlags & multiTargetFlags) != TARGET_MULTIPLE_DEFAULT) {
                        pickRandomTarget = 1;
                    }

                    if (g_CurrentAction->targetFlags & TARGET_RANDOM) {
                        pickRandomTarget = 1;
                    }

                    if (g_CurrentAction->cmdIndex == CMD_SUMMON) {
                        pickRandomTarget = 0;
                    }

                    if (pickRandomTarget) {
                        g_CurrentAction->allowedTargetsMask = SysSelectRandomBit(g_CurrentAction->allowedTargetsMask);
                    }

                    for (targetSlot = 0; targetSlot < NUM_BATTLE_ACTOR; targetSlot++) {
                        if ((g_CurrentAction->allowedTargetsMask >> targetSlot) & 1) {
                            BattleMainDmgCalculation(i, targetSlot);
                        }
                    }

                    if (g_CurrentAction->multiHitsLeft == 0 || --g_CurrentAction->multiHitsLeft == 0) {
                        break;
                    }
                }

                BattleEndQueueTargets();
                BattleApplyActionEffect(EFFECT_PHASE_ACTION_END);
            }

            // Drain is paid to each source after every hit in the pass has resolved.
            for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                if (g_BattleWork.turn[i].pendingHpAbsorb) {
                    BattleApplyPendingAbsorb(i, 0);
                }

                if (g_BattleWork.turn[i].pendingMpAbsorb) {
                    BattleApplyPendingAbsorb(i, 1);
                }
            }

            // Process reflected hits before spending another Quadra Magic cast.
            if (!(g_BattlePassFlags & PASS_REFLECTED)) {
                if (g_CurrentAction->quadraHitsLeft) {
                    g_CurrentAction->quadraHitsLeft--;
                }

                if (g_CurrentAction->quadraHitsLeft) {
                    // Only the original JP release goes back to the full sequence
                    // target mask. Other versions keep the last hit's selection.
#ifdef QUADRA_RESELECT_FROM_SEQUENCE
                    s32 nextCastTargets = g_CurrentAction->sequenceTargetsMask;
#else
                    s32 nextCastTargets = g_CurrentAction->allowedTargetsMask;
#endif
                    if (g_CurrentAction->cmdIndex == CMD_SUMMON) {
                        nextCastTargets = g_BattleData.targetableMask & ENEMY_TEAM_MASK;
                    }

                    if (nextCastTargets) {
                        s32 targetSlot;
                        for (targetSlot = 0; targetSlot < NUM_BATTLE_ACTOR; targetSlot++) {
                            if (g_BattleState.combatant[targetSlot].status & STATUS_DEATH) {
                                nextCastTargets &= ~(1 << targetSlot);
                            }
                        }

                        g_BattleNextPassTargetMasks[g_CurrentAction->actorSlot] = nextCastTargets;
                        if (!nextCastTargets) {
                            g_CurrentAction->quadraHitsLeft = 0;
                        }
                    }
                }
                if (g_CurrentAction->quadraHitsLeft) {
                    g_BattlePassFlags |= PASS_QUADRA;
                } else {
                    g_BattlePassFlags &= ~PASS_PENDING;
                }
            }

            if (g_CurrentAction->actionFlags & ACTION_KEEP_CAMERA) {
                g_CurrentAction->cameraIdSingle = CAM_SCRIPT_KEEP;
            } else {
                g_CurrentAction->cameraIdSingle = CAM_SCRIPT_IDLE;
            }
            g_CurrentAction->cameraIdMulti = g_CurrentAction->cameraIdSingle;
        }

        if (g_CurrentAction->animId == ANIM_4X_CUT) {
            g_CurrentAction->animId = ANIM_4X_CUT_2;
        } else if (g_CurrentAction->animId == ANIM_4X_CUT_2) {
            g_CurrentAction->animId = ANIM_4X_CUT_3;
        } else if (g_CurrentAction->animId == ANIM_4X_CUT_3) {
            g_CurrentAction->animId = ANIM_4X_CUT_4;
        } else if (g_CurrentAction->animId == ANIM_2X_CUT) {
            g_CurrentAction->animId = ANIM_2X_CUT_2;
            g_CurrentAction->sequenceTargetsMask = g_CurrentAction->allowedTargetsMask;
        }

        g_CurrentAction->sequenceLength--;
    }

    if (g_CurrentAction->actionFlags & ACTION_END_POSE) {
        BattleQueueActorAnim(ANIM_END_SEQUENCE);
    }

    if (g_CurrentAction->endTextId != -1) {
        BattleQueueMessage(g_CurrentAction->endTextId);
    }
}
