static void BattleResolveCaitSithSlotsResult(void);
static void BattleApplyCaitSithTransform(void);
static void BattleApplyStatusCountDmgBonus(void);
static void BattleApplyNearDeathDmgBonus(void);
static void BattleApplyKoAllyDmgBonus(void);
static void BattleAddStatMult(s32 unitSlot, s32 deltaPct, s32 statMask);

// Additional attack effects
//
// The same effect can run during setup, for each hit and at the end of the
// action. For example, Odin ejects each enemy he hits and only uses Gunge Lance
// if he missed them all. The callers ignore the return value, which can be unset.
s32 BattleApplyActionEffect(s32 effectPhase) {
    // Phases in which each effect has work to do, indexed by effectId
    static const u16 effectPhaseMasks[] = {
        /* RANDOM_HITS */ 1 << EFFECT_PHASE_SETUP,
        /* GUNGE_LANCE */ 1 << EFFECT_PHASE_SETUP | 1 << EFFECT_PHASE_AFTER_DAMAGE | 1 << EFFECT_PHASE_LANDED_HIT |
            1 << EFFECT_PHASE_ACTION_END,
        /* FAT_CHOCOBO */ 1 << EFFECT_PHASE_SETUP,
        /* VINCENT_TRANSFORM */ 1 << EFFECT_PHASE_ACTION_END,
        /* BACK_ATTACK */ 1 << EFFECT_PHASE_BEFORE_FORMULA,
        /* ESCAPE */ 1 << EFFECT_PHASE_SETUP | 1 << EFFECT_PHASE_ACTION_END,
        /* STEAL_GIL */ 1 << EFFECT_PHASE_LANDED_HIT,
        /* STEAL_ITEM */ 1 << EFFECT_PHASE_LANDED_HIT,
        /* TOY_BOX */ 1 << EFFECT_PHASE_SETUP,
        /* SAME_LEVEL */ 1 << EFFECT_PHASE_AFTER_FORMULA,
        /* STATUS_COUNT */ 1 << EFFECT_PHASE_AFTER_FORMULA,
        /* NEAR_DEATH */ 1 << EFFECT_PHASE_AFTER_FORMULA,
        /* KO_ALLIES */ 1 << EFFECT_PHASE_AFTER_FORMULA,
        /* TARGET_LEVEL */ 1 << EFFECT_PHASE_BEFORE_FORMULA,
        /* REVIVE_PARTY */ 1 << EFFECT_PHASE_ACTION_END,
        /* SLOTS */ 1 << EFFECT_PHASE_SETUP,
        /* CAIT_SITH_TRANSFORM */ 1 << EFFECT_PHASE_SETUP | 1 << EFFECT_PHASE_ACTION_END,
        /* REMOVE_PLAYER */ 1 << EFFECT_PHASE_LANDED_HIT,
        /* BLOW_AWAY */ 1 << EFFECT_PHASE_LANDED_HIT,
        /* TIFA_REELS */ 1 << EFFECT_PHASE_SETUP,
        /* FILL_LIMITS */ 1 << EFFECT_PHASE_ACTION_END,
        /* TARGET_STATS */ 1 << EFFECT_PHASE_LANDED_HIT,
        /* ACTOR_EVADE */ 1 << EFFECT_PHASE_LANDED_HIT,
        /* ACTOR_ATTACK */ 1 << EFFECT_PHASE_LANDED_HIT,
        /* FOLLOW_UP_SAME */ 1 << EFFECT_PHASE_LANDED_HIT | 1 << EFFECT_PHASE_ACTION_END,
        /* SWITCH_ROW */ 1 << EFFECT_PHASE_LANDED_HIT,
        /* FOLLOW_UP_OTHERS */ 1 << EFFECT_PHASE_ACTION_END,
        /* ENEMY_ESCAPE */ 1 << EFFECT_PHASE_LANDED_HIT,
        /* TARGET_DEFENCE */ 1 << EFFECT_PHASE_LANDED_HIT,
        /* BRING_BACK */ 1 << EFFECT_PHASE_SETUP | 1 << EFFECT_PHASE_LANDED_HIT,
        /* POWER_FROM_HP */ 1 << EFFECT_PHASE_BEFORE_FORMULA,
        /* POWER_FROM_MP */ 1 << EFFECT_PHASE_BEFORE_FORMULA,
        /* POWER_FROM_AP */ 1 << EFFECT_PHASE_BEFORE_FORMULA,
        /* POWER_FROM_KILLS */ 1 << EFFECT_PHASE_BEFORE_FORMULA,
        /* POWER_FROM_LIMIT */ 1 << EFFECT_PHASE_BEFORE_FORMULA,
        /* REMOVE_ENEMY */ 1 << EFFECT_PHASE_AFTER_DAMAGE | 1 << EFFECT_PHASE_LANDED_HIT,
    };

    const s32 attackStatsMask = 1 << STAT_MULT_PHYS_ATTACK | 1 << STAT_MULT_MAG_ATTACK;
    const s32 defenceStatsMask = 1 << STAT_MULT_PHYS_DEFENCE | 1 << STAT_MULT_MAG_DEFENCE;
    BattlePartyWork* party;
    s32 actorSlot;
    s32 i;
    s32 j;

    if (g_CurrentAction->effectId == -1) {
        return 0;
    }

    if (!((effectPhaseMasks[g_CurrentAction->effectId] >> effectPhase) & 1)) {
        return 0;
    }

    actorSlot = g_CurrentAction->actorSlot;
    party = &g_BattleWork.party[actorSlot];

    switch (g_CurrentAction->effectId) {
    case ACTION_EFFECT_RANDOM_HITS:
        g_CurrentAction->multiHitsLeft = g_CurrentAction->effectModifier;
        break;
    case ACTION_EFFECT_GUNGE_LANCE:
        switch (effectPhase) {
        case EFFECT_PHASE_SETUP:
            g_CurrentAction->actionFlags |= ACTION_SHOW_MISS;
            break;
        case EFFECT_PHASE_AFTER_DAMAGE:
            if (g_CurrentAction->affinityFlags & AFFINITY_FULL_CURE) {
                g_CurrentAction->hitFlags |= ACTION_MISS;
            }
            break;
        case EFFECT_PHASE_LANDED_HIT:
            if (g_CurrentAction->targetSlot >= START_ENEMY) {
                g_BattleWork.ejectedUnitMask |= 1 << g_CurrentAction->targetSlot;
            }
            break;
        case EFFECT_PHASE_ACTION_END:
            if (!g_CurrentAction->landedHitCount) {
                g_CurrentAction->displayActionIndex = ATTACK_ID_GUNGE_LANCE;
                g_CurrentAction->sequenceLength++;

                BattleRestoreActionQueuePos();
                BattleAddSequenceAction(g_CurrentAction->displayActionIndex);
            }
            break;
        }
        break;
    case ACTION_EFFECT_FAT_CHOCOBO:
        if ((u8)SysGetRandomByteFromTable() < g_CurrentAction->effectModifier) {
            g_CurrentAction->absoluteActionIndex = ATTACK_ID_FAT_CHOCOBO;
            g_CurrentAction->displayActionIndex = ATTACK_ID_FAT_CHOCOBO;
            BattleReloadAttackData();
        }
        break;
    case ACTION_EFFECT_VINCENT_TRANSFORM:
        BattleApplyVincentLimitTransform();
        break;
    case ACTION_EFFECT_BACK_ATTACK: {
        u32 stateFlags = g_BattleState.combatant[g_CurrentAction->targetSlot].stateFlags;

        g_CurrentAction->facingFlags &= ~FACING_BACK_ATTACK;
        g_CurrentAction->damageFlags &= ~DAMAGE_CRITICAL;
        // bit 7 is UNIT_FACING_REVERSED
        if (((stateFlags >> 7) & 1) == g_CurrentAction->effectModifier) {
            g_CurrentAction->facingFlags |= FACING_BACK_ATTACK;
        }
        break;
    }
    case ACTION_EFFECT_ESCAPE:
        switch (effectPhase) {
        case EFFECT_PHASE_SETUP:
            if (!(g_BattleData.activeEncounter.setup.flags & SETUP_CAN_ESCAPE)) {
                g_CurrentAction->failReasonTextId = BATTLE_TEXT_CANNOT_ESCAPE;
            }
            break;
        case EFFECT_PHASE_ACTION_END:
            g_BattleState.cycleFlags |= BATTLE_END_ESCAPE_EFFECT;
            break;
        }
        break;
    case ACTION_EFFECT_STEAL_GIL:
        if (g_CurrentAction->targetSlot < NUM_PARTY) {
            u16 gil = g_CurrentAction->characterLevel * 20;
            if (Savemap.gil < gil) {
                gil = Savemap.gil;
            }

            if (gil && g_BattleState.combatant[actorSlot].stolenGil + gil < 0xFFFF) {
                g_BattleState.combatant[actorSlot].stolenGil += gil;
                Savemap.gil -= gil;
                BattleAddStringToDisplay(actorSlot, BATTLE_TEXT_GIL_STOLEN, 1, &gil);
            }
        }

        if (g_CurrentAction->power == 0) {
            g_CurrentAction->hitFlags |= ACTION_NO_DAMAGE;
            g_CurrentAction->hurtAnimId = g_BattleState.combatant[g_CurrentAction->targetSlot].hurtActionId;
        }
        break;
    case ACTION_EFFECT_STEAL_ITEM:
        if (g_BattleState.combatant[actorSlot].stolenItem == ITEM_NONE && g_CurrentAction->targetSlot < NUM_PARTY) {
            BattleQueueEvent(EVENT_QUEUE_VSYNC, actorSlot, VSYNC_EVENT_STEAL_PARTY_ITEM, 0);
        }

        if (g_CurrentAction->power == 0) {
            g_CurrentAction->hitFlags |= ACTION_NO_DAMAGE;
            g_CurrentAction->hurtAnimId = g_BattleState.combatant[g_CurrentAction->targetSlot].hurtActionId;
        }
        break;
    case ACTION_EFFECT_TOY_BOX:
        g_CurrentAction->power = (u8)SysGetRandomByteRange(7);
        g_CurrentAction->attackEffectId += g_CurrentAction->power;
        g_CurrentAction->power = (g_CurrentAction->power + 4) * 8;
        break;
    case ACTION_EFFECT_SAME_LEVEL:
        if (g_CurrentAction->characterLevel == g_CurrentAction->targetLevel) {
            g_CurrentAction->damage *= 8;
        }
        break;
    case ACTION_EFFECT_STATUS_COUNT:
        BattleApplyStatusCountDmgBonus();
        break;
    case ACTION_EFFECT_NEAR_DEATH:
        BattleApplyNearDeathDmgBonus();
        break;
    case ACTION_EFFECT_KO_ALLIES:
        BattleApplyKoAllyDmgBonus();
        break;
    case ACTION_EFFECT_TARGET_LEVEL: {
        // A3 uses the mean level of all selected enemies, even on a single hit.
        s32 levelSum = 0;
        s32 targetCount = 0;
        s32 enemySlot;

        for (enemySlot = START_ENEMY; enemySlot < NUM_BATTLE_ACTOR; enemySlot++) {
            if ((g_CurrentAction->allowedTargetsMask >> enemySlot) & 1) {
                targetCount++;
                levelSum += g_BattleState.combatant[enemySlot].level;
            }
        }

        if (targetCount) {
            levelSum /= targetCount;
        }
        g_CurrentAction->power = levelSum;
        break;
    }
    case ACTION_EFFECT_REVIVE_PARTY:
        for (i = 0; i < NUM_PARTY; i++) {
            if (g_BattleState.combatant[i].status & STATUS_DEATH) {
                g_BattleState.combatant[i].status &= ~STATUS_DEATH;
                g_BattleState.combatant[i].curHP = g_BattleState.combatant[i].maxHP;
            }
        }
        break;
    case ACTION_EFFECT_SLOTS:
        BattleResolveCaitSithSlotsResult();
        break;
    case ACTION_EFFECT_CAIT_SITH_TRANSFORM:
        switch (effectPhase) {
        case EFFECT_PHASE_SETUP: {
            s32 count = 0;

            for (i = 0; i < NUM_PARTY; i++) {
                if (g_BattleState.combatant[i].actorId != -1) {
                    count++;
                }
            }
            if (count < 2) {
                g_CurrentAction->failReasonTextId = BATTLE_TEXT_FAIL_UNION;
            }
            break;
        }
        case EFFECT_PHASE_ACTION_END:
            BattleApplyCaitSithTransform();
            break;
        }
        break;
    case ACTION_EFFECT_REMOVE_PLAYER:
        if (g_CurrentAction->targetSlot < NUM_PARTY) {
            BattleQueueEvent(EVENT_QUEUE_MAIN, g_CurrentAction->targetSlot, MAIN_EVENT_REMOVE_PLAYERS,
                             1 << g_CurrentAction->targetSlot);
        }

        g_CurrentAction->hurtAnimId = BattleGetHurtAnimScript();
        break;
    case ACTION_EFFECT_BLOW_AWAY: {
        s32 targetMask = 1 << g_CurrentAction->targetSlot;

        if (g_CurrentAction->targetSlot < NUM_PARTY) {
            BattleQueueEvent(EVENT_QUEUE_MAIN, g_CurrentAction->targetSlot, MAIN_EVENT_REMOVE_PLAYERS, targetMask);
        }

        g_BattleWork.escapedUnitMask |= targetMask;
        g_CurrentAction->hurtAnimId = BattleGetHurtAnimScript();
        break;
    }
    case ACTION_EFFECT_TIFA_REELS: {
        s32 charId;
        s32 learnedLimits;
        s32 firstLimitId;
        s32 limitId;
        s32 reel;

        g_CurrentAction->allowedTargetsMask = 0;
        g_CurrentAction->sequenceLength = 0;

        charId = g_BattleData.actors[actorSlot].charId;
        learnedLimits = g_BattleWork.party[actorSlot].partyMember->limit_learn;
        firstLimitId = SysGetLimitCmdId(charId, 0);
        for (i = 0; i < LEN(g_BattleData.tifaReels); i++) {
            reel = g_BattleData.tifaReels[i];

            // Take the next learned limit: the lowest bit still set in learnedLimits
            limitId = LIMIT_CMD_NONE;
            for (j = 0; j < NUM_CHARACTER_LIMITS; j++) {
                if ((learnedLimits >> j) & 1) {
                    limitId = SysGetLimitCmdId(charId, j);
                    learnedLimits &= ~(1 << j);
                    break;
                }
            }

            limitId -= firstLimitId;
            if (reel != TIFA_REEL_MISS && limitId < NUM_TIFA_REELS) {
                limitId += ATTACK_ID_TIFA_LIMITS;
                if (reel >= TIFA_REEL_YEAH) {
                    limitId |= SEQUENCE_ACTION_CRITICAL;
                }

                BattleAddSequenceAction(limitId);
                g_CurrentAction->sequenceLength++;
            }
        }

        g_CurrentAction->actionFlags |= ACTION_END_POSE;
        break;
    }
    case ACTION_EFFECT_FILL_LIMITS:
        for (i = 0; i < NUM_PARTY; i++) {
            if (actorSlot != i) {
                g_BattleWork.party[i].limitBar = LIMIT_GAUGE_FULL;
            }
        }
        break;
    case ACTION_EFFECT_TARGET_STATS:
        BattleAddStatMult(g_CurrentAction->targetSlot, g_CurrentAction->effectModifier - 100,
                          attackStatsMask | defenceStatsMask);
        break;
    case ACTION_EFFECT_ACTOR_EVADE:
        BattleAddStatMult(actorSlot, g_CurrentAction->effectModifier - 100, 1 << STAT_MULT_PHYS_EVADE);
        break;
    case ACTION_EFFECT_ACTOR_ATTACK:
        BattleAddStatMult(actorSlot, g_CurrentAction->effectModifier - 100, 1 << STAT_MULT_PHYS_ATTACK);
        break;
    case ACTION_EFFECT_FOLLOW_UP_SAME:
        switch (effectPhase) {
        case EFFECT_PHASE_LANDED_HIT:
            if (g_CurrentAction->targetSlot >= START_ENEMY) {
                g_BattleWork.ejectedUnitMask |= 1 << g_CurrentAction->targetSlot;
            }
            break;
        case EFFECT_PHASE_ACTION_END:
            g_CurrentAction->displayActionIndex = g_CurrentAction->effectModifier;
            g_CurrentAction->sequenceTargetsMask = g_CurrentAction->allowedTargetsMask;
            g_CurrentAction->sequenceLength++;

            BattleAddSequenceAction(g_CurrentAction->displayActionIndex);
            g_CurrentAction->actionFlags |= ACTION_SKIP_DEAD_TARGETS | ACTION_KEEP_CAMERA;
            break;
        }
        break;
    case ACTION_EFFECT_SWITCH_ROW:
        if (BattleCanChangeRow() && g_CurrentAction->targetSlot < NUM_PARTY) {
            g_CurrentAction->hurtAnimId =
                (g_BattleState.combatant[g_CurrentAction->targetSlot].stateFlags & UNIT_BACK_ROW) ? ANIM_TO_FRONT_ROW
                                                                                                  : ANIM_TO_BACK_ROW;
            g_BattleState.combatant[g_CurrentAction->targetSlot].stateFlags ^= UNIT_BACK_ROW;
        }
        break;
    case ACTION_EFFECT_FOLLOW_UP_OTHERS: {
        s32 originalTargets = g_CurrentAction->allowedTargetsMask;
        s32 teamMask = originalTargets & ALLY_TEAM_MASK ? ALLY_TEAM_MASK : ENEMY_TEAM_MASK;
        s32 otherTargets = g_BattleData.targetableMask;
        otherTargets &= ~g_BattleData.downedActors;
        otherTargets &= teamMask;
        otherTargets &= ~originalTargets;

        g_CurrentAction->sequenceTargetsMask = otherTargets;
        g_CurrentAction->sequenceLength++;
        g_CurrentAction->displayActionIndex = g_CurrentAction->effectModifier;

        BattleAddSequenceAction(g_CurrentAction->displayActionIndex);

        g_CurrentAction->actionFlags |= ACTION_SKIP_DEAD_TARGETS | ACTION_FIXED_TARGETS | ACTION_KEEP_CAMERA;
        break;
    }
    case ACTION_EFFECT_ENEMY_ESCAPE:
        if (g_CurrentAction->targetSlot >= START_ENEMY) {
            s32 bit = 1 << g_CurrentAction->targetSlot;
            g_BattleWork.escapedUnitMask |= bit;
        }
        break;
    case ACTION_EFFECT_TARGET_DEFENCE:
        BattleAddStatMult(g_CurrentAction->targetSlot, g_CurrentAction->effectModifier - 100, defenceStatsMask);
        break;
    case ACTION_EFFECT_BRING_BACK:
        switch (effectPhase) {
        case EFFECT_PHASE_SETUP:
            g_CurrentAction->actionFlags |= ACTION_TARGET_DEPARTED;
            break;
        case EFFECT_PHASE_LANDED_HIT:
            g_CurrentAction->hurtAnimId = ANIM_NO_REACTION;
            break;
        }
        break;
    // A4-A8 replace power before physical damage. In PREVIEWS and JP this
    // discards Morph's reduction. Later releases scale by the power saved
    // in BattleActionExecute, leaving the final +1 or +10 unscaled.
    case ACTION_EFFECT_POWER_FROM_HP: // HP Shout
#ifdef SCALED_WEAPON_POWER
        g_CurrentAction->power = g_CurrentAction->basePower * 3 * g_BattleWork.turn[actorSlot].prevHP /
                                     g_BattleState.combatant[actorSlot].maxHP +
                                 1;
#else
        g_CurrentAction->power =
            g_BattleWork.turn[actorSlot].prevHP * 3 * NORMAL_WEAPON_POWER / g_BattleState.combatant[actorSlot].maxHP +
            1;
#endif
        break;
    case ACTION_EFFECT_POWER_FROM_MP: // Limited Moon
#ifdef SCALED_WEAPON_POWER
        g_CurrentAction->power = g_CurrentAction->basePower * 3 * g_BattleWork.turn[actorSlot].prevMP /
                                     g_BattleState.combatant[actorSlot].maxMP +
                                 1;
#else
        g_CurrentAction->power =
            g_BattleWork.turn[actorSlot].prevMP * 3 * NORMAL_WEAPON_POWER / g_BattleState.combatant[actorSlot].maxMP +
            1;
#endif
        break;
    case ACTION_EFFECT_POWER_FROM_AP: // Missing Score
        BattleSetPowerFromWeaponMateriaAp();
        break;
    case ACTION_EFFECT_POWER_FROM_KILLS: // Death Penalty
#ifdef SCALED_WEAPON_POWER
        g_CurrentAction->power =
            (party->partyMember->kill_count / 128) * g_CurrentAction->basePower / NORMAL_WEAPON_POWER + 10;
#else
        g_CurrentAction->power = party->partyMember->kill_count / 128 + 10;
#endif
        break;
    case ACTION_EFFECT_POWER_FROM_LIMIT: // Premium Heart
#ifdef SCALED_WEAPON_POWER
        g_CurrentAction->power =
            (party->limitBarUI * (party->limitLevel + 1) >> 4) * g_CurrentAction->basePower / NORMAL_WEAPON_POWER + 1;
#else
        g_CurrentAction->power = (party->limitBarUI * (party->limitLevel + 1) >> 4) + 1;
#endif
        break;
    case ACTION_EFFECT_REMOVE_ENEMY:
        switch (effectPhase) {
        case EFFECT_PHASE_AFTER_DAMAGE:
            if (g_CurrentAction->affinityFlags & AFFINITY_FULL_CURE) {
                g_CurrentAction->hitFlags |= ACTION_MISS;
            }
            break;
        case EFFECT_PHASE_LANDED_HIT:
            if (g_CurrentAction->targetSlot >= START_ENEMY) {
                s32 bit = 1 << g_CurrentAction->targetSlot;
                g_BattleWork.ejectedUnitMask |= bit;
                g_BattleWork.turn[g_CurrentAction->targetSlot].miscFlags |= BATTLE_MISC_UNSTEALABLE;
                g_BattleState.combatant[g_CurrentAction->targetSlot].gil = 0;
            }
            break;
        }
        break;
    }

    return 0;
}

