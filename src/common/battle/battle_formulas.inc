// Hit scripts and damage formulas

void BattleHitFormulaInit(void) {
    s32 scriptId;
    s32 scriptStart;
    u32 offset;

    scriptId = 0;
    offset = 0;
    scriptStart = 0;
    for (; offset < LEN(g_BattleHitFormulaOpcodeStream); offset++) {
        if (scriptId < LEN(g_BattleHitFormulaOffs)) {
            if (offset == scriptStart) {
                g_BattleHitFormulaOffs[scriptId] = offset;
                scriptId++;
            }
            if (g_BattleHitFormulaOpcodeStream[offset] == HIT_OPCODE_DELIM) {
                scriptStart = offset + 1;
            }
        }
    }
}

void BattleDmgFormulaRun(void) {
    BattleFormula damageFormula = g_BattleDmgFormulaJmpTbl[g_CurrentAction->dmgFormulaId];
    s32 scriptOffset = g_BattleHitFormulaOffs[g_CurrentAction->hitFormulaId];
    s32 opcode;

    // A miss still runs the rest of the script. Only the critical roll
    // checks ACTION_MISS before drawing its random number.
    while ((opcode = g_BattleHitFormulaOpcodeStream[scriptOffset++]) != HIT_OPCODE_DELIM) {
        g_BattleHitFormulaJmpTbl[opcode]();
    }

    // Test power before any effect can replace it. A miss can still
    // consume a damage variance roll.
    if (g_CurrentAction->power && (damageFormula != NULL)) {
        BattleApplyActionEffect(EFFECT_PHASE_BEFORE_FORMULA);
        damageFormula();
        BattleApplyActionEffect(EFFECT_PHASE_AFTER_FORMULA);
    }
}

void BattleSetFormulaAndAttackStat(void) {
    // Effects of the damage formulas A0-A8
    static const u8 weaponEffectIds[] = {
        /* 0xA0 */ ACTION_EFFECT_STATUS_COUNT,
        /* 0xA1 */ ACTION_EFFECT_NEAR_DEATH,
        /* 0xA2 */ ACTION_EFFECT_KO_ALLIES,
        /* 0xA3 */ ACTION_EFFECT_TARGET_LEVEL,
        /* 0xA4 */ ACTION_EFFECT_POWER_FROM_HP,
        /* 0xA5 */ ACTION_EFFECT_POWER_FROM_MP,
        /* 0xA6 */ ACTION_EFFECT_POWER_FROM_AP,
        /* 0xA7 */ ACTION_EFFECT_POWER_FROM_KILLS,
        /* 0xA8 */ ACTION_EFFECT_POWER_FROM_LIMIT,
#ifndef FF7_RETAIL
        // left behind the table by the assembler, other bytes in every release
        14,
        0,
        0,
#endif
    };

    s32 formulaIds = g_CurrentAction->formulaIds;
    s32 attack;
    u8 modifiers;

    // high nibble = hit-roll script (g_BattleHitFormulaOffs index)
    // low nibble = damage formula (g_BattleDmgFormulaJmpTbl index)
    g_CurrentAction->hitFormulaId = (formulaIds & 0xF0) >> 4;
    g_CurrentAction->dmgFormulaId = formulaIds & 0xF;

    modifiers = g_BattleFormulaModifierFlagsTable[g_CurrentAction->hitFormulaId];

    // Force the physical stat without changing the damage routine.
    if (modifiers & FORMULA_MODIFIER_FORCE_PHYSICAL) {
        g_CurrentAction->attackFlags &= ~ATTACK_MAGICAL;
    }

    // 6x and 7x share the second bank of damage routines.
    if (modifiers & FORMULA_MODIFIER_CUSTOM_DMG) {
        g_CurrentAction->dmgFormulaId |= DMG_FORMULA_SPECIAL;
    }

    // Ax uses its low nibble for a weapon effect. A0-A2 multiply the
    // rolled result, A3-A8 replace power before physical damage.
    if (modifiers & FORMULA_MODIFIER_SPECIAL_EFFECT) {
        g_CurrentAction->effectId = weaponEffectIds[g_CurrentAction->dmgFormulaId];
        g_CurrentAction->dmgFormulaId = DMG_FORMULA_PHYSICAL;
    }

    if (g_CurrentAction->attackFlags & ATTACK_MAGICAL) {
        attack = g_BattleState.combatant[g_CurrentAction->actorSlot].magAttack;
        g_CurrentAction->attackStat = BattleApplyStatMult(g_CurrentAction->actorSlot, attack, STAT_MULT_MAG_ATTACK);
    } else {
        attack = g_BattleState.combatant[g_CurrentAction->actorSlot].physAttack;
        g_CurrentAction->attackStat = BattleApplyStatMult(g_CurrentAction->actorSlot, attack, STAT_MULT_PHYS_ATTACK);
    }
}

