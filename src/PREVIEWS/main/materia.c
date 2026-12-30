//! PSYQ=3.3 CC1=2.6.3 G=8 COMM=true

#include "main/main_private.h"
#include <savevars.h>
#include "main/main_calls.h"

#define MATERIA_ATTR_UNDERWATER 0x0C
#define MATERIA_ATTR_HP_MP_SWAP 0x62
#define MP_TURBO_MAX 5
#define MP_TURBO_LEVEL(flags) (((flags) & MATERIA_EFFECT_POWER) >> 5)
#define RATE_MAX 32
#define PREEMPTIVE_MAX 85
#ifdef MP_TURBO_PRESERVES_SUPPORT_EFFECTS
// Unlike the demos and the first Japanese release, MP Turbo preserves the other five bits.
#define TURBO_COST(previous, stars) (((previous) & ~MATERIA_EFFECT_POWER) | (((stars) & 7) << 5))
#else
// Bug of the original: the other MATERIA_EFFECT flags are lost.
#define TURBO_COST(previous, stars) (((stars) & 7) << 5)
#endif

// Indexes of g_FieldBonuses, what materia add to the rates of the party. Enemy Away has g_EncounterDownBonus
typedef enum {
    FIELD_BONUS_GIL,
    FIELD_BONUS_ENCOUNTER,
    FIELD_BONUS_CHOCOBO,
    FIELD_BONUS_PREEMPTIVE,
} FieldBonus;

u8 g_MateriaInfoMode;
s32 g_MateriaMaxStars;
s32 g_MateriaApToNextStar;
u8 g_MateriaInfoType;
MateriaInfo* g_MateriaInfo;

#ifdef RETAIL_GAME
#include "../../retail/main/menu_files.inc"
#else
s32 g_MenuFiles[34] = {
    0, 0,
    51427, 18432,
    51436, 12288,
    51442, 88064,
    51442, 88064,
    51485, 8192,
    51489, 2048,
    51490, 10240,
    51495, 10240,
    51572, 61440,
    51602, 114688,
    51532, 30720,
    51500, 4096,
    51547, 51200,
    51572, 61440,
    51502, 61440,
    51602, 114688,
};
s32 g_AvatarFiles[30] = {
    51401, 4096,
    51403, 4096,
    51405, 4096,
    51407, 4096,
    51409, 4096,
    51411, 4096,
    51413, 4096,
    51415, 4096,
    51417, 4096,
    51419, 4096,
    51421, 4096,
    51423, 4096,
    51425, 4096,
    51425, 4096,
    51425, 4096,
};
#endif
// Level-independent effects. HP and MP are percentages, even on a materia
// whose learned ability has nothing to do with stats.
MateriaEquipEffect g_EquipEffectTable[21] = {
    // Str, Vit, Mag, Spr, Dex, Luck     HP%, MP%
    {{0}},
    {{-2, -1, 2, 1, 0, 0}, -5, 5},
    {{-4, -2, 4, 2, 0, 0}, -10, 10},
    {{0, 0, 0, 0, 2, -2}},
    {{-1, -1, 1, 1}},
    {{1, 1, -1, -1}},
    {{0, 1}},
    {{0, 0, 0, 0, 0, 1}},
    {{0, 0, 0, 0, 0, -1}},
    {{0, 0, 0, 0, -2}},
    {{0, 0, 0, 0, 2}},
    {{-1, 0, 1, 0, 0, 0}, -2, 2},
    {{0, 0, 1, 0, 0, 0}, -2, 2},
    {{0, 0, 1, 1, 0, 0}, -5, 5},
    {{0, 0, 2, 2, 0, 0}, -10, 10},
    {{0, 0, 4, 4, 0, 0}, -10, 15},
    {{0, 0, 8, 8, 0, 0}, -10, 20},
    {{0}},
    {{0}},
    {{0}},
    {{0}},
};
u16 g_ElementIdToBitmask[16] = {
    1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768,
};
s32 g_BattleCharIdToCharId[14] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 6, 7, 0, 0, 0,
};
#ifndef RETAIL_GAME
u8 g_MateriaDummyText[] = {0x69, 0x99, 0x53, 0xFF} /* "うんこ" */; // unused in the original
#endif

static u8 s_SupportAttributes[8]; // of the support materia, by star: a chance in percent or a number of uses
static u8 g_PreemptiveMastered;
static ActiveCharacterData* s_Character;
static u8 g_TempCommandCount;
static u8 g_TempMagicCount;
static s16 g_FieldBonuses[4];
static s16 g_EncounterDownBonus;
static u8 s_MateriaEffectFlag;
static s32 g_CommandCount;
static s32 s_CounterCount;
static s32 s_CounterTypeBase;
static u16 s_CounterTypeOffset;
static u8 g_MagicCommandType;
static u8 g_SummonCommandType;
static u8 g_TempSummonAllLeft[NUM_SUMMONS];
static u8 g_TempSummonQuadraLevel[NUM_SUMMONS];
static u8 g_TempSummonQuadraLeft[NUM_SUMMONS];
static s16 g_StatPercents[NUM_STATS];
static s16 g_StatBonuses[NUM_PRIMARY_STATS];
static CurrentCharBattleMenuCommand g_TempCommands[NUM_BATTLE_COMMANDS];
static CurrentCharStats g_TempStats;
static CurrentCharMagicCommand g_TempMagics[NUM_MAGICS];
static u32 g_EquippedMateria[NUM_MATERIA_ROW * 2];

static s32 SysGetMateriaActivatedStars(u8 materiaId, s32 ap);

// Splits a materia into its id and AP and returns its stars
static s32 SysUnpackMateria(u32 materia, u32* ap, u8* id) {
    *id = materia;
    *ap = MATERIA_AP(materia);
    // The AP update checks for MATERIA_NONE only after this call.
    return SysGetMateriaActivatedStars(*id, *ap);
}

void SysGiveApToEquippedMateria(s16 partySlot, u16 earnedAp) {
    ArmorRecord* armor;
    u32* weaponMateria;
    u32* armorMateria;
    u32 materiaAp;
    u8 materiaId;
    s32 starsBefore;
    s32 starsAfter;
    s32 slot;

    // Weapon bits occupy the low byte, armor bits the high byte. MAIN consumes them in that order.
    g_MateriaInfoMode = 0;
    g_MateriaLevelUpMasks[partySlot] = 0;
    if (Savemap.partyID[partySlot] == CHAR_EMPTY) {
        return;
    }
    s_Character = SysGetPartyPlayerStructureAddressByPartyId(partySlot);
    weaponMateria = Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[partySlot]]].materia_weapon;
    // Enemy Skill stores learned skills in the AP bits. A newly mastered orb stays equipped
    // and gives the inventory a second copy with zero AP.
    for (slot = 0; slot < NUM_MATERIA_ROW; slot++) {
        starsBefore = SysUnpackMateria(weaponMateria[slot], &materiaAp, &materiaId);
        if (materiaId == MATERIA_NONE || materiaId == MATERIA_ENEMY_SKILL || materiaAp == MATERIA_AP_MASTER) {
            continue;
        }
        switch (s_Character->weapon.materiaGrowth) {
        case AP_GROWTH_NONE:
            break;
        case AP_GROWTH_NORMAL:
        default:
            materiaAp += earnedAp;
            break;
        case AP_GROWTH_DOUBLE:
            materiaAp += earnedAp * 2;
            break;
        case AP_GROWTH_TRIPLE:
            materiaAp += earnedAp * 3;
            break;
        }
        weaponMateria[slot] = ((materiaAp & MATERIA_AP_MASK) << 8) | materiaId;
        starsAfter = SysUnpackMateria(weaponMateria[slot], &materiaAp, &materiaId);
        if (starsBefore < starsAfter) {
            g_MateriaLevelUpMasks[partySlot] |= 1 << slot;
            if (starsAfter == g_MateriaMaxStars) {
                SysAddMateriaReplacingLowest(materiaId);
                weaponMateria[slot] = materiaId | MATERIA_AP_MASTER << 8;
            }
        }
    }
    armor = SysGetArmorAddressById(Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[partySlot]]].armor);
    armorMateria = Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[partySlot]]].materia_armor;
    for (slot = 0; slot < NUM_MATERIA_ROW; slot++) {
        starsBefore = SysUnpackMateria(armorMateria[slot], &materiaAp, &materiaId);
        if (materiaId == MATERIA_NONE || materiaId == MATERIA_ENEMY_SKILL || materiaAp == MATERIA_AP_MASTER) {
            continue;
        }
        switch (armor->materiaGrowth) {
        case AP_GROWTH_NONE:
            break;
        case AP_GROWTH_NORMAL:
        default:
            materiaAp += earnedAp;
            break;
        case AP_GROWTH_DOUBLE:
            materiaAp += earnedAp * 2;
            break;
        case AP_GROWTH_TRIPLE:
            materiaAp += earnedAp * 3;
            break;
        }
        armorMateria[slot] = ((materiaAp & MATERIA_AP_MASK) << 8) | materiaId;
        starsAfter = SysUnpackMateria(armorMateria[slot], &materiaAp, &materiaId);
        if (starsBefore < starsAfter) {
            g_MateriaLevelUpMasks[partySlot] |= 1 << (slot + NUM_MATERIA_ROW);
            if (starsAfter == g_MateriaMaxStars) {
                SysAddMateriaReplacingLowest(materiaId);
                armorMateria[slot] = materiaId | MATERIA_AP_MASTER << 8;
            }
        }
    }
}

void SysCalcTotalLureGilPreempVal(void) {
    s32 i;
    s32 encounterDown;
    s32 encounterUp;

    encounterUp = 0;
    encounterDown = 0;
    g_GilRate = RATE_NORMAL;
    g_EncounterRate = RATE_NORMAL;
    g_ChocoboRate = 0;
    g_PreemptiveRate = RATE_NORMAL;
#ifdef UNDERWATER_MATERIA
    // Recompute the party-wide Underwater flag in the field script bank.
    Savemap.memory_bank_1[BANK1_MIXED_FLAGS] &= ~BANK1_UNDERWATER;
#endif
    for (i = 0; i < NUM_PARTY; i++) {
        if (Savemap.partyID[i] != CHAR_EMPTY) {
            s_Character = SysGetPartyPlayerStructureAddressByPartyId(i);
            g_GilRate += s_Character->gilBonus;
            encounterUp += s_Character->encounterUpRate;
            encounterDown += s_Character->encounterDownRate;
            g_ChocoboRate += s_Character->chocoboChance;
            g_PreemptiveRate += s_Character->preemptiveChance;
#ifdef UNDERWATER_MATERIA
            if (s_Character->characterFlags & CHARFLAG_UNDERWATER) {
                Savemap.memory_bank_1[BANK1_MIXED_FLAGS] |= BANK1_UNDERWATER;
            }
#endif
        }
    }
    // A tie gives zero. Only a strictly negative rate falls back to 2/16.
    if (encounterUp + RATE_NORMAL < encounterDown) {
        g_EncounterRate = 2;
    } else {
        g_EncounterRate = encounterUp + RATE_NORMAL - encounterDown;
    }
    if (g_GilRate > RATE_MAX) {
        g_GilRate = RATE_MAX;
    }
    if (g_EncounterRate > RATE_MAX) {
        g_EncounterRate = RATE_MAX;
    }
    if (g_ChocoboRate > RATE_MAX) {
        g_ChocoboRate = RATE_MAX;
    }
    if (g_PreemptiveRate > PREEMPTIVE_MAX) {
        g_PreemptiveRate = PREEMPTIVE_MAX;
    }
    if (g_PreemptiveMastered) {
        g_PreemptiveRate |= PREEMPTIVE_MASTERED_FLAG;
    }
}

