// Command script handlers. Each command resolves its attack data, targeting
// and additional effect before passing the action to BattleActionExecute.

void BattleResolveMagicActionIndex(void) {
    g_CurrentAction->absoluteActionIndex = MAGIC_START + g_CurrentAction->relativeActionIndex;
}

void BattleResolveSummonActionIndex(void) {
    g_CurrentAction->absoluteActionIndex = SUMMON_START + g_CurrentAction->relativeActionIndex;
}

void BattleActionUseItem(void) {
    g_CurrentAction->absoluteActionIndex = g_CurrentAction->relativeActionIndex;
    g_CurrentAction->attackEffectId = g_CurrentAction->relativeActionIndex;
    BattleRemoveUnitReservedItem(g_CurrentAction->actorSlot, g_CurrentAction->absoluteActionIndex);
    if (!(g_CurrentAction->allowedTargetsMask & ALLY_TEAM_MASK)) {
        g_CurrentAction->animId = ANIM_USE_ITEM_ON_ENEMY;
    } else {
        g_CurrentAction->animId = ANIM_USE_ITEM;
    }
}

void BattleSetupThrowAction(void) {
    s32 id;
    s32 weapon;

    if (g_CurrentAction->relativeActionIndex == ITEM_NONE) {
        g_CurrentAction->relativeActionIndex = BattlePickRandomThrowItem() & 0xFFFF;
    }
    id = g_CurrentAction->relativeActionIndex;
    if (id != ITEM_NONE) {
        g_CurrentAction->absoluteActionIndex = id;
        g_CurrentAction->displayActionIndex = g_CurrentAction->relativeActionIndex;
        g_CurrentAction->attackEffectId = g_CurrentAction->relativeActionIndex - INV_TYPE_WEAPON_START;
        BattleRemoveUnitReservedItem(g_CurrentAction->actorSlot, g_CurrentAction->absoluteActionIndex);
        g_CurrentAction->power = NORMAL_WEAPON_POWER;
        weapon = g_CurrentAction->attackEffectId;
        g_CurrentAction->throwAttackPower =
            g_WeaponTable[weapon].attack + g_ActiveCharacters[g_CurrentAction->actorSlot].strength;
        g_CurrentAction->impactEffectId = g_WeaponTable[weapon].impactEffect;
    } else {
        g_CurrentAction->animId = -1;
    }
}

void BattleSetupCoinThrowAction(void) {
    s32 cost = g_CurrentAction->relativeActionIndex * 10;
    s32 i;

    // -1 from an auto battle materia, no fixed amount: enough to kill the strongest enemy when split between all of
    // them
    if (g_CurrentAction->relativeActionIndex == 0xFFFF) {
        s32 highestHp = 0;
        s32 numEnemies = 0;

        for (i = START_ENEMY; i < NUM_BATTLE_ACTOR; i++) {
            if (((g_BattleData.targetableMask & ENEMY_TEAM_MASK) >> i) & 1) {
                if (highestHp < g_BattleState.combatant[i].curHP) {
                    highestHp = g_BattleState.combatant[i].curHP;
                }
                numEnemies++;
            }
        }

        if (highestHp > 10000) {
            highestHp = 10000;
        }

        cost = highestHp * numEnemies * 10;
    }

    if (cost > COIN_MAX) {
        cost = COIN_MAX;
    }

    if (!(g_CurrentAction->actionFlags & ACTION_MIMED)) {
        if (Savemap.gil < cost) {
            cost = Savemap.gil;
        }
        Savemap.gil -= cost;
    }

    g_CurrentAction->relativeActionIndex = cost / 10;
    g_CurrentAction->power = cost / 10;
    g_CurrentAction->displayActionIndex = g_CurrentAction->relativeActionIndex;
}

void BattleResolveEnemySkillActionIndex(void) {
    g_CurrentAction->absoluteActionIndex = ENEMY_SKILL_START + g_CurrentAction->relativeActionIndex;
}

static u32 BattleCanChangeRow(void);

void BattleActionChangeRow(void) {
    s32 animId;

    g_CurrentAction->animId = -1;
    if (BattleCanChangeRow() != 0) {
        animId = ANIM_STEP_BACK;
        if (g_BattleState.combatant[g_CurrentAction->actorSlot].stateFlags & UNIT_BACK_ROW) {
            animId = ANIM_STEP_FORWARD;
        }
        g_CurrentAction->animId = animId;
        g_BattleState.combatant[g_CurrentAction->actorSlot].stateFlags ^= UNIT_BACK_ROW;
    }
}

