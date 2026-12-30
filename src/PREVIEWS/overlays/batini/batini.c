//! PSYQ=3.3 CC1=2.7.2

#include <libetc.h>
#include "battle/battle_private.h"
#include "battle/battle_random.h"
#include "main/main_private.h"
#include "main/overlay.h"
#include "unzip.h"

// SCENE.BIN is read in packs. A pack starts with the offsets of its files, counted in words, and a packed file has
// the four scenes that share their enemies.
#define SCENE_PACK_BUFFER ((s32*)BATTLE_LOAD_ADDR)
#define SCENE_PACK_SECTORS 4
#define CD_SECTOR_SIZE 2048
#define SCENES_PER_FILE 4

#define BATTLE_SQUARE_STAGE 37
#define BATTLE_SQUARE_CAMERAS 0x60 // four of them

#define ATB_ALMOST_FULL 0xFFFE // one below ATB_FULL: the next tick fills the gauge and lets the unit act

// Scene and formation data
static void BattleInitLoadSceneData(s32 sceneID, void (*cb)(void));
static void BattleInitEnemyAI(void);
static void BattleInitFormation(void);

// Inventory, scripts and turn order
static void BattleInitItemList(void);
static void BattleInitPartyScripts(void);
static void BattleInitSetSpeed(s32 speed);
static void BattleInitResetExtraCmds(s32 unitSlot);
static void BattleInitATBTimers(void);
static void BattleInitPlayer(void);
void BattleInitEnemyUnits(void);

// Sets up the first battle after the overlay is loaded.
void BattleInitMain(s32 sceneID) {
    s32 mask;
    s32 i;
    s32 tableIndex;
    BattleUnit* unit;
#ifdef KERNEL_BATTLE_FONT_OFFSETS
    u8* offsets;
#endif

    SysInitRndTablePos(VSync(-1));
    VSync(-1);

    for (i = 0; i < NUM_PARTY; i++) {
        SysInitPlayerStatFromEquip(i);
        SysInitPlayerStatFromMateria(i);
    }
    SysCalcTotalLureGilPreempVal();
#ifdef KERNEL_BATTLE_FONT_OFFSETS
    offsets = SysGetKernBattleTextById(BATTLE_TEXT_OFFSET_ENTRY);
    g_FFTextNumberOffset = offsets[0];
    g_FFTextLetterOffset = offsets[1];
#endif
    BattleActionQueueReset();
    BattleCmdScriptInitTbl();
    BattleHitFormulaInit();
    for (i = 0; i < LEN(g_BattleWork.actionQueue); i++) {
        g_BattleWork.actionQueue[i].priority = 0xFF;
    }
    for (i = 0; i < LEN(g_BattleWork.delayedActions); i++) {
        g_BattleWork.delayedActions[i].priority = 0xFF;
    }
    for (i = 0; i < LEN(g_BattleWork.postExecAction); i++) {
        g_BattleWork.postExecAction[i].unitSlot = -1;
    }
    BattleEventQueueInit();
    g_BattleStartMessage = -1;
    BattleBannerSetMessage(-1);
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        g_BattleState.combatant[i].actorId = -1;
        g_BattleState.combatant[i].modelScale = 0x10;
    }
    BattleResetReservedItems();
    BattleInitPlayer();
    BattleInitItemList();
    BattleInitLoadSceneData(sceneID, NULL);
    BattleInitEnemyUnits();
    BattleInitSetSpeed(Savemap.battle_speed);

    g_BattleWork.atbWaitMode = (Savemap.config & 0xC0) >> 6; // CONFIG_ATB, whose shift comes first in the code
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        BattleUnitCalcSpeed(i);
        unit = &g_BattleState.combatant[i];
        if (unit->actorId != -1) {
            g_BattleState.presentMask |= 1 << i;
        }
    }

    g_BattleState.sceneID = sceneID;
    g_BattleState.encounterType = g_BattleData.activeEncounter.setup.type;
    BattleInitFormation();
    BattleUpdateUnitMasks();
    BattleInitPartyScripts();
    BattleInitEnemyAI();
    BattleExecFormationAIScripts();
    BattleUpdateUnitMasks();
    BattleInitATBTimers();
    BattleInitTurnWorkHPMP();
    g_BattleTimeStopped |= 1;
    for (i = 0; i < NUM_PARTY; i++) {
        BattleAddAutoBattleActionByChance(i, COUNTER_TRIGGER_SNEAK_ATTACK);
    }
    if (g_BattleState.setupFlags & BATTLE_MODE_LIMIT_ONLY) {
        BattleInitSetSpeed(0x80);
        g_BattleWork.atbWaitMode = 0;
        for (i = 0; i < NUM_PARTY; i++) {
            BattleInitResetExtraCmds(i);
        }
    } else {
        BattleCheckAllLucky7s();
    }

    if (g_BattleState.setupFlags & BATTLE_MODE_KEEP_ENEMY_HP) {
        if (!(g_BattleLoadFlags & BATTLE_MODE_KEEP_ENEMY_HP)) {
            g_BattleLoadFlags |= BATTLE_MODE_KEEP_ENEMY_HP;
            g_BatresShared.savedEnemyHP.restoreSkipMask = -1;
        }

        tableIndex = g_BattleState.setupParam;
        g_BatresShared.savedEnemyHP.tableIndex = tableIndex;
        mask = 1 << (tableIndex * NUM_ENEMY);

        for (i = 0; i < NUM_ENEMY; i++) {
            if (g_BatresShared.savedEnemyHP.restoreSkipMask & mask) {
                g_BatresShared.savedEnemyHP.restoreSkipMask &= ~mask;
            } else if (g_BattleState.combatant[i + START_ENEMY].actorId != -1) {
                g_BattleState.combatant[i + START_ENEMY].curHP = g_BatresShared.savedEnemyHP.enemyHP[tableIndex][i];
                if (g_BattleState.combatant[i + START_ENEMY].curHP == 0) {
                    g_BattleState.combatant[i + START_ENEMY].status |= STATUS_DEATH;
                    g_BattleState.combatant[i + START_ENEMY].prevStatus |= STATUS_DEATH;
                    g_BattleState.combatant[i + START_ENEMY].stateFlags &= ~(UNIT_TARGETABLE | UNIT_AI_CONTROLLED);
                }
            }
            mask <<= 1;
        }

        BattleUpdateUnitMasks();
    }
}

static void BattleInitPartyFromSavemap(void);