// Build one party member in scratch space, then transfer the finished commands, magic and stats.
static void SysApplyLinkedSlots(u8 slot1, u8 slot2, u32 materia1, u32 materia2, u8 unused1, u8 unused2, u8 isArmor);
static void SysParseMegaallMateria(u32 materia);
static void SysApplyFieldBonuses(void);
static void SysCopyBoostedStatToUnitStructure(void);
static void SysCopySummonToUnitStructure(void);
static void SysCopyAndSortCommand(void);
static void SysCopyTempMagicToUnitStructure(void);
static void SysInitPlayerTempStat(u8 partyId, ActiveCharacterData* chr);

void SysInitPlayerStatFromMateria(s32 slot) {
    u32 leftMateria;
    u32 rightMateria;
    s32 mpCost;
    s32 i;
    u8 rightSocket;
    u32* materia;
    u8 leftSocket;
    u8* armorSlots;
    u8* armorLayout;
    u8 partySlot;

    partySlot = slot;
    if (Savemap.partyID[partySlot] == CHAR_EMPTY) {
        return;
    }
    armorLayout = GetPartySlotArmorMateriaSlots(partySlot);
    s_Character = SysGetPartyPlayerStructureAddressByPartyId(partySlot);
    SysInitPlayerTempStat(partySlot, s_Character);
    g_MateriaInfoMode = 0;
    materia = Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[partySlot]]].materia_weapon;
    for (i = 0; i < NUM_MATERIA_ROW; i++) {
        g_EquippedMateria[i] = *materia++;
    }
    materia = Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[partySlot]]].materia_armor;
    for (i = NUM_MATERIA_ROW; i < NUM_MATERIA_ROW * 2; i++) {
        g_EquippedMateria[i] = *materia++;
    }
    // Build the member's commands and spells before applying support effects to linked pairs.
    for (i = 0; i < NUM_MATERIA_ROW * 2; i++) {
        SysParseMateriaEquip(g_EquippedMateria[i]);
    }
    armorSlots = armorLayout;
    materia = g_EquippedMateria;
    for (i = 0; i < NUM_MATERIA_ROW / 2; i++) {
        leftMateria = *materia++;
        rightMateria = *materia++;
        SysApplyLinkedSlots(s_Character->weapon.materiaSlot[i * 2], s_Character->weapon.materiaSlot[i * 2 + 1],
                            leftMateria, rightMateria, 0, 0, 0);
    }
    materia = &g_EquippedMateria[NUM_MATERIA_ROW];
    for (i = 0; i < NUM_MATERIA_ROW / 2; i++) {
        leftSocket = *armorSlots++;
        rightSocket = *armorSlots++;
        leftMateria = *materia++;
        rightMateria = *materia++;
        SysApplyLinkedSlots(leftSocket, rightSocket, leftMateria, rightMateria, 0, 0, 1);
    }

    // Apply primary stat bonuses before adding them to the equipment's attack and defence.
    // The equipment contributes zero to both magic stats, even for armor with magic defence.
    SysCopyTempMagicToUnitStructure();
    SysCopyAndSortCommand();
    SysCopySummonToUnitStructure();
    SysCopyBoostedStatToUnitStructure();
    g_TempStats.physAttack += s_Character->strength;
    g_TempStats.physDefence += s_Character->vitality;
    g_TempStats.magAttack += s_Character->magic;
    g_TempStats.magDefence += s_Character->spirit;
    if (g_TempStats.physAttack > STAT_MAX) {
        g_TempStats.physAttack = STAT_MAX;
    }
    if (g_TempStats.physDefence > STAT_MAX) {
        g_TempStats.physDefence = STAT_MAX;
    }
    if (g_TempStats.magAttack > STAT_MAX) {
        g_TempStats.magAttack = STAT_MAX;
    }
    if (g_TempStats.magDefence > STAT_MAX) {
        g_TempStats.magDefence = STAT_MAX;
    }
    if (g_TempStats.physAttack < 0) {
        g_TempStats.physAttack = 0;
    }
    if (g_TempStats.physDefence < 0) {
        g_TempStats.physDefence = 0;
    }
    if (g_TempStats.magAttack < 0) {
        g_TempStats.magAttack = 0;
    }
    if (g_TempStats.magDefence < 0) {
        g_TempStats.magDefence = 0;
    }
    s_Character->physAttack = g_TempStats.physAttack;
    s_Character->physDefence = g_TempStats.physDefence;
    s_Character->magAttack = g_TempStats.magAttack;
    s_Character->magDefence = g_TempStats.magDefence;

    SysApplyFieldBonuses();
    for (i = 0; i < NUM_MATERIA_ROW * 2; i++) {
        SysParseMegaallMateria(g_EquippedMateria[i]);
    }
    SysSortMagicInUnitStructure(partySlot);

    // MP Turbo affects magic and summons only. The extra point is unconditional,
    // even when ten percent of the cost is an integer.
    for (i = MAGIC_START; i < SUMMON_END; i++) {
        if (s_Character->enabledMagic[i].materiaEffectFlags & MATERIA_EFFECT_POWER) {
            mpCost = s_Character->enabledMagic[i].mpCost +
                     (s_Character->enabledMagic[i].mpCost *
                          MP_TURBO_LEVEL(s_Character->enabledMagic[i].materiaEffectFlags) / 10 +
                      1);
            if (mpCost > 255) {
                mpCost = 255;
            }
            s_Character->enabledMagic[i].mpCost = mpCost;
        }
    }

    // HP <-> MP exchanges the capped maxima. Apply the minimum afterwards and
    // write lost HP/MP through to the save, without healing on a later increase.
    if (s_Character->characterFlags & CHARFLAG_HP_MP_SWAP) {
        i = s_Character->maxHp;
        s_Character->maxHp = s_Character->maxMp;
        s_Character->maxMp = i;
    }
    if (s_Character->maxHp < 10) {
        s_Character->maxHp = 10;
    }
    if (s_Character->maxMp < 10) {
        s_Character->maxMp = 10;
    }
    if (s_Character->maxHp < s_Character->hp) {
        s_Character->hp = s_Character->maxHp;
        Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[partySlot]]].curHP = s_Character->hp;
    }
    if (s_Character->maxMp < s_Character->mp) {
        s_Character->mp = s_Character->maxMp;
        Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[partySlot]]].curMP = s_Character->mp;
    }
    Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[partySlot]]].hp_max = s_Character->maxHp;
    Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[partySlot]]].mp_max = s_Character->maxMp;
}

static void SysResolveSupportPair(u32 materia1, u32 materia2, u8 unused1, u8 unused2, u8 isArmor);

// Pairs two materia if their slots are linked
static void SysApplyLinkedSlots(u8 slot1, u8 slot2, u32 materia1, u32 materia2, u8 unused1, u8 unused2, u8 isArmor) {
    if (slot1 == SLOT_LINK_LEFT && slot2 == SLOT_LINK_RIGHT) {
        SysResolveSupportPair(materia1, materia2, unused1, unused2, isArmor);
    }
    if (slot1 == SLOT_GROWTH_LINK_LEFT && slot2 == SLOT_GROWTH_LINK_RIGHT) {
        SysResolveSupportPair(materia1, materia2, unused1, unused2, isArmor);
    }
}

static void SysApplySupportMateria(u32 supportMateria, u32 pairedMateria, u8 unused, u8 isArmor);

static void SysResolveSupportPair(u32 materia1, u32 materia2, u8 unused1, u8 unused2, u8 isArmor) {
    u8 types[2];
    u8 ids[2];

    // The original looks up both types before rejecting an empty slot (ID 0xFF).
    ids[0] = materia1;
    types[0] = g_MateriaData[ids[0]].materiaType & 0xF;
    ids[1] = materia2;
    types[1] = g_MateriaData[ids[1]].materiaType & 0xF;

    if (ids[0] == MATERIA_NONE || ids[1] == MATERIA_NONE) {
        return;
    }

    if (types[0] != MATERIA_TYPE_SUPPORT && types[1] != MATERIA_TYPE_SUPPORT) {
        return;
    }
    if (types[0] == MATERIA_TYPE_SUPPORT && types[1] == MATERIA_TYPE_SUPPORT) {
        return;
    }
    if (types[0] == MATERIA_TYPE_SUPPORT) {
        SysApplySupportMateria(materia1, materia2, unused2, isArmor);
    } else {
        SysApplySupportMateria(materia2, materia1, unused1, isArmor);
    }
}

// Support materia chooses the effect. The linked slot supplies its target.
// The callers pass the packed materia. The two old-style definitions take its low byte as the id.
static void SysAddPairWithElemental();
static void SysAddPairWithAddedEffect();
static void SysAddPairWithCounter(s32 supportId, s32 stars, u32 materia);
static void SysAddPairWithMagicCounter(s32 supportId, s32 stars, u32 materia);
static void SysAddPairWithSneakFinalAttack(s32 supportId, s32 stars, u32 materia);
static void SysAddPairWithMpTurbo(s32 stars, u32 materia);
static void SysAddPairFlagToCommandMagicSummon(u32 materia);
static void SysAddPairWithQuadraMagic(s32 supportId, s32 stars, u32 materia);
static void SysAddPairWithAll(s32 supportId, s32 stars, u32 materia);

static void SysApplySupportMateria(u32 supportMateria, u32 pairedMateria, u8 unused, u8 isArmor) {
    s32 i;
    u8 stars;
    u8 id;
    MateriaSupportAbility ability;

    id = supportMateria;
    stars = SysGetMateriaActivatedStars(id, supportMateria >> 8);
    for (i = 0; i < LEN(g_MateriaData[id].materiaAttributes) - 1; i++) {
        s_SupportAttributes[i] = g_MateriaData[id].materiaAttributes[i + 1];
    }
    ability = g_MateriaData[id].materiaAttributes[0];
    switch (ability) {
    case MATERIA_SUPPORT_QUADRA_MAGIC:
        SysAddPairWithQuadraMagic(id, stars, pairedMateria);
        break;
    case MATERIA_SUPPORT_ALL:
        SysAddPairWithAll(id, stars, pairedMateria);
        break;
    case MATERIA_SUPPORT_MP_ABSORB:
        s_MateriaEffectFlag = MATERIA_EFFECT_MP_ABSORB;
        SysAddPairFlagToCommandMagicSummon(pairedMateria);
        break;
    case MATERIA_SUPPORT_HP_ABSORB:
        s_MateriaEffectFlag = MATERIA_EFFECT_HP_ABSORB;
        SysAddPairFlagToCommandMagicSummon(pairedMateria);
        break;
    case MATERIA_SUPPORT_MP_TURBO:
        SysAddPairWithMpTurbo(stars, pairedMateria);
        break;
    case MATERIA_SUPPORT_STEAL:
        s_MateriaEffectFlag = MATERIA_EFFECT_STEAL;
        SysAddPairFlagToCommandMagicSummon(pairedMateria);
        break;
    case MATERIA_SUPPORT_ADDED_CUT:
        s_MateriaEffectFlag = MATERIA_EFFECT_ADDED_CUT;
        SysAddPairFlagToCommandMagicSummon(pairedMateria);
        break;
    case MATERIA_SUPPORT_FINAL_ATTACK:
        s_CounterTypeBase = COUNTER_FINAL_ATTACK;
        SysAddPairWithSneakFinalAttack(id, stars, pairedMateria);
        break;
    case MATERIA_SUPPORT_SNEAK_ATTACK:
        s_CounterTypeBase = COUNTER_SNEAK_ATTACK;
        SysAddPairWithSneakFinalAttack(id, stars, pairedMateria);
        break;
    case MATERIA_SUPPORT_MAGIC_COUNTER:
        s_CounterTypeBase = COUNTER_MAGIC;
        SysAddPairWithMagicCounter(id, stars, pairedMateria);
        break;
    case MATERIA_SUPPORT_COUNTER:
        s_CounterTypeBase = COUNTER_COMMAND;
        SysAddPairWithCounter(id, stars, pairedMateria);
        break;
    case MATERIA_SUPPORT_ELEMENTAL:
        SysAddPairWithElemental(stars, pairedMateria, isArmor);
        break;
    case MATERIA_SUPPORT_ADDED_EFFECT:
        SysAddPairWithAddedEffect(stars, pairedMateria, isArmor);
        break;
    }
}