// Halve once for either barrier, then compute the bonus from the rounded result.
static s32 BattleApplyBarrierModifier(s32 damage) {
    if (g_CurrentAction->attackFlags & ATTACK_MAGICAL) {
        if (g_CurrentAction->targetStatus & STATUS_M_BARRIER) {
            g_CurrentAction->hitFlags |= ACTION_M_BARRIER;
        }
    } else if (g_CurrentAction->targetStatus & STATUS_BARRIER) {
        g_CurrentAction->hitFlags |= ACTION_BARRIER;
    }

    if (g_CurrentAction->hitFlags & (ACTION_BARRIER | ACTION_M_BARRIER)) {
        damage = damage / 2;
    }
    if (g_CurrentAction->powerBonusPercent != 0) {
        damage += (damage * g_CurrentAction->powerBonusPercent) / 100;
    }

    return damage;
}

// Quadra Magic always halves damage, even on a single target. Otherwise
// the 2/3 split applies only to multiple non-random targets.
static s32 BattleApplySplitModifier(s32 damage, s32 fullDamage) {
    if (fullDamage == 0) {
        if ((g_CurrentAction->targetCount < 2) || (g_CurrentAction->targetFlags & TARGET_RANDOM)) {
            fullDamage = 1;
        }
    }

    if (g_CurrentAction->quadraHitsLeft != 0) {
        damage >>= 1;
    } else if (fullDamage == 0) {
        damage = (damage * 2) / 3;
    }

    return damage;
}

// Sadness subtracts a truncated penalty. For example, 9 loses 2, leaving 7.
static s32 BattleApplySadnessDamageReduction(s32 damage) {
    if (g_CurrentAction->targetStatus & STATUS_SADNESS) {
        damage -= (damage * 3) / 10;
    }
    return damage;
}

// The random multiplier ranges from 3841/4096 to 1. Only zero becomes
// one. Negative results from a signed product overflow pass through.
static s32 BattleApplyRndModifier(s32 value) {
    value = (value * (SysGetRandomByteFromTable() + 4096 - 255)) >> 12;
    if (value == 0) {
        value = 1;
    }
    return value;
}

void BattleSetDamageNone(void) { g_CurrentAction->hitFlags |= ACTION_NO_DAMAGE; }

// Physical and magical attacks both scale power in sixteenths and
// remaining defence in 512ths. Divide once after the signed 32-bit product.
#define DAMAGE_DIVISOR (NORMAL_WEAPON_POWER * MAX_DEFENCE)