void BattleActionDefend(void) {}

// Limit Breaks from 0x60 are attacks of the kernel's table (Tifa's, Cait Sith's, those of Vincent's forms); the
// others come 7 per character in the order Cloud, Barret, Aerith, Tifa, Cid, Red XIII, Cait Sith and Vincent, Yuffie
void BattleResolveLimitActionIndex(void) {
    s32 unitSlot;
    s32 relativeActionIndex;

    unitSlot = g_CurrentAction->actorSlot;
    if (unitSlot >= START_ENEMY) {
        SysSetEngineErrorCode(BATTLE_ERROR_ENEMY_LIMIT, unitSlot);
        return;
    }
    relativeActionIndex = g_CurrentAction->relativeActionIndex;
    g_CurrentAction->absoluteActionIndex = relativeActionIndex;
    if (relativeActionIndex < ATTACK_ID_FAT_CHOCOBO) {
        g_CurrentAction->absoluteActionIndex = relativeActionIndex + LIMIT_START;
        g_BattleWork.party[unitSlot].limitBar = 0;
        g_BattleWork.party[unitSlot].limitCount++;
        if (!(g_BattleState.setupFlags & BATTLE_MODE_LIMIT_ONLY)) {
            BattleQueueEvent(EVENT_QUEUE_MAIN, unitSlot, MAIN_EVENT_RESET_LIMIT, 0);
        }
    }
}

// When an enemy attacks, rewrites the cmd index as the appropriate type
// based on the absolute index, and stores the relative index as the one to display
void BattleActionResolveEnemyAttack(void) {
    g_CurrentAction->absoluteActionIndex = g_BattleWork.attackIDs[g_CurrentAction->relativeActionIndex];
    if (g_CurrentAction->queuedCmdIndex == CMD_ENEMY_ATTACK) {
        u16 bases[] = {MAGIC_START, SUMMON_START, ENEMY_SKILL_START, ENEMY_SKILL_END, SCENE_ATTACK_START};
        u8 cmds[] = {CMD_MAGIC, CMD_SUMMON, CMD_ENEMY_SKILL, CMD_LIMIT};
        u32 i;

        for (i = 0; i < LEN(bases) - 1; i++) {
            if (g_CurrentAction->absoluteActionIndex < bases[i + 1]) {
                g_CurrentAction->cmdIndex = cmds[i];
                g_CurrentAction->displayActionIndex = g_CurrentAction->absoluteActionIndex - bases[i];
                break;
            }
        }
    }
}

// Animations of the attacks from ENEMY_SKILL_END on, 0xFF = the one of the command
const u8 g_BattleKernelAttackAnims[32] = {
    0xFF, 0xFF, 0x3C, 0x3D, 0x3E, 0x3F, 0x40, 0x41,
    0x42, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47,
    0x43, 0x48, 0x44, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
};

void BattleActionManipulate(void) {
    g_CurrentAction->statusChanges[STATUS_INFLICT] = STATUS_MANIPULATE;
    g_CurrentAction->endTextId = BATTLE_TEXT_CANNOT_MANIPULATE;
}

void BattleActionShowMessage(void) { BattleQueueMessage(g_CurrentAction->relativeActionIndex); }

void BattleActionSelectTargets(void) { BattleSelectTargets(); }

void BattleActionTargetSelf(void) {
    g_CurrentAction->targetFlags = 0;
    g_CurrentAction->allowedTargetsMask = 1 << g_CurrentAction->actorSlot;
}

static void BattleSetDefaultTargetFlags(s32 targetFlags);
static void BattleSetActionEffect(s32 effectId, s32 effectModifier);
static void BattleSetActionStatusChange(u32 change, s32 statusMask);

// Caller handles an empty counter differently for summons and All.
static inline void BattleSpendSpellUse(MagicRecord* spell, s32 dirtyList) {
    if (spell->allAttacksLeft != SPELL_COUNT_INFINITE) {
        spell->allAttacksLeft--;
        BattleQueueEvent(EVENT_QUEUE_MAIN, g_CurrentAction->actorSlot, MAIN_EVENT_MENU_LIST_FLAGS, dirtyList);
    }
}

