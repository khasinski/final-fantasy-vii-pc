#ifndef BATTLE_H
#define BATTLE_H

#include <game.h>

#define FP12_ONE 0x1000 // 1.0 of a scale or a share, with 12 bits behind the point

// A bit for each actor slot, including the effect model between the two teams.
// Queue entries and pass rows store 16 bits. BattleCurrentAction works on 32-bit copies.
typedef u16 BattleTargetMask;

#define PARTY_TEAM_MASK 0x7
#define ALLY_TEAM_MASK 0xF
#define ENEMY_TEAM_MASK 0x3F0
#define ALL_UNITS_MASK (ENEMY_TEAM_MASK | ALLY_TEAM_MASK)

#define EFFECT_MODEL_SLOT (NUM_PARTY) // holds the model an effect overlay supplies
#define START_ENEMY (NUM_PARTY + 1)
#define NUM_ENEMY (6)
#define NUM_ENEMY_TYPES (3)                        // distinct enemy records per scene (SceneContainer.enemy)
#define NUM_BATTLE_ACTOR (START_ENEMY + NUM_ENEMY) // 10
#define NUM_ZONES (3)                              // battlefield zones, see BattleData.unitZoneMask
#define LIMIT_LEVEL_DISABLED 0xFF                  // BattlePartyWork.limitLevel: no Limit Breaks

// ItemRestrictionFlags kept in BattleItemEntry.restrictionMask; field use doesn't apply in battle
#define BATTLE_ITEM_RESTRICT_MASK (ITEM_RESTRICT_SELL | ITEM_RESTRICT_BATTLE | ITEM_RESTRICT_THROW)

// https://github.com/petfriendamy/ff7-scarlet/blob/main/src/SceneEditor/BattleFlags.cs#L4
typedef enum {
    SETUP_ENEMIES_IN_STEP = 0x2, // their idle animations all start at the same frame
    SETUP_CAN_ESCAPE = 0x4,
    SETUP_VICTORY_POSE = 0x8,
    SETUP_CAN_PREEMPT = 0x10,
} BattleSetupFlags;

// attackEffectId of a summon (CMD_SUMMON), named after its MAGIC/*.BIN.
typedef enum {
    SUMMON_CHOCO0,   // Choco/Mog
    SUMMON_SIVA,     // Shiva
    SUMMON_IFLEET,   // Ifrit
    SUMMON_LAMU,     // Ramuh
    SUMMON_TITAN,    // Titan
    SUMMON_ODIN2,    // Odin
    SUMMON_RIVA,     // Leviathan
    SUMMON_VAHAMUT,  // Bahamut
    SUMMON_KUJATA,   // Kujata
    SUMMON_ALEX,     // Alexander
    SUMMON_PHOENIX,  // Phoenix
    SUMMON_VAHAMUT2, // Neo Bahamut
    SUMMON_HADES,    // Hades
    SUMMON_TUPON,    // Typhon
    SUMMON_VAHAMUT0, // Bahamut ZERO
    SUMMON_KNIGHTS,  // Knights of the Round
    SUMMON_DEBUCHO,  // Fat Chocobo
    SUMMON_ODIN1,    // Odin
} Summon;

// https://github.com/petfriendamy/ff7-scarlet/blob/main/src/SceneEditor/BattleType.cs#L3
typedef enum {
    SETUP_DEFAULT,
    SETUP_PREEMPTIVE,
    SETUP_BACK_ATTACK,
    SETUP_SIDE_ATTACK,
    SETUP_PINCER,
    SETUP_SIDE_ATTACK_2,
    SETUP_SIDE_ATTACK_3,
    SETUP_SIDE_ATTACK_4,
    SETUP_FRONT_ROW_ONLY,
    NUM_SETUP,
    // BattleWork.encounterType is g_BattleTypeMap[type]: all side attacks become SETUP_SIDE_ATTACK, and this number
    // stands for SETUP_FRONT_ROW_ONLY
    SETUP_MAPPED_FRONT_ROW_ONLY = 5,
} BattleSetupType;

// BattleState.setupFlags, set by the AI scripts
typedef enum {
    BATTLE_MODE_STOP_TIME = 0x1,
    BATTLE_MODE_PAUSED = 0x2,        // while a question is on the screen
    BATTLE_MODE_KEEP_ENEMY_HP = 0x4, // the party takes turns fighting; see BattleSavedEnemyHP
    BATTLE_MODE_LIMIT_ONLY = 0x8,    // no commands but Limit, whose gauge fills over time
    BATTLE_MODE_LEARN_LIMITS = 0x10, // Cloud knows every Limit after the battle
    BATTLE_MODE_NO_REWARDS = 0x20,   // no result screen either
} BattleModeFlags;

// BattleState.cycleFlags: why the battle is over
typedef enum {
    BATTLE_END_SCRIPT = 0x1,
    BATTLE_END_DEFEAT = 0x2,
    BATTLE_END_ESCAPED = 0x4,       // ran away with L1+R1, or left the Battle Square
    BATTLE_END_ESCAPE_EFFECT = 0x8, // ran away with an attack or an item
    BATTLE_END_TIME_OUT = 0x10,
    BATTLE_END_SIDE_GONE = 0x20,
} BattleEndFlags;

// g_BattleParams.mode once the battle is over (BattleResultsMain). At its start the same word holds BattleEventType.
typedef enum {
    BATTLE_RESULT_DEFEAT = 0x1,
    BATTLE_RESULT_ESCAPED = 0x8, // the party ran away, or every enemy did
} BattleResultFlags;

// Battle message IDs, the entries of KERNEL_TEXT_BATTLE_MESSAGES.
typedef enum {
    BATTLE_TEXT_ALL_ALLIES = 0x05,
    BATTLE_TEXT_ALL_ENEMIES = 0x06,
    BATTLE_TEXT_DEFEAT = 0x08,
    BATTLE_TEXT_LIMIT_BREAK = 0x26,
    BATTLE_TEXT_STOLE_ITEM = 0x2F,
    BATTLE_TEXT_STEAL_FAILED = 0x30,
    BATTLE_TEXT_NOTHING_TO_STEAL = 0x31,
    BATTLE_TEXT_PREEMPTIVE_ATTACK = 0x32,
    BATTLE_TEXT_BACK_ATTACK = 0x33,
    BATTLE_TEXT_SIDE_ATTACK = 0x34,
    BATTLE_TEXT_PINCER_ATTACK = 0x35,
    BATTLE_TEXT_CANNOT_ESCAPE = 0x36,
    BATTLE_TEXT_FAIL_UNION = 0x50,
    BATTLE_TEXT_LUCKY_7777 = 0x51,
    BATTLE_TEXT_RECEIVED_ITEM = 0x52,
    BATTLE_TEXT_ITEM_STOLEN = 0x53,
    BATTLE_TEXT_RECEIVED_GIL = 0x54,
    BATTLE_TEXT_GIL_STOLEN = 0x55,
    BATTLE_TEXT_MORPH_ITEM = 0x56,
    BATTLE_TEXT_CANNOT_MIMIC = 0x57,
    BATTLE_TEXT_USELESS_IMITATION = 0x58,
    BATTLE_TEXT_CANNOT_MANIPULATE = 0x59,
    BATTLE_TEXT_MANIPULATED = 0x5A,
    BATTLE_TEXT_NOT_ENOUGH_MP = 0x5B,
    BATTLE_TEXT_SKILL_POWER_USED_UP = 0x5C,
    BATTLE_TEXT_ELEMENT_NAMES_START = 0x5D,
    BATTLE_TEXT_WEAK_AGAINST_ELEMENT = 0x6D,
    BATTLE_TEXT_BACK_ROW = 0x71,
    BATTLE_TEXT_DATA_ERROR_START = 0x6E,
    BATTLE_TEXT_SENSE_HP = 0x72,
    BATTLE_TEXT_LEARNED_ENEMY_SKILL = 0x73,
    BATTLE_TEXT_SENSE_NAME_LEVEL = 0x74,
    BATTLE_TEXT_SENSE_HP_MP = 0x75,
    BATTLE_TEXT_SENSE_FAILED = 0x76,
    BATTLE_TEXT_CANNOT_REACH = 0x77,
    BATTLE_TEXT_SUMMON_DEPLETED = 0x79,
    BATTLE_TEXT_CAUGHT_BY_SURPRISE = 0x7A,
    BATTLE_TEXT_OFFSET_ENTRY = 0x7E,
    BATTLE_TEXT_SPACES = 0x7F,
} BattleTextId;