// Cait Sith's Slots: finds the combination of the three reels. The first one (three Bars) is a
// random summon, the next 6 are attacks of their own, and anything else is a Toy Box
static void BattleResolveCaitSithSlotsResult(void) {
    s32 prevAnimId;
    s32 rollSum;
    s32 comboIndex;

    comboIndex = 0;
    while (comboIndex < NUM_SLOT_COMBOS) {
        if (g_BattleData.caitSithRolls[0] == g_BattleCaitSithSlotCombos[comboIndex][0] &&
            g_BattleData.caitSithRolls[1] == g_BattleCaitSithSlotCombos[comboIndex][1] &&
            g_BattleData.caitSithRolls[2] == g_BattleCaitSithSlotCombos[comboIndex][2]) {
            break;
        }
        comboIndex++;
    }
    if (comboIndex) {
        g_CurrentAction->absoluteActionIndex = ATTACK_ID_SLOTS - 1 + comboIndex;
    } else {
        // Four rolls of 1-10 and the level pick the summon; most of the time it is one in the middle
        rollSum = 4;
        for (comboIndex = 0; comboIndex < 4; comboIndex++) {
            rollSum += SysGetRandomByteRange(10) & 0xFF;
            SysNextRndTablePos();
        }
        rollSum += g_CurrentAction->characterLevel / 21;
        rollSum /= 2;
        rollSum -= 4;
        if (rollSum < 0) {
            rollSum = 0;
        }
        if (rollSum > NUM_SUMMONS - 1) {
            rollSum = NUM_SUMMONS - 1;
        }
        g_CurrentAction->absoluteActionIndex = SUMMON_START + rollSum;
        g_CurrentAction->cmdIndex = CMD_SUMMON;
    }
    g_CurrentAction->targetFlags = TARGET_FLAGS_UNSET;
    g_CurrentAction->displayActionIndex = g_CurrentAction->absoluteActionIndex;
    prevAnimId = g_CurrentAction->animId;
    BattleReloadAttackData();
    g_CurrentAction->animId = prevAnimId;
    g_CurrentAction->mpCost = 0;
}