// Loads the AttackData for a Magic/Summon/E.Skill/Limit/enemy attack action into g_CurrentAction
void BattleActionLoadAttack(void) {
    s32 cameraId = 0xFFFF;
    AttackData* attackData = NULL;
    s32 isDeathSentenceExpiry = 0;
    s32 i;
    s32 j;

    g_CurrentAction->mpCost = -1;
    if (g_CurrentAction->cmdIndex == CMD_ENEMY_ATTACK) {
        s32 index = BattleGetSceneAttackIndex(g_CurrentAction->absoluteActionIndex);
        attackData = &g_BattleWork.attacks[index];
        g_CurrentAction->displayActionIndex = index;
    } else if (g_CurrentAction->absoluteActionIndex < LIMIT_START) {
        attackData = &g_AttackTable[g_CurrentAction->absoluteActionIndex];
        if (g_CurrentAction->absoluteActionIndex >= ENEMY_SKILL_END) {
            u8 animId = g_BattleKernelAttackAnims[g_CurrentAction->absoluteActionIndex - ENEMY_SKILL_END];
            if (animId != 0xFF) {
                g_CurrentAction->animId = animId;
            }
            g_CurrentAction->enabledMagicIndex = MAGIC_SLOT_NONE;
        }
    } else if (g_CurrentAction->actorSlot < NUM_PARTY) {
        s32 charId = g_BattleData.actors[g_CurrentAction->actorSlot].charId;
        BattleLimitData* limits = &g_ActiveCharacters[g_CurrentAction->actorSlot].limits;
        for (i = 0; i < LEN(limits->limitId); i++) {
            s32 limitId = limits->limitId[i];
            if (LIMIT_START + limitId == g_CurrentAction->absoluteActionIndex) {
                s32 count = 0;
                for (j = 0; j < NUM_CHARACTER_LIMITS; j++) {
                    s32 cmdId = SysGetLimitCmdId(charId, j);
                    if (cmdId != LIMIT_CMD_NONE) {
                        if (cmdId == limitId) {
                            break;
                        }
                        count++;
                    }
                }

                attackData = &limits->limitData[i];
                g_CurrentAction->animId = count + ANIM_LIMITS;
                break;
            }
        }
    }

    if (attackData == NULL) {
        SysSetEngineErrorCode(BATTLE_ERROR_NO_ATTACK);
        return;
    }

    // Queued by BattleExpireDeathSentence
    if (g_CurrentAction->queuedCmdIndex == CMD_MAGIC &&
        g_CurrentAction->absoluteActionIndex == ATTACK_ID_DEATH_SENTENCE) {
        isDeathSentenceExpiry = 1;
    }

    // The menu slot overrides the kernel cost and spends charges before
    // BattleCheckActionBlocked sees Silence, Frog or an MP shortage.
    if (g_CurrentAction->enabledMagicIndex != MAGIC_SLOT_NONE && !(g_CurrentAction->actionFlags & ACTION_MIMED)) {
        s32 magicIndex = g_CurrentAction->enabledMagicIndex;
        MagicRecord* magicRecord = &g_ActiveCharacters[g_CurrentAction->actorSlot].enabledMagic[magicIndex];

        g_CurrentAction->mpCost = magicRecord->mpCost;

        // Quadra spends its own charge instead of All or a summon use.
        // Its counter also decrements at 0xFF.
        if (magicRecord->quadraAttacksLeft && magicRecord->quadraLevel) {
            magicRecord->quadraAttacksLeft--;

            BattleSetQuadraMagic(magicRecord->quadraLevel);
            BattleQueueEvent(EVENT_QUEUE_MAIN, g_CurrentAction->actorSlot, MAIN_EVENT_MENU_LIST_FLAGS,
                             MENU_LIST_DIRTY_MAGIC | MENU_LIST_DIRTY_SUMMON);
        } else if (g_CurrentAction->cmdIndex == CMD_SUMMON) {
            if (magicRecord->allAttacksLeft) {
                BattleSpendSpellUse(magicRecord, MENU_LIST_DIRTY_SUMMON);
            } else {
                g_CurrentAction->failReasonTextId = BATTLE_TEXT_SUMMON_DEPLETED;
            }
        } else if (g_CurrentAction->actionFlags & ACTION_MULTI_TARGET) {
            if (magicRecord->allAttacksLeft) {
                BattleSpendSpellUse(magicRecord, MENU_LIST_DIRTY_MAGIC);
            } else if (attackData->targetFlags & TARGET_TOGGLE_MULTIPLE) {
                g_CurrentAction->actionFlags |= ACTION_ALL_USED_UP;
            }
        }

        if (g_BattleWork.currentAction.priority >= PRIORITY_LIMIT && !(g_CurrentAction->actionFlags & ACTION_MIMED)) {
            g_CurrentAction->materiaEffects = magicRecord->materiaEffectFlags;
        }
    }

    if (!isDeathSentenceExpiry) {
        if (g_CurrentAction->actorSlot >= START_ENEMY) {
            SceneEnemy* enemy = &g_BattleWork.enemy[g_CurrentAction->enemyTypeIndex];

            for (i = 0; i < LEN(enemy->attackID); i++) {
                if (g_CurrentAction->absoluteActionIndex == enemy->attackID[i]) {
                    g_CurrentAction->animId = enemy->actionAnimeIdx[i];
                    cameraId = enemy->cameraMovementIDs[i];
                    break;
                }
            }

            if (i == LEN(enemy->attackID)) {
                SysSetEngineErrorCode(BATTLE_ERROR_NO_ATTACK);
                return;
            }
        }
    } else {
        g_CurrentAction->animId = ANIM_SELF_EFFECT;
    }

    if (g_CurrentAction->mpCost < 0) {
        g_CurrentAction->mpCost = attackData->mpCost;
    }

    if (g_BattleWork.currentAction.priority == PRIORITY_FOLLOW_UP || (g_CurrentAction->actionFlags & ACTION_MIMED)) {
        g_CurrentAction->mpCost = 0;
    }

    g_CurrentAction->attackPercent = attackData->accuracyRate;
    g_CurrentAction->formulaIds = attackData->damageCalcID;
    g_CurrentAction->elements = (attackData->elements == 0xFFFF) ? 0 : attackData->elements;
    g_CurrentAction->power = attackData->strength;
    g_CurrentAction->impactAnimId = attackData->impactAnimID;

    BattleSetDefaultTargetFlags(attackData->targetFlags);

    if (g_CurrentAction->cmdIndex == CMD_LIMIT) {
        // The final duel has its own camera
        cameraId = attackData->cameraIDs[(g_BattleState.setupFlags & BATTLE_MODE_LIMIT_ONLY) >> 3];
    }

    if (cameraId == 0xFFFF) {
        g_CurrentAction->cameraIdSingle = attackData->cameraIDs[BATTLE_ATK_CAMERA_SINGLE];
        g_CurrentAction->cameraIdMulti = attackData->cameraIDs[BATTLE_ATK_CAMERA_MULTI];
    } else {
        g_CurrentAction->cameraIdSingle = cameraId;
        g_CurrentAction->cameraIdMulti = cameraId;
    }

    if (attackData->impactEffectID != 0xFF) {
        g_CurrentAction->impactEffectId = attackData->impactEffectID;
    }

    g_CurrentAction->attackEffectId = attackData->attackEffectID;
    g_CurrentAction->attackFlags = attackData->attackFlags;
    g_CurrentAction->impactSfxIds[0] = attackData->impactSfxID;
    g_CurrentAction->impactSfxIds[1] = attackData->impactSfxID;
    g_CurrentAction->impactSfxIds[2] = attackData->impactSfxID;

    if (!(g_CurrentAction->attackFlags & ATTACK_MAGICAL) &&
        (g_BattleState.combatant[g_CurrentAction->actorSlot].status & STATUS_DARKNESS)) {
        g_CurrentAction->attackPercent >>= 1;
    }

    BattleSetActionStatusChange(attackData->statusChange, attackData->statuses);

    if (isDeathSentenceExpiry) {
        g_BattleState.combatant[g_CurrentAction->actorSlot].status &= ~STATUS_D_SENTENCE;
    }

    BattleSetActionEffect(attackData->additionalEffects, attackData->effectsModifier);
}