typedef enum {
    FORMULA_MODIFIER_NONE = 0x0,
    FORMULA_MODIFIER_FORCE_PHYSICAL = 0x1, // clears ATTACK_MAGICAL
    FORMULA_MODIFIER_CUSTOM_DMG = 0x2,     // adds DMG_FORMULA_SPECIAL to dmgFormulaId
    FORMULA_MODIFIER_SPECIAL_EFFECT = 0x4, // selects effect from table, forces physical damage formula
} BattleFormulaModifierFlags;

// Used to index BattleTurnWork.statusTimers; g_StatusBitTable[index] is the bit
// number (0-31) of the BattleUnit.status flag that timer belongs to, and also
// used to index g_StatusTimerInitValues
typedef enum {
    TIMER_STOP,
    TIMER_PARALYSIS,
    TIMER_D_SENTENCE,
    TIMER_SLOW_NUMB,
    TIMER_BARRIER,
    TIMER_M_BARRIER,
    TIMER_POISON,
    TIMER_SLEEP,
    TIMER_REGEN,
    TIMER_DUAL_DRAIN,
    TIMER_SHIELD,
    TIMER_PEERLESS,
    NUM_STATUS_TIMERS = 16,
} BattleStatusTimerIndex;

// Used to index BattleTurnWork.statMults
typedef enum {
    STAT_MULT_PHYS_ATTACK,
    STAT_MULT_MAG_ATTACK,
    STAT_MULT_PHYS_DEFENCE,
    STAT_MULT_MAG_DEFENCE,
    STAT_MULT_PHYS_EVADE,
    STAT_MULT_DEXTERITY,
    NUM_STAT_MULTS = 8,
} BattleStatMultIndex;

// BattleUnit.idleActionId and idleActionOverride of the party
typedef enum {
    IDLE_WEAK = 1, // little HP or a bad status
    IDLE_DEAD = 2,
    IDLE_VICTORY = 12,
    IDLE_ESCAPING = 13,
    IDLE_ESCAPED = 14,
    IDLE_IMPRISONED = 19, // IMPRISONED_STOP_POSE
} BattlePartyIdleAction;

typedef enum {
    AFFINITY_DEATH = 0x1,
    AFFINITY_SURE_HIT = 0x2,
    AFFINITY_DOUBLE = 0x4,
    AFFINITY_NORMAL = 0x8, // nothing tests it
    AFFINITY_HALF = 0x10,
    AFFINITY_NULLIFY = 0x20,
    AFFINITY_ABSORB = 0x40,
    AFFINITY_FULL_CURE = 0x80,
} BattleAffinityFlags;

// BattleUnit.stateFlags. For enemies, the low five bits come from the formation data
// (FormationEntry.flags). AI scripts address the bits as 0x4020 + n.
typedef enum {
    UNIT_VISIBLE = 0x1,      // read once at battle start: clear = the model starts hidden (still targetable)
    UNIT_ALT_ZONE = 0x2,     // in zone index 2; only side-attack-style setups and pincers use it
    UNIT_MODEL_ACTIVE = 0x4, // read once at battle start: clear = the model is never posed or drawn (still targetable)
    UNIT_TARGETABLE = 0x8,
    UNIT_AI_CONTROLLED = 0x10, // main AI script runs; a party member skips the command menu (e.g. Vincent's Limits)
    UNIT_DEFENDING = 0x20,
    UNIT_BACK_ROW = 0x40,
    UNIT_FACING_REVERSED = 0x80, // turned 180 degrees from the default facing; enemies have it in a normal battle
    UNIT_IMMUNE_PHYSICAL = 0x100,
    UNIT_IMMUNE_MAGICAL = 0x200,
    UNIT_SKIP_ACTION_CHECKS = 0x400, // skips the MP cost and the Silence/Frog checks
    UNIT_BEHIND_COVER = 0x800,       // covered by an enemy in a lower row: short-range attacks can't target it
    UNIT_DEATH_IMMUNE = 0x1000,      // protects against Death and D.Sentence; on KO, CMD_KO isn't queued by default
    UNIT_KO_PROCESSED = 0x2000,      // KO handling has run; cleared on revive
    UNIT_AUTO_EVADE = 0x4000,        // every action on this unit misses (even beneficial ones like Cure)
} UnitStateFlags;

typedef enum {
    BATTLE_MSG_ARG_CHAR_NAME = 0xEA,
    BATTLE_MSG_ARG_ITEM_NAME = 0xEB,
    BATTLE_MSG_ARG_NUMBER = 0xEC,
    BATTLE_MSG_ARG_UNIT_NAME = 0xED,
    BATTLE_MSG_ARG_MAGIC_NAME = 0xEE,
    BATTLE_MSG_ARG_ENEMY_LETTER = 0xEF,
    BATTLE_MSG_ARG_BATTLE_TEXT = 0xF0,
    BATTLE_MSG_ARG_KERNEL_TEXT = 0xF1,
    BATTLE_MSG_ARG_START = BATTLE_MSG_ARG_CHAR_NAME,
    BATTLE_MSG_ARG_END = BATTLE_MSG_ARG_KERNEL_TEXT,
} BattleMessageArgType;