static void SysAddPairWithElemental(stars, materiaId, isArmor)
u8 stars, materiaId, isArmor;
{
    u16 element;
    u8 elementIndex;

    elementIndex = g_MateriaData[materiaId].elementIndex;
    if (elementIndex >= 32) {
        return;
    }
    element = g_ElementIdToBitmask[elementIndex];
    if (!isArmor) {
        s_Character->physicalAttackElements |= element;
    } else {
        switch (stars) {
        case 1:
            s_Character->halvedElements |= element;
            break;
        case 2:
            s_Character->nullifiedElements |= element;
            break;
        case 3:
        default:
            s_Character->absorbedElements |= element;
            break;
        }
    }
}

static void SysAddPairWithAddedEffect(stars, materiaId, isArmor)
s32 stars;
u8 materiaId, isArmor;
{
    u32 statusEffects;

    statusEffects = g_MateriaData[materiaId].statusEffects[0] + (g_MateriaData[materiaId].statusEffects[1] << 8) +
                    (g_MateriaData[materiaId].statusEffects[2] << 16);
    if (!isArmor) {
        s_Character->physicalAttackStatuses |= statusEffects;
    } else {
        s_Character->immuneStatuses |= statusEffects;
    }
}

static void SysAddPairMasterMateriaWithCounter(u8 stars, u8 masterAction);
static void SysAddPairCommandWithCounter(u8 stars, u8 materiaId, s32 ap);

static void SysAddPairWithCounter(s32 supportId, s32 stars, u32 materia) {
    s32 materiaId;
    s32 ap;
    s32 type;

    materiaId = MATERIA_ID(materia);
    ap = MATERIA_AP(materia);
    type = g_MateriaData[materiaId].materiaType & 0xF;
    s_CounterTypeOffset = 0;
    switch (type) {
    case MATERIA_TYPE_COMMAND:
        SysAddPairCommandWithCounter(stars, materiaId, ap);
        break;
    case MATERIA_TYPE_MASTER_COMMAND:
        SysAddPairMasterMateriaWithCounter(stars, COUNTER_ANY_COMMAND);
        break;
    }
}

static void SysAddPairMagicWithMagicCounter(u8 stars, u8 materiaId, s32 ap);
static void SysAddPairSummonWithMagicCounter(u8 stars, u8 materiaId, s32 ap);

static void SysAddPairWithMagicCounter(s32 supportId, s32 stars, u32 materia) {
    s32 materiaId;
    s32 ap;
    s32 type;

    materiaId = MATERIA_ID(materia);
    ap = MATERIA_AP(materia);
    type = g_MateriaData[materiaId].materiaType & 0xF;
    s_CounterTypeOffset = 0;
    switch (type) {
    case MATERIA_TYPE_MAGIC:
        SysAddPairMagicWithMagicCounter(stars, materiaId, ap);
        break;
    case MATERIA_TYPE_MASTER_MAGIC:
        SysAddPairMasterMateriaWithCounter(stars, COUNTER_ANY_MAGIC);
        break;
    case MATERIA_TYPE_SUMMON:
        SysAddPairSummonWithMagicCounter(stars, materiaId, ap);
        break;
    case MATERIA_TYPE_MASTER_SUMMON:
        SysAddPairMasterMateriaWithCounter(stars, COUNTER_ANY_SUMMON);
        break;
    }
}

static void SysAddPairWithSneakFinalAttack(s32 supportId, s32 stars, u32 materia) {
    u8 materiaId;
    u32 ap;
    s32 type;

    materiaId = MATERIA_ID(materia);
    ap = MATERIA_AP(materia);
    type = g_MateriaData[materiaId].materiaType & 0xF;
    // Both triggers accept either kind of link. Counter and Magic Counter
    // already include the kind in s_CounterTypeBase and keep the offset zero.
    s_CounterTypeOffset = COUNTER_KIND_MAGIC;
    switch (type) {
    case MATERIA_TYPE_COMMAND:
        s_CounterTypeOffset = COUNTER_KIND_COMMAND;
        SysAddPairCommandWithCounter(stars, materiaId, ap);
        break;
    case MATERIA_TYPE_MASTER_COMMAND:
        s_CounterTypeOffset = COUNTER_KIND_COMMAND;
        SysAddPairMasterMateriaWithCounter(stars, COUNTER_ANY_COMMAND);
        break;
    case MATERIA_TYPE_MAGIC:
        SysAddPairMagicWithMagicCounter(stars, materiaId, ap);
        break;
    case MATERIA_TYPE_MASTER_MAGIC:
        SysAddPairMasterMateriaWithCounter(stars, COUNTER_ANY_MAGIC);
        break;
    case MATERIA_TYPE_SUMMON:
        SysAddPairSummonWithMagicCounter(stars, materiaId, ap);
        break;
    case MATERIA_TYPE_MASTER_SUMMON:
        SysAddPairMasterMateriaWithCounter(stars, COUNTER_ANY_SUMMON);
        break;
    }
}

// Callers check capacity for each action. Keep the three stores inline and
// read the linked action after the type write, as in the original code.
#define APPEND_LINKED_COUNTER(supportStars, action)                                                                    \
    {                                                                                                               \
        s_Character->enabledCounters[s_CounterCount].counterType = s_CounterTypeBase + s_CounterTypeOffset;            \
        s_Character->enabledCounters[s_CounterCount].actionId = (action);                                              \
        s_Character->enabledCounters[s_CounterCount++].chanceOrUses = s_SupportAttributes[(supportStars) - 1];         \
    }

static void SysAddPairMasterMateriaWithCounter(u8 stars, u8 masterAction) {
    if (s_CounterCount == LEN(s_Character->enabledCounters)) {
        return;
    }
    APPEND_LINKED_COUNTER(stars, masterAction);
}

static s32 SysSearchExistedCommand(u8 commandId);

static void SysAddPairCommandWithCounter(u8 stars, u8 materiaId, s32 ap) {
    u8 baseCommand;
    u8 upgradedCommand;

    // Test both commands against the prepared menu. Each match gets its own
    // record, including Mug or Coin if the upgrade is present.
    SysGetMateriaActivatedStars(materiaId, ap);
    baseCommand = g_MateriaData[materiaId].materiaAttributes[0];
    switch (baseCommand) {
    case CMD_STEAL:
    case CMD_SENSE:
    case CMD_THROW:
    case CMD_MORPH:
    case CMD_DEATHBLOW:
    case CMD_MANIPULATE:
    case CMD_MIME:
        if (SysSearchExistedCommand(baseCommand) != -1 && s_CounterCount != LEN(s_Character->enabledCounters)) {
            APPEND_LINKED_COUNTER(stars, g_MateriaData[materiaId].materiaAttributes[0]);
        }
        break;
    }
    upgradedCommand = g_MateriaData[materiaId].materiaAttributes[1];
    if ((upgradedCommand == CMD_COIN || upgradedCommand == CMD_MUG) && SysSearchExistedCommand(upgradedCommand) != -1 &&
        s_CounterCount != LEN(s_Character->enabledCounters)) {
        APPEND_LINKED_COUNTER(stars, g_MateriaData[materiaId].materiaAttributes[1]);
    }
}

static void SysAddPairMagicWithMagicCounter(u8 stars, u8 materiaId, s32 ap) {
    s32 spellRank;

    // The linked materia picks the highest learned spell. The support's own
    // stars determine the chance or number of uses.
    for (spellRank = SysGetMateriaActivatedStars(materiaId, ap); spellRank > 0; spellRank--) {
        if (g_MateriaData[materiaId].materiaAttributes[spellRank - 1] == MAGIC_NONE) {
            continue;
        }
        if (s_CounterCount != LEN(s_Character->enabledCounters)) {
            APPEND_LINKED_COUNTER(stars, g_MateriaData[materiaId].materiaAttributes[spellRank - 1]);
        }
        break;
    }
}

static void SysAddPairSummonWithMagicCounter(u8 stars, u8 materiaId, s32 ap) {
    SysGetMateriaActivatedStars(materiaId, ap);
    if (s_CounterCount == LEN(s_Character->enabledCounters)) {
        return;
    }
    APPEND_LINKED_COUNTER(stars, g_MateriaData[materiaId].materiaAttributes[0]);
}

#undef APPEND_LINKED_COUNTER

// The attributes of a summon after the first are 1 to 5, not magic ids. With more than one star this changes
// magic slots 1 to 4 too, which SysCopyTempMagicToUnitStructure sets again later
static void SysAddPairSummonWithMpTurbo(s32 stars, s32 materiaId, s32 ap) {
    s32 count;
    u8 costMod;
    s32 newVal;
    u8 turbo;
    u8 id;

    id = materiaId;
    turbo = stars;
    count = SysGetMateriaActivatedStars(id, ap);
    while (count > 0) {
        costMod = s_Character->enabledMagic[g_MateriaData[id].materiaAttributes[count - 1]].materiaEffectFlags;
        newVal = (costMod >> 5) + turbo;
        if (newVal > MP_TURBO_MAX) {
            newVal = MP_TURBO_MAX;
        }
        s_Character->enabledMagic[g_MateriaData[id].materiaAttributes[count - 1]].materiaEffectFlags =
            TURBO_COST(costMod, newVal);
        count--;
    }
}

static void SysAddPairMasterSummonWithMpTurbo(u8 stars) {
    s32 i;
    u8 costMod;
    s32 newVal;

    for (i = 0; i < NUM_SUMMONS; i++) {
        costMod = s_Character->enabledMagic[NUM_MAGICS + i].materiaEffectFlags;
        newVal = (costMod >> 5) + stars;
        if (newVal > MP_TURBO_MAX) {
            newVal = MP_TURBO_MAX;
        }
        s_Character->enabledMagic[NUM_MAGICS + i].materiaEffectFlags = TURBO_COST(costMod, newVal);
    }
}

static s32 SysSearchExistedMagic(u8 magicId);

static void SysAddPairMasterMagicWithMpTurbo(s32 stars) {
    s32 i;
    s32 idx;
    s32 newVal;

    for (i = 0; i < NUM_MAGICS; i++) {
        idx = SysSearchExistedMagic(i);
        if (idx != -1) {
            newVal = (g_TempMagics[idx].materiaEffectFlags >> 5) + (u8)stars;
            if (newVal > MP_TURBO_MAX) {
                newVal = MP_TURBO_MAX;
            }
            (&g_TempMagics[idx])->materiaEffectFlags = TURBO_COST(g_TempMagics[idx].materiaEffectFlags, newVal);
        }
    }
}