// Sets up the next battle while the last one still runs: another scene with the same party, or the next round of the
// Battle Square, which also takes the party over from the save data again.
void BattleInitSetup(s32 sceneID) {
    BattleUnit* unit;
    s32 i;
    s32 firstCleared;

    firstCleared = START_ENEMY;
    if (g_BattleData.squareRoundsWon) {
        firstCleared = 0;
        BattleQueueEvent(EVENT_QUEUE_VSYNC, 0, VSYNC_EVENT_RESUME_PARTY_TURNS, 0);
        BattleQueueEvent(EVENT_QUEUE_VSYNC, 0, VSYNC_EVENT_FLUSH_ENEMY_TURNS, 0);
    }
    for (i = 0; i < LEN(g_BattleWork.actionQueue); i++) {
        if (g_BattleWork.actionQueue[i].unitSlot >= firstCleared) {
            g_BattleWork.actionQueue[i].unitSlot = -1;
        }
    }
    for (i = 0; i < NUM_PARTY; i++) {
        g_BattleWork.party[i].manipulatedSlot = 0;
    }
    if (g_BattleData.squareRoundsWon) {
        BattleInitPartyFromSavemap();
    }
    BattleInitLoadSceneData(sceneID, BattleRunFrame);
    BattleInitEnemyUnits();
    g_BattleState.presentMask = 0;
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        BattleUnitCalcSpeed(i);
        unit = &g_BattleState.combatant[i];
        if (unit->actorId != -1) {
            g_BattleState.presentMask |= 1 << i;
        }
    }
    g_BattleState.sceneID = sceneID;
    g_BattleState.encounterType = g_BattleData.activeEncounter.setup.type;
    BattleInitFormation();
    BattleUpdateUnitMasks();
    BattleInitEnemyAI();
    BattleUpdateUnitMasks();
    for (i = START_ENEMY; i < NUM_BATTLE_ACTOR; i++) {
        g_BattleWork.turn[i].atbGauge = (SysGetRandomByteRange(0x40) + 0x80) << 8;
        BattleQueueShowStatus(i);
    }
}

// Rolls the initial ATB gauge of every present unit. In a normal battle the best roll starts at 0xE000. Back attacks
// and pincers empty the gauges of the party, preemptive and side attacks fill them. BATTLE_MODE_LIMIT_ONLY overrides
// all of this: only the party starts with (almost) full gauges.
static void BattleInitATBTimers(void) {
    s32 timer[NUM_BATTLE_ACTOR];
    s32 presentMask;
    s32 max;
    s32 time;
    s32 t;
    s32 i;

    presentMask = g_BattleData.unitPresentMask;
    max = 0;
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        g_BattleWork.turn[i].atbGauge = 0;
        time = 0;
        if ((presentMask >> i) & 1) {
            time = BattleGetRndU16() >> 1;
            if (max < time) {
                max = time;
            }
        }
        timer[i] = time;
    }
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        if ((presentMask >> i) & 1) {
            switch (g_BattleWork.encounterType) {
            case SETUP_DEFAULT:
            case SETUP_MAPPED_FRONT_ROW_ONLY:
                t = timer[i] + 0xE000;
                timer[i] = t - max;
                break;
            case SETUP_BACK_ATTACK:
            case SETUP_PINCER:
                if (i < START_ENEMY) {
                    timer[i] = 0;
                } else {
                    t = timer[i] + 0xF000;
                    timer[i] = t - max;
                }
                break;
            default:
                if (i < START_ENEMY) {
                    timer[i] = ATB_ALMOST_FULL;
                } else {
                    timer[i] = timer[i] >> 3;
                }
                break;
            }
            if (g_BattleState.setupFlags & BATTLE_MODE_LIMIT_ONLY) {
                if (i < NUM_PARTY) {
                    timer[i] = ATB_ALMOST_FULL;
                } else {
                    timer[i] = 0;
                }
            }
            g_BattleWork.turn[i].atbGauge = timer[i];
        }
    }
    for (i = 0; i < NUM_PARTY; i++) {
        g_ActiveCharacters[i].atbGauge = g_BattleWork.turn[i].atbGauge;
    }
}

static void BattleInitSetSpeed(s32 speed) { g_BattleWork.battleSpeed = 0x10000 / ((speed * 480 / 256 + 0x78) * 2); }

static void BattleInitCharStats(ActiveCharacterData* character, BattlePartyWork* party, BattleUnit* unit);
static void BattleInitApplyAccStatus(s32 unitSlot, s32 accessory);
static void BattleInitCharCmdMenu(s32 unitSlot);
static void BattleInitLimits(s32 charId, s32 learnedLimits, BattleLimitData* data);
static s32 BattleGetEquipEnemySkillMask(SavePartyMember* member);