// Transform (Cait Sith's Slots): merges other party members into the actor. Their stats are
// averaged and adjusted by statBonusPercent; HP and MP are summed and capped.
static void BattleApplyCaitSithTransform(void) {
    // physAttack, magAttack, physDefence, magDefence, physEvade, magEvade, dexterity, luck
    static const s8 statBonusPercent[] = {100, 20, 20, 20, -20, -50, -50, 0};

    s32 actorSlot = g_CurrentAction->actorSlot;
    s32 stats[LEN(statBonusPercent)];
    s32 playerCount = 0;
    s32 totalCurHp = 0;
    s32 totalCurMp = 0;
    s32 totalMaxHp = 0;
    s32 totalMaxMp = 0;
    s32 capHp = g_BattleWork.party[actorSlot].capHP;
    s32 capMp = g_BattleWork.party[actorSlot].capMP;
    s32 i;

    for (i = 0; i < LEN(stats); i++) {
        stats[i] = 0;
    }

    for (i = 0; i < NUM_PARTY; i++) {
        if (g_BattleState.combatant[i].actorId != -1) {
            stats[0] += g_BattleState.combatant[i].physAttack;
            stats[1] += g_BattleState.combatant[i].magAttack;
            stats[2] += g_BattleState.combatant[i].physDefence;
            stats[3] += g_BattleState.combatant[i].magDefence;
            stats[4] += g_BattleState.combatant[i].physEvade;
            stats[5] += g_BattleState.combatant[i].magEvade;
            stats[6] += g_BattleState.combatant[i].dexterity;
            stats[7] += g_BattleState.combatant[i].luck;

            totalCurHp += g_BattleState.combatant[i].curHP;
            totalCurMp += g_BattleState.combatant[i].curMP;
            totalMaxHp += g_BattleState.combatant[i].maxHP;
            totalMaxMp += g_BattleState.combatant[i].maxMP;

            if (actorSlot != i) {
                BattleQueueEvent(EVENT_QUEUE_MAIN, i, MAIN_EVENT_REMOVE_PLAYERS, 1 << i);
            }

            playerCount++;
            g_BattleWork.mergedPartyMask |= 1 << i;
        }
    }

    for (i = 0; i < LEN(stats); i++) {
        stats[i] /= playerCount;
        stats[i] += stats[i] * statBonusPercent[i] / 100;
        if (stats[i] > STAT_MAX) {
            stats[i] = STAT_MAX;
        }
    }

    if (capHp < totalCurHp) {
        totalCurHp = capHp;
    }
    if (capHp < totalMaxHp) {
        totalMaxHp = capHp;
    }
    if (capMp < totalCurMp) {
        totalCurMp = capMp;
    }
    if (capMp < totalMaxMp) {
        totalMaxMp = capMp;
    }

    g_BattleState.combatant[actorSlot].physAttack = stats[0];
    g_BattleState.combatant[actorSlot].magAttack = stats[1];
    g_BattleState.combatant[actorSlot].physDefence = stats[2];
    g_BattleState.combatant[actorSlot].magDefence = stats[3];
    g_BattleState.combatant[actorSlot].physEvade = stats[4];
    g_BattleState.combatant[actorSlot].magEvade = stats[5];
    g_BattleState.combatant[actorSlot].dexterity = stats[6];
    g_BattleState.combatant[actorSlot].luck = stats[7];
    g_BattleState.combatant[actorSlot].curHP = totalCurHp;
    g_BattleState.combatant[actorSlot].curMP = totalCurMp;
    g_BattleState.combatant[actorSlot].maxHP = totalMaxHp;
    g_BattleState.combatant[actorSlot].maxMP = totalMaxMp;

    BattleQueueEvent(EVENT_QUEUE_MAIN, actorSlot, MAIN_EVENT_MAX_HP_MP, 1);
    g_BattleWork.party[actorSlot].limitLevel = LIMIT_LEVEL_DISABLED; // Cannot limit while transformed
}