typedef struct {
    /* 0x00 */ s32 status;     // BattleStatusFlags
    /* 0x04 */ u32 stateFlags; // UnitStateFlags
    /* 0x08 */ s8 actorId;     // party: character ID (Savemap.partyID, BattleInitPlayer);
                               // enemies: enemy type index (0-2, BattleInitEnemyUnits); -1 = empty slot
    /* 0x09 */ u8 level;
    /* 0x0A */ s8 targetSubSlot;
    /* 0x0B */ s8 minElemInfluence;
    /* 0x0C */ u8 unitLetterIndex; // enemy letter (0 = A, 1 = B, ...), party charId + 0x10, or 0xFF if empty
    /* 0x0D */ u8 physAttack;
    /* 0x0E */ u8 magAttack;
    /* 0x0F */ u8 physEvade;
    /* 0x10 */ s8 idleActionId;
    /* 0x11 */ u8 hurtActionId;
    /* 0x12 */ u8 backDamageMult;
    /* 0x13 */ u8 modelScale; // 16 = full size
    /* 0x14 */ u8 dexterity;
    /* 0x15 */ u8 luck;
    /* 0x16 */ s8 idleActionOverride; // BattlePartyIdleAction, 0 = none
    /* 0x17 */ u8 coverTargetId;      // unitLetterIndex of the unit this one covered, 0xFF = none
    /* 0x18 */ u16 attackMask;
    /* 0x1A */ u16 attackerMask;     // bit of the last unit whose action hit or killed this one
    /* 0x1C */ u16 physAttackerMask; // attackerMask, but only for physical actions that provoked this unit
    /* 0x1E */ u16 magAttackerMask;  // attackerMask, but only for magical actions that provoked this unit
    /* 0x20 */ u16 physDefence;
    /* 0x22 */ u16 magDefence;
    /* 0x24 */ u16 enemyId;
    /* 0x26 */ u16 elemAbsorbExtra;
    /* 0x28 */ u16 curMP;
    /* 0x2A */ u16 maxMP;
    /* 0x2C */ u32 curHP;
    /* 0x30 */ u32 maxHP;
    /* 0x34 */ u32 elemHalve;
    /* 0x38 */ u32 elemNullify;
    /* 0x3C */ u32 elemAbsorb;
    /* 0x40 */ u32 elemWeakness;
    /* 0x44 */ u32 prevStatus;
    /* 0x48 */ u32 pad0;
    /* 0x4C */ u8 hurtActionId2;
    /* 0x4D */ u8 magEvade;
    /* 0x4E */ u8 formationRow;
    /* 0x4F */ u8 rootBoneIndex; // 0xFF = the model's own
    /* 0x50 */ u16 stolenGil;
    /* 0x52 */ u16 stolenItem;
    /* 0x54 */ u16 elemImmuneExtra;
    /* 0x56 */ u8 evadeActionId;
    /* 0x57 */ u8 pad1;
    /* 0x58 */ u32 gil;
    /* 0x5C */ u32 exp;
    /* 0x60 */ u32 pad2[2];
} BattleUnit; // size:0x68

// What the AI scripts can address: variables of the battle, the record of each unit with its HP and abilities, and the
// own variables of the scripts. BattleWork has what the rules need besides, BattleData what the display reads too.
typedef struct {
    // AI scripts address global battle data from 0x2000, in bits (byte n = 0x2000 + n * 8)
    /* 0x000 */ u8 lastActionCmdIndex;
    /* 0x001 */ u8 lastActionRelIndex;
    /* 0x002 */ u8 memoryBankValue;
    /* 0x003 */ u8 pad0;
    /* 0x004 */ u8 encounterType; // BattleSetupType as in the scene file
    /* 0x005 */ u8 pad1;
    /* 0x006 */ u8 pad2;
    /* 0x007 */ u8 vincentLimitLevel;
    /* 0x008 */ u16 pad3;
    /* 0x00A */ u16 presentMask;
    /* 0x00C */ u16 scriptSelfMask;
    /* 0x00E */ u16 scriptTargetMask; // targets for queued actions, initially living opponents, writable by AI
    /* 0x010 */ u16 scriptAllyAliveMask;
    /* 0x012 */ u16 scriptAllyDeadMask;
    /* 0x014 */ u16 scriptOpponentAliveMask;
    /* 0x016 */ u16 scriptOpponentDeadMask;
    /* 0x018 */ u16 playerUnitMask;
    /* 0x01A */ u16 enemyUnitMask;
    /* 0x01C */ u16 allUnitsMask;
    /* 0x01E */ u16 pad4;
    /* 0x020 */ u16 pad5;
    /* 0x022 */ u16 cycleFlags;         // BattleEndFlags
    /* 0x024 */ u16 lastActionElements; // g_CurrentAction->elements of the last dispatched action
    /* 0x026 */ u16 pad6;
    /* 0x028 */ u16 sceneID;
    /* 0x02A */ u16 lastActionIndex;     // g_CurrentAction->absoluteActionIndex of the last dispatched action
    /* 0x02C */ u16 setupFlags;          // BattleModeFlags
    /* 0x02E */ u16 attackCategoryFlags; // BattleAttackFlags of the last action
    // BATTLE_MODE_KEEP_ENEMY_HP uses tableIndex. BATTLE_MODE_LIMIT_ONLY uses frames to fill the gauge.
    /* 0x030 */ u16 setupParam;
    /* 0x032 */ u16 pad7;
    /* 0x034 */ u16 messageArgs[2]; // arguments of the message an AI script shows
    /* 0x038 */ u32 partyGil;

    // AI scripts address each unit's record from 0x4000, in bits (byte n of combatant[unit] = 0x4000 + n * 8)
    /* 0x03C */ BattleUnit combatant[NUM_BATTLE_ACTOR];

    // AI scripts address the running script's own unit vars from 0x0000, in bits (byte n = n * 8)
    /* 0x44C */ s32 scriptUnitVars[NUM_BATTLE_ACTOR][32];
} BattleState; // size:0x94C

// Enemy HP carried over between battles. BattleInitMain restores it when
// BATTLE_MODE_KEEP_ENEMY_HP is set: the party is split up into up to 3 groups that
// take turns fighting, probably against Bizarro-Sephiroth
typedef struct {
    s32 restoreSkipMask; // bit (tableIndex * NUM_ENEMY + enemy slot) skips one restore
    s32 tableIndex;
    s32 enemyHP[3][NUM_ENEMY]; // [tableIndex][enemy slot]
} BattleSavedEnemyHP;

// The results summary and the saved enemy HP use the same memory; these share the
// same memory region and are accessed differently depending on the battle setup flags
typedef union {
    ResultsExp summary;
    BattleSavedEnemyHP savedEnemyHP;
} BatresShared;

// https://github.com/petfriendamy/ff7-scarlet/blob/main/src/SceneEditor/BattleSetupData.cs
typedef struct {
    /* 0x00 */ u16 stageID; // load STAGE/ files
    /* 0x02 */ u16 nextSceneID;
    /* 0x04 */ s16 escapeCounter;
    /* 0x06 */ s16 pad;
    /* 0x08 */ u16 battleSquareSceneIDs[4];
    /* 0x10 */ u16 flags; // BattleSetupFlags
    /* 0x12 */ u8 type;   // BattleSetupType
    /* 0x13 */ s8 cameraID;
} BattleSetup; // size:0x14

// https://github.com/petfriendamy/ff7-scarlet/blob/main/src/SceneEditor/CameraPlacementData.cs
typedef struct {
    short x, y, z;
} CameraPos;
typedef struct {
    CameraPos pos;
    CameraPos target;
} CameraPlacement;

// https://github.com/petfriendamy/ff7-scarlet/blob/main/src/SceneEditor/EnemyLocation.cs
typedef struct {
    // SCENE.BIN enemy ID as loaded (-1 = empty position); BattleInitEnemyUnits replaces it
    // with the enemy type index (0-2) into g_BattleWork.enemy[]
    s16 enemyTypeIndex;
    u16 x, y;
    s16 z;
    u16 row;
    u16 coverFlags;
    u32 flags; // the enemy's starting UnitStateFlags (low five bits)
} FormationEntry;

// https://github.com/petfriendamy/ff7-scarlet/blob/main/src/SceneEditor/Enemy.cs
#define SCENE_RUBY_WEAPON 982 // retail: it has tentacles behind the party, and no introduction