static void BattleInitPlayer(void) {
    s32 i;
    s32 dexTotal;
    s32 memberCount;
    ActiveCharacterData* character;
    BattlePartyWork* party;
    BattleUnit* unit;
    BattleUnitAttackSetup* setup;
    BattleTurnWork* turn;
    s32 soundIdx;
    s32 bit;
    s32 j;
    u32 enemySkillMateria;
    SavePartyMember* member;
    s32 charId;
    s32 limitCharge;
    u32 limitLevel;
    u16 soundId;
    WeaponRecord* weapon;
    ArmorRecord* armor;

    dexTotal = 0;
    memberCount = 0;
    g_BattleState.playerUnitMask = 0;
    for (i = 0; i < NUM_PARTY; i++) {
        charId = Savemap.partyID[i];
        g_BattleData.actors[i].charId = -1;
        turn = &g_BattleWork.turn[i];
        party = &g_BattleWork.party[i];
        setup = &g_BattleWork.setup[i];
        character = &g_ActiveCharacters[i];
        unit = &g_BattleState.combatant[i];
        if (charId == CHAR_EMPTY) {
            continue;
        }
        for (j = 0; j < NUM_CHARACTERS; j++) {
            member = &Savemap.party[j];
            if (g_BattleData.flags & EVENT_BATTLE_SQUARE) {
                // copies every record on the way too; the one of the last member stays, and BATRES gives it back
                g_BattleSquareSavedMember = *member;
            }
            if (member->char_id != charId) {
                continue;
            }
            turn->miscFlags = BATTLE_MISC_UNSTEALABLE;
            turn->successorSlot = -1;
            bit = 1;
            turn->nameLetterIndex = 0xFF;
            g_BattleData.actors[i].charId = charId;
            unit->actorId = charId;
            unit->unitLetterIndex = charId + 0x10;
            unit->level = member->level;
            unit->idleActionOverride = 0;
            unit->evadeActionId = 8;
            unit->hurtActionId = 5;
            unit->stateFlags = UNIT_TARGETABLE;
            party->partyMember = member;
            g_BattleState.playerUnitMask |= bit << i;
            if (!(member->order & 1)) {
                unit->stateFlags |= UNIT_BACK_ROW;
            }
            unit->curHP = character->hp;
            unit->curMP = character->mp;
            party->curHP = unit->curHP;
            party->curMP = unit->curMP;
            BattleInitCharStats(character, party, unit);
            unit->backDamageMult = 0x10;
            unit->status = member->status_flags & (STATUS_SADNESS | STATUS_FURY);
            unit->prevStatus = 0;
            turn->statusProtectionMask = character->immuneStatuses;
            setup->targetFlags = character->weapon.targetFlags;
            setup->attackEffectId = character->weapon.attackEffectId;
            setup->damageFormulaId = character->weapon.damageCalcID;
            setup->hitChance = character->weapon.attackPercent;
            setup->impactEffectId = character->weapon.impactEffect;
            setup->criticalHitChance = character->weapon.criticalPercent;
            setup->attackElement = character->weapon.attackElement | character->physicalAttackElements;
            setup->cameraMovementId = character->weapon.cameraMovementId;
            setup->attackFlags = character->weapon.attackFlags;
            setup->attackStatusMask = character->physicalAttackStatuses;
            armor = &g_ArmorTable[member->armor];
            unit->physEvade = armor->defensePercent;
            unit->magEvade = armor->magicDefensePercent;
            weapon = &character->weapon;
            BattleInitApplyAccStatus(i, member->accessory);
            unit->stolenGil = 0;
            unit->stolenItem = ITEM_NONE;
            for (soundIdx = 0; soundIdx < LEN(weapon->attackSound); soundIdx++) {
                soundId = weapon->attackSound[soundIdx];
                if (weapon->soundIdMask & bit) {
                    soundId |= 0x100;
                }
                setup->attackSound[soundIdx] = soundId;
                bit <<= 1;
            }
            turn->miscFlags &= ~BATTLE_MISC_LONG_RANGE;
            if (character->characterFlags & CHARFLAG_LONG_RANGE) {
                setup->targetFlags &= ~TARGET_SHORT_RANGE;
            }
            if (!(setup->targetFlags & TARGET_SHORT_RANGE)) {
                turn->miscFlags |= BATTLE_MISC_LONG_RANGE;
            }
            turn->atbGauge = 0;
            character->reserved = 0;
            character->atbGauge = 0;
            character->barrierGauge = 0;
            character->mBarrierGauge = 0;
            character->limitGauge = 0;
            character->limitLevel = 1;
            party->limitLevel = LIMIT_LEVEL_DISABLED;
            if (charId < NUM_CHARACTERS) {
                limitLevel = member->limit_level - 1;
                if (limitLevel < LEN(g_CharacterTable[0].hpDivisor)) {
                    limitCharge = member->limit_charge;
                    party->limitLevel = limitLevel;
                    party->limitBar = limitCharge;
                    party->limitBarUI = limitCharge;
                    party->limitBreakHPDivisor = g_CharacterTable[charId].hpDivisor[limitLevel];
                    character->limitGauge = party->limitBar << 8;
                    character->limitLevel = member->limit_level;
                    BattleInitLimits(charId, member->limit_learn, &character->limits);
                    if (party->limitBreakHPDivisor == 0) {
                        SysSetEngineErrorCode(BATTLE_ERROR_LIMIT_DATA);
                    }
                } else {
                    SysSetEngineErrorCode(BATTLE_ERROR_LIMIT_DATA);
                }
            }
            unit->stateFlags |= UNIT_TARGETABLE;
            if (unit->curHP == 0) {
                unit->status |= STATUS_DEATH;
            }
            BattleInitCharCmdMenu(i);
            BattleInitCharCmdState(i);
            if (party->limitBar == LIMIT_GAUGE_FULL) {
                BattleEnableLimitToPlayerWithSpeed(i);
                g_BattleWork.turn[i].limitSpeedFlag &= ~1; // the ATB gauge does not run faster yet
            }
            if (unit->status != 0) {
                BattleQueueShowStatus(i);
            }
            enemySkillMateria = BattleGetEquipEnemySkillMask(member);
            party->enemySkillMateriaData = enemySkillMateria;
            party->enemySkillsAtStart = enemySkillMateria;
            memberCount += 1;
            dexTotal += member->dexterity;
            break;
        }
    }
    if (memberCount != 0) {
        g_BattleWork.avgPartyDexterity = (dexTotal + (memberCount - 1)) / memberCount + 0x32;
    }
}

static s32 BattleInitApplyStartFX(s32 unitSlot);

// Takes over the level, HP, MP and accessory of the party from the save data and its stats and commands from
// g_ActiveCharacters for the next round of the Battle Square. BattleHandicapApply has put most handicaps into these
// already; those in g_BattleStartFXFlags are applied here.
static void BattleInitPartyFromSavemap(void) {
    BattlePartyWork* party;
    ActiveCharacterData* character;
    BattleUnit* unit;
    BattleTurnWork* turn;
    BattleUnitAttackSetup* setup;
    SavePartyMember* member;
    s32 charId;
    s32 i;
    s32 j;

    for (i = 0; i < NUM_PARTY; i++) {
        turn = &g_BattleWork.turn[i];
        party = &g_BattleWork.party[i];
        character = &g_ActiveCharacters[i];
        unit = &g_BattleState.combatant[i];
        setup = &g_BattleWork.setup[i];
        charId = Savemap.partyID[i];
        if (charId != CHAR_EMPTY) {
            for (j = 0; j < NUM_CHARACTERS; j++) {
                member = &Savemap.party[j];
                if (member->char_id == charId) {
                    unit->level = member->level;
                    unit->curHP = member->curHP;
                    unit->curMP = member->curMP;
                    turn->prevHP = unit->curHP;
                    turn->prevMP = unit->curMP;
                    BattleInitCharStats(character, party, unit);
                    turn->statusProtectionMask = character->immuneStatuses;
                    setup->attackElement = character->weapon.attackElement | character->physicalAttackElements;
                    setup->attackStatusMask = character->physicalAttackStatuses;
                    setup->hitChance = character->weapon.attackPercent;
                    setup->targetFlags = character->weapon.targetFlags;
                    turn->miscFlags &= ~BATTLE_MISC_LONG_RANGE;
                    if (character->characterFlags & CHARFLAG_LONG_RANGE) {
                        setup->targetFlags &= ~TARGET_SHORT_RANGE;
                    }
                    if (!(setup->targetFlags & TARGET_SHORT_RANGE)) {
                        turn->miscFlags |= BATTLE_MISC_LONG_RANGE;
                    }
                    BattleInitApplyAccStatus(i, member->accessory);
                    BattleInitCharCmdMenu(i);
                    BattleInitCharCmdState(i);
                    if (BattleInitApplyStartFX(i) == 0) {
                        BattleQueueShowStatus(i);
                    }
                    break;
                }
            }
        }
    }
}