static void SysAddPairMagicWithMpTurbo(u8 stars, u8 materiaId, s32 ap) {
    s32 count;
    s32 idx;
    s32 newVal;
    u8 id;

    id = materiaId;
    count = SysGetMateriaActivatedStars(id, ap);
    while (count > 0) {
        idx = SysSearchExistedMagic(g_MateriaData[id].materiaAttributes[count - 1]);
        if (idx != -1) {
            newVal = (g_TempMagics[idx].materiaEffectFlags >> 5) + stars;
            if (newVal > MP_TURBO_MAX) {
                newVal = MP_TURBO_MAX;
            }
            g_TempMagics[idx].materiaEffectFlags = TURBO_COST(g_TempMagics[idx].materiaEffectFlags, newVal);
        }
        count--;
    }
}

static void SysAddPairWithMpTurbo(s32 stars, u32 materia) {
    s32 materiaId;
    s32 ap;
    s32 type;

    materiaId = MATERIA_ID(materia);
    ap = MATERIA_AP(materia);
    type = g_MateriaData[materiaId].materiaType & 0xF;
    switch (type) {
    case MATERIA_TYPE_MAGIC:
        SysAddPairMagicWithMpTurbo(stars & 0xFF, materiaId, ap);
        break;
    case MATERIA_TYPE_MASTER_MAGIC:
        SysAddPairMasterMagicWithMpTurbo(stars & 0xFF);
        break;
    case MATERIA_TYPE_SUMMON:
        SysAddPairSummonWithMpTurbo(stars & 0xFF, materiaId, ap);
        break;
    case MATERIA_TYPE_MASTER_SUMMON:
        SysAddPairMasterSummonWithMpTurbo(stars & 0xFF);
        break;
    }
}

// Apply the current support flag to the entries unlocked by the paired materia.
static void SysAddPairFlagToSummon(u8 materiaId, s32 ap);
static void SysAddPairFlagToAllSummons(void);
static void SysAddPairFlagToActiveCommand(u8 materiaId);
static void SysAddPairFlagToAllActiveCommands(void);
static void SysAddPairFlagToAllMagics(void);
static void SysAddPairFlagToMagic(u8 materiaId, s32 ap);

static void SysAddPairFlagToCommandMagicSummon(u32 materia) {
    u8 materiaId;
    s32 ap;
    s32 type;

    materiaId = materia;
    type = g_MateriaData[materiaId].materiaType & 0xF;
    ap = materia >> 8;
    switch (type) {
    case MATERIA_TYPE_COMMAND:
        SysAddPairFlagToActiveCommand(materiaId);
        break;
    case MATERIA_TYPE_MASTER_COMMAND:
        SysAddPairFlagToAllActiveCommands();
        break;
    case MATERIA_TYPE_MAGIC:
        SysAddPairFlagToMagic(materiaId, ap);
        break;
    case MATERIA_TYPE_MASTER_MAGIC:
        SysAddPairFlagToAllMagics();
        break;
    case MATERIA_TYPE_SUMMON:
        SysAddPairFlagToSummon(materiaId, ap);
        break;
    case MATERIA_TYPE_MASTER_SUMMON:
        SysAddPairFlagToAllSummons();
        break;
    }
}

// Goes through the attributes like SysAddPairSummonWithMpTurbo
static void SysAddPairFlagToSummon(u8 materiaId, s32 ap) {
    s32 id;
    s32 stars;
    u8 attr;
    id = materiaId;
    stars = SysGetMateriaActivatedStars(id, ap);
    while (stars > 0) {
        attr = g_MateriaData[id].materiaAttributes[stars - 1];
        s_Character->enabledMagic[attr].materiaEffectFlags |= s_MateriaEffectFlag;
        stars--;
    }
}

static void SysAddPairFlagToAllSummons(void) {
    s32 i;

    for (i = 0; i < NUM_SUMMONS; i++) {
        s_Character->enabledMagic[NUM_MAGICS + i].materiaEffectFlags |= s_MateriaEffectFlag;
    }
}

static void SysAddPairFlagToActiveCommand(u8 materiaId) {
    s32 cmdIdx;
    u8 id;

    cmdIdx = SysSearchExistedCommand(g_MateriaData[materiaId].materiaAttributes[0]);
    if (cmdIdx != -1) {
        g_TempCommands[cmdIdx].materiaEffectFlags |= s_MateriaEffectFlag;
    }
    id = g_MateriaData[materiaId].materiaAttributes[1];
    if (id != CMD_COIN && id != CMD_MUG) {
        return;
    }
    cmdIdx = SysSearchExistedCommand(id);
    if (cmdIdx != -1) {
        g_TempCommands[cmdIdx].materiaEffectFlags |= s_MateriaEffectFlag;
    }
}

static void SysAddPairFlagToAllActiveCommands(void) {
    s32 cmdIdx;
    s32 i;

    for (i = 0; i < NUM_BATTLE_COMMANDS; i++) {
        cmdIdx = SysSearchExistedCommand(g_TempCommands[i].id);
        if (cmdIdx != -1) {
            g_TempCommands[cmdIdx].materiaEffectFlags |= s_MateriaEffectFlag;
        }
    }
}

static void SysAddPairFlagToAllMagics(void) {
    s32 i;
    s32 foundIdx;

    for (i = 0; i < NUM_MAGICS; i++) {
        foundIdx = SysSearchExistedMagic(i);
        if (foundIdx != -1) {
            g_TempMagics[foundIdx].materiaEffectFlags |= s_MateriaEffectFlag;
        }
    }
}

static void SysAddPairFlagToMagic(u8 materiaId, s32 ap) {
    s32 i;
    s32 stars;
    s32 foundIdx;

    stars = SysGetMateriaActivatedStars(materiaId, ap);
    for (i = stars; i > 0; i--) {
        foundIdx = SysSearchExistedMagic(g_MateriaData[materiaId].materiaAttributes[i - 1]);
        if (foundIdx != -1) {
            g_TempMagics[foundIdx].materiaEffectFlags |= s_MateriaEffectFlag;
        }
    }
}

static void SysAddPairMagicWithQuadraMagic(u8 quadCount, u8 materiaId, s32 ap);
static void SysAddPairMasterMagicWithQuadraMagic(u8 quadCount);
static void SysAddPairSummonWithQuadraMagic(u8 quadCount, u8 materiaId);
static void SysAddPairMasterSummonWithQuadraMagic(u8 quadCount);

static void SysAddPairWithQuadraMagic(s32 supportId, s32 stars, u32 materia) {
    s32 materiaId;
    s32 ap;
    s32 type;

    materiaId = MATERIA_ID(materia);
    ap = MATERIA_AP(materia);
    type = g_MateriaData[materiaId].materiaType & 0xF;
    switch (type) {
    case MATERIA_TYPE_MAGIC:
        SysAddPairMagicWithQuadraMagic(stars, materiaId, ap);
        break;
    case MATERIA_TYPE_MASTER_MAGIC:
        SysAddPairMasterMagicWithQuadraMagic(stars);
        break;
    case MATERIA_TYPE_SUMMON:
        SysAddPairSummonWithQuadraMagic(stars, materiaId);
        break;
    case MATERIA_TYPE_MASTER_SUMMON:
        SysAddPairMasterSummonWithQuadraMagic(stars);
        break;
    }
}

static void SysAddPairMagicWithQuadraMagic(u8 quadCount, u8 materiaId, s32 ap) {
    s32 i;
    s32 stars;
    s32 foundIdx;

    stars = SysGetMateriaActivatedStars(materiaId, ap);
    for (i = stars; i > 0; i--) {
        foundIdx = SysSearchExistedMagic(g_MateriaData[materiaId].materiaAttributes[i - 1]);
        if (foundIdx != -1) {
            g_TempMagics[foundIdx].quadraLevel++;
            g_TempMagics[foundIdx].quadCount += quadCount;
        }
    }
}

static void SysAddPairMasterMagicWithQuadraMagic(u8 quadCount) {
    s32 i;

    for (i = 0; i < LEN(g_TempMagics); i++) {
        g_TempMagics[i].quadraLevel = g_TempMagics[i].quadraLevel + 1;
        g_TempMagics[i].quadCount = quadCount + g_TempMagics[i].quadCount;
    }
}

static void SysAddPairSummonWithQuadraMagic(u8 quadCount, u8 materiaId) {
    s32 idx;

    idx = g_MateriaData[materiaId].materiaAttributes[0] - SUMMON_START;
    g_TempSummonQuadraLevel[idx] = g_TempSummonQuadraLevel[idx] + 1;
    g_TempSummonQuadraLeft[idx] = g_TempSummonQuadraLeft[idx] + quadCount;
}

static void SysAddPairMasterSummonWithQuadraMagic(u8 quadCount) {
    s32 i;

    for (i = 0; i < LEN(g_TempSummonQuadraLevel); i++) {
        g_TempSummonQuadraLevel[i]++;
        g_TempSummonQuadraLeft[i] += quadCount;
    }
}

static void SysAddPairMasterMagicWithAll(u8 allCount, u8 materiaId, s32 ap);
static void SysAddPairMagicWithAll(u8 allCount, u8 materiaId, s32 ap);

static void SysAddPairWithAll(s32 supportId, s32 stars, u32 materia) {
    u8 id;
    s32 type;
    s32 ap;

    id = materia;
    type = g_MateriaData[id].materiaType & 0xF;
    ap = materia >> 8;

    switch (type) {
    case MATERIA_TYPE_MAGIC:
        SysAddPairMagicWithAll(stars, id, ap);
        break;
    case MATERIA_TYPE_MASTER_MAGIC:
        SysAddPairMasterMagicWithAll(stars, id, ap);
        break;
    }
}

static void SysAddPairMasterMagicWithAll(u8 allCount, u8 materiaId, s32 ap) {
    s32 i;
    s32 foundIdx;

    for (i = 0; i < NUM_MAGICS; i++) {
        foundIdx = SysSearchExistedMagic(i);
        if (foundIdx != -1) {
            g_TempMagics[foundIdx].allCount += allCount;
        }
    }
}

static void SysAddPairMagicWithAll(u8 allCount, u8 materiaId, s32 ap) {
    s32 i;
    s32 stars;
    s32 foundIdx;

    stars = SysGetMateriaActivatedStars(materiaId, ap);
    for (i = stars; i > 0; i--) {
        foundIdx = SysSearchExistedMagic(g_MateriaData[materiaId].materiaAttributes[i - 1]);
        if (foundIdx != -1) {
            g_TempMagics[foundIdx].allCount += allCount;
        }
    }
}

static s32 SysSearchExistedCommand(u8 commandId) {
    s32 i;

    for (i = 0; i < NUM_BATTLE_COMMANDS; i++) {
        if (g_TempCommands[i].id == commandId) {
            return i;
        }
    }
    return -1;
}

static s32 SysSearchExistedMagic(u8 magicId) {
    s32 i;

    for (i = 0; i < NUM_MAGICS; i++) {
        if (g_TempMagics[i].id == magicId) {
            return i;
        }
    }
    return -1;
}

static void SysCopyCommandToUnitStructure(u8 commandId, u8 order);