// Vincent's Limit Breaks; the effect modifier picks the form
void BattleApplyVincentLimitTransform(void) {
    s32 unitSlot;

    unitSlot = g_CurrentAction->actorSlot;
    g_BattleState.combatant[unitSlot].stateFlags |= UNIT_AI_CONTROLLED;
    g_BattleState.combatant[unitSlot].status &= ~(STATUS_CONFUSE | STATUS_FROG | STATUS_BERSERK);
    g_BattleWork.turn[unitSlot].miscFlags |= BATTLE_MISC_TRANSFORMED;
    BattleQueueImmediateAction(unitSlot, PRIORITY_REACTION, CMD_DEFERRED, 0, 0);
    g_BattleState.vincentLimitLevel = g_CurrentAction->effectModifier;

    switch (g_CurrentAction->effectModifier) {
    case 0: // Lvl 1. Galian Beast
        BattleAddStatMult(unitSlot, 20, 1 << STAT_MULT_PHYS_EVADE);
        BattleAddStatMult(unitSlot, 50, 1 << STAT_MULT_DEXTERITY);
        g_BattleState.combatant[unitSlot].maxHP = g_BattleState.combatant[unitSlot].maxHP * 13 / 10;
        break;
    case 1: // Lvl 2. Death Gigas
        BattleAddStatMult(unitSlot, 50, 1 << STAT_MULT_PHYS_DEFENCE);
        BattleAddStatMult(unitSlot, -70, 1 << STAT_MULT_MAG_DEFENCE);
        BattleAddStatMult(unitSlot, -20, 1 << STAT_MULT_DEXTERITY);
        g_BattleState.combatant[unitSlot].maxHP *= 2;
        break;
    case 2: // Lvl 3. Hellmasker
        BattleAddStatMult(unitSlot, 50, 1 << STAT_MULT_PHYS_DEFENCE);
        BattleAddStatMult(unitSlot, 50, 1 << STAT_MULT_PHYS_EVADE);
        break;
    case 3: // Lvl 4. Chaos
        BattleAddStatMult(unitSlot, 100, 1 << STAT_MULT_PHYS_DEFENCE);
        BattleAddStatMult(unitSlot, 100, 1 << STAT_MULT_MAG_DEFENCE);
        break;
    }

    if (g_BattleState.combatant[unitSlot].maxHP > g_BattleWork.party[unitSlot].capHP) {
        g_BattleState.combatant[unitSlot].maxHP = g_BattleWork.party[unitSlot].capHP;
    }
    g_BattleState.combatant[unitSlot].curHP = g_BattleState.combatant[unitSlot].maxHP;

    BattleUnitCalcSpeed(unitSlot);
    BattleQueueEvent(EVENT_QUEUE_MAIN, unitSlot, MAIN_EVENT_MAX_HP_MP, 1);
}