static void BattleInitPartyScripts(void) {
    s32 i;

    for (i = 0; i < NUM_PARTY; i++) {
        if ((g_BattleData.actors[i].charId != -1) && !(g_BattleState.combatant[i].status & STATUS_DEATH)) {
            BattleRunUnitScript(i, AI_SCRIPT_START, PRIORITY_REACTION);
        }
    }
}

// Completes the command menu of a party member: each command gets its target flags from the command table (or from the
// weapon), with extra flags for commands paired with All, and commandColumns becomes the number of columns in use.
// The second pass takes All away from the spells that cannot switch between one and all targets.
static void BattleInitCharCmdMenu(s32 unitSlot) {
    ActiveCharacterData* character;
    s32 cmd;
    s32 flags;
    s32 id;
    s32 i;

    character = &g_ActiveCharacters[unitSlot];
    character->commandColumns = 1;
    for (i = 0; i < LEN(character->commandMenu); i++) {
        flags = 0xFF;
        cmd = character->commandMenu[i].id;
        if (cmd != CMD_NONE) {
            flags = g_BattleCommandTable[cmd].targetFlags;
            if (flags == 0xFF) {
                flags = g_BattleWork.setup[unitSlot].targetFlags;
            }
            if (cmd <= CMD_4X_CUT) {
                if (cmd >= CMD_SLASH_ALL) {
                    character->commandMenu[i].allCount = 0xFF;
                }
            }
            if (character->commandMenu[i].initialCursorAction == CURSOR_ACTION_TARGET_IN_REACH) {
                if (g_BattleWork.turn[unitSlot].miscFlags & BATTLE_MISC_LONG_RANGE) {
                    character->commandMenu[i].initialCursorAction = CURSOR_ACTION_TARGET;
                }
                if (character->commandMenu[i].allCount != 0) {
                    if (character->commandMenu[i].id != CMD_2X_CUT) {
                        flags |= TARGET_MULTIPLE_DEFAULT | TARGET_TOGGLE_MULTIPLE;
                    }
                }
                cmd = character->commandMenu[i].id;
                if (cmd == CMD_STEAL || cmd == CMD_MUG) {
                    flags |= TARGET_ONE_ROW_ONLY;
                    if (character->commandMenu[i].allCount != 0) {
                        character->commandMenu[i].initialCursorAction = CURSOR_ACTION_TARGET;
                    }
                }
            }
            character->commandColumns = i / 4 + 1;
        }
        character->commandMenu[i].targetFlags = flags;
    }
    for (i = 0; i < NUM_MAGICS_ALL; i++) {
        id = character->enabledMagic[i].id;
        if (id != MAGIC_NONE) {
            if (i >= ENEMY_SKILL_START) {
                id += ENEMY_SKILL_START;
            } else if (i >= SUMMON_START) {
                id += SUMMON_START;
            }
            if (i < MAGIC_END) {
                if (!(g_AttackTable[id].targetFlags & TARGET_TOGGLE_MULTIPLE)) {
                    character->enabledMagic[i].allAttacksLeft = 0;
                }
            }
        }
    }
}

// Leaves only the first command, for BATTLE_MODE_LIMIT_ONLY.
static void BattleInitResetExtraCmds(s32 unitSlot) {
    s32 i;
    ActiveCharacterData* character;

    character = &g_ActiveCharacters[unitSlot];
    character->commandColumns = 1;
    for (i = 1; i < 4; i++) {
        character->commandMenu[i].id = CMD_NONE;
        character->commandMenu[i].initialCursorAction = CURSOR_ACTION_TARGET;
        character->commandMenu[i].targetFlags = 0;
        character->commandMenu[i].menuOptionFlags = MENU_OPTION_EMPTY | MENU_OPTION_DISABLED;
        character->commandMenu[i].allCount = 0;
        character->commandMenu[i].materiaEffectFlags = 0;
    }
}

// Counts which of the three Limits in the menu the character has learned (learnedLimits is
// SavePartyMember.limit_learn) and gives these their target flags.
static void BattleInitLimits(s32 charId, s32 learnedLimits, BattleLimitData* data) {
    s32 activeLimits;
    s32 i;
    s32 j;

    activeLimits = 0;
    for (i = 0; i < LEN(data->limitId); i++) {
        if (data->limitId[i] != 0xFF) {
            for (j = 0; j < NUM_CHARACTER_LIMITS; j++) {
                if (SysGetLimitCmdId(charId, j) == data->limitId[i]) {
                    break;
                }
            }
            if (j == NUM_CHARACTER_LIMITS) {
                SysSetEngineErrorCode(BATTLE_ERROR_LIMIT_DATA);
            } else if ((learnedLimits >> j) & 1) {
                activeLimits++;
                data->targetFlags[i] = data->limitData[i].targetFlags;
            }
        }
    }
    data->reserved = 0;
    data->activeLimits = activeLimits;
}

// The learned skills are kept in place of the AP. Bit 31 tells an Enemy Skill materia without any skill from none.
static s32 BattleGetEnemySkillMask(Materia materia) {
    s32 ret;

    ret = 0;
    if (materia.materiaId != MATERIA_NONE &&
        (g_MateriaData[materia.materiaId].materiaType & 0xF) == MATERIA_TYPE_ENEMY_SKILL) {
        ret = materia.ap | 0x80000000;
    }
    return ret;
}

static s32 BattleGetEquipEnemySkillMask(SavePartyMember* member) {
    s32 ret;
    s32 i;

    ret = 0;
    // the save data has its materia as words
    for (i = 0; i < LEN(member->materia_weapon); i++) {
        ret |= BattleGetEnemySkillMask(*(Materia*)&member->materia_weapon[i]);
        ret |= BattleGetEnemySkillMask(*(Materia*)&member->materia_armor[i]);
    }
    return ret;
}