static void SysParseMegaallMateria(u32 materia) {
    s32 i;
    s32 stars;
    u8 id;
    s32 ap;

    id = materia;
    ap = materia >> 8;
    if ((g_MateriaData[id].materiaType & 0xF) != MATERIA_TYPE_MEGA_ALL) {
        return;
    }
    stars = SysGetMateriaActivatedStars(id, ap);
    for (i = 0; i < NUM_MAGICS; i++) {
        if (s_Character->enabledMagic[i].id != MAGIC_NONE) {
            s_Character->enabledMagic[i].allAttacksLeft += stars;
        }
    }
    for (i = 0; i < NUM_BATTLE_COMMANDS; i++) {
        if (s_Character->commandMenu[i].id != CMD_NONE) {
            switch (s_Character->commandMenu[i].id) {
            case CMD_STEAL:
            case CMD_SENSE:
            case CMD_MORPH:
            case CMD_DEATHBLOW:
            case CMD_MANIPULATE:
            case CMD_MUG:
                s_Character->commandMenu[i].allCount += stars;
                break;
            }
        }
    }
    if (s_Character->commandMenu[0].id != CMD_FLASH) {
        SysCopyCommandToUnitStructure(CMD_SLASH_ALL, 0);
    }
}

// Equipment effects of one materia, selected by its type in KERNEL.BIN.
static void SysAddMateriaEquipStatBonus(u8 materiaId);
static void SysAddMateriaStat(u8 subType, u8 materiaId, s32 ap);
static void SysAddMateriaField(u8 subType, u8 materiaId, s32 ap);
static void SysAddMateriaCommandReplace(u8 subType, u8 materiaId, s32 ap);
static void SysAddMateriaWCommand(u8 subType, u8 id, s32 ap);
static void SysAddMateriaMegaAll(u8 materiaId, s32 ap);
static void SysAddMateriaSupport(u8 subType, u8 materiaId, s32 ap);

// Commands, spells and summons available in the battle menu.
static void SysAddMateriaCommand(u8 materiaId, s32 ap);
static void SysAddMateriaEnemySkill(s32 subType, s32 materiaId, s32 ap);
static void SysAddMateriaMasterCommand(void);
static void SysAddMateriaMagic(u8 materiaId, s32 ap);
static void SysAddMateriaMasterMagic(void);
static void SysAddMateriaSummon(u8 materiaId, s32 ap);
static void SysAddMateriaMasterSummon(void);

void SysParseMateriaEquip(u32 materia) {
    MateriaInfo* info;
    u8 i;
    u8 materiaId;
    u8 subType;
    s32 ap;

    if (g_MateriaInfoMode) {
        info = g_MateriaInfo;
        for (i = 0; i < LEN(info->statBonus); i++) {
            info->statBonus[i] = 0;
        }
    }
    materiaId = MATERIA_ID(materia);
    ap = MATERIA_AP(materia);
    if (materiaId == MATERIA_NONE) {
        return;
    }
    SysAddMateriaEquipStatBonus(materiaId);
    subType = g_MateriaData[materiaId].materiaType >> 4;
    switch (g_MateriaData[materiaId].materiaType & 0xF) {
    case MATERIA_TYPE_STAT:
        SysAddMateriaStat(subType, materiaId, ap);
        break;
    case MATERIA_TYPE_FIELD:
        SysAddMateriaField(subType, materiaId, ap);
        break;
    case MATERIA_TYPE_COMMAND_REPLACE:
        SysAddMateriaCommandReplace(subType, materiaId, ap);
        break;
    case MATERIA_TYPE_W_COMMAND:
        SysAddMateriaWCommand(subType, materiaId, ap);
        break;
    case MATERIA_TYPE_MEGA_ALL:
        SysAddMateriaMegaAll(materiaId, ap);
        break;
    case MATERIA_TYPE_SUPPORT:
        SysAddMateriaSupport(subType, materiaId, ap);
        break;
    case MATERIA_TYPE_COMMAND:
        SysAddMateriaCommand(materiaId, ap);
        break;
    case MATERIA_TYPE_ENEMY_SKILL:
        SysAddMateriaEnemySkill(subType, materiaId, ap);
        break;
    case MATERIA_TYPE_MASTER_COMMAND:
        SysAddMateriaMasterCommand();
        break;
    case MATERIA_TYPE_MAGIC:
        SysAddMateriaMagic(materiaId, ap);
        break;
    case MATERIA_TYPE_MASTER_MAGIC:
        SysAddMateriaMasterMagic();
        break;
    case MATERIA_TYPE_SUMMON:
        SysAddMateriaSummon(materiaId, ap);
        break;
    case MATERIA_TYPE_MASTER_SUMMON:
        SysAddMateriaMasterSummon();
        break;
    }
}

// Adds the stat changes that come with the materia, or shows them in the menu
// Keep the table lookup at each access as in the original code.
#define EQUIP_EFFECT(id) g_EquipEffectTable[g_MateriaData[id].equipEffect]

static void SysAddMateriaEquipStatBonus(u8 materiaId) {
    // Equipping accumulates across both rows. Inspecting one orb fills only the menu panel.
    if (!g_MateriaInfoMode) {
        if (g_MateriaData[materiaId].equipEffect != EQUIP_EFFECT_NONE) {
            g_StatBonuses[STAT_STRENGTH] += EQUIP_EFFECT(materiaId).points[STAT_STRENGTH];
            g_StatBonuses[STAT_VITALITY] += EQUIP_EFFECT(materiaId).points[STAT_VITALITY];
            g_StatBonuses[STAT_MAGIC] += EQUIP_EFFECT(materiaId).points[STAT_MAGIC];
            g_StatBonuses[STAT_SPIRIT] += EQUIP_EFFECT(materiaId).points[STAT_SPIRIT];
            g_StatBonuses[STAT_DEXTERITY] += EQUIP_EFFECT(materiaId).points[STAT_DEXTERITY];
            g_StatBonuses[STAT_LUCK] += EQUIP_EFFECT(materiaId).points[STAT_LUCK];
            g_StatPercents[STAT_HP] += EQUIP_EFFECT(materiaId).hpPercent;
            g_StatPercents[STAT_MP] += EQUIP_EFFECT(materiaId).mpPercent;
        }
    } else if (g_MateriaData[materiaId].equipEffect != EQUIP_EFFECT_NONE) {
        g_MateriaInfo->statBonus[STAT_STRENGTH] = EQUIP_EFFECT(materiaId).points[STAT_STRENGTH];
        g_MateriaInfo->statBonus[STAT_VITALITY] = EQUIP_EFFECT(materiaId).points[STAT_VITALITY];
        g_MateriaInfo->statBonus[STAT_MAGIC] = EQUIP_EFFECT(materiaId).points[STAT_MAGIC];
        g_MateriaInfo->statBonus[STAT_SPIRIT] = EQUIP_EFFECT(materiaId).points[STAT_SPIRIT];
        g_MateriaInfo->statBonus[STAT_DEXTERITY] = EQUIP_EFFECT(materiaId).points[STAT_DEXTERITY];
        g_MateriaInfo->statBonus[STAT_LUCK] = EQUIP_EFFECT(materiaId).points[STAT_LUCK];
        g_MateriaInfo->statBonus[MATERIA_PANEL_HP] = EQUIP_EFFECT(materiaId).hpPercent;
        g_MateriaInfo->statBonus[MATERIA_PANEL_MP] = EQUIP_EFFECT(materiaId).mpPercent;
    }
}

#undef EQUIP_EFFECT

static void SysAddMateriaAttackCommand(u8 stars, u8 materiaId);

static void SysAddMateriaCommandReplace(u8 subType, u8 materiaId, s32 ap) {
    u8 stars;
    u8 id;

    id = materiaId;
    stars = SysGetMateriaActivatedStars(id, ap);
    if (subType == 1) {
        SysAddMateriaAttackCommand(stars, id);
    }
}

static void SysAddMateriaLongRange(u8 stars);

static void SysAddMateriaAbility(u8 stars, u8 materiaId) {
    if (materiaId == MATERIA_LONG_RANGE) {
        SysAddMateriaLongRange(stars);
    }
}

static void SysAddMateriaCounterAttack(u8 stars, u8 materiaId) {
    if (!g_MateriaInfoMode) {
        if (s_CounterCount != LEN(s_Character->enabledCounters)) {
            s_Character->enabledCounters[s_CounterCount].counterType = COUNTER_ATTACK;
            // Counter Attack duplicates the type in the action byte. BATTLE
            // selects CMD_ATTACK directly and ignores this second copy.
            s_Character->enabledCounters[s_CounterCount].actionId = COUNTER_ATTACK;
            s_Character->enabledCounters[s_CounterCount++].chanceOrUses =
                g_MateriaData[materiaId].materiaAttributes[stars];
        }
    } else {
        g_MateriaInfoType = MATERIA_INFO_ABILITY;
    }
}

static void SysAddMateriaLongRange(u8 stars) {
    if (!g_MateriaInfoMode) {
        s_Character->characterFlags |= CHARFLAG_LONG_RANGE;
        return;
    }
    g_MateriaInfoType = MATERIA_INFO_ABILITY;
}

// The commands of Slash-All (Slash-All, Flash) and Double Cut (2x-Cut, 4x-Cut), which take the place of Attack
static void SysAddMateriaAttackCommand(u8 stars, u8 materiaId) {
    s32 i;
    u8* ptr;
    MateriaInfo* info;

    i = 0;
    if (!g_MateriaInfoMode) {
        for (i = stars - 1; i > 0; i--) {
            if (g_MateriaData[materiaId].materiaAttributes[i] != CMD_NONE) {
                break;
            }
        }
        g_TempCommands[0].id = g_MateriaData[materiaId].materiaAttributes[i];
    } else {
        info = g_MateriaInfo;
        ptr = g_MateriaData[materiaId].materiaAttributes;
        for (; i < LEN(info->attributes); i++) {
            info->attributes[i].abilityId = *ptr++;
            info->attributes[i].unlockedOrValue = 0;
        }
        if (info->maxStars == stars) {
            info->attributes[stars - 2].unlockedOrValue = 1;
        } else {
            info->attributes[stars - 1].unlockedOrValue = 1;
        }
        g_MateriaInfoType = MATERIA_INFO_ATTACK_COMMAND;
    }
}

static s32 SysAddCommandToTemp(u8 id);

// Double Magic, Summon and Item
static void SysAddMateriaWCommand(u8 subType, u8 id, s32 ap) {
    s32 stars;
    s32 i;
    u8 command;
    MateriaInfo* info;

    stars = SysGetMateriaActivatedStars(id, ap);
    if (!g_MateriaInfoMode) {
        switch (g_MateriaData[id].materiaAttributes[0]) {
        case CMD_W_MAGIC:
            g_MagicCommandType = 2;
            i = SysSearchExistedCommand(CMD_MAGIC);
            if (i == -1) {
                g_TempCommands[SysAddCommandToTemp(CMD_MAGIC)].allCount = stars;
            } else {
                g_TempCommands[i].id = CMD_MAGIC;
                g_TempCommands[i].allCount = stars;
            }
            break;
        case CMD_W_SUMMON:
            g_SummonCommandType = 2;
            i = SysSearchExistedCommand(CMD_SUMMON);
            if (i == -1) {
                g_TempCommands[SysAddCommandToTemp(CMD_SUMMON)].allCount = stars;
            } else {
                g_TempCommands[i].id = CMD_SUMMON;
                g_TempCommands[i].allCount = stars;
            }
            break;
        case CMD_W_ITEM:
            // Bug of the original: a second W-Item finds no Item any more and writes before the array
            i = SysSearchExistedCommand(CMD_ITEM);
            command = g_MateriaData[id].materiaAttributes[0];
            g_TempCommands[i].allCount = stars;
            g_TempCommands[i].id = command;
            break;
        }
    } else {
        g_MateriaInfoType = MATERIA_INFO_W_COMMAND;
        info = g_MateriaInfo;
        info->attributes[0].abilityId = g_MateriaData[id].materiaAttributes[0];
        info->attributes[0].unlockedOrValue = stars;
    }
}