void BattleSetDamageAsPhysical(void) {
    s32 attack;
    s32 level;
    s32 targetSlot;
    s32 damageNumerator;
    s32 damage;
    s32 halveForRow;
    s32 scaledSum;
    s32 scaledProduct;
    s32 targetBackRow;

    if (!(g_CurrentAction->attackFlags & ATTACK_NO_SURE_CRITICAL)) {
        g_CurrentAction->damageFlags |= DAMAGE_CRITICAL;
    }

    // Truncate each level term separately before multiplying them.
    attack = g_CurrentAction->attackStat;
    level = g_CurrentAction->characterLevel;
    scaledProduct = (level * attack) / 32;
    scaledSum = (level + attack) / 32;
    damageNumerator = ((scaledProduct * scaledSum) + attack) * (MAX_DEFENCE - g_CurrentAction->targetDefense) *
                      g_CurrentAction->power;
    damage = damageNumerator / DAMAGE_DIVISOR;

    if (g_CurrentAction->damageFlags & DAMAGE_CRITICAL) {
        damage *= 2;
    }
    if (g_CurrentAction->attackerStatus & STATUS_BERSERK) {
        damage *= 3;
        damage >>= 1;
    }

    // Either participant in the back row incurs one penalty, even if both
    // are there. Enemy Attack checks rows regardless of the range flag.
    targetBackRow = g_BattleState.combatant[g_CurrentAction->targetSlot].stateFlags & UNIT_BACK_ROW;
    halveForRow = targetBackRow != 0;
    if ((g_CurrentAction->targetFlags & TARGET_SHORT_RANGE) || (g_CurrentAction->cmdIndex == CMD_ENEMY_ATTACK)) {
        if (g_BattleState.combatant[g_CurrentAction->actorSlot].stateFlags & UNIT_BACK_ROW) {
            halveForRow = 1;
        }
    } else {
        halveForRow = 0;
    }
    if (halveForRow) {
        damage = damage / 2;
    }

    targetSlot = g_CurrentAction->targetSlot;
    if (g_BattleState.combatant[targetSlot].stateFlags & UNIT_DEFENDING) {
        damage = damage / 2;
    }
    if (g_CurrentAction->facingFlags & FACING_BACK_ATTACK) {
        // The target supplies the rear attack multiplier in eighths.
        damage = (damage * g_BattleState.combatant[targetSlot].backDamageMult) >> 3;
    }
    if (g_CurrentAction->attackerStatus & STATUS_FROG) {
        damage >>= 2;
    }

    damage = BattleApplySadnessDamageReduction(damage);
    damage = BattleApplySplitModifier(damage, 0);
    damage = BattleApplyBarrierModifier(damage);
    if (g_CurrentAction->attackerStatus & STATUS_SMALL) {
        // Variance still consumes a byte and turns this zero into one.
        damage = 0;
    }
    g_CurrentAction->damage = BattleApplyRndModifier(damage);
}

void BattleSetDamageAsMagical(void) {
    s32 base;
    s32 damage;
    s32 fixedMultiTarget;

    base = (g_CurrentAction->attackStat + g_CurrentAction->characterLevel) * 6;
    damage = base * (MAX_DEFENCE - g_CurrentAction->targetDefense) * g_CurrentAction->power;

    // A fixed multi-target spell skips the 2/3 split.
    fixedMultiTarget =
        (g_CurrentAction->targetFlags & (TARGET_MULTIPLE_DEFAULT | TARGET_TOGGLE_MULTIPLE)) == TARGET_MULTIPLE_DEFAULT;
    // Keep these nested. Separate assignments add an instruction with CC1.
    g_CurrentAction->damage = BattleApplyRndModifier(BattleApplyBarrierModifier(
        BattleApplySplitModifier(BattleApplySadnessDamageReduction(damage / DAMAGE_DIVISOR), fixedMultiTarget)));
}

// Fractional attacks use units of 1/32 of current or maximum HP/MP.
// Only Quadra Magic modifies this amount here. There is no variance roll.
#define FRACTIONAL_DAMAGE_SCALE 32

void BattleSetDamageFromCurrent(void) {
    s32 damage;

    if (g_CurrentAction->attackFlags & ATTACK_DAMAGES_HP) {
        damage = g_BattleState.combatant[g_CurrentAction->targetSlot].curHP;
    } else {
        damage = g_BattleState.combatant[g_CurrentAction->targetSlot].curMP;
    }

    damage = damage * g_CurrentAction->power / FRACTIONAL_DAMAGE_SCALE;
    if (g_CurrentAction->quadraHitsLeft) {
        damage >>= 1;
    }
    g_CurrentAction->damage = damage;
}

void BattleSetDamageFromMax(void) {
    s32 damage;

    if (g_CurrentAction->attackFlags & ATTACK_DAMAGES_HP) {
        damage = g_BattleState.combatant[g_CurrentAction->targetSlot].maxHP;
    } else {
        damage = g_BattleState.combatant[g_CurrentAction->targetSlot].maxMP;
    }

    damage = damage * g_CurrentAction->power / FRACTIONAL_DAMAGE_SCALE;
    if (g_CurrentAction->quadraHitsLeft) {
        damage >>= 1;
    }
    g_CurrentAction->damage = damage;
}

void BattleSetDamageAsCure(void) {
    s32 base = g_CurrentAction->attackStat + g_CurrentAction->characterLevel;
    s32 casterBonus = base * 3;
    s32 spellBonus = g_CurrentAction->power * 11;
    s32 damage = (spellBonus + casterBonus) * 2;

    damage = BattleApplySplitModifier(damage, 0);
    damage = BattleApplyBarrierModifier(damage);
    g_CurrentAction->damage = BattleApplyRndModifier(damage);
}