void BattleActionLoadItem(void) {
    ItemRecord* atk;
    u16 elements;

    g_CurrentAction->attackPercent = 255;
    atk = &g_ItemTable[g_CurrentAction->absoluteActionIndex];
    g_CurrentAction->formulaIds = atk->damageCalcID;
    g_CurrentAction->power = atk->strength;
    elements = atk->elements;
    if (elements != 0xFFFF) {
        g_CurrentAction->elements = elements;
    }
    g_CurrentAction->cameraIdSingle = atk->cameraID;
    g_CurrentAction->cameraIdMulti = atk->cameraID;
    g_CurrentAction->attackEffectId = atk->attackEffectID;
    g_CurrentAction->attackFlags = atk->attackFlags;
    BattleSetDefaultTargetFlags(atk->targetFlags);
    BattleSetActionStatusChange(atk->statusChange, atk->statuses);
    BattleSetActionEffect(atk->additionalEffects, atk->effectsModifier);
}

#define WEAPON_STATUS_CHANGE 5 // see BattleSetActionStatusChange: inflicts, chance 5 * 4 = 20

void BattleActionLoadWeapon(void) {
    BattleUnitAttackSetup* attackSetup;
    s32 i;

    g_CurrentAction->power = NORMAL_WEAPON_POWER;

    if (g_CurrentAction->actorSlot < NUM_PARTY) {
        attackSetup = &g_BattleWork.setup[g_CurrentAction->actorSlot];
        g_CurrentAction->attackEffectId = attackSetup->attackEffectId;
        g_CurrentAction->formulaIds = attackSetup->damageFormulaId;
        g_CurrentAction->attackPercent = attackSetup->hitChance;
        g_CurrentAction->impactEffectId = attackSetup->impactEffectId;
        g_CurrentAction->elements = attackSetup->attackElement;

        BattleSetActionStatusChange(WEAPON_STATUS_CHANGE, attackSetup->attackStatusMask);

        if (g_CurrentAction->cameraIdSingle == 0xFFFF) {
            g_CurrentAction->cameraIdSingle = attackSetup->cameraMovementId;
        }

        if (g_CurrentAction->cameraIdMulti == 0xFFFF) {
            g_CurrentAction->cameraIdMulti = attackSetup->cameraMovementId;
        }

        g_CurrentAction->attackFlags = attackSetup->attackFlags;
        BattleSetDefaultTargetFlags(attackSetup->targetFlags);

        for (i = 0; i < LEN(attackSetup->attackSound); i++) {
            g_CurrentAction->impactSfxIds[i] = attackSetup->attackSound[i];
        }

        g_CurrentAction->elements |= g_ActiveCharacters[g_CurrentAction->actorSlot].physicalAttackElements;
    }

    if (g_BattleState.combatant[g_CurrentAction->actorSlot].status & STATUS_DARKNESS) {
        g_CurrentAction->attackPercent >>= 1;
    }

    if (g_BattleState.combatant[g_CurrentAction->actorSlot].status & STATUS_FROG) {
        g_CurrentAction->impactSfxIds[0] = SFX_16B;
        g_CurrentAction->impactSfxIds[1] = SFX_16C;
        g_CurrentAction->impactSfxIds[2] = SFX_SWORD_MISS;
        g_CurrentAction->impactEffectId = 0;
    }

    if (g_BattleWork.turn[g_CurrentAction->actorSlot].prevHP == LUCKY_7777) {
        g_CurrentAction->elements = 0;
        g_CurrentAction->statusChanges[STATUS_INFLICT] = 0;
        g_CurrentAction->statusChanges[STATUS_CURE] = 0;
        g_CurrentAction->statusChanges[STATUS_TOGGLE] = 0;
    }
}