static void SysAddMateriaSupportCount(u8 materiaId, s32 ap);
static void SysAddMateriaSupportPercent(u8 materiaId, s32 ap);

static void SysAddMateriaSupport(u8 subType, u8 materiaId, s32 ap) {
    switch (subType) {
    case 2:
        SysAddMateriaSupportPercent(materiaId, ap);
        break;
    case 3:
        SysAddMateriaSupportCount(materiaId, ap);
        break;
    }
}

static void SysAddMateriaSupportCount(u8 materiaId, s32 ap) {
    MateriaInfo* info;
    u8 stars;

    stars = SysGetMateriaActivatedStars(materiaId, ap);
    if (!g_MateriaInfoMode) {
        return;
    }
    info = g_MateriaInfo;
    info->attributes[0].abilityId = g_MateriaData[materiaId].materiaAttributes[0];
    info->attributes[0].unlockedOrValue = stars;
    switch (g_MateriaData[materiaId].materiaAttributes[0]) {
    case MATERIA_SUPPORT_FINAL_ATTACK:
        g_MateriaInfoType = MATERIA_INFO_SUPPORT;
        break;
    case MATERIA_SUPPORT_ALL:
    case MATERIA_SUPPORT_QUADRA_MAGIC:
        g_MateriaInfoType = MATERIA_INFO_SUPPORT_COUNT;
        break;
    }
}

static void SysAddMateriaSupportPercent(u8 materiaId, s32 ap) {
    MateriaInfo* info;
    s32 stars;

    stars = SysGetMateriaActivatedStars(materiaId, ap);
    if (!g_MateriaInfoMode) {
        return;
    }
    info = g_MateriaInfo;
    info->attributes[0].abilityId = g_MateriaData[materiaId].materiaAttributes[0];
    info->attributes[0].unlockedOrValue = stars * 10;
    switch (g_MateriaData[materiaId].materiaAttributes[0]) {
    case 0x64: // SysApplySupportMateria has no such ability
        g_MateriaInfoType = MATERIA_INFO_SUPPORT;
        break;
    case MATERIA_SUPPORT_MP_TURBO:
        g_MateriaInfoType = MATERIA_INFO_SUPPORT;
        break;
    case MATERIA_SUPPORT_MP_ABSORB:
        g_MateriaInfoType = MATERIA_INFO_SUPPORT;
        break;
    case MATERIA_SUPPORT_HP_ABSORB:
        g_MateriaInfoType = MATERIA_INFO_SUPPORT;
        break;
    case MATERIA_SUPPORT_SNEAK_ATTACK:
        g_MateriaInfoType = MATERIA_INFO_SUPPORT;
        break;
    case MATERIA_SUPPORT_ADDED_CUT:
        g_MateriaInfoType = MATERIA_INFO_SUPPORT;
        break;
    case MATERIA_SUPPORT_STEAL:
        g_MateriaInfoType = MATERIA_INFO_SUPPORT;
        break;
    case MATERIA_SUPPORT_ELEMENTAL:
        g_MateriaInfoType = MATERIA_INFO_SUPPORT;
        break;
    case MATERIA_SUPPORT_ADDED_EFFECT:
        g_MateriaInfoType = MATERIA_INFO_SUPPORT;
        break;
    case MATERIA_SUPPORT_COUNTER:
    case MATERIA_SUPPORT_MAGIC_COUNTER:
        g_MateriaInfoType = MATERIA_INFO_SUPPORT_COUNT;
        break;
    }
}

// Mega All, see SysParseMegaallMateria
static void SysAddMateriaMegaAll(u8 materiaId, s32 ap) {
    SysGetMateriaActivatedStars(materiaId, ap);
    if (g_MateriaInfoMode) {
        g_MateriaInfoType = MATERIA_INFO_MEGA_ALL;
    }
}

static void SysAddMagicSummonSkillToUnitStructure(u8 id, u8 slot, u8 attack);

// Enemy Skill, whose AP hold a bit for each skill learned
static void SysAddMateriaEnemySkill(s32 subType, s32 materiaId, s32 ap) {
    u8 attack;
    s32 i;
    s32 enabled;
    s32 bits;

    if (!g_MateriaInfoMode) {
        bits = ap & 0xFFFFFF;
        for (i = 0; i < NUM_ENEMY_SKILLS; i++) {
            enabled = bits & 1;
            bits >>= 1;
            if (enabled) {
                attack = ENEMY_SKILL_START + i;
                SysAddMagicSummonSkillToUnitStructure(i, attack, attack);
            }
        }

        SysAddCommandToTemp(CMD_ENEMY_SKILL);
        return;
    }
    g_MateriaInfoType = MATERIA_INFO_ENEMY_SKILL;
}

// Master Command
static void SysAddMateriaMasterCommand(void) {
    if (!g_MateriaInfoMode) {
        SysAddCommandToTemp(CMD_STEAL);
        SysAddCommandToTemp(CMD_SENSE);
        SysAddCommandToTemp(CMD_COIN);
        SysAddCommandToTemp(CMD_MORPH);
        SysAddCommandToTemp(CMD_DEATHBLOW);
        SysAddCommandToTemp(CMD_MANIPULATE);
        SysAddCommandToTemp(CMD_MIME);
        return;
    }
    g_MateriaInfoType = MATERIA_INFO_MASTER_COMMAND;
}

static void SysAddMagicToTemp(u8 id);

// Master Magic
static void SysAddMateriaMasterMagic(void) {
    s32 i;

    if (!g_MateriaInfoMode) {
        for (i = 0; i < NUM_MAGICS; i++) {
            SysAddMagicToTemp(i);
        }
        SysAddCommandToTemp(CMD_MAGIC);
        if (!g_MagicCommandType) {
            g_MagicCommandType = 1;
        }
    } else {
        g_MateriaInfoType = MATERIA_INFO_MASTER_MAGIC;
    }
}

// Master Summon
static void SysAddMateriaMasterSummon(void) {
    s32 i;

    if (!g_MateriaInfoMode) {
        for (i = 0; i < NUM_SUMMONS; i++) {
            g_TempSummonAllLeft[i] = SPELL_COUNT_INFINITE;
        }
        for (i = SUMMON_START; i < SUMMON_END; i++) {
            SysAddMagicSummonSkillToUnitStructure(i - SUMMON_START, i, i);
        }
        SysAddCommandToTemp(CMD_SUMMON);
        if (!g_SummonCommandType) {
            g_SummonCommandType = 1;
        }
    } else {
        g_MateriaInfoType = MATERIA_INFO_MASTER_SUMMON;
    }
}

static void SysAddMateriaHpMpSwap(u8 materiaId, s32 ap);
static void SysAddMateriaStatPlus(u8 id, s32 ap);
static void SysAddMateriaStatValue(u8 materiaId, s32 ap);

static void SysAddMateriaStat(u8 subType, u8 materiaId, s32 ap) {
    u8 id;
    u8 stars;

    id = materiaId;
    stars = SysGetMateriaActivatedStars(id, ap);
    switch (subType) {
    case 0:
        SysAddMateriaHpMpSwap(id, ap);
        break;
    case 2:
        SysAddMateriaStatPlus(id, ap);
        break;
    case 4:
        SysAddMateriaStatValue(id, ap);
        break;
    case 3:
        SysAddMateriaAbility(stars, id);
        break;
    }
}

// HP<->MP and Underwater
static void SysAddMateriaHpMpSwap(u8 materiaId, s32 ap) {
    SysGetMateriaActivatedStars(materiaId, ap);
    if (!g_MateriaInfoMode) {
        if (g_MateriaData[materiaId].materiaAttributes[0] == MATERIA_ATTR_HP_MP_SWAP) {
            s_Character->characterFlags |= CHARFLAG_HP_MP_SWAP;
        }
#ifdef UNDERWATER_MATERIA
        if (g_MateriaData[materiaId].materiaAttributes[0] == MATERIA_ATTR_UNDERWATER) {
            s_Character->characterFlags |= CHARFLAG_UNDERWATER;
        }
#endif
    } else {
        if (g_MateriaData[materiaId].materiaAttributes[0] == MATERIA_ATTR_HP_MP_SWAP) {
            g_MateriaInfoType = MATERIA_INFO_HP_MP_SWAP;
        }
#ifdef UNDERWATER_MATERIA
        // Both independent materia use the same detail panel.
        if (g_MateriaData[materiaId].materiaAttributes[0] == MATERIA_ATTR_UNDERWATER) {
            g_MateriaInfoType = MATERIA_INFO_HP_MP_SWAP;
        }
#endif
    }
}

static void SysAddMateriaStatPlus(u8 id, s32 ap) {
    u8 materiaId;
    s32 stars;
    MateriaInfo* info;

    materiaId = id;
    stars = SysGetMateriaActivatedStars(materiaId, ap);
    if (materiaId == MATERIA_COUNTER_ATTACK) {
        SysAddMateriaCounterAttack(stars, MATERIA_COUNTER_ATTACK);
        return;
    }
    if (!g_MateriaInfoMode) {
        g_StatPercents[g_MateriaData[materiaId].materiaAttributes[0]] +=
            g_MateriaData[materiaId].materiaAttributes[stars];
    } else {
        info = g_MateriaInfo;
        info->attributes[0].abilityId = g_MateriaData[materiaId].materiaAttributes[0];
        info->attributes[0].unlockedOrValue = g_MateriaData[materiaId].materiaAttributes[stars];
        g_MateriaInfoType = MATERIA_INFO_STAT_PLUS;
    }
}

static void SysAddMateriaStatValue(u8 materiaId, s32 ap) {
    s32 stars = SysGetMateriaActivatedStars(materiaId, ap);
    s32 value;
    MateriaInfo* info;

    for (; stars > 0; stars--) {
        if (g_MateriaData[materiaId].materiaAttributes[stars] != 0xFF) {
            value = g_MateriaData[materiaId].materiaAttributes[stars];
            break;
        }
    }
    if (!g_MateriaInfoMode) {
        g_StatPercents[g_MateriaData[materiaId].materiaAttributes[0]] += value;
    } else {
        info = g_MateriaInfo;
        info->attributes[0].abilityId = g_MateriaData[materiaId].materiaAttributes[0];
        info->attributes[0].unlockedOrValue = value;
        g_MateriaInfoType = MATERIA_INFO_VALUE;
    }
}

static void SysAddMateriaPreEmptive(u8 materiaId, s32 ap);
static void SysAddMateriaGilEncounter(u8 materiaId, s32 ap);

static void SysAddMateriaField(u8 subType, u8 materiaId, s32 ap) {
    switch (subType) {
    case 4:
        SysAddMateriaGilEncounter(materiaId, ap);
        return;
    case 2:
        SysAddMateriaPreEmptive(materiaId, ap);
        return;
    }
}