void BattleSetDamageAsFixed(void) { g_CurrentAction->damage = g_CurrentAction->power * 20; }

// At zero defence, each point of item power gives 16 damage before variance.
void BattleSetDamageAsItem(void) {
    s32 damageNumerator = g_CurrentAction->power * (MAX_DEFENCE - g_CurrentAction->targetDefense);
    g_CurrentAction->damage = BattleApplyRndModifier(damageNumerator / 32);
}

void BattleSetDamageAsFullCure(void) {
    if (g_CurrentAction->affinityFlags & AFFINITY_ABSORB) {
        g_CurrentAction->affinityFlags = AFFINITY_DEATH;
    } else {
        g_CurrentAction->affinityFlags = AFFINITY_FULL_CURE;
    }
}

void BattleSetDamageAsThrow(void) {
    g_CurrentAction->attackStat = g_CurrentAction->throwAttackPower * 2;
    BattleSetDamageAsPhysical();
}

void BattleSetDamageAsCoin(void) {
    s32 targetCount = SysCountActiveBits(g_CurrentAction->allowedTargetsMask);
    s32 perTarget = 0;

    // Round up each share using all allowed targets, including misses.
    if (targetCount != 0) {
        perTarget = (g_CurrentAction->power + (targetCount - 1)) / targetCount;
    }
    g_CurrentAction->damage = perTarget;
}

// White Wind heals as much as the caster's HP
void BattleSetDamageAsCurrentHp(void) {
    g_CurrentAction->damage = g_BattleWork.turn[g_CurrentAction->actorSlot].prevHP;
}

// ????: the HP that its user has lost
void BattleSetDamageAsMaxHpMinusCurrentHp(void) {
    s32 unitSlot = g_CurrentAction->actorSlot;
    g_CurrentAction->damage = g_BattleState.combatant[unitSlot].maxHP - g_BattleWork.turn[unitSlot].prevHP;
}

void BattleLowerFunc12(void) {}

void BattleLowerFunc13(void) {}

void BattleLowerFunc14(void) {}

void BattleLowerFunc15(void) {}

void BattleLowerFunc16(void) {}

void BattleLowerFunc17(void) {}

// Cait Sith's Dice multiplies the sum of all pips by 100 and by the
// largest group of matching faces. Two pairs still give just a 2x bonus.
#define DIE_FACES 6

void BattleSetDamageAsDice(void) {
    s32 i;
    s32 j;
    s32 numDice;
    s32 dieValue;
    s32 dieValues[LEN(g_BattleData.caitSithRolls) * 2];
    s32 diceSum;
    s32 matches;
    s32 mostMatches;

    numDice = g_CurrentAction->characterLevel / 10;
    if (numDice < 2) {
        numDice = 2;
    }
    if (numDice > 6) {
        numDice = 6;
    }

    for (i = 0; i < LEN(g_BattleData.caitSithRolls); i++) {
        g_BattleData.caitSithRolls[i] = 0xFF;
    }

    // Pack two zero-based faces per byte for the animation. Unused
    // nibbles stay at 0xF. Only damage counts faces from one to six.
    diceSum = 0;
    for (i = 0; i < numDice; i++) {
        dieValue = SysGetRandomByteRange(DIE_FACES);
        dieValues[i] = dieValue;
        diceSum += dieValue + 1;
        if (i & 1) {
            g_BattleData.caitSithRolls[i / 2] = (dieValue << 4) | (g_BattleData.caitSithRolls[i / 2] & 0xF);
        } else {
            g_BattleData.caitSithRolls[i / 2] = dieValue | 0xF0;
        }
        SysNextRndTablePos();
    }

    mostMatches = 0;
    for (i = 0; i < DIE_FACES; i++) {
        matches = 0;
        for (j = 0; j < numDice; j++) {
            if (dieValues[j] == i) {
                matches++;
            }
        }
        if (mostMatches < matches) {
            mostMatches = matches;
        }
    }

    diceSum *= 100 * mostMatches;
    g_CurrentAction->damage = diceSum;
}