typedef struct {
    u8 name[ENEMY_NAME_SIZE];

    u8 level;
    u8 speed;
    u8 luck;
    u8 evade;
    u8 strength;
    u8 defense;
    u8 magic;
    u8 magicDef;
    u8 affinityIds[8];   // which element or status bit (0-63, 0xFF empty)
    u8 affinityTypes[8]; // bit numbers of BattleAffinityFlags
    u8 actionAnimeIdx[16];
    u16 attackID[16];
    u16 cameraMovementIDs[16];
    u8 dropItemRates[4];
    u16 dropItemIDs[4];
    u16 manipAttackIDs[3]; // for Manipulate; the first one is also the attack under Berserk or Silence
    u16 silenceFlags;      // bit 0: the AI script still runs under Silence
    u16 mp;
    u16 ap;
    u16 morphItem;
    u8 backAttackMultiplier;
    u8 pad0;
    u32 hp;
    u32 exp;
    u32 gil;
    u32 statusVulnerabilityMask;
    u32 pad1;
} SceneEnemy;

// https://github.com/petfriendamy/ff7-scarlet/blob/main/src/Shared/DataParser.cs

typedef struct {
    /* 0x000 */ u16 scriptOffsets[4]; // Offsets for formations 1 through 4 (0x00 - 0x07)
    /* 0x008 */ u8 scriptData[504];   // Bytecode stream for formation scripts (0x08 - 0x1FF)
} FormationAIScripts;                 // size:0x200

// an uncompressed chunk from SCENE.BIN
typedef struct {
    s16 enemyModelIDs[4];
    BattleSetup setup[4];
    CameraPlacement camera[4][4];
    FormationEntry formation[4][6];
    SceneEnemy enemy[NUM_ENEMY_TYPES];
    AttackData attacks[0x20];
    u16 attackIDs[0x20];
    u8 attackNames[0x20][ENEMY_NAME_SIZE];

    FormationAIScripts formationAI;
    u8 aiScriptBuffer[0x1000];
} SceneContainer;

typedef struct {
    s16 enemyModelIDs[4];
    BattleSetup setup;
    CameraPlacement camera[4];
    FormationEntry formation[NUM_ENEMY];
} ActiveEncounterData;

typedef struct {
    s8 charId;
    u8 idleActionId;
    s8 deathSentenceCount;
    s8 slowNumbCount;
    u8 deathType;
    s8 pad;
    s16 backRow;
    s32 status;
    s32 displayStatus;
} BattleActor;

// What the rules share with the display (models, camera, menu and windows): the encounter, how each unit looks and who
// can be a target. BattleState and BattleWork belong to the rules.
typedef struct {
    ActiveEncounterData activeEncounter;
    BattleActor actors[NUM_BATTLE_ACTOR];
    u16 targetableMask;
    u16 unitPresentMask;
    u16 shortRangeTargetMask;
    u16 longRangeTargetMask;
    u16 pad0;
    u16 limitReadyMask;
    u16 pad1;
    u16 downedActors;
    u16 aiControlledMask;                     // units with UNIT_AI_CONTROLLED
    u16 flags;                                // BattleEventType
    u16 squareRoundsWon;                      // number of Battle Square rounds won
    BattleTargetMask unitZoneMask[NUM_ZONES]; // set by BattleInitFormation; [1] is the middle in pincer/side attacks
    u8 caitSithRolls[4];                      // Dice: packed die values, 2 per byte; Slots: the 3 landed reel symbols
    u8 tifaReels[7];
    u8 pad2;
    u16 pincerClearedSide; // pincer attack: side without enemies left, 2 = both sides have some
    u16 pad3;
} BattleData;

// Priority tiers of g_BattleWork.actionQueue, the first one runs first
typedef enum {
    /* 0x00 */ PRIORITY_REACTION,  // AI scripts of hit and killed units, Final Attack
    /* 0x01 */ PRIORITY_COUNTER,   // counter attacks, Sneak Attack, Lucky 7s
    /* 0x02 */ PRIORITY_AI,        // AI turns
    /* 0x03 */ PRIORITY_FOLLOW_UP, // Added Cut, poison, Death Sentence
    /* 0x04 */ PRIORITY_MIME,
    /* 0x05 */ PRIORITY_LIMIT,
    /* 0x06 */ PRIORITY_COMMAND, // other commands, and turns whose command isn't chosen yet
    /* 0x07 */ NUM_PRIORITIES,
} BattleActionPriority;

// A canceled action keeps its place until the dispatcher reaches it.
// Only a free entry can be reused by BattleScheduleAction.
#define PRIORITY_EMPTY 0xFF
#define ACTION_CANCELED_SLOT (-1)
#define CMD_DEFERRED (-1)    // signed cmdIndex, resolved by AI at dispatch
#define MAGIC_SLOT_NONE (-1) // no matching entry in enabledMagic

// One command of a unit.
// Entries reach g_BattleWork.actionQueue (a 64-slot priority table) through BattleScheduleAction,
// either directly (BattleQueueImmediateAction) or via the g_BattlePendingActions ring
// (BattleQueuePendingAction). BattleExecuteQueuedActions drains the table in priority
// order into BattleCmdScriptDispatch, which runs the command as a sequence of byte
// opcodes (g_BattleCmdOpcodeStream).
typedef struct {
    /* 0x00 */ u8 priority;        // BattleActionPriority, 0xFF = free entry
    /* 0x01 */ s8 orderInPriority; // position within the priority band, set by BattleScheduleAction
    /* 0x02 */ s8 unitSlot;        // ACTION_CANCELED_SLOT after cancellation
    /* 0x03 */ s8 cmdIndex;        // BattleCommand, possibly with CMD_FLAG_MIMED, or CMD_DEFERRED
    /* 0x04 */ u16 attackIndex;    // spell or item ID, gil / 10 for CMD_COIN
    /* 0x06 */ u16 targetMask;
} BattleActionEntry; // size:0x8

// BattleActionEntry.cmdIndex bits
#define CMD_INDEX_MASK 0x3F
#define CMD_FLAG_MIMED 0x40 // queued by Mime (BattleActionMime)

typedef struct {
    MATRIX m;
    SVECTOR rot;
    SVECTOR trans;
    MATRIX* parentMatrix;
} BattleModelSub;

// BattleActorState.animSpeed: how fast the idle animation runs
typedef enum {
    ANIM_SPEED_NORMAL,
    ANIM_SPEED_FAST, // two frames at a time
    ANIM_SPEED_SLOW, // every other frame
    ANIM_SPEED_STOPPED,
} BattleAnimSpeed;

typedef enum {
    ACTOR_DRAW_LAST = 0x1,     // held by another unit; if it is a party member, the party is drawn after the enemies
    ACTOR_FROZEN = 0x2,        // the animation stands still; set by effects
    ACTOR_LINKED_SCRIPT = 0x4, // an enemy running a script another unit gave it
    ACTOR_HURT = 0x8,
    ACTOR_KILLED_BY_IMPACT = 0x10,
    ACTOR_DYING = 0x20, // drawn with scaleX/Y/Z
    ACTOR_FROG = 0x40,
    ACTOR_SMALL = 0x80,
} BattleActorStateFlags;

// Display state of a unit, the part that is not in its BattleModel.
typedef struct {
    s32 status;            // BattleStatusFlags on show; follows g_BattleData with the animations
    u16 cameraScale[4];    // x, y, z scale of camera script offsets, 0x100 = 1
    s16 flags;             // BattleActorStateFlags
    s16 cameraViews[2][6]; // x, y, z of the camera, then of its target
    u16 height;
    s16 approachRange;
    u16 iconHeight;
    s16 attackedAngle; // from the unit towards its attacker
    s16 textureOffset; // set by the texture scripts
    s16 cameraHeight;
    u8 modelFile;       // index into g_BattleModelFiles
    u8 animSpeed;       // BattleAnimSpeed
    u8 textureScriptId; // the texture script started last
    u8 fading;
    u8 animFrames; // frames of the current animation read so far
    u8 pad;
    s16 scaleX;
    s16 scaleY;
    s16 scaleZ;
    s16 actionIndex;
    BattleModelSub popupBone; // where the damage number stands
} BattleActorState;