static s32 BattleUnitIsNearDeath(s32 unitSlot);

static void BattleApplyStatusCountDmgBonus(void) {
    const u32 singleWeightStatuses =
        STATUS_DARKNESS | STATUS_SLOW | STATUS_SILENCE | STATUS_SADNESS | STATUS_POISON | STATUS_NEAR_DEATH;
    const u32 doubleWeightStatuses = STATUS_D_SENTENCE | STATUS_SLOW_NUMB;
    u32 attackerStatus = g_CurrentAction->attackerStatus;
    s32 bonusSteps;

    if (BattleUnitIsNearDeath(g_CurrentAction->actorSlot)) {
        attackerStatus |= STATUS_NEAR_DEATH;
    }
    bonusSteps = SysCountActiveBits(attackerStatus & singleWeightStatuses);
    bonusSteps += SysCountActiveBits(attackerStatus & doubleWeightStatuses) * 2;
    g_CurrentAction->damage *= bonusSteps + 1;
}

static void BattleApplyNearDeathDmgBonus(void) {
    s32 damageMultiplier = 1;

    if (BattleUnitIsNearDeath(g_CurrentAction->actorSlot)) {
        damageMultiplier = 2;
    }
    // At or below a quarter of max HP, Death Sentence brings the total to 8x.
    if (g_CurrentAction->attackerStatus & STATUS_D_SENTENCE) {
        damageMultiplier *= 4;
    }
    g_CurrentAction->damage *= damageMultiplier;
}