// Takes the permanent status of the last accessory away from a party member and gives the one of `accessory`.
static void BattleInitApplyAccStatus(s32 unitSlot, s32 accessory) {
    BattleTurnWork* turn;
    BattlePartyWork* party;
    BattleUnit* unit;
    u8 effect;

    turn = &g_BattleWork.turn[unitSlot];
    party = &g_BattleWork.party[unitSlot];
    unit = &g_BattleState.combatant[unitSlot];
    unit->status &= ~party->accessoryStatusMask;
    turn->statusProtectionMask &= ~party->accessoryStatusMask;
    party->accessoryStatusMask = 0;
    turn->accessoryEffectId = 0xFF;
    if (accessory != ACCESSORY_NONE) {
        effect = g_AccessoryTable[accessory].specialEffect;
        turn->accessoryEffectId = effect;
        switch (effect) {
        case ACCESSORY_EFFECT_HASTE:
            unit->status |= STATUS_HASTE;
            turn->statusProtectionMask |= STATUS_HASTE;
            party->accessoryStatusMask |= STATUS_HASTE;
            break;
        case ACCESSORY_EFFECT_BERSERK:
            unit->status |= STATUS_BERSERK;
            turn->statusProtectionMask |= STATUS_BERSERK;
            party->accessoryStatusMask |= STATUS_BERSERK;
            break;
        case ACCESSORY_EFFECT_CURSE:
            unit->status |= STATUS_D_SENTENCE;
            turn->statusProtectionMask |= STATUS_D_SENTENCE;
            party->accessoryStatusMask |= STATUS_D_SENTENCE;
            turn->statusTimers[TIMER_D_SENTENCE] = 0xFF;
            break;
        case ACCESSORY_EFFECT_REFLECT:
            unit->status |= STATUS_REFLECT;
            turn->statusProtectionMask |= STATUS_REFLECT;
            party->accessoryStatusMask |= STATUS_REFLECT;
            break;
        case ACCESSORY_EFFECT_BARRIER:
            unit->status |= STATUS_BARRIER | STATUS_M_BARRIER;
            party->accessoryStatusMask |= STATUS_BARRIER | STATUS_M_BARRIER;
            break;
        }
    }
}

// By bit of g_BattleStartFXFlags, START_FX_SMALL to START_FX_FROG. The lowest bit is never set.
static const s32 s_BattleStartStatuses[4] = {0, STATUS_SMALL, STATUS_POISON, STATUS_FROG};
// The attacks whose effects are shown; 39 is Bio. BUG: Small has the effect of Toad, Mini is attack 9.
static const s32 s_BattleStartAttacks[4] = {0, ATTACK_ID_TOAD, 39, ATTACK_ID_TOAD};

// Applies the handicaps in g_BattleStartFXFlags to a party member: START_FX_RESTORE_HP gives back half of the max HP,
// the bits of s_BattleStartStatuses inflict their status unless the member is protected against it. Returns nonzero if
// any of these bits is set. Death Sentence is taken away first, even the one that the accessory has just given.
static s32 BattleInitApplyStartFX(s32 unitSlot) {
    s32 mask;
    s32 ret;
    s32 i;

    mask = g_BattleWork.turn[unitSlot].statusProtectionMask;
    g_BattleState.combatant[unitSlot].status &= ~STATUS_D_SENTENCE;
    ret = 0;
    if (g_BattleWork.turn[unitSlot].miscFlags & BATTLE_MISC_TRANSFORMED) {
        mask |= STATUS_FROG;
    }
    if (g_BattleStartFXFlags & START_FX_RESTORE_HP) {
        g_BattleState.combatant[unitSlot].curHP += g_BattleState.combatant[unitSlot].maxHP >> 1;
        if (g_BattleState.combatant[unitSlot].curHP > g_BattleState.combatant[unitSlot].maxHP) {
            g_BattleState.combatant[unitSlot].curHP = g_BattleState.combatant[unitSlot].maxHP;
        }
        BattleQueueEvent(EVENT_QUEUE_MAIN, unitSlot, MAIN_EVENT_ATTACK_EFFECT, 0);
    }
    for (i = 0; i < LEN(s_BattleStartStatuses); i++) {
        if ((g_BattleStartFXFlags >> i) & 1) {
            g_BattleState.combatant[unitSlot].status |= s_BattleStartStatuses[i] & ~mask;
            BattleQueueEvent(EVENT_QUEUE_MAIN, unitSlot, MAIN_EVENT_ATTACK_EFFECT, s_BattleStartAttacks[i]);
            ret = 1;
        }
    }
    return ret;
}

static void BattleInitCharStats(ActiveCharacterData* character, BattlePartyWork* party, BattleUnit* unit) {
    unit->dexterity = character->dexterity;
    unit->luck = character->luck;
    unit->maxHP = character->maxHp;
    unit->maxMP = character->maxMp;
    unit->physAttack = character->physAttack;
    unit->magAttack = character->magAttack;
    unit->physDefence = character->physDefence;
    unit->magDefence = character->magDefence;
    if (unit->physAttack == 0) {
        unit->physAttack = 1;
    }
    party->maxHP = unit->maxHP;
    party->maxMP = unit->maxMP;
    if (character->characterFlags & CHARFLAG_HP_MP_SWAP) {
        party->capHP = MAX_MP;
        party->capMP = MAX_HP;
    } else {
        party->capHP = MAX_HP;
        party->capMP = MAX_MP;
    }
}

static const u8 s_BattleIntroMessages[] = {
    0xFF, BATTLE_TEXT_PREEMPTIVE_ATTACK, BATTLE_TEXT_BACK_ATTACK, BATTLE_TEXT_SIDE_ATTACK, BATTLE_TEXT_PINCER_ATTACK,
    0xFF,
#ifndef FF7_RETAIL
    // Not part of the table, which has the six types of g_BattleTypeMap: garbage that the assembler left behind it.
    // Every retail release has other bytes there, see the notes on alignment in README.md.
    13, 0,
#endif
}; // by g_BattleWork.encounterType, 0xFF = none