typedef struct {
    u16 damage;
    u16 damageFlags;
    s16 impactSfxId;
    s16 impactEffectId;
    u16 impactIndex;
    u16 targetIndex;
} BattleTargetEffectSettings;

// A weapon file has a single bone.
typedef struct {
    s32 animBitPos;
    s32* boneModels[1];
    BattleModelSub bones[1];
    s16 numBones;
    u8 boneFlags[2]; // ModelRenderFlags
} BattleWeaponModel;

enum BattleModelSpecialFlags {
    BATTLE_MODEL_NO_CURSOR = 0x1,
    BATTLE_MODEL_INACTIVE = 0x2,
    BATTLE_MODEL_HIDDEN = 0x4,
    BATTLE_MODEL_PULSE_TINT = 0x8,
    BATTLE_MODEL_NO_SHADOW = 0x10,
    BATTLE_MODEL_REMOVED = 0x40, // enemy of a battle that is over, its file is about to be replaced
    BATTLE_MODEL_LOADED = 0x80,
};

enum BattleModelAnimControlFlags {
    ANIM_CTRL_RESTART = 0x1, // start the script of animId from the beginning
    ANIM_CTRL_FADE_OUT = 0x2,
    ANIM_CTRL_FADE_IN = 0x4,
    ANIM_CTRL_STATUS_CHANGED = 0x20,
};

// BattleModel.deathType: the type itself and two flags
enum BattleModelDeathTypeBits {
    DEATH_TYPE_MASK = 0x3F,
    DEATH_TYPE_NO_TURN = 0x40, // never turned towards its attacker
    DEATH_TYPE_HAS_WEAPON = 0x80,
};

// Added to the CLUT field of every primitive of a model: one line of the video memory
#define CLUT_ROW 64

typedef struct {
    s16 modelId;
    s16 animId;
    s16 hurtAnimId;
    s16 scale;
    u16 shadowScaleX;
    u16 shadowScaleZ;
    s16 shadowOffsetZ; // -1: the shadow stays at the root
    s16 animClipId;
    s16 numBones;
    s16 collisionRadius;
    s16 blendAlpha;
    s16 clutOffset;
    s16 defaultRotY;     // way the unit faces when it is not turned to a target
    s16 muzzleDepths[2]; // distance from the gun hand's bone to the muzzle, right and left
    s16 pad;
    s16 modelFlags;
    u8 attackEffectId;
    u8 currentActionId;
    u8 pulsePhase;
    u8 specialFlags;
    u8 ready;
    u8 deathType;
    u8 colorR;
    u8 colorG;
    u8 colorB;
    u8 boneIndices[16]; // [0] root, [6] and [7] hands, [11] and [12] feet

    u8 scriptEnabled;
    u8 scriptPc;
    u8 scriptWaitFrames;
    u8 animControlFlags;
    u8 boneFlags[53];
    s32 animBitPos;
    s32* boneModels[50];
    MATRIX rootMatrix;
    SVECTOR rootRot;
    SVECTOR rootTrans;
    MATRIX* parentMatrix;
    BattleModelSub bones[50];
} BattleModel;

// The root matrix, rotation, translation and parent of a model seen as one more bone
#define MODEL_ROOT(model) ((BattleModelSub*)&(model).rootMatrix)

// Everything one of the two frames needs. The ordering tables are joined before drawing.
typedef struct {
    DRAWENV draw;
    DISPENV disp;
    OT_TYPE ot[0x1000];         // the scene, by depth
    OT_TYPE otStage[2];         // ground of the stage
    OT_TYPE otShadow[2];        // shadows and blending modes
    OT_TYPE otFront[9];         // numbers and flashes over the scene
    OT_TYPE otBackground[0x10]; // far part of the stage
    OT_TYPE otBanner[2];        // message at the top and countdown timer
    OT_TYPE otScreen[2];        // fades and bands over everything
} DB;

typedef struct {
    MATRIX m;
    SVECTOR rot;
    union {
        VECTOR v;
        SVECTOR trans;
    } u;
} BattleWorldView;

// Flag word at offset 4, as BattleModelAddPrims tests it. Each mirror bit negates
// one rotation column, reversing polygon winding, so the cull test XORs their
// parity back out. Readings agree with Akari's q-gears_reverse
// (ffvii/DISC/BATTLE/BATTLE.X_model.cpp, "funcd29d4").
enum ModelRenderFlags {
    MODEL_MIRROR_X = 0x1,           // negates R11/R21/R31
    MODEL_MIRROR_Y = 0x2,           // negates R12/R22/R32
    MODEL_MIRROR_Z = 0x4,           // negates R13/R23/R33
    MODEL_SEMI_TRANS = 0x8,         // sets bit 1 of the GPU command byte
    MODEL_NO_DEPTH_CUE = 0x10,      // skips dpcs/dpct under MODEL_DEPTH_CUE
    MODEL_NO_CULL = 0x20,           // skips nclip; both faces emitted
    MODEL_PRIM_TPAGE = 0x40,        // tpage from primitive byte 7, not tpage
    MODEL_DEPTH_CUE = 0x80,         // offset 0xA feeds GTE IR0; see below
    MODEL_PRIM_PACKET_BITS = 0x100, // primitive byte 7 << 18 ORed into colour
    MODEL_FLIP_V = 0x200,           // only BattleModelAddPrimsMoved: turns the texture upside down
};

// Model descriptor read by BattleModelAddPrims. Field readings agree with Akari's
// q-gears_reverse (ffvii/DISC/BATTLE/BATTLE.X_model.cpp, "funcd29d4").
typedef struct {
    s32* model;
    s32 flags;    // ModelRenderFlags
    u16 uvOffset; // added to every UV halfword
    s16 color;    // grey level ORed into the colour word; under
                  // MODEL_DEPTH_CUE it feeds GTE IR0 instead, so
                  // 0x1000 blends the model fully into SetFarColor
    s16 tpage;    // packet +0x16; Akari: "blending option"
    s16 clut;     // packet clut halfword
} ModelRenderDesc;

// The same for BattleModelAddPrimsMoved, which draws the faces apart from each other.
typedef struct {
    ModelRenderDesc base;
    SVECTOR* faceOffsets; // added to the vertices, one per face
} MovedModelRenderDesc;

typedef struct {
    u32 flags;
    s16 x;
    s16 y;
    u16 u;
    u16 v;
    u16 tpage;
    u16 clut;
    u8 w;
    u8 uw;
    u8 h;
    u8 vh;
} SpriteQuad;

typedef struct {
    s16 pad;
    s16 quadCount;
    SpriteQuad quads[1];
} SpriteFrame;

typedef struct {
    s32 pad;
    s32 frameCount;
    SpriteFrame frames[1];
} SpriteAnim;

// Textured-quad descriptor read by BattleSpriteAnimAdd; ROM instances are packed
// 0xC apart. Akari: BATTLE.X_units_functions.cpp, "funcd4d90".
typedef struct {
    SpriteAnim* frames;
    CVECTOR color;  // packet colour word; cd is 0x2C or 0x2E (POLY_FT4)
    u16 frameIndex; // blocks skipped; bit 15 enables clutBias
    s16 clutBias;   // added to each quad's clut halfword
} SpriteRenderDesc;