// Missing Score counts AP from materia in the weapon up to its last level
// threshold. Only complete groups of 10,000 AP count, even when basePower
// is large enough that keeping the remainder would change the result.
void BattleSetPowerFromWeaponMateriaAp(void) {
    SavePartyMember* partyMember = g_BattleWork.party[g_CurrentAction->actorSlot].partyMember;
    const s32 apPerPower = 10000;
    s32 totalAp = 0;
    s32 slot;
    s32 level;

    for (slot = 0; slot < NUM_MATERIA_ROW; slot++) {
        u32 materia = partyMember->materia_weapon[slot];
        s32 ap = MATERIA_AP(materia);

        if (materia != MATERIA_EMPTY) {
            MateriaData* materiaData = &g_MateriaData[MATERIA_ID(materia)];
            s32 masteryAp = 0;

            for (level = 0; level < LEN(materiaData->levelUpApLimits); level++) {
                if (materiaData->levelUpApLimits[level] != 0xFFFF) {
                    masteryAp = materiaData->levelUpApLimits[level] * 100;
                }
            }

            if (masteryAp < ap) {
                ap = masteryAp;
            }

            totalAp += ap;
        }
    }

#ifdef SCALED_WEAPON_POWER
    g_CurrentAction->power = totalAp / apPerPower * g_CurrentAction->basePower / NORMAL_WEAPON_POWER + 1;
#else
    g_CurrentAction->power = totalAp / apPerPower + 1;
#endif
}