// Chocobuckle counts escapes. PREVIEWS and the first JP release also
// multiply by the caster's level.
void BattleSetDamageAsNumOfEscapes(void) {
    g_CurrentAction->damage =
#ifdef ESCAPE_DAMAGE_IGNORES_LEVEL
        Savemap.memory_bank_1[BANK1_BATTLE_ESCAPES_LO] + Savemap.memory_bank_1[BANK1_BATTLE_ESCAPES_HI] * 256;
#else
        (Savemap.memory_bank_1[BANK1_BATTLE_ESCAPES_LO] + (Savemap.memory_bank_1[BANK1_BATTLE_ESCAPES_HI] << 8)) *
        g_CurrentAction->characterLevel;
#endif
}

// Sephiroth's Heartless Angel leaves 1 HP
void BattleSetDamageAsTargetHpMinusOne(void) {
    g_CurrentAction->damage = g_BattleState.combatant[g_CurrentAction->targetSlot].curHP - 1;
}

// Tonberry's Time Damage: hours * 100 + minutes of play
void BattleSetDamageAsPlayTime(void) {
    s32 minutes = Savemap.time / 60;
    g_CurrentAction->damage = (minutes / 60) * 100 + minutes % 60;
}

// Master Tonberry's Everyone's Grudge: 10 HP for each enemy the target has killed before this battle; only party
// members have the count
void BattleSetDamageAsKillCount(void) {
    s32 killCount = 0;

    if (g_CurrentAction->targetSlot < NUM_PARTY) {
        killCount = g_BattleWork.party[g_CurrentAction->targetSlot].partyMember->kill_count;
    }
    g_CurrentAction->damage = killCount * 10;
}

#ifdef AIRE_TAM_STORM_DAMAGE
// Emerald Weapon's Aire Tam Storm: 1111 for every materia of the target
void BattleSetDamageAsMateriaCount(void) {
    SavePartyMember* partyMember;
    s32 targetSlot;
    s32 equippedMateria;
    s32 slot;

    targetSlot = g_CurrentAction->targetSlot;
    equippedMateria = 0;
    if (targetSlot < NUM_PARTY) {
        slot = 0;
        partyMember = g_BattleWork.party[targetSlot].partyMember;
        for (; slot < NUM_MATERIA_ROW; slot++) {
            if (partyMember->materia_weapon[slot] != MATERIA_EMPTY) {
                equippedMateria++;
            }
            if (partyMember->materia_armor[slot] != MATERIA_EMPTY) {
                equippedMateria++;
            }
        }
    }
    g_CurrentAction->damage = equippedMateria * 1111;
}
#endif

// masks: the unit's elements and statuses of each BattleAffinityType, out of the given ones. The nullified statuses
// are left out unless they are all of the given ones
void BattleGetAffinityMasks(s32 elementMask, s32 statusMask, s32 unitSlot, BattleAffinityMasks* masks, s32 inAction,
                            s32 isRevive) {
    ActiveCharacterData* charData;
    s32 i;

    for (i = 0; i < NUM_AFFINITY_TYPES; i++) {
        masks->byType.elements[i] = 0;
        masks->byType.statuses[i] = 0;
    }

    if (unitSlot < NUM_PARTY) {
        charData = &g_ActiveCharacters[unitSlot];
        masks->byType.elements[AFFINITY_TYPE_HALF] = charData->halvedElements;
        masks->byType.elements[AFFINITY_TYPE_NULLIFY] = charData->nullifiedElements;
        masks->byType.elements[AFFINITY_TYPE_ABSORB] = charData->absorbedElements;
    } else if (unitSlot >= START_ENEMY) {
        SceneEnemy* enemy =
            &g_BattleWork.enemy[g_BattleData.activeEncounter.formation[unitSlot - START_ENEMY].enemyTypeIndex];
        for (i = 0; i < sizeof(enemy->affinityIds); i++) {
            s32 id = enemy->affinityIds[i];
            s32 type = enemy->affinityTypes[i];
            if (id != 0xFF) {
                masks->flat[(id / 32) * NUM_AFFINITY_TYPES + type] |= 1 << (id % 32);
            }
        }
    }

    masks->byType.statuses[AFFINITY_TYPE_NULLIFY] |= BattleGetStatusProtectionMask(unitSlot, inAction, isRevive);

    if (inAction != 0 && (g_BattleState.combatant[unitSlot].status & STATUS_SHIELD)) {
        masks->byType.elements[AFFINITY_TYPE_ABSORB] |= ELEMENTS_MAGIC;
        masks->byType.elements[AFFINITY_TYPE_NULLIFY] |= ELEMENTS_PHYSICAL;
    }

    masks->byType.elements[AFFINITY_TYPE_ABSORB] |= g_BattleState.combatant[unitSlot].elemAbsorbExtra;
    masks->byType.elements[AFFINITY_TYPE_NULLIFY] |= g_BattleState.combatant[unitSlot].elemImmuneExtra;

    if ((masks->byType.elements[AFFINITY_TYPE_NULLIFY] & ELEMENT_POISON) ||
        (masks->byType.statuses[AFFINITY_TYPE_NULLIFY] & STATUS_POISON)) {
        masks->byType.elements[AFFINITY_TYPE_NULLIFY] |= ELEMENT_POISON;
        masks->byType.statuses[AFFINITY_TYPE_NULLIFY] |= STATUS_POISON;
    }

    for (i = 0; i < NUM_AFFINITY_TYPES; i++) {
        masks->byType.elements[i] &= elementMask;
        masks->byType.statuses[i] &= statusMask;
        if (i == AFFINITY_TYPE_NULLIFY && masks->byType.statuses[AFFINITY_TYPE_NULLIFY] != statusMask) {
            masks->byType.statuses[AFFINITY_TYPE_NULLIFY] = 0;
        }
    }
}