// Sprite descriptor read by BattleEffectSpriteAdd.
typedef struct {
    s16 x;
    s16 y;
    u8 u;
    u8 v;
    u8 w;
    u8 h;
    u8 r;
    u8 g;
    u8 b;
    u8 code;
    u16 tpage; // POLY_FT4 tpage halfword
    u16 clut;  // POLY_FT4 clut halfword
} BattleSpriteDesc;

typedef enum {
    BATTLE_MISC_UNSTEALABLE = 0x1,   // can't be stolen from: party members, enemies stolen from or hit by Remove
    BATTLE_MISC_LONG_RANGE = 0x2,    // attacks aren't short range (long-range weapon or CHARFLAG_LONG_RANGE)
    BATTLE_MISC_SNEAK_ATTACK = 0x4,  // Sneak Attack auto action set to run; cleared by BattleCmdScriptDispatch
    BATTLE_MISC_TRANSFORMED = 0x8,   // transformed by one of Vincent's Limits; cleared on KO
    BATTLE_MISC_MORPHED = 0x10,      // Morph has already given this unit's item
    BATTLE_MISC_KILL_COUNTED = 0x20, // enemy KO already processed for killCount (only party killers add to it)
    BATTLE_MISC_SENSED = 0x40,       // Sense was used on the unit: its HP / max HP are shown with its name
    BATTLE_MISC_LUCKY7 = 0x80,       // All Lucky 7s auto action set to run; cleared by BattleCmdScriptDispatch
} BattleUnitMiscFlags;

typedef struct {
    /* 0x00 */ u16 varSpeed;
    /* 0x02 */ u16 atbIncrement;
    /* 0x04 */ u16 atbGauge;     // ATB fill gauge, saturates/compares at 0xFFFF -- unsigned
    /* 0x06 */ s16 hpChangeRate; // HP per 4 var ticks: +maxHP/32 Regen, -maxHP/32 Dual Drain
    /* 0x08 */ s16 limitSpeedFlag;
    /* 0x0A */ u16 constSpeed;
    /* 0x0C */ u8 successorSlot; // slot that took over this unit's state (-1 = none)
    /* 0x0D */ u8 accessoryEffectId;
    /* 0x0E */ u8 menuListFlags;
    /* 0x0F */ u8 nameLetterIndex; // letter behind the enemy's name, 0xFF = none
    /* 0x10 */ u8 statusTimers[NUM_STATUS_TIMERS];
    /* 0x20 */ s8 statMults[NUM_STAT_MULTS];
    /* 0x28 */ u8 reflectsLeft; // at 0 one more reflection takes the status away
    /* 0x29 */ u8 miscFlags;    // BattleUnitMiscFlags
    /* 0x2A */ u8 turnCount;    // goes on with each turn and each reaction; tells for Mime which commands were one turn
    /* 0x2B */ u8 savedDeathType;
    /* 0x2C */ s32 pendingHpAbsorb; // negative = gain; see BattleAddPendingAbsorb
    /* 0x30 */ s32 pendingMpAbsorb;
    /* 0x34 */ s32 statusProtectionMask;
    /* 0x38 */ SceneEnemy* enemy;
    /* 0x3C */ u16 prevHP;
    /* 0x3E */ u16 prevMP;
    /* 0x40 */ s32 pad;
} BattleTurnWork; // size:0x44

/* one battle-usable item in the in-battle item list (built from the inventory
   by BATINI; counts are committed back when the battle ends) */
typedef struct {
    /* 0x00 */ u16 id;
    /* 0x02 */ u8 count;
    /* 0x03 */ u8 targetFlags;
    /* 0x04 */ u8 restrictionMask;
    /* 0x05 */ u8 pad;
} BattleItemEntry; // size:0x6

// An attack the player can choose for a manipulated enemy, written by BattleInitEnemyUnits
typedef struct {
    u8 attackIndex;
    u8 initialCursorAction; // always CURSOR_ACTION_TARGET
    u8 targetFlags;
    u8 menuOptionFlags;
    u8 pad[2];
} BattleManipulateAttack;

typedef struct {
    SavePartyMember* partyMember;
    u8 limitCount; // Limit Breaks used
    u8 limitLevel;
    u8 manipulatedSlot; // enemy this member is manipulating; 0 = none
    u8 killCount;       // enemy kills this battle; added to
                        // SavePartyMember.kill_count after the battle
    u16 limitBar;
    u16 limitBarUI;
    u16 curMP;
    u16 curHP;
    u16 maxMP;
    u16 maxHP;
    u16 capMP;
    u16 capHP;
    u16 mimeContexts[2]; // BattleWork.postExecContext of the actions being mimed, 0xFFFF = none
    u32 limitBreakHPDivisor;
    u32 accessoryStatusMask; // status mask granted by the equipped accessory
    u32 enemySkillMateriaData;
    u32 enemySkillsAtStart; // enemySkillMateriaData before the battle
    u16 pad0;
    u16 pad1;
    u16 pad2;
    u16 pad3;
} BattlePartyWork;

typedef struct {
    /* 0x00 */ u8 targetFlags;
    /* 0x01 */ u8 attackEffectId;
    /* 0x02 */ u8 damageFormulaId;
    /* 0x03 */ u8 hitChance;
    /* 0x04 */ u8 impactEffectId;
    /* 0x05 */ u8 criticalHitChance;
    /* 0x06 */ u8 pad0;
    /* 0x07 */ u8 pad1;
    /* 0x08 */ s16 attackSound[3]; // [0] normal hit, [1] critical, [2] miss; 0x100 set from WeaponRecord.soundIdMask
    /* 0x0E */ u16 attackElement;
    /* 0x10 */ u16 cameraMovementId;
    /* 0x12 */ u16 attackFlags;
    /* 0x14 */ s32 attackStatusMask;
} BattleUnitAttackSetup; // size:0x18

// The rest of the rules of the battle: turns and gauges, the queue of actions, escape, and the enemies and attacks of
// the scene. Scripts cannot address it (see BattleState) and the display does not read it (see BattleData).
typedef struct {
    BattleTurnWork turn[NUM_BATTLE_ACTOR];
    BattlePartyWork party[NUM_PARTY];
    BattleUnitAttackSetup setup[NUM_PARTY];
    SceneEnemy enemy[NUM_ENEMY_TYPES];
    AttackData attacks[0x20];
    u16 attackIDs[0x20];
    u8 attackNames[0x20][ENEMY_NAME_SIZE];

    BattleActionEntry currentAction;
    BattleActionEntry actionQueue[64];
    BattleActionEntry delayedActions[NUM_BATTLE_ACTOR]; // one saved turn per actor
    BattleActionEntry postExecAction[2];
    u8 nextOrderToExecute[NUM_PRIORITIES];
    u8 nextOrderToAssign[NUM_PRIORITIES];
    u8 pad0[2];
    FormationAIScripts formationAI;
    u8 aiScriptBuffer[0x1000];
    u16 configFlags;
    u16 battleSpeed;
    u16 avgPartyDexterity;
    u16 atbWaitMode;
    u16 activeUnitCmdMask;
    u16 escapeHoldTicks;
    u16 escapeTicks;
    u16 escapeCounter1;
    u16 escapeSubCounter;
    u16 escapeCounter2;
    u16 isQueueExecuting;
    u16 currentQueuePriority;
    u16 activeScriptMask;
    u16 bannerStringId;   // message at the top of the screen
    u16 bannerFramesLeft; // and how long it stays
    u16 turnReadyUnitMask;
    u16 disabledUnitMask;
    u16 imprisonedType;
    u16 encounterType; // mapped, see BattleSetupType
    u16 manipulatedUnitMask;
    u16 escapedUnitMask; // left the battle alive
    u16 petrifiedMask;
    u16 frameRnd; // Random u16 roll every frame, used for steal and escape
    u16 mergedPartyMask;
    u8 enemyTypeCount[NUM_ENEMY_TYPES];
    u8 pad1;
    u16 hitReactedUnitMask;
    u16 postExecContext[2]; // materiaEffects | quadraLevel << 8 of postExecAction
    s16 pendingActionPriority;
    u16 ejectedUnitMask; // removed by an attack, no reaction or KO script
    u16 lucky7777Count;
} BattleWork;