static void BattleApplyKoAllyDmgBonus(void) {
    s32 damageMultiplier = 1;
    s32 partySlot;

    for (partySlot = 0; partySlot < NUM_PARTY; partySlot++) {
        if (g_BattleState.combatant[partySlot].status & STATUS_DEATH) {
            damageMultiplier += 1;
        }
    }
    g_CurrentAction->damage *= damageMultiplier;
}

static s32 BattleIsOpposingTeams(s32 firstSlot, s32 secondSlot) {
    s32 partyCount = firstSlot < START_ENEMY;

    if (secondSlot < START_ENEMY) {
        partyCount++;
    }
    return partyCount & 1;
}

static s32 BattleGetRndOpponentBit(s32 unitSlot) {
    s32 teamMask = ALLY_TEAM_MASK;
    if (unitSlot < START_ENEMY) {
        teamMask = ENEMY_TEAM_MASK;
    }
    return BattleOpcodeGetRndBit(g_BattleData.targetableMask & teamMask) & 0xFFFF;
}

// Queues a battle action from the current action state
void BattleQueueCurrentAction(s32 targetMask) {
    BattleActionQueueEntry* entry = BattleActionQueueAlloc();
    s32 i;

    g_CurrentAction->targetCount = SysCountActiveBits(targetMask);
    entry->actorSlot = g_CurrentAction->actorSlot;
    entry->type = g_CurrentAction->queueEntryType;
    entry->animId = g_CurrentAction->animId;

    // An enemy under Frog attacks with the animations of the party's commands
#ifdef PRESERVE_FROG_SELF_EFFECT
    if (g_CurrentAction->actorSlot >= START_ENEMY && (g_CurrentAction->attackerStatus & STATUS_FROG) &&
        entry->animId != ANIM_SELF_EFFECT) {
#else
    if (g_CurrentAction->actorSlot >= START_ENEMY && (g_CurrentAction->attackerStatus & STATUS_FROG)) {
#endif
        if (g_CurrentAction->cmdIndex == CMD_ENEMY_ATTACK && g_CurrentAction->attackEffectId == 0xFF) {
            entry->animId = ANIM_ATTACK;
        } else if (g_CurrentAction->cmdIndex <= CMD_ENEMY_ATTACK) {
            entry->animId = ANIM_MAGIC;
        }
    }

    // Remap animId from single to multi when hitting multiple targets
    if (g_CurrentAction->actorSlot < NUM_PARTY &&
        (g_CurrentAction->targetCount >= 2 || (g_CurrentAction->actionFlags & ACTION_MULTI_TARGET_ANIM))) {
        for (i = 0; i < NUM_MULTI_TARGET_ANIMS; i++) {
            if (entry->animId == g_BattleMultiTargetAnims[i][0]) {
                entry->animId = g_BattleMultiTargetAnims[i][1];
                break;
            }
        }
    }

    entry->cmdIndex = g_CurrentAction->cmdIndex;
    entry->attackEffectId = g_CurrentAction->attackEffectId;
    entry->cameraId =
        g_CurrentAction->targetCount >= 2 ? g_CurrentAction->cameraIdMulti : g_CurrentAction->cameraIdSingle;
    entry->param = g_CurrentAction->displayActionIndex;
    entry->reserved4 = 0;
}

// Selects a random eligible party member in the same zone to cover the targeted ally, and
// redirects the attack to them
void BattleResolveCover(BattleQueueTargetEntry* entry) {
    const s32 coverBlockStatuses =
        (STATUS_DEATH | STATUS_SLEEP | STATUS_CONFUSE | STATUS_STOP | STATUS_FROG | STATUS_SMALL | STATUS_PETRIFY |
         STATUS_BERSERK | STATUS_PARALYSIS | STATUS_DARKNESS | STATUS_IMPRISONED);
    s32 targetSlot = entry->targetSlot;
    u16 targetZone;
    s32 changedStatuses;
    s32 successfulCovers;
    s32 zone;
    s32 ally;

    // Zone masks can overlap. Use the first match.
    for (zone = 0; zone < LEN(g_BattleData.unitZoneMask); zone++) {
        targetZone = g_BattleData.unitZoneMask[zone];
        if ((targetZone >> targetSlot) & 1) {
            break;
        }
    }

    if (targetSlot >= NUM_PARTY) {
        return;
    }

    if (g_CurrentAction->power == 0) {
        return;
    }

    if (targetSlot == g_CurrentAction->actorSlot) {
        return;
    }

    if (g_CurrentAction->targetCount != 1) {
        return;
    }

    changedStatuses = g_CurrentAction->statusChanges[STATUS_INFLICT] | g_CurrentAction->statusChanges[STATUS_CURE] |
                      g_CurrentAction->statusChanges[STATUS_TOGGLE];
    if (g_CurrentAction->attackFlags & ATTACK_MAGICAL || changedStatuses & STATUS_FROG) {
        return;
    }

    if (g_CurrentAction->cmdIndex == CMD_ENEMY_ATTACK && g_CurrentAction->attackEffectId != 0xFF) {
        return;
    }

    // Roll once per eligible ally, then pick one of the successful players.
    successfulCovers = 0;
    for (ally = 0; ally < NUM_PARTY; ally++) {
        if (!(g_BattleWork.turn[ally].miscFlags & BATTLE_MISC_TRANSFORMED) && (targetZone >> ally) & 1) {
            s32 coverChance = g_ActiveCharacters[ally].coverChance;
            if (!coverChance) {
                continue;
            }

            if (g_CurrentAction->actorSlot == ally || targetSlot == ally) {
                continue;
            }

            if (g_BattleState.combatant[ally].status & coverBlockStatuses) {
                continue;
            }

            if ((u8)SysGetRandomByteRange(100) < coverChance) {
                successfulCovers |= 1 << ally;
            }
        }
    }

    successfulCovers = SysSelectRandomBit(successfulCovers & g_BattleState.playerUnitMask);
    if (successfulCovers) {
        entry->targetSlot = SysGetHighestBitNumber(successfulCovers);
        // The animation needs the original target here to move the covering player.
        entry->sourceSlot = targetSlot;
        g_BattleState.combatant[entry->targetSlot].coverTargetId = g_BattleState.combatant[targetSlot].unitLetterIndex;
    }
}