void BattleQueueCurrentActionEffect(void) {
    BattleActionQueueEntry* entry;
    BattleQueueTargetEntry* target;

    if (g_CurrentAction->animId >= 0) {
        entry = BattleActionQueueAlloc();
        entry->actorSlot = g_CurrentAction->actorSlot;
        entry->type = g_CurrentAction->queueEntryType;
        entry->animId = g_CurrentAction->animId;
        entry->cmdIndex = g_CurrentAction->cmdIndex;
        entry->attackEffectId = g_CurrentAction->attackEffectId;
        entry->cameraId = g_CurrentAction->cameraIdSingle;
        entry->reserved4 = 0;
        target = BattleQueueTargetAlloc();
        target->targetSlot = g_CurrentAction->actorSlot;
        target->sourceSlot = g_CurrentAction->actorSlot;
        target->hurtAnimId = 0;
        target->flags = 0;
        BattleEndQueueTargets();
    }
}

void BattleAction4xCut(void) { g_CurrentAction->sequenceLength = 4; }

void BattleActionRunScript(void) {
    s32 i;

    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        if ((g_CurrentAction->allowedTargetsMask >> i) & 1) {
            BattleRunUnitScript(i, g_CurrentAction->relativeActionIndex, PRIORITY_REACTION);
        }
    }
}