typedef struct BattleCurrentAction {
    /* 0x000 */ s32 actorSlot; // original actor through the whole sequence, including reflections
    /* 0x004 */ s32 characterLevel;
    /* 0x008 */ s32 enemyTypeIndex;
    /* 0x00C */ s32 queuedCmdIndex;
    /* 0x010 */ s32 relativeActionIndex; // index within its own category (spell #, summon
                                         // #, etc) - see MAGIC_START in game.h for range defines
    /* 0x014 */ s32 enabledMagicIndex;   // slot after menu sorting, or MAGIC_SLOT_NONE
    /* 0x018 */ s32 allowedTargetsMask;
    /* 0x01C */ s32 queueEntryType; // BattleQueueEntryType
    /* 0x020 */ s32 animId;         // actor's animation (copied to BattleModel.animId), -1 = none
    /* 0x024 */ s32 attackEffectId;
    /* 0x028 */ s32 cmdIndex;
    /* 0x02C */ s32 absoluteActionIndex; // relativeActionIndex remapped into the single
                                         // shared spell/summon/enemy-skill/limit name
                                         // table (kernel.bin section 18) - see MAGIC_START
                                         // in game.h for range defines
    /* 0x030 */ s32 actorMask;
    /* 0x034 */ u8 pad0[4];
    /* 0x038 */ s32 mpCost;
    /* 0x03C */ s32 attackPercent;
    /* 0x040 */ s32 formulaIds;
    /* 0x044 */ s32 elements;
    /* 0x048 */ s32 power;
    /* 0x04C */ s32 attackStat;
    /* 0x050 */ s32 targetFlags;
    /* 0x054 */ s32 impactSfxIds[3];
    /* 0x060 */ s32 cameraIdSingle; // camera for one target, -1 (table 0xFFFF) for none, -4 to keep current
    /* 0x064 */ s32 cameraIdMulti;
    /* 0x068 */ s32 impactEffectId;
    /* 0x06C */ s32 attackFlags; // BattleAttackFlags
    /* 0x070 */ s32 pad1;
    /* 0x074 */ s32 pad2;
    /* 0x078 */ s32 hitMask;          // targets hit by this action (never the actor)
    /* 0x07C */ s32 killedMask;       // targets with STATUS_DEATH after this action's hit
    /* 0x080 */ s32 statusChanges[3]; // statuses to inflict, cure and toggle
    /* 0x08C */ s32 statusChangeChance;
    /* 0x090 */ s32 actionFlags;       // BattleActionFlags
    /* 0x094 */ s32 initialTargetMask; // targets as queued, before targeting logic (final targets if none were queued)
    /* 0x098 */ s32 displayActionIndex;
    /* 0x09C */ s32 pad3;
    /* 0x0A0 */ s32 hitFormulaId;
    /* 0x0A4 */ s32 dmgFormulaId;
    /* 0x0A8 */ s32 provokedMask;   // targets damaged (not healed) or given one of the action's statuses
    /* 0x0AC */ s32 quadraHitsLeft; // damage and chances are halved while it isn't 0
    /* 0x0B0 */ s32 multiHitsLeft;
    /* 0x0B4 */ s32 sequenceLength;
    /* 0x0B8 */ s32 targetCount;
    /* 0x0BC */ s32 effectId;
    /* 0x0C0 */ s32 effectModifier;
    /* 0x0C4 */ s32 basePower;
    /* 0x0C8 */ s32 attackerStatus;
    /* 0x0CC */ s32 impactAnimId;
    /* 0x0D0 */ u8 sequenceActions[8]; // Action index per later sequence step; 0xFF = empty
    /* 0x0D8 */ s32 throwAttackPower;
    /* 0x0DC */ s32 failReasonTextId;
    /* 0x0E0 */ s32 landedHitCount;
    /* 0x0E4 */ s32 endTextId; // message after the action, -1 = none
    /* 0x0E8 */ s32 powerBonusPercent;
    /* 0x0EC */ s32 sequenceTargetsMask;
    /* 0x0F0 */ s32 materiaEffects; // BattleMateriaEffects
    /* 0x0F4 */ s32 sourceSlot;     // unit the current hit comes from: the actor, or the reflector on a reflected pass
    /* 0x0F8 */ s32 quadraLevel;
    /* 0x0FC */ s32 multiHitCount; // 0 = not a multi-hit (one round of hits only)
    /* 0x100 */ s32 pad4[0x40];
    /* 0x200 */ BattleTurnWork* turnWork;
    /* 0x204 */ BattlePartyWork* partyWork;
    /* 0x208 */ s32 targetSlot;
    /* 0x20C */ s32 targetEnemyTypeIndex;
    /* 0x210 */ s32 targetDefense;
    /* 0x214 */ s32 damage;
    /* 0x218 */ s32 hitFlags; // BattleActionFlags; starts as a copy of actionFlags
    /* 0x21C */ s32 reserved;
    /* 0x220 */ s32 damageFlags; // BattleDamageFlags
    /* 0x224 */ s32 hurtAnimId;
    /* 0x228 */ u32 targetStatus;
    /* 0x22C */ s32 targetProtectionStatus;
    /* 0x230 */ s32 affinityFlags;
    /* 0x234 */ s32 facingFlags; // BattleFacingFlags
    /* 0x238 */ s32 targetStatusChanges[3];
    /* 0x244 */ s32 targetStatusChangeMask;
    /* 0x248 */ s32 targetImpactSfxId;
    /* 0x24C */ s32 targetImpactEffectId;
    /* 0x250 */ s32 displayDamage; // number or BattleDamageText
    /* 0x254 */ s32 targetLevel;
    /* 0x258 */ s32 targetHP;
    /* 0x25C */ s32 targetMP;
    /* 0x260 */ s32 targetAttackPercent;
} BattleCurrentAction; // size:0x264

// A colour and how far things fade to it
typedef struct {
    CVECTOR color;
    s16 level; // 0x1000: all the way
} ColorFade;

extern ColorFade g_BattleStageTint;
BattleWork g_BattleWork;
BattleState g_BattleState;
BatresShared g_BatresShared;
extern DB* g_CurrentDb;
extern DB g_Db[2];
extern volatile s32 g_DbIndex; // frame buffer being drawn; the menu reads it from the VSync interrupt
extern s16 g_BattleCurrentTargetMask;
extern u8 g_BattleHitActor;      // the unit that is hit, CAM_FOCUS_ALL_TARGETS if there are several
extern u8 g_BattleTargetSlots[]; // the units that are hit in the order of the hits, 0xFF ends the list
extern BattleModel g_BattleModels[NUM_BATTLE_ACTOR];
extern s32 g_BattleStartMessage;
BattleData g_BattleData;
extern u8 g_BattlePartyIDs[]; // copy of Savemap.partyID taken when the battle starts
extern BattleItemEntry g_BattleItemList[];