// Shows the message of the battle type, for example "Back attack!", and decides which zones the party and the enemies
// stand in and which units start with UNIT_FACING_REVERSED. A back attack swaps the rows of the party; side attacks,
// pincers and SETUP_FRONT_ROW_ONLY have no back row. The fight with Ruby Weapon shows no message, and nobody of
// the party turns around in it.
// BUG: SETUP_FRONT_ROW_ONLY gets the zones of a side attack although its whole party stands on one side. The first and
// the third member then make a back attack on an enemy that faces them.
static void BattleInitFormation(void) {
    BattleTargetMask zone[NUM_ZONES];
    s32 enemyMask;
    s32 partyMask;
    s32 sideMask;
    u16 reversedMask;
    s32 backRow;
    s32 message;
    s32 i;

    enemyMask = g_BattleState.enemyUnitMask;
    partyMask = g_BattleState.playerUnitMask;
    sideMask = 5; // the first and the third member stand on one side, the second on the other
    if (g_BattleData.activeEncounter.setup.type == SETUP_SIDE_ATTACK_4) {
        sideMask = ~5;
    }
    message = s_BattleIntroMessages[g_BattleWork.encounterType];
#ifdef RUBY_WEAPON_FORMATION
    if (message != 0xFF && g_BattleState.sceneID != SCENE_RUBY_WEAPON) {
#else
    if (message != 0xFF) {
#endif
        BattleQueueMessage(message);
    }
    reversedMask = 0;
    zone[0] = 0;
    zone[1] = 0;
    zone[2] = 0;
    switch (g_BattleWork.encounterType) {
    case SETUP_DEFAULT:
        reversedMask = enemyMask;
        // fallthrough
    case SETUP_PREEMPTIVE:
        zone[0] = partyMask;
        zone[1] = enemyMask;
        break;
    case SETUP_BACK_ATTACK:
        reversedMask = partyMask;
        zone[0] = enemyMask;
        zone[1] = reversedMask;
        break;
    case SETUP_PINCER:
        zone[1] = partyMask;
        for (i = 0; i < NUM_ENEMY; i++) {
            if ((enemyMask >> (i + START_ENEMY)) & 1) {
                // UNIT_ALT_ZONE's value (0 or 2) is the zone index
                zone[g_BattleState.combatant[i + START_ENEMY].stateFlags & UNIT_ALT_ZONE] |= 1 << (i + START_ENEMY);
            }
        }
        reversedMask = zone[2] | (partyMask & 2);
#ifdef RUBY_WEAPON_FORMATION
        if (g_BattleState.sceneID == SCENE_RUBY_WEAPON) {
            reversedMask &= ~partyMask;
        }
#endif
        break;
    default:
        zone[0] = partyMask & sideMask;
        zone[1] = enemyMask;
        zone[2] = partyMask & ~sideMask;
        reversedMask = zone[2];
        for (i = 0; i < NUM_ENEMY; i++) {
            if (((enemyMask >> (i + START_ENEMY)) & 1) && g_BattleData.activeEncounter.formation[i].z >= 0) {
                reversedMask |= 1 << (i + START_ENEMY);
            }
        }
        break;
    }
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        g_BattleState.combatant[i].stateFlags &= ~(UNIT_ALT_ZONE | UNIT_FACING_REVERSED);
        if ((zone[2] >> i) & 1) {
            g_BattleState.combatant[i].stateFlags |= UNIT_ALT_ZONE;
        }
        if ((reversedMask >> i) & 1) {
            g_BattleState.combatant[i].stateFlags |= UNIT_FACING_REVERSED;
        }
    }
    for (i = 0; i < NUM_PARTY; i++) {
        backRow = (g_BattleState.combatant[i].stateFlags & UNIT_BACK_ROW) != 0;
        switch (g_BattleWork.encounterType) {
        case SETUP_DEFAULT:
        case SETUP_PREEMPTIVE:
            break;
        case SETUP_BACK_ATTACK:
            backRow = !backRow;
            g_BattleState.combatant[i].stateFlags ^= UNIT_BACK_ROW;
            break;
        default:
            backRow = 0;
            g_BattleState.combatant[i].stateFlags &= ~UNIT_BACK_ROW;
            break;
        }
        g_BattleData.actors[i].backRow = backRow;
    }
    g_BattleData.unitZoneMask[0] = zone[0];
    g_BattleData.unitZoneMask[1] = zone[1];
    g_BattleData.unitZoneMask[2] = zone[2];
}

// Builds the item list of the battle from the inventory, with the target and restriction flags of the items, weapons,
// armors and accessories. The menu shows two items in a row and scrolls down to the last used slot.
// The first Japanese release also empties the slots with an impossible item or count. BUG: it leaves their
// entries in the list at zero, and BATRES writes them back to the inventory as zero Potions.
static void BattleInitItemList(void) {
    BattleItemEntry* entry;
    s32 i;
    s32 last;
    s32 rows;
    s32 id;
    s32 count;
    s32 targetFlags;
    s32 restrictionMask;

    last = 0;
    for (i = 0; i < MAX_INVENTORY_COUNT; i++) {
        entry = &g_BattleItemList[i];
        id = Savemap.inventory[i];
        count = 0;
        targetFlags = 0;
        restrictionMask = BATTLE_ITEM_RESTRICT_MASK;
        if (id != INV_EMPTY) {
            count = INV_COUNT((u32)id);
            id = INV_ID(id);
#ifdef VALIDATE_INVENTORY_ON_BATTLE_START
            if (id >= INV_TYPE_ACCESSORY_END || count > MAX_INVENTORY_STACK || count == 0) {
                SysSetEngineErrorCode(BATTLE_ERROR_INVENTORY);
                Savemap.inventory[i] = INV_EMPTY;
                continue;
            }
#endif
            if (id < INV_TYPE_ITEM_END) {
                restrictionMask = g_ItemTable[id].restrictionMask & BATTLE_ITEM_RESTRICT_MASK;
                targetFlags = g_ItemTable[id].targetFlags;
            } else if (id < INV_TYPE_WEAPON_END) {
                restrictionMask = g_WeaponTable[id - INV_TYPE_WEAPON_START].restrictionMask & BATTLE_ITEM_RESTRICT_MASK;
                targetFlags = g_WeaponTable[id - INV_TYPE_WEAPON_START].targetFlags;
            } else if (id < INV_TYPE_ARMOR_END) {
                restrictionMask = g_ArmorTable[id - INV_TYPE_ARMOR_START].restrictionMask & BATTLE_ITEM_RESTRICT_MASK;
                targetFlags = TARGET_ENABLE_SELECTION | TARGET_START_ENEMY_ROW;
            } else if (id < INV_TYPE_ACCESSORY_END) {
                restrictionMask =
                    g_AccessoryTable[id - INV_TYPE_ACCESSORY_START].restrictionMask & BATTLE_ITEM_RESTRICT_MASK;
                targetFlags = TARGET_ENABLE_SELECTION | TARGET_START_ENEMY_ROW;
            }
            last = i + 1;
        }
        entry->id = id;
        entry->count = count;
        entry->targetFlags = targetFlags;
        entry->restrictionMask = restrictionMask;
    }
    rows = (last + 1) / 2;
    if (rows < 3) {
        rows = 3;
    }
    g_BattleItemMenuRowCount = rows;
}