void BattleAction2xCut(void) { g_CurrentAction->sequenceLength = 2; }

void BattleActionPoisonTick(void) {
    g_CurrentAction->elements = ELEMENT_POISON;
    g_CurrentAction->power = 1;
    g_CurrentAction->targetFlags = 0;
    if (!((g_BattleData.unitPresentMask >> g_CurrentAction->actorSlot) & 1)) {
        g_CurrentAction->animId = -1;
    }
}

void BattleActionEnemyDeath(void) {
    u16 allowedTargetsMask;

    // Don't continue if this actor is a party member
    if (g_CurrentAction->actorSlot < NUM_PARTY) {
        g_CurrentAction->animId = -1;
    } else {
        g_CurrentAction->queuedCmdIndex = CMD_ATTACK;
        g_CurrentAction->targetFlags = 0;
        allowedTargetsMask = BattleOpcodeGetRndBit(g_CurrentAction->allowedTargetsMask);
        g_CurrentAction->allowedTargetsMask = allowedTargetsMask;
        g_CurrentAction->actorSlot = SysGetHighestBitNumber(allowedTargetsMask);
        g_CurrentAction->animId = ANIM_KILLED;
    }
}

static s32 BattleUnitGetFirstAffinityIndex(s32 unitSlot, s32 elementMask, s32 statusMask);