static void SysAddMateriaPreEmptive(u8 materiaId, s32 ap) {
    s32 stars = SysGetMateriaActivatedStars(materiaId, ap);
    s32 star;
    s32 value;
    MateriaInfo* info;

    for (star = stars; star > 0; star--) {
        if (g_MateriaData[materiaId].materiaAttributes[star] != 0xFF) {
            value = g_MateriaData[materiaId].materiaAttributes[star];
            break;
        }
    }
    if (!g_MateriaInfoMode) {
        g_FieldBonuses[g_MateriaData[materiaId].materiaAttributes[0]] += value;
        if (materiaId == MATERIA_PRE_EMPTIVE) {
            if (g_FieldBonuses[FIELD_BONUS_PREEMPTIVE] > PREEMPTIVE_MAX) {
                g_FieldBonuses[FIELD_BONUS_PREEMPTIVE] = PREEMPTIVE_MAX;
            }
            if (stars == 5) {
                g_PreemptiveMastered = 1;
            }
        }
    } else {
        info = g_MateriaInfo;
        info->attributes[0].abilityId = g_MateriaData[materiaId].materiaAttributes[0];
        info->attributes[0].unlockedOrValue = stars;
        g_MateriaInfoType = MATERIA_INFO_PRE_EMPTIVE;
    }
}

// Gil Plus, Enemy Away, Enemy Lure and Chocobo Lure
static void SysAddMateriaGilEncounter(u8 materiaId, s32 ap) {
    s32 stars = SysGetMateriaActivatedStars(materiaId, ap);
    s32 star;
    s32 value;
    s32 encounterDown;
    MateriaInfo* info;

    if (materiaId == MATERIA_ENEMY_AWAY) {
        for (star = stars; star > 0; star--) {
            if (g_MateriaData[materiaId].materiaAttributes[star] != 0xFF) {
                encounterDown = g_MateriaData[materiaId].materiaAttributes[star];
                break;
            }
        }
    } else {
        for (star = stars; star > 0; star--) {
            if (g_MateriaData[materiaId].materiaAttributes[star] != 0xFF) {
                value = g_MateriaData[materiaId].materiaAttributes[star];
                break;
            }
        }
    }
    if (!g_MateriaInfoMode) {
        if (materiaId == MATERIA_ENEMY_AWAY) {
            g_EncounterDownBonus += encounterDown;
        } else {
            g_FieldBonuses[g_MateriaData[materiaId].materiaAttributes[0]] += value;
        }
    } else {
        info = g_MateriaInfo;
        info->attributes[0].abilityId = g_MateriaData[materiaId].materiaAttributes[0];
        info->attributes[0].unlockedOrValue = value; // bug of the original: not set for Enemy Away
        g_MateriaInfoType = MATERIA_INFO_GIL_ENCOUNTER;
    }
}

// Limits are in hundreds of AP. 0xFFFF marks a missing star. The AP award reads g_MateriaMaxStars
// immediately after unpacking the updated orb. Only the menu also needs the distance to the next star.
static s32 SysGetMateriaActivatedStars(u8 materiaId, s32 ap) {
    s32 i;
    s32 stars;
    u16 limit;
    MateriaInfo* info;

    stars = 1;
    for (i = LEN(g_MateriaData[0].levelUpApLimits) - 1; i >= 0; i--) {
        limit = g_MateriaData[materiaId].levelUpApLimits[i];
        if (limit == 0xFFFF || ap < limit * 100) {
            continue;
        }
        stars = i + 2;
        break;
    }
    g_MateriaMaxStars = 1;
    for (i = 0; i < LEN(g_MateriaData[0].levelUpApLimits); i++) {
        limit = g_MateriaData[materiaId].levelUpApLimits[i];
        if (limit != 0xFFFF) {
            g_MateriaMaxStars++;
        }
    }
    if (g_MateriaInfoMode) {
        // At five stars this reads past the fourth limit before the mastery check below.
        limit = g_MateriaData[materiaId].levelUpApLimits[stars - 1];
        if (limit == 0xFFFF || stars == g_MateriaMaxStars) {
            g_MateriaApToNextStar = 0;
        } else {
            g_MateriaApToNextStar = limit * 100 - ap;
        }
        info = g_MateriaInfo;
        info->stars = stars;
        info->maxStars = g_MateriaMaxStars;
        info->apToNextStar = g_MateriaApToNextStar;
    }
    return stars;
}

static void SysApplyFieldBonuses(void) {
    if (g_FieldBonuses[FIELD_BONUS_GIL] > RATE_MAX) {
        g_FieldBonuses[FIELD_BONUS_GIL] = RATE_MAX;
    }
    if (g_FieldBonuses[FIELD_BONUS_CHOCOBO] > RATE_MAX) {
        g_FieldBonuses[FIELD_BONUS_CHOCOBO] = RATE_MAX;
    }
    if (g_FieldBonuses[FIELD_BONUS_ENCOUNTER] > 255) {
        g_FieldBonuses[FIELD_BONUS_ENCOUNTER] = 255;
    }
    if (g_EncounterDownBonus > 255) {
        g_EncounterDownBonus = 255;
    }
    s_Character->gilBonus += g_FieldBonuses[FIELD_BONUS_GIL];
    s_Character->encounterUpRate += g_FieldBonuses[FIELD_BONUS_ENCOUNTER];
    s_Character->encounterDownRate += g_EncounterDownBonus;
    s_Character->chocoboChance += g_FieldBonuses[FIELD_BONUS_CHOCOBO];
    s_Character->preemptiveChance += g_FieldBonuses[FIELD_BONUS_PREEMPTIVE];
}

// Bonuses scale the equipment-adjusted base. Truncate the percentage term
// before adding flat points. The integer order matters for negative bonuses.
#define BOOSTED_STAT(field, stat) (g_TempStats.field + g_TempStats.field * g_StatPercents[stat] / 100)
static void SysCopyBoostedStatToUnitStructure(void) {
    s32 i;

    for (i = 0; i < STAT_COVER; i++) {
        if (g_StatPercents[i] > 100) {
            g_StatPercents[i] = 100;
        }
    }
    if (g_StatPercents[STAT_EXP] > RATE_MAX) {
        g_StatPercents[STAT_EXP] = RATE_MAX;
    }
#ifdef WRAP_POSITIVE_STAT_BONUSES
    // Negative bonuses stay signed. Nonnegative bonuses wrap at 256.
    for (i = 0; i < LEN(g_StatBonuses); i++) {
        if (!(g_StatBonuses[i] & 0x8000)) {
            g_StatBonuses[i] &= 0xFF;
        }
    }
#endif
    g_TempStats.strength = BOOSTED_STAT(strength, STAT_STRENGTH) + g_StatBonuses[STAT_STRENGTH];
    g_TempStats.vitality = BOOSTED_STAT(vitality, STAT_VITALITY) + g_StatBonuses[STAT_VITALITY];
    g_TempStats.magic = BOOSTED_STAT(magic, STAT_MAGIC) + g_StatBonuses[STAT_MAGIC];
    g_TempStats.spirit = BOOSTED_STAT(spirit, STAT_SPIRIT) + g_StatBonuses[STAT_SPIRIT];
    g_TempStats.dexterity = BOOSTED_STAT(dexterity, STAT_DEXTERITY) + g_StatBonuses[STAT_DEXTERITY];
    g_TempStats.luck = BOOSTED_STAT(luck, STAT_LUCK) + g_StatBonuses[STAT_LUCK];
    g_TempStats.maxHp = BOOSTED_STAT(maxHp, STAT_HP);
    g_TempStats.physAttack = BOOSTED_STAT(physAttack, STAT_ATTACK);
    g_TempStats.physDefence = BOOSTED_STAT(physDefence, STAT_DEFENCE);
    g_TempStats.maxMp = BOOSTED_STAT(maxMp, STAT_MP);

    if (g_TempStats.strength > STAT_MAX) {
        g_TempStats.strength = STAT_MAX;
    }
    if (g_TempStats.vitality > STAT_MAX) {
        g_TempStats.vitality = STAT_MAX;
    }
    if (g_TempStats.magic > STAT_MAX) {
        g_TempStats.magic = STAT_MAX;
    }
    if (g_TempStats.spirit > STAT_MAX) {
        g_TempStats.spirit = STAT_MAX;
    }
    if (g_TempStats.dexterity > STAT_MAX) {
        g_TempStats.dexterity = STAT_MAX;
    }
    if (g_TempStats.luck > STAT_MAX) {
        g_TempStats.luck = STAT_MAX;
    }
    if (g_TempStats.maxHp > MAX_HP) {
        g_TempStats.maxHp = MAX_HP;
    }
    if (g_TempStats.maxMp > MAX_MP) {
        g_TempStats.maxMp = MAX_MP;
    }
    if (g_TempStats.strength < 0) {
        g_TempStats.strength = 0;
    }
    if (g_TempStats.vitality < 0) {
        g_TempStats.vitality = 0;
    }
    if (g_TempStats.magic < 0) {
        g_TempStats.magic = 0;
    }
    if (g_TempStats.spirit < 0) {
        g_TempStats.spirit = 0;
    }
    if (g_TempStats.dexterity < 0) {
        g_TempStats.dexterity = 0;
    }
    if (g_TempStats.luck < 0) {
        g_TempStats.luck = 0;
    }
    if (g_TempStats.maxHp < 0) {
        g_TempStats.maxHp = 0;
    }
    if (g_TempStats.maxMp < 0) {
        g_TempStats.maxMp = 0;
    }

    s_Character->magAttack = g_TempStats.magAttack;
    s_Character->magDefence = g_TempStats.magDefence;
    s_Character->strength = g_TempStats.strength;
    s_Character->vitality = g_TempStats.vitality;
    s_Character->magic = g_TempStats.magic;
    s_Character->spirit = g_TempStats.spirit;
    s_Character->dexterity = g_TempStats.dexterity;
    s_Character->luck = g_TempStats.luck;
    s_Character->maxHp = g_TempStats.maxHp;
    s_Character->maxMp = g_TempStats.maxMp;
    s_Character->expRate = g_StatPercents[STAT_EXP];
    s_Character->coverChance = g_StatPercents[STAT_COVER];
}

#undef BOOSTED_STAT

// Summons
static void SysAddMateriaSummon(u8 materiaId, s32 ap) {
    s32 stars = SysGetMateriaActivatedStars(materiaId, ap);
    s32 summon = g_MateriaData[materiaId].materiaAttributes[0];

    if (!g_MateriaInfoMode) {
        if (g_TempSummonAllLeft[summon - SUMMON_START] != SPELL_COUNT_INFINITE) {
            g_TempSummonAllLeft[summon - SUMMON_START] += stars;
        }
        SysAddMagicSummonSkillToUnitStructure(summon - SUMMON_START, summon, summon);
        SysAddCommandToTemp(CMD_SUMMON);
        if (!g_SummonCommandType) {
            g_SummonCommandType = 1;
        }
    } else {
        MateriaInfo* info = g_MateriaInfo;

        info->attributes[0].abilityId = summon - SUMMON_START;
        info->attributes[0].unlockedOrValue = stars;
        g_MateriaInfoType = MATERIA_INFO_SUMMON;
    }
}

static void SysCopySummonToUnitStructure(void) {
    s32 i;

    for (i = 0; i < NUM_SUMMONS; i++) {
        s_Character->enabledMagic[NUM_MAGICS + i].allAttacksLeft = g_TempSummonAllLeft[i];
        s_Character->enabledMagic[NUM_MAGICS + i].quadraLevel = g_TempSummonQuadraLevel[i];
        s_Character->enabledMagic[NUM_MAGICS + i].quadraAttacksLeft = g_TempSummonQuadraLeft[i];
    }
}