// Scratch copy of a party member's save record, taken when g_BattleData.flags bit EVENT_BATTLE_SQUARE is set.
extern SavePartyMember g_BattleSquareSavedMember;

void BattleSetLoadTimToVram(u32* addr, s16 pageStep, s16 clutX, s16 clutY);
void BattleEnqueueClearImage(RECT* rect, s32 r, s32 g, s32 b);
void BattleEnqueueLoadImage(RECT* rect, u32* ptr);
void BattleAddDrawModePrim(OT_TYPE* ot, u16 tpage);
void* BattleModelAddPrims(ModelRenderDesc*, OT_TYPE*, s32, u8*);
void* BattleModelAddPrimsMoved(MovedModelRenderDesc*, OT_TYPE*, s32, u8*);
// Build the model matrix for a battle effect: `scale` goes on the matrix
// diagonal, `pos` is transformed into view space to become the translation,
// and `depthBias` nudges it along that view vector (negative pulls it toward
// the camera). Leaves the result installed as the rot/trans matrix.
MATRIX* BattleSetBillboardMatrix(SVECTOR* pos, s32 scale, s32 depthBias);
void* BattleSpriteAnimAdd(SpriteRenderDesc* desc, OT_TYPE* ot, s32 depth, void* prim);
void* BattleEffectSpriteAdd(BattleSpriteDesc* desc, OT_TYPE* ot, s32 depth, void* prim);

// Returns a scale derived from the target's model size.
s32 BattleGetTargetRadius(s32 target);
void BattleAkaoCommand(s32 cmdId, ...);
void BattleGetPartPosition(s32 actor, s32 bone, SVECTOR* pos);
SVECTOR* BattleEntityGetCenter(s32 targetMask, SVECTOR* center);
s32 BattleCountSetBits(s32 mask);
void BattleWaitCdrom(void);
void BattleSpawnKeyframeEffectAt(SVECTOR* pos, s32 scriptAndFlags, s32 depthBias);
void BattleFadeInAfterSummon(void);
void BattleModelScaleTick(void); // for BattleEffectRegister
s32 BattleEffectRegister(void (*callback)(void));
s32 BattleDetachedRegister(void (*callback)(void));
void BattleModelDeactivate(u8 actor);
void BattleEnqueueStoreImage(RECT* rect, u32* ptr);
s32 BattleModelReadAnimStream(BattleModelSub* bones, s32 pos, s16 numBones, u8* anim);
MATRIX* BattleSetMatrixPosition(SVECTOR* pos, s32 depthBias, MATRIX* m);
void BattleGetMatrixPosition(MATRIX* m, SVECTOR* pos);
void BattleComputeRelativeMatrix(MATRIX* view, MATRIX* m, MATRIX* out);
void BattleLookAt(MATRIX* m, SVECTOR* eye, SVECTOR* target, VECTOR* up);
void BattleSpawnSparkleEffect(SVECTOR* pos, s16 scaleX, s16 scaleY);
void BattleSpawnFootDust(s32 actor);
void BattleSpawnGunFire(s32 target, s32 actor, BattleModelSub* bone, s16 depth, s32 delay, s32 flags);
#define KEYFRAME_MIRROR 0x100 // with the number of a keyframe effect: mirrored
void BattleSpawnKeyframeEffectOnUnit(s32 actor, s32 scriptAndFlags);
void BattleSpawnKeyframeEffectOnUnitScaled(s32 actor, s32 scriptAndFlags, s32 scale);
void BattleSpawnTrail(BattleModelSub* bone, s32 length, u32 color, s32 fadeFrames, s32 duration);
void BattleScreenFlashIn(s32 frames);
void BattleScreenFlashOut(s32 frames);
enum BattleEventQueueType {
    BATTLE_EVENT_EFFECT_MODEL_START = 1,
    BATTLE_EVENT_EFFECT_MODEL_END = 2,
    BATTLE_EVENT_TARGET_IMPACT = 4,
    BATTLE_EVENT_TARGET_IMPACT_2 = 5,
    BATTLE_EVENT_TARGET_REFLECT = 6,
    BATTLE_EVENT_LOAD_FILE = 7,
    BATTLE_EVENT_TARGET_DAMAGE = 9,    // an impact that leaves the shown status alone
    BATTLE_EVENT_TARGET_SEQUENCE = 10, // an impact on the next target of a list
};
// The arguments of an event. Which of them count depends on its type.
typedef struct {
    s16 target;
    s16 pad02;
    SVECTOR pos;    // EFFECT_MODEL_START: where the model of the effect begins
    u32* buffer; // LOAD_FILE: where the file goes
    union {
        s16 hit;  // TARGET_SEQUENCE: which of the hits it is
        s16 rotY; // EFFECT_MODEL_START
        s16 file; // LOAD_FILE: index of the file
    } u;
    s16 pad12;
} BattleEvent;

BattleEvent* BattleEventQueuePush(s32 type);
// Runs `func` once per set bit in targetMask, frameStep frames apart.
void MagicAnimationRegister(s32 targetMask, s32 callbackArg, s32 frameStep, void (*func)()); // func takes the target and callbackArg, or only the target
s32 BattlePositionToStereoPan(SVECTOR* sv);
s32 BattleEntityGetStereoPan(s32 targetMask);
void BattleQueueTargetImpact(u32 target);
void BattleRunFrame(void);
void BattleUnitCalcSpeed(s32 unitSlot);
void BattleCheckAllLucky7s(void);
void BattleCmdScriptInitTbl(void);
void BattleHitFormulaInit(void);
void BattleEventQueueInit(void);
void BattleResetReservedItems(void);
void BattleQueueShowStatus(s32 unitSlot);
void BattleEnableLimitToPlayerWithSpeed(s32 unitSlot);

s8* BattleGetStringPtrFromStringBuffer(s32 slot);

// BATINI entry points, called by BATTLE_Main after loading the overlay
void BattleInitMain(s32 sceneID);
void BattleInitSetup(s32 sceneID);

// BATRES entry point, called by BATTLE_Main after the battle ends
void BattleResultsMain(void);

// The triangles that BattleModelAddPrims was given and those that passed the clipping. A quad counts as two.
u16 g_BattleTrianglesTested;
u16 g_BattleTrianglesDrawn;

extern u8 g_BattleMenuLocked;
extern u8 g_BattleEffectOnlyAction;
extern s16 g_BattleHitTargetMask;
extern s16 g_BattleKilledTargetMask;
extern s16 g_BattleReflectTargetMask;
extern u8 g_BattleLimitSideTarget; // for the small waves of Blade Beam, which go on to the other enemies
extern BattleActorState g_BattleActorStates[NUM_BATTLE_ACTOR];
extern BattleWeaponModel g_BattleWeaponModels[];
extern BattleTargetEffectSettings g_BattleTargetEffects[];
extern s32 g_BattleShadowModel[]; // the round shadow, which many effects draw too
extern u8* g_BattleStageFirstPart;
extern u8 g_BattleStageHideFlags;
extern SVECTOR g_BattleCameraTarget;
extern VECTOR g_BattleCameraUp;
extern u8 g_BattleCameraPlacement;
extern s16 g_BattleDetachedCursor;
extern s16 g_BattleDetachedCount;
extern void (*g_BattleEffectCallbacks[100])(void);
extern SVECTOR g_BattleCameraPos;
extern s16 g_BattleProjection; // distance of the screen, for SetGeomScreen
extern BattleWorldView g_BattleWorldView;
extern short g_BattleEffectCursor;
extern short g_BattleEffectCount;
extern void* g_BattlePrim; // battle's own primitive buffer cursor

#endif