// Sense command handler
void BattleActionSense(void) {
    s32 weakElemMasks[NUM_BATTLE_ACTOR];
    s32 sensedEnemyIds[NUM_ENEMY_TYPES];
    u16 msgArgs[4];
    s32 targetMask = g_CurrentAction->allowedTargetsMask;
    s32 msgDelay = 32;
    s32 numWeaknesses = 0;
    s32 numTargets = 0;
    s32 totalMsgs;
    s32 msgTime;
    s32 msgId;
    s32 enemyId;
    s32 i;
    s32 j;

    for (i = 0; i < LEN(sensedEnemyIds); i++) {
        sensedEnemyIds[i] = -1;
    }

    // Targets with 30000 or more max HP are immune to sense
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        if (((targetMask >> i) & 1) && g_BattleState.combatant[i].maxHP >= 30000) {
            targetMask &= ~(1 << i);
        }
    }

    if (!targetMask) {
        BattleAddStringToDisplay(g_CurrentAction->actorSlot, BATTLE_TEXT_SENSE_FAILED, msgDelay, msgArgs);
        return;
    }

    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        weakElemMasks[i] = 0;
        if (!((targetMask >> i) & 1)) {
            continue;
        }

        enemyId = g_BattleState.combatant[i].enemyId;
        for (j = 0; j < LEN(sensedEnemyIds); j++) {
            if (enemyId == sensedEnemyIds[j]) {
                break;
            }
        }

        // Weaknesses are listed once per enemy type, for the first target of
        // each type. Bit j of weakElemMasks is element j (16 elements).
        if (j == LEN(sensedEnemyIds)) {
            for (j = 0; j < LEN(sensedEnemyIds); j++) {
                if (sensedEnemyIds[j] == -1) {
                    sensedEnemyIds[j] = enemyId;
                    break;
                }
            }

            for (j = 0; j < 16; j++) {
                // Death, sure hit and double damage count as a weakness
                if (BattleUnitGetFirstAffinityIndex(i, 1 << j, 0) < AFFINITY_TYPE_NORMAL) {
                    numWeaknesses++;
                    weakElemMasks[i] |= 1 << j;
                }
            }
        }

        numTargets++;
    }

    // Split the display time (60 frames, 90 for several targets) across all messages
    msgTime = numTargets >= 2 ? 90 : 60;
    totalMsgs = numTargets * 2 + numWeaknesses;

    if (totalMsgs) {
        msgTime /= totalMsgs;
    }

    if (msgTime < 4) {
        msgTime = 4;
    }

    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        if (!((targetMask >> i) & 1)) {
            continue;
        }

        BattleQueueEvent(EVENT_QUEUE_MAIN, i, MAIN_EVENT_SENSED, 0);

        msgArgs[0] = i;
        msgArgs[1] = -1;
        if (g_BattleWork.turn[i].nameLetterIndex != 0xFF) {
            msgArgs[1] = g_BattleWork.turn[i].nameLetterIndex;
        }
        msgArgs[2] = g_BattleState.combatant[i].level;

        BattleAddStringToDisplay(g_CurrentAction->actorSlot, BATTLE_TEXT_SENSE_NAME_LEVEL, msgDelay, msgArgs);

        // Only the first message of each target has a sound. It's an on/off switch: the
        // message always plays the same one
        BattleSetLastMsgTimeAndSfx(msgTime, SFX_2D7);

        msgArgs[0] = g_BattleState.combatant[i].curHP;
        msgArgs[1] = g_BattleState.combatant[i].maxHP;
        msgArgs[2] = g_BattleState.combatant[i].curMP;
        msgArgs[3] = g_BattleState.combatant[i].maxMP;

        msgId = BATTLE_TEXT_SENSE_HP;
        if (g_BattleState.combatant[i].maxMP) {
            msgId = BATTLE_TEXT_SENSE_HP_MP;
        }

        BattleAddStringToDisplay(g_CurrentAction->actorSlot, msgId, 1, msgArgs);
        BattleSetLastMsgTimeAndSfx(msgTime, 0);

        for (j = 0; j < 16; j++) {
            if ((weakElemMasks[i] >> j) & 1) {
                msgArgs[0] = BATTLE_TEXT_ELEMENT_NAMES_START + j;

                BattleAddStringToDisplay(g_CurrentAction->actorSlot, BATTLE_TEXT_WEAK_AGAINST_ELEMENT, 1, msgArgs);
                BattleSetLastMsgTimeAndSfx(msgTime, 0);
            }
        }

        msgDelay = 1;
    }
}

// Mime command handler
void BattleActionMime(void) {
    s32 unitSlot = g_CurrentAction->actorSlot;
    s32 copiesQueued = 0;
    s32 charId;
    s32 textId = -1;
    u16 msgArgs[2];
    s32 animId = ANIM_STEP_FORWARD;
    s32 attackIndex;
    s32 cmdIndex;
    u16 targetMask;
    s32 priority;
    s32 i;
    s32 limitSlot;

    msgArgs[0] = unitSlot;
    charId = g_BattleData.actors[unitSlot].charId;

    for (i = 0; i < LEN(g_BattleWork.postExecAction); i++) {
        g_BattleWork.party[unitSlot].mimeContexts[i] = MIME_CONTEXT_EMPTY;
        if (g_BattleWork.postExecAction[i].unitSlot == -1) {
            continue;
        }

        attackIndex = (s16)g_BattleWork.postExecAction[i].attackIndex;
        targetMask = g_BattleWork.postExecAction[i].targetMask;
        cmdIndex = g_BattleWork.postExecAction[i].cmdIndex & CMD_INDEX_MASK;
        if (cmdIndex == CMD_MIME) {
            continue;
        }

        if (cmdIndex == CMD_LIMIT) {
            // Only a Limit in the mimic's own list can be copied.
            for (limitSlot = 0; limitSlot < NUM_CHARACTER_LIMITS; limitSlot++) {
                if (SysGetLimitCmdId(charId, limitSlot) == attackIndex) {
                    break;
                }
            }

            if (limitSlot == NUM_CHARACTER_LIMITS) {
                textId = BATTLE_TEXT_CANNOT_MIMIC;
                animId = ANIM_EFFECT_WAIT;
                g_CurrentAction->displayActionIndex = attackIndex;
                msgArgs[1] = LIMIT_START + attackIndex;
                continue;
            }
        }

#ifdef MIME_CHAINED_TURNS
        priority = g_BattleWork.currentQueuePriority;
        if (priority != PRIORITY_COUNTER) {
            priority = PRIORITY_MIME;
        }

        g_BattleMimedActionsLeft++;

        BattleQueueImmediateAction(unitSlot, priority, cmdIndex | CMD_FLAG_MIMED, attackIndex, targetMask);
#else
        BattleQueueImmediateAction(unitSlot, PRIORITY_MIME, cmdIndex | CMD_FLAG_MIMED, attackIndex, targetMask);
#endif
        copiesQueued++;
        g_BattleWork.party[unitSlot].mimeContexts[i] = g_BattleWork.postExecContext[i];
    }

    // Only show a failure if neither history slot produced a copy.
    if (copiesQueued != 0) {
        return;
    }

    if (textId == -1) {
        textId = BATTLE_TEXT_USELESS_IMITATION;
    }

    BattleQueueActorAnim(animId);
    BattleAddStringToDisplay(unitSlot, textId, 1, msgArgs);

    if (animId == ANIM_STEP_FORWARD) {
        BattleQueueActorAnim(ANIM_IDLE);
        BattleQueueActorAnim(ANIM_STEP_BACK);
    }
}