// Magic
static void SysAddMateriaMagic(u8 materiaId, s32 ap) {
    s32 stars;
    MateriaInfo* info;
    u8* ptr;
    s32 i;

    stars = SysGetMateriaActivatedStars(materiaId, ap);
    if (!g_MateriaInfoMode) {
        for (i = stars - 1; i >= 0; i--) {
            if (g_MateriaData[materiaId].materiaAttributes[i] != MAGIC_NONE) {
                SysAddMagicToTemp(g_MateriaData[materiaId].materiaAttributes[i]);
            }
        }
        SysAddCommandToTemp(CMD_MAGIC);
        if (!g_MagicCommandType) {
            g_MagicCommandType = 1;
        }
    } else {
        i = 0;
        info = g_MateriaInfo;
        ptr = g_MateriaData[materiaId].materiaAttributes;
        do {
            info->attributes[i].abilityId = *ptr++;
            info->attributes[i].unlockedOrValue = 0;
            i++;
        } while (i < LEN(info->attributes));
        for (i = 0; i < stars; i++) {
            info->attributes[i].unlockedOrValue = 1;
        }
        g_MateriaInfoType = MATERIA_INFO_MAGIC;
    }
}

// Commands
static void SysAddMateriaCommand(u8 materiaId, s32 ap) {
    s32 stars;
    MateriaInfo* info;
    u8* ptr;
    s32 i;

    stars = SysGetMateriaActivatedStars(materiaId, ap);
    if (!g_MateriaInfoMode) {
        for (i = stars - 1; i >= 0; i--) {
            if (g_MateriaData[materiaId].materiaAttributes[i] != CMD_NONE) {
                break;
            }
        }
        SysAddCommandToTemp(g_MateriaData[materiaId].materiaAttributes[i]);
    } else {
        i = 0;
        info = g_MateriaInfo;
        ptr = g_MateriaData[materiaId].materiaAttributes;
        do {
            info->attributes[i].abilityId = *ptr++;
            info->attributes[i].unlockedOrValue = 0;
            i++;
        } while (i < LEN(info->attributes));
        if (info->maxStars == stars) {
            info->attributes[stars - 2].unlockedOrValue = 1;
        } else {
            info->attributes[stars - 1].unlockedOrValue = 1;
        }
        g_MateriaInfoType = MATERIA_INFO_COMMAND;
    }
}

// Adds a command unless it is there already and returns its index
static s32 SysAddCommandToTemp(u8 id) {
    s32 i;

    for (i = 0; i < NUM_BATTLE_COMMANDS; i++) {
        if (g_TempCommands[i].id == id) {
            return i;
        }
    }
    g_TempCommands[g_TempCommandCount++].id = id;
    return g_TempCommandCount - 1;
}

static void SysRemoveStealIfMug(void) {
    s32 i;
    s32 hasMug = 0;

    for (i = 0; i < NUM_BATTLE_COMMANDS; i++) {
        if (g_TempCommands[i].id == CMD_MUG) {
            hasMug = 1;
            break;
        }
    }

    for (i = 0; i < NUM_BATTLE_COMMANDS; i++) {
        if (hasMug != 1) {
            continue;
        }
        if (g_TempCommands[i].id == CMD_STEAL) {
            g_TempCommands[i].id = CMD_NONE;
        }
    }
}

static s32 SysGetCommandOrder(s32 command);

static void SysCopyAndSortCommand(void) {
    s32 i;

    g_CommandCount = 0;
    s_CounterCount = 0;
    SysRemoveStealIfMug();
    for (i = 0; i < NUM_BATTLE_COMMANDS; i++) {
        if (g_TempCommands[i].id == CMD_NONE) {
            continue;
        }
        if (g_TempCommands[i].id == CMD_MAGIC && g_MagicCommandType == 2) {
            g_TempCommands[i].id = CMD_W_MAGIC;
        }
        if (g_TempCommands[i].id == CMD_SUMMON && g_SummonCommandType == 2) {
            g_TempCommands[i].id = CMD_W_SUMMON;
        }
        SysCopyCommandToUnitStructure(g_TempCommands[i].id, SysGetCommandOrder(g_TempCommands[i].id));
        g_CommandCount++;
    }
    s_Character->commandColumns = (g_CommandCount - 1) / 4 + 1;
}

// Place of a command in the battle menu. Attack, Magic, Summon and Item have fixed ones; those of Magic
// and Summon go to other commands when the member has none
static s32 SysGetCommandOrder(s32 command) {
    s32 i;

    if (command == CMD_SLASH_ALL) {
        return 0;
    }
    if (command == CMD_2X_CUT) {
        return 0;
    }
    if (command == CMD_FLASH) {
        return 0;
    }
    if (command == CMD_4X_CUT) {
        return 0;
    }
    if (command == CMD_ATTACK) {
        return 0;
    }
    if (command == CMD_ITEM) {
        return 3;
    }
    if (command == CMD_W_ITEM) {
        return 3;
    }
    if (command == CMD_MAGIC) {
        return 1;
    }
    if (command == CMD_W_MAGIC) {
        return 1;
    }
    if (command == CMD_SUMMON) {
        return 2;
    }
    if (command == CMD_W_SUMMON) {
        return 2;
    }
    if (!g_MagicCommandType) {
        g_MagicCommandType = 1;
        return 1;
    }
    if (!g_SummonCommandType) {
        g_SummonCommandType = 1;
        return 2;
    }
    for (i = 4; i < NUM_BATTLE_COMMANDS; i++) {
        if (s_Character->commandMenu[i].id == CMD_NONE) {
            return i;
        }
    }
    return 0;
}

static void SysCopyCommandToUnitStructure(u8 commandId, u8 order) {
    s32 i;

    s_Character->commandMenu[order].id = commandId;
    s_Character->commandMenu[order].menuOptionFlags = MENU_OPTION_NONE;
    s_Character->commandMenu[order].initialCursorAction = g_BattleCommandTable[commandId].initialCursorAction;
    s_Character->commandMenu[order].targetFlags = g_BattleCommandTable[commandId].targetFlags;

    for (i = 0; i < NUM_BATTLE_COMMANDS; i++) {
        if (commandId != g_TempCommands[i].id) {
            continue;
        }
        s_Character->commandMenu[order].allCount = g_TempCommands[i].allCount;
        s_Character->commandMenu[order].materiaEffectFlags = g_TempCommands[i].materiaEffectFlags;
        break;
    }
}

static void SysCopyTempMagicToUnitStructure(void) {
    s32 i;

    for (i = 0; i < NUM_MAGICS; i++) {
        SysAddMagicSummonSkillToUnitStructure(g_TempMagics[i].id, i, g_TempMagics[i].id);
        s_Character->enabledMagic[i].allAttacksLeft = g_TempMagics[i].allCount;
        s_Character->enabledMagic[i].quadraLevel = g_TempMagics[i].quadraLevel;
        s_Character->enabledMagic[i].quadraAttacksLeft = g_TempMagics[i].quadCount;
        s_Character->enabledMagic[i].materiaEffectFlags = g_TempMagics[i].materiaEffectFlags;
    }
}

// Adds a magic unless it is there already
static void SysAddMagicToTemp(u8 id) {
    s32 i;

    for (i = 0; i < NUM_MAGICS; i++) {
        if (g_TempMagics[i].id == id) {
            return;
        }
    }
    g_TempMagics[g_TempMagicCount++].id = id;
}

static void SysAddMagicSummonSkillToUnitStructure(u8 id, u8 slot, u8 attack) {
    s_Character->enabledMagic[slot].id = id;
    s_Character->enabledMagic[slot].mpCost = g_AttackTable[attack].mpCost;
    s_Character->enabledMagic[slot].targetFlags = g_AttackTable[attack].targetFlags;
}

static void SysInitPlayerTempStat(u8 partyId, ActiveCharacterData* chr) {
    s32 i;
    ActiveCharacterData* unit;
    CurrentCharMagicCommand* magic;

    g_TempCommandCount = 0;
    g_TempMagicCount = 0;
    g_SummonCommandType = 0;
    g_MagicCommandType = 0;
    for (i = 0; i < NUM_MAGICS; i++) {
        g_TempMagics[i].id = MAGIC_NONE;
        magic = &g_TempMagics[i];
        magic->quadCount = 0;
        magic->quadraLevel = 0;
        g_TempMagics[i].allCount = 0;
        g_TempMagics[i].materiaEffectFlags = 0;
    }
    for (i = 0; i < NUM_MAGICS_ALL; i++) {
        chr->enabledMagic[i].id = MAGIC_NONE;
        chr->enabledMagic[i].quadraAttacksLeft = 0;
        chr->enabledMagic[i].quadraLevel = 0;
        chr->enabledMagic[i].allAttacksLeft = 0;
        chr->enabledMagic[i].materiaEffectFlags = 0;
    }
    for (i = 0; i < LEN(g_TempSummonQuadraLeft); i++) {
        g_TempSummonQuadraLeft[i] = 0;
        g_TempSummonQuadraLevel[i] = 0;
        g_TempSummonAllLeft[i] = 0;
    }
    for (i = 0; i < LEN(g_StatPercents); i++) {
        g_StatPercents[i] = 0;
    }
    for (i = 0; i < LEN(g_StatBonuses); i++) {
        g_StatBonuses[i] = 0;
    }
    for (i = 0; i < NUM_BATTLE_COMMANDS; i++) {
        g_TempCommands[i].id = CMD_NONE;
        g_TempCommands[i].allCount = 0;
        g_TempCommands[i].materiaEffectFlags = 0;
    }
    for (i = 0; i < NUM_BATTLE_COMMANDS; i++) {
        chr->commandMenu[i].id = CMD_NONE;
        chr->commandMenu[i].menuOptionFlags = MENU_OPTION_EMPTY;
        chr->commandMenu[i].materiaEffectFlags = 0;
    }
    for (i = 0; i < LEN(unit->enabledCounters); i++) {
        unit = s_Character;
        unit->enabledCounters[i].chanceOrUses = 0;
        unit->enabledCounters[i].actionId = 0;
        unit->enabledCounters[i].counterType = COUNTER_NONE;
    }
    g_TempStats.strength = s_Character->strength;
    g_TempStats.vitality = s_Character->vitality;
    g_TempStats.magic = s_Character->magic;
    g_TempStats.spirit = s_Character->spirit;
    g_TempStats.dexterity = s_Character->dexterity;
    g_TempStats.luck = s_Character->luck;
    g_TempStats.maxHp = s_Character->maxHp;
    g_TempStats.maxMp = s_Character->maxMp;
    g_TempStats.expRate = s_Character->expRate;
    g_TempStats.coverChance = s_Character->coverChance;
    s_Character->characterFlags = 0;
    g_TempStats.physAttack = SysGetPlayerBaseAttackDefense(partyId, EQUIP_ATTACK);
    g_TempStats.physDefence = SysGetPlayerBaseAttackDefense(partyId, EQUIP_DEFENCE);
    g_TempStats.magAttack = SysGetPlayerBaseAttackDefense(partyId, EQUIP_MAGIC_ATTACK);
    g_TempStats.magDefence = SysGetPlayerBaseAttackDefense(partyId, EQUIP_MAGIC_DEFENCE);
    SysAddCommandToTemp(CMD_ATTACK);
    SysAddCommandToTemp(CMD_ITEM);
    for (i = 0; i < LEN(g_FieldBonuses); i++) {
        g_FieldBonuses[i] = 0;
    }
    g_EncounterDownBonus = 0;
    s_Character->gilBonus = 0;
    s_Character->encounterUpRate = 0;
    s_Character->encounterDownRate = 0;
    s_Character->chocoboChance = 0;
    s_Character->preemptiveChance = 0;
    g_PreemptiveMastered = 0; // bug of the original: only the member set up last counts
}