// Fills the units of the enemies from the scene and lists the attacks that they can use when manipulated.
void BattleInitEnemyUnits(void) {
    BattleTurnWork* turn;
    BattleUnit* unit;
    SceneEnemy* enemy;
    s32 i;
    s32 j;
    s32 k;
    s32 manipSlotEnd;
    s16 id;
    u16 attack;
    u8 targetFlags;

    g_BattleState.enemyUnitMask = 0;
    for (i = 0; i < LEN(g_BattleWork.enemyTypeCount); i++) {
        g_BattleWork.enemyTypeCount[i] = 0;
    }

    for (i = 0; i < NUM_ENEMY; i++) {
        for (j = 0; j < LEN(g_BattleState.scriptUnitVars[0]); j++) {
            g_BattleState.scriptUnitVars[i + START_ENEMY][j] = 0;
        }
    }

    for (i = 0; i < NUM_ENEMY; i++) {
        turn = &g_BattleWork.turn[i + START_ENEMY];
        unit = &g_BattleState.combatant[i + START_ENEMY];

        // Formation entries still hold SCENE.BIN enemy IDs here; swapped for the type index below
        id = g_BattleData.activeEncounter.formation[i].enemyTypeIndex;
        unit->actorId = -1;
        unit->enemyId = -1;
        unit->stateFlags = 0;
        unit->status = 0;
        unit->rootBoneIndex = 0xFF;
        g_BattleWork.delayedActions[i + START_ENEMY].priority = 0xFF;

        for (j = 0; j < NUM_STATUS_TIMERS; ++j) {
            turn->statusTimers[j] = 0;
        }

        for (j = 0; j < NUM_STAT_MULTS; ++j) {
            turn->statMults[j] = 0;
        }

        if (id != -1) {
            unit->enemyId = id;

            for (j = 0; j < LEN(g_BattleWork.enemyTypeCount); j++) {
                if (g_BattleData.activeEncounter.enemyModelIDs[j] == id) {
                    break;
                }
            }

            g_BattleWork.enemyTypeCount[j]++;

            // Swap the SCENE.BIN enemy ID for its type index; all later readers expect the index
            id = j;
            g_BattleData.activeEncounter.formation[i].enemyTypeIndex = id;
            enemy = &g_BattleWork.enemy[id];
            unit->actorId = id;
            unit->curHP = unit->maxHP = enemy->hp;
            unit->curMP = unit->maxMP = enemy->mp;
            unit->physAttack = enemy->strength;
            unit->magAttack = enemy->magic;
            unit->physDefence = enemy->defense * 2;
            unit->magDefence = enemy->magicDef * 2;
            unit->physEvade = enemy->evade;
            unit->dexterity = enemy->speed;
            unit->luck = enemy->luck;
            unit->level = enemy->level;
            unit->backDamageMult = enemy->backAttackMultiplier;
            unit->gil = enemy->gil;
            unit->exp = enemy->exp;
            unit->hurtActionId = 1;
            unit->hurtActionId2 = 1;
            unit->evadeActionId = 2;
            unit->idleActionId = 0;
            unit->status = 0;
            unit->prevStatus = 0;
            unit->stolenGil = 0;
            unit->stolenItem = ITEM_NONE;
            // the formation data supplies only UNIT_VISIBLE..UNIT_AI_CONTROLLED
            unit->stateFlags = g_BattleData.activeEncounter.formation[i].flags & 0x1F;
            unit->formationRow = g_BattleData.activeEncounter.formation[i].row;

            turn->enemy = enemy;
            turn->accessoryEffectId = -1;
            turn->successorSlot = -1;
            turn->nameLetterIndex = -1;
            turn->statusProtectionMask = ~enemy->statusVulnerabilityMask;

            g_BattleState.enemyUnitMask |= 1 << (i + START_ENEMY);

            unit->unitLetterIndex = 0;
            for (j = 0; j < i; j++) {
                if (g_BattleState.combatant[j + START_ENEMY].enemyId == unit->enemyId) {
                    unit->unitLetterIndex++;
                }
            }

            manipSlotEnd = LEN(enemy->manipAttackIDs);
            for (j = 0; j < manipSlotEnd; j++) {
                BattleManipulateAttack* entry = &g_BattleManipulateAttacks[i][j];
                attack = enemy->manipAttackIDs[j];
                entry->attackIndex = -1;
                entry->initialCursorAction = CURSOR_ACTION_TARGET;
                entry->targetFlags = 0;
                entry->menuOptionFlags = MENU_OPTION_EMPTY | MENU_OPTION_DISABLED;
                if (attack != 0xFFFF) {
                    for (k = 0; k < LEN(g_BattleWork.attackIDs); k++) {
                        if (g_BattleWork.attackIDs[k] == attack) {
                            targetFlags = g_BattleWork.attacks[k].targetFlags;
                            if (targetFlags != 0) {
                                targetFlags ^= TARGET_START_ENEMY_ROW;
                            }
                            entry->attackIndex = k;
                            entry->targetFlags = targetFlags;
                            entry->menuOptionFlags = 0;
                            break;
                        }
                    }
                }
            }

            for (j = manipSlotEnd; j < LEN(g_BattleManipulateAttacks[0]); j++) {
                BattleManipulateAttack* entry = &g_BattleManipulateAttacks[i][j];
                entry->attackIndex = -1;
                entry->initialCursorAction = CURSOR_ACTION_TARGET;
                entry->targetFlags = 0;
                entry->menuOptionFlags = MENU_OPTION_EMPTY | MENU_OPTION_DISABLED;
            }
            turn->miscFlags = 0;
        }
    }

    // Only enemies that are there more than once get a letter behind their name. For an empty position this reads the
    // byte in front of the counters.
    for (i = 0; i < NUM_ENEMY; i++) {
        if (g_BattleWork.enemyTypeCount[g_BattleData.activeEncounter.formation[i].enemyTypeIndex] >= 2) {
            g_BattleWork.turn[i + START_ENEMY].nameLetterIndex =
                g_BattleState.combatant[i + START_ENEMY].unitLetterIndex;
        }
    }
}

static void BattleInitEnemyAI(void) {
    s32 i;

    for (i = 0; i < NUM_ENEMY; i++) {
        if (g_BattleData.activeEncounter.formation[i].enemyTypeIndex != -1) {
            BattleRunUnitScript(i + START_ENEMY, AI_SCRIPT_START, PRIORITY_REACTION);
        }
    }
    for (i = 0; i < NUM_ENEMY; i++) {
        g_BattleData.activeEncounter.formation[i].flags = g_BattleState.combatant[START_ENEMY + i].stateFlags;
        g_BattleData.actors[START_ENEMY + i].idleActionId = g_BattleState.combatant[START_ENEMY + i].idleActionId;
        g_BattleState.combatant[START_ENEMY + i].prevStatus = g_BattleState.combatant[START_ENEMY + i].status;
    }
}