void BattleActionFlash(void) {
    g_CurrentAction->statusChangeChance = 255;
    g_CurrentAction->formulaIds = FORMULA_IDS(11, DMG_FORMULA_NONE);
    g_CurrentAction->statusChanges[STATUS_INFLICT] |= STATUS_DEATH;
    g_CurrentAction->attackPercent >>= 1;
}

// Deathblow cuts only the weapon's At%. Dexterity and both Df% terms enter
// later, at full strength. Physical damage forces the critical after the roll.
void BattleActionDeathblow(void) {
    g_CurrentAction->attackFlags &= ~ATTACK_NO_SURE_CRITICAL;
    g_CurrentAction->attackPercent /= 3;
}

// Morph changes power before the defence calculation and rounding.
void BattleActionMorph(void) { g_CurrentAction->power = NORMAL_WEAPON_POWER / 8; }

void BattleActionSetWeaponTargets(void) {
    BattleSetDefaultTargetFlags(g_BattleWork.setup[g_CurrentAction->actorSlot].targetFlags);
}

static void BattleSetDefaultTargetFlags(s32 targetFlags) {
    if (g_CurrentAction->targetFlags == TARGET_FLAGS_UNSET) {
        g_CurrentAction->targetFlags = targetFlags;
    }
}

static void BattleSetActionEffect(s32 effectId, s32 effectModifier) {
    g_CurrentAction->effectId = -1;
    if (effectId != 0xFF) {
        g_CurrentAction->effectId = effectId;
        g_CurrentAction->effectModifier = effectModifier;
        BattleApplyActionEffect(EFFECT_PHASE_SETUP);
    }
}

// change: chance / 4 in the low six bits, kind (inflict, cure, toggle, none) in the top two
static void BattleSetActionStatusChange(u32 change, s32 statusMask) {
    u8 unused[8]; // the original has a stack frame that nothing uses
    BattleCurrentAction* act = g_CurrentAction;
    s32 kind = change >> 6;
    s32 chance;
    s32 mask;

    act->statusChanges[STATUS_INFLICT] = 0;
    act->statusChanges[STATUS_CURE] = 0;
    act->statusChanges[STATUS_TOGGLE] = 0;

    if (kind < STATUS_NO_CHANGE) {
        chance = (change & 0x3F) * 4;
        mask = STATUS_IMPRISONED;
        if (statusMask < 0) {
            act->statusChanges[STATUS_INFLICT] = mask;
            g_BattleWork.imprisonedType = statusMask & 3;
        } else {
            mask = statusMask;
            act->statusChangeChance = chance;
            act->statusChanges[kind] = mask;
        }
    }
}

static void BattleReloadAttackData(void) { BattleActionLoadAttack(); }

// Quadra Magic carries out the action level + 3 times in all, at most 8
void BattleSetQuadraMagic(s32 level) {
    g_CurrentAction->quadraLevel = level;
    g_CurrentAction->quadraHitsLeft = level + 3;
    if (g_CurrentAction->quadraHitsLeft > MAX_QUADRA_CASTS) {
        g_CurrentAction->quadraHitsLeft = MAX_QUADRA_CASTS;
    }
}