// Bug: when opcode 96 takes a scalar element mask, its BattleScriptVm lies over g_CurrentAction. The attackFlags that
// BattleGetStatusProtectionMask reads are then the element mask, so a protection against poison counts only if the
// mask has the bit of ATTACK_USE_AFFINITY (Wind)
static s32 BattleUnitGetFirstAffinityIndex(s32 unitSlot, s32 elementMask, s32 statusMask) {
    BattleAffinityMasks masks;
    s32 i;

    BattleGetAffinityMasks(elementMask, statusMask, unitSlot, &masks, 0, 0);

    for (i = 0; i < NUM_AFFINITY_TYPES; i++) {
        if ((masks.byType.elements[i] & elementMask) || (masks.byType.statuses[i] & statusMask)) {
            break;
        }
    }

    if (i == NUM_AFFINITY_TYPES) {
        i = AFFINITY_TYPE_NORMAL;
    }

    return i;
}

// Leaves the units with a special affinity in scriptTargetMask
static void BattleScriptCheckAffinity(s32 unitMask, s32 elementMask, s32 statusMask) {
    u8 unused[64]; // the original has a stack frame that nothing uses
    s32 i;
    s32 affectedMask;
    s32 type;

    affectedMask = 0;
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        g_BattleState.combatant[i].minElemInfluence = AFFINITY_TYPE_NORMAL;
        if ((unitMask >> i) & 1) {
            type = BattleUnitGetFirstAffinityIndex(i, elementMask, statusMask);
            if (type != AFFINITY_TYPE_NORMAL) {
                g_BattleState.combatant[i].minElemInfluence = type;
                affectedMask |= 1 << i;
            }
        }
    }
    g_BattleState.scriptTargetMask = affectedMask;
}

// An item disregards Shield, Resist and Death Force here, but not if it is used with W-Item
void BattleCalcAffinityFlags(void) {
    BattleAffinityMasks masks;
    s32 elements = g_CurrentAction->elements;
    s32 result = 0;
    s32 statusMask = 0;
    s32 i;
    s32 isNotItem;
    s32 isRevive;

    for (i = 0; i < LEN(g_CurrentAction->statusChanges); i++) {
        statusMask |= g_CurrentAction->statusChanges[i];
    }

    isNotItem = g_CurrentAction->queuedCmdIndex != CMD_ITEM;
    isRevive = g_CurrentAction->statusChanges[STATUS_CURE] & STATUS_DEATH;
    BattleGetAffinityMasks(elements, statusMask, g_CurrentAction->targetSlot, &masks, isNotItem, isRevive);

    if (g_CurrentAction->power != 0 && masks.byType.statuses[AFFINITY_TYPE_NULLIFY] != 0) {
        masks.byType.statuses[AFFINITY_TYPE_NULLIFY] = 0;
    }

    for (i = 0; i < LEN(masks.flat); i++) {
        if (masks.flat[i] != 0) {
            result |= 1 << (i % NUM_AFFINITY_TYPES);
        }
    }

    g_CurrentAction->affinityFlags = result & 0xFFFF;
    if (!(g_CurrentAction->attackFlags & ATTACK_USE_AFFINITY)) {
        g_CurrentAction->affinityFlags = 0;
    }
}