// g_BattleWork.encounterType for each type of the scene file. The rules of the battle go by it, and four types are the
// same side attack to them; the models, the camera and the menus go by the type of the file.
const u8 g_BattleTypeMap[NUM_SETUP] = {
    SETUP_DEFAULT,
    SETUP_PREEMPTIVE,
    SETUP_BACK_ATTACK,
    SETUP_SIDE_ATTACK,
    SETUP_PINCER,
    SETUP_SIDE_ATTACK, // SETUP_SIDE_ATTACK_2
    SETUP_SIDE_ATTACK, // SETUP_SIDE_ATTACK_3
    SETUP_SIDE_ATTACK, // SETUP_SIDE_ATTACK_4
    SETUP_MAPPED_FRONT_ROW_ONLY,
};

static s32 BattleGetScenePackId(s32 sceneFileID);
static s32 BattleBoostVal25Percent(s32 value);

// Loads a scene from SCENE.BIN, while `cb` keeps running, and adapts it to the flags of the battle.
static void BattleInitLoadSceneData(s32 sceneID, void (*cb)(void)) {
    u8 unused[0x100]; // only the stack frame shows it
    SceneContainer scene;
    s32 sceneFileID;
    s32 scenePackID;
    s32 formationIndex;
    s32 i;
    s32* scenePackBuffer;

    scenePackBuffer = SCENE_PACK_BUFFER;
    sceneFileID = sceneID / SCENES_PER_FILE;
    scenePackID = BattleGetScenePackId(sceneFileID);
    SystemLoadFileBySector(SystemGetFileLBA(BATTLE_SCENE) + scenePackID * SCENE_PACK_SECTORS,
                           CD_SECTOR_SIZE * SCENE_PACK_SECTORS, (u32*)scenePackBuffer, NULL);
    formationIndex = sceneFileID - g_BattleScenePackStarts[scenePackID]; // here the place in the pack
    SystemCdWaitCallback(cb);
    i = scenePackBuffer[formationIndex];
    Unzip((u8*)&scenePackBuffer[i], (u8*)&scene);
    formationIndex = sceneID - sceneFileID * SCENES_PER_FILE;
    SysMemCopy32(g_BattleData.activeEncounter.enemyModelIDs, scene.enemyModelIDs, sizeof(scene.enemyModelIDs));
    SysMemCopy32(&g_BattleData.activeEncounter.setup, &scene.setup[formationIndex], sizeof(scene.setup[0]));
    SysMemCopy32(&g_BattleData.activeEncounter.camera, &scene.camera[formationIndex], sizeof(scene.camera[0]));
    SysMemCopy32(&g_BattleData.activeEncounter.formation, &scene.formation[formationIndex], sizeof(scene.formation[0]));
    SysMemCopy32(&g_BattleWork.enemy, &scene.enemy, sizeof(scene.enemy));
    SysMemCopy32(&g_BattleWork.attacks, &scene.attacks, sizeof(scene.attacks));
    SysMemCopy32(&g_BattleWork.attackIDs, scene.attackIDs, sizeof(scene.attackIDs));
    SysMemCopy32(&g_BattleWork.attackNames, &scene.attackNames, sizeof(scene.attackNames));
    SysMemCopy32(&g_BattleWork.formationAI, &scene.formationAI, sizeof(scene.formationAI));
    SysMemCopy32(&g_BattleWork.aiScriptBuffer, &scene.aiScriptBuffer, sizeof(scene.aiScriptBuffer));
    if ((g_BattleData.flags & EVENT_BATTLE_PREEMPTIVE) &&
        (g_BattleData.activeEncounter.setup.flags & SETUP_CAN_PREEMPT)) {
        if (g_BattleData.activeEncounter.setup.type == SETUP_DEFAULT) {
            g_BattleData.activeEncounter.setup.type = SETUP_PREEMPTIVE;
        }
    }
    g_BattleWork.encounterType = g_BattleTypeMap[g_BattleData.activeEncounter.setup.type];
    if (g_BattleData.flags & EVENT_BATTLE_SQUARE) {
        g_BattleData.activeEncounter.setup.stageID = BATTLE_SQUARE_STAGE;
        g_BattleData.activeEncounter.setup.flags |= SETUP_CAN_ESCAPE;
        g_BattleData.activeEncounter.setup.cameraID = (SysGetRandomByteFromTable() & 3) + BATTLE_SQUARE_CAMERAS;
        g_BattleData.activeEncounter.setup.escapeCounter = 1;
        // The Battle Square doubles the HP of the enemies and gives them a quarter more strength and magic.
        for (i = 0; i < NUM_ENEMY_TYPES; i++) {
            g_BattleWork.enemy[i].hp *= 2;
            g_BattleWork.enemy[i].strength = BattleBoostVal25Percent(g_BattleWork.enemy[i].strength);
            g_BattleWork.enemy[i].magic = BattleBoostVal25Percent(g_BattleWork.enemy[i].magic);
        }
    } else if (g_BattleData.flags & EVENT_BATTLE_NO_ESCAPE) {
        g_BattleData.activeEncounter.setup.flags &= ~SETUP_CAN_ESCAPE;
    }
    if (!(g_BattleData.activeEncounter.setup.flags & SETUP_CAN_ESCAPE)) {
        g_BattleData.flags |= EVENT_BATTLE_NO_ESCAPE;
    }
    g_BattleWork.escapeCounter1 = g_BattleData.activeEncounter.setup.escapeCounter;
    if (g_BattleWork.encounterType == SETUP_PREEMPTIVE || g_BattleWork.encounterType == SETUP_SIDE_ATTACK) {
        g_BattleWork.escapeCounter1 = 1;
    }
    g_BattleWork.escapeCounter2 = g_BattleWork.escapeCounter1;
}

// The pack of SCENE.BIN that holds a file; g_BattleScenePackStarts has the first file of each pack.
static s32 BattleGetScenePackId(s32 sceneFileID) {
    u32 i;

    for (i = 1; i < LEN(g_BattleScenePackStarts); i++) {
        if (sceneFileID < g_BattleScenePackStarts[i]) {
            break;
        }
    }
    return i - 1;
}

static s32 BattleBoostVal25Percent(s32 value) {
    value = value * 125 / 100;
    if (value > STAT_MAX) {
        value = STAT_MAX;
    }
    return value;
}
