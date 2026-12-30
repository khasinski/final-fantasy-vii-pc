//! PSYQ=3.6 CC1=2.7.2 COMM=true
//! PREVIEWS,JP: PSYQ=3.3 CC1=2.7.2 COMM=true
// Battle turns. BattleFrameUpdate schedules commands, BattleActionExecute resolves them
// and BattleRunFrame plays the queued animations. BattleRunUnitScript enters the AI
// interpreter at BattleOpcodeCycle, which can schedule commands of its own.
#include "battle_version.h"
#include "battle/battle_private.h"
#include "battle/battle_random.h"
#include <host/start.h>
#include "battle_turn_handlers.h"

static void BattleQueueOpcodeAction(s16 unitSlot, s16 cmdIndex, s16 attackIndex);

// g_BattleBacklogState
#define BACKLOG_RUNNING 1 // a turn is being carried out
#define BACKLOG_WAITING 2 // and another one is waiting

#define SCENE_ATTACK_START 256 // the ids of the scene's own attacks start here

#define SEQUENCE_ACTION_EMPTY 0xFF
#define TARGET_FLAGS_UNSET 0xFF
#define CALLBACK_SLOT_EMPTY 0xFF
#define NUM_SLOT_COMBOS 7 // excludes the assembler padding after g_BattleCaitSithSlotCombos
#define MAX_QUADRA_CASTS 8
#define NORMAL_WEAPON_POWER 16 // one full-strength physical attack

// The two high bits of the status byte select which mask to fill in BattleCurrentAction.
// Each hit gets a copy so that Absorb can reverse inflict and cure for just that target.
typedef enum {
    STATUS_INFLICT,
    STATUS_CURE,
    STATUS_TOGGLE,
    STATUS_NO_CHANGE,
} StatusChangeKind;

typedef void (*BattleEventHandler)();

extern const u8 g_StatusBitTable[16];

// Dispatch tables. Each event queue has its own callback numbers, while command
// scripts use g_BattleActionHandlers to build and execute g_CurrentAction.
void (*g_BattleUnitEventHandlers[17])() = {
    BattleUnitResetAtbGauge, BattleUnitResetLimit, BattleUnitResetAtbLimitTurn, BattleReceiveItem,
    BattleUnitCloseCommandMenu, BattleUnitResetTurn, BattleUnitChkClearActiveTurn, BattleUnitSetBacklogState,
    BattleUnitSetDisabledTurn, BattleUnitClrDisabledTurn, BattleUnitSetManipulated, BattleUnitStealRndPartyItem,
    BattleUnitAddMenuListFlags, BattleUnitAddEnemySkill, BattleUnitFlushEnemyTurnMasks, BattleTurnSchedUpdateParty,
    BattleSearchAndRemoveItemFromSlot,
};
void (*g_BattleFrameEventHandlers[3])() = {
    BattleFrameEventNop, BattleSetLimitBreakStringToDisplay, BattleUnitSetStolenItem,
};
void (*g_BattleMainEventHandlers[26])() = {
    BattleClearStatusBit, BattleClearStatusBit, BattleExpireDeathSentence, BattleChangeSlownumbToPetrify,
    BattleClearStatusBit, BattleClearStatusBit, BattleTickPoison, BattleClearStatusBit, BattleClearStatusBit,
    BattleClearStatusBit, BattleClearStatusBit, BattleClearStatusBit, BattleStatusTimerNop, BattleStatusTimerNop,
    BattleStatusTimerNop, BattleStatusTimerNop, BattleMainEventNop, BattleHudResetLimit, BattleUnitQueueEnemySkill,
    BattleRemovePlayersFromBattle, BattleSetItemWasStolenStringToDisplay, BattleUnitQueueMenuListFlags,
    BattleUnitMarkSensed, BattleUnitPlayAttackEffect, BattleUnitSetMenuMaxHpMp, BattleMainEventLastNop,
};
BattleEventHandler* g_BattleEventHandlerTables[NUM_EVENT_QUEUES] = {
    g_BattleUnitEventHandlers, g_BattleFrameEventHandlers, g_BattleMainEventHandlers,
};
void (*g_BattleActionHandlers[31])() = {
    BattleResolveMagicActionIndex, BattleResolveSummonActionIndex, BattleActionUseItem,
    BattleResolveEnemySkillActionIndex, BattleActionChangeRow, BattleActionDefend, BattleResolveLimitActionIndex,
    BattleActionResolveEnemyAttack, BattleActionShowMessage, BattleActionExecute, BattleActionSelectTargets,
    BattleActionTargetSelf, BattleActionLoadAttack, BattleActionLoadItem, BattleActionLoadWeapon,
    BattleQueueCurrentActionEffect, BattleAction4xCut, BattleActionRunScript, BattleAction2xCut,
    BattleActionPoisonTick, BattleActionWaitMessages, BattleActionEnemyDeath, BattleActionSense, BattleActionMime,
    BattleActionFlash, BattleSetupThrowAction, BattleActionManipulate, BattleActionDeathblow, BattleActionMorph,
    BattleSetupCoinThrowAction, BattleActionSetWeaponTargets,
};
// See BattleResolveCaitSithSlotsResult. 1 is the Bar
u8 g_BattleCaitSithSlotCombos[][3] = {
    {1, 1, 1},
    {0},
    {0, 0, 1},
    {2, 2, 2},
    {3, 3, 3},
    {4, 4, 4},
    {5, 5, 5},
#ifndef FF7_RETAIL
    {31, 3}, // left behind the table by the assembler, other bytes in every release
#endif
};
#define NUM_MULTI_TARGET_ANIMS 7
u8 g_BattleMultiTargetAnims[][2] = {
    {ANIM_ATTACK, ANIM_ATTACK + 1},       {ANIM_STEAL, ANIM_STEAL + 1}, {ANIM_MUG, ANIM_MUG + 1},
    {ANIM_SENSE, ANIM_SENSE + 1},         {ANIM_MORPH, ANIM_MORPH + 1}, {ANIM_DEATHBLOW, ANIM_DEATHBLOW + 1},
    {ANIM_MANIPULATE, ANIM_MANIPULATE + 1},
#ifndef FF7_RETAIL
    {67, 0}, // left behind the table too
#endif
};
// The high nibble of an attack's formula byte picks a script here. The opcodes
// index g_BattleHitFormulaJmpTbl. Opcodes 3 to 5 all call BattleUpperFunc03.
typedef enum {
    HIT_ROLL_PHYSICAL,
    HIT_ROLL_MAGICAL,
    HIT_ROLL_CRITICAL,
    HIT_ROLL_NOP_3,
    HIT_ROLL_NOP_4,
    HIT_ROLL_NOP_5,
    HIT_ROLL_MANIPULATE,
    HIT_ROLL_LEVEL,
} HitRollOpcode;

u8 g_BattleHitFormulaOpcodeStream[30] = {
    /* 0x0 */ HIT_OPCODE_DELIM,
    /* 0x1 */ HIT_ROLL_PHYSICAL, HIT_ROLL_CRITICAL, HIT_OPCODE_DELIM,
    /* 0x2 */ HIT_ROLL_MAGICAL, HIT_OPCODE_DELIM,
    /* 0x3 */ HIT_ROLL_NOP_3, HIT_OPCODE_DELIM,
    /* 0x4 */ HIT_ROLL_NOP_4, HIT_OPCODE_DELIM,
    /* 0x5 */ HIT_ROLL_NOP_5, HIT_OPCODE_DELIM,
    /* 0x6 */ HIT_ROLL_PHYSICAL, HIT_ROLL_CRITICAL, HIT_OPCODE_DELIM,
    /* 0x7 */ HIT_ROLL_MAGICAL, HIT_OPCODE_DELIM,
    /* 0x8 */ HIT_ROLL_LEVEL, HIT_OPCODE_DELIM,
    /* 0x9 */ HIT_ROLL_MANIPULATE, HIT_OPCODE_DELIM,
    /* 0xA */ HIT_ROLL_PHYSICAL, HIT_ROLL_CRITICAL, HIT_OPCODE_DELIM,
    /* 0xB */ HIT_ROLL_PHYSICAL, HIT_OPCODE_DELIM,
    /* 0xC */ HIT_OPCODE_DELIM,
    /* 0xD */ HIT_OPCODE_DELIM,
    /* 0xE */ HIT_OPCODE_DELIM,
    /* 0xF */ HIT_OPCODE_DELIM,
};

// The same high nibble also selects the flags used by BattleSetFormulaAndAttackStat.
u8 g_BattleFormulaModifierFlagsTable[16] = {
    /* 0x0 */ FORMULA_MODIFIER_FORCE_PHYSICAL,
    /* 0x1 */ FORMULA_MODIFIER_FORCE_PHYSICAL,
    /* 0x2 */ FORMULA_MODIFIER_NONE,
    /* 0x3 */ FORMULA_MODIFIER_FORCE_PHYSICAL,
    /* 0x4 */ FORMULA_MODIFIER_NONE,
    /* 0x5 */ FORMULA_MODIFIER_NONE,
    /* 0x6 */ FORMULA_MODIFIER_FORCE_PHYSICAL | FORMULA_MODIFIER_CUSTOM_DMG,
    /* 0x7 */ FORMULA_MODIFIER_CUSTOM_DMG,
    /* 0x8 */ FORMULA_MODIFIER_NONE,
    /* 0x9 */ FORMULA_MODIFIER_NONE,
    /* 0xA */ FORMULA_MODIFIER_FORCE_PHYSICAL | FORMULA_MODIFIER_SPECIAL_EFFECT,
    /* 0xB */ FORMULA_MODIFIER_FORCE_PHYSICAL,
    /* 0xC */ FORMULA_MODIFIER_NONE,
    /* 0xD */ FORMULA_MODIFIER_NONE,
    /* 0xE */ FORMULA_MODIFIER_NONE,
    /* 0xF */ FORMULA_MODIFIER_NONE,
};

// BattleSetFormulaAndAttackStat decodes the low nibble into one of two banks.
// Entries 0x12-0x17 are real no-ops. Unlike a null slot, they still run the
// before and after effects in BattleDmgFormulaRun when power is nonzero.
BattleFormula g_BattleDmgFormulaJmpTbl[32] = {
    /* 0x00 */ BattleSetDamageNone,
    /* 0x01 */ BattleSetDamageAsPhysical,
    /* 0x02 */ BattleSetDamageAsMagical,
    /* 0x03 */ BattleSetDamageFromCurrent,
    /* 0x04 */ BattleSetDamageFromMax,
    /* 0x05 */ BattleSetDamageAsCure,
    /* 0x06 */ BattleSetDamageAsFixed,
    /* 0x07 */ BattleSetDamageAsItem,
    /* 0x08 */ BattleSetDamageAsFullCure,
    /* 0x09 */ BattleSetDamageAsThrow,
    /* 0x0A */ BattleSetDamageAsCoin,
    /* 0x0B-0x0F */ 0, 0, 0, 0, 0,

    /* 0x10 */ BattleSetDamageAsCurrentHp,
    /* 0x11 */ BattleSetDamageAsMaxHpMinusCurrentHp,
    /* 0x12 */ BattleLowerFunc12,
    /* 0x13 */ BattleLowerFunc13,
    /* 0x14 */ BattleLowerFunc14,
    /* 0x15 */ BattleLowerFunc15,
    /* 0x16 */ BattleLowerFunc16,
    /* 0x17 */ BattleLowerFunc17,
    /* 0x18 */ BattleSetDamageAsDice,
    /* 0x19 */ BattleSetDamageAsNumOfEscapes,
    /* 0x1A */ BattleSetDamageAsTargetHpMinusOne,
    /* 0x1B */ BattleSetDamageAsPlayTime,
    /* 0x1C */ BattleSetDamageAsKillCount,
#ifdef AIRE_TAM_STORM_DAMAGE
    /* 0x1D */ BattleSetDamageAsMateriaCount,
#else
    /* 0x1D */ 0,
#endif
    /* 0x1E-0x1F */ 0, 0,
};

// Handler numbers shared by the gain and loss tables. Timer handlers run
// once per changed bit. All other handlers run at most once per unit.
typedef enum {
    ON_STATUS_DEATH = 0,
    ON_STATUS_REVIVE = 1,
    ON_STATUS_SPEED = 2,
    ON_STATUS_REFRESH_MENUS = 3,
    ON_STATUS_DISABLE = 4,
    ON_STATUS_ENABLE = 5,
    ON_STATUS_HP_RATE = 6,
    ON_STATUS_REFLECT = 7,
    ON_STATUS_LOSE_CONTROL = 8,
    // 9 is BattleRestoreBattleActionIfCan. Neither table selects it.
    ON_STATUS_RETURN_CONTROL = 10,
    ON_STATUS_IMPRISONED = 11,
    ON_STATUS_MANIPULATE = 12,
    ON_STATUS_START_TIMER = 13,
    ON_STATUS_CLEAR_TIMER = 14,
    ON_STATUS_SHOW = 15,
    NO_STATUS_HANDLER = 0xFF,
} StatusHandlerId;

void (*g_BattleStatusChangeHandlers[16])() = {
    BattlePostAddDeath, BattlePostRemoveDeath, BattlePostChangeSpeed, BattlePostRefreshMenus,
    BattlePostAddIncapacity, BattlePostRemoveIncapacity, BattleUnitSetHpChangeRate, BattlePostAddReflect,
    BattlePostAddConfuseBerserk, BattleRestoreBattleActionIfCan, BattlePostRemoveConfuseBerserk,
    BattlePostChangeImprisoned, BattlePostChangeManipulate, BattleUnitInitStatusTimer, BattleUnitClearStatusTimer,
    BattlePostShowStatus,
};

// In BattleStatusFlags order. Each row starts at the indicated bit index.
u8 g_BattleStatusGainHandlerIds[32] = {
    /* 0x00 */ ON_STATUS_DEATH, NO_STATUS_HANDLER, ON_STATUS_DISABLE, ON_STATUS_START_TIMER,
    /* 0x04 */ NO_STATUS_HANDLER, NO_STATUS_HANDLER, ON_STATUS_LOSE_CONTROL, ON_STATUS_REFRESH_MENUS,
    /* 0x08 */ ON_STATUS_SPEED, ON_STATUS_SPEED, ON_STATUS_DISABLE, ON_STATUS_REFRESH_MENUS,
    /* 0x0C */ NO_STATUS_HANDLER, ON_STATUS_START_TIMER, ON_STATUS_DISABLE, ON_STATUS_HP_RATE,
    /* 0x10 */ ON_STATUS_START_TIMER, ON_STATUS_START_TIMER, ON_STATUS_REFLECT, NO_STATUS_HANDLER,
    /* 0x14 */ ON_STATUS_START_TIMER, ON_STATUS_START_TIMER, ON_STATUS_MANIPULATE, ON_STATUS_LOSE_CONTROL,
    /* 0x18 */ ON_STATUS_START_TIMER, ON_STATUS_DISABLE, NO_STATUS_HANDLER, ON_STATUS_HP_RATE,
    /* 0x1C */ NO_STATUS_HANDLER, NO_STATUS_HANDLER, NO_STATUS_HANDLER, ON_STATUS_IMPRISONED,
};

u8 g_BattleStatusLossHandlerIds[32] = {
    /* 0x00 */ ON_STATUS_REVIVE, NO_STATUS_HANDLER, ON_STATUS_ENABLE, ON_STATUS_CLEAR_TIMER,
    /* 0x04 */ NO_STATUS_HANDLER, NO_STATUS_HANDLER, ON_STATUS_RETURN_CONTROL, ON_STATUS_REFRESH_MENUS,
    /* 0x08 */ ON_STATUS_SPEED, ON_STATUS_SPEED, ON_STATUS_ENABLE, ON_STATUS_REFRESH_MENUS,
    /* 0x0C */ NO_STATUS_HANDLER, ON_STATUS_CLEAR_TIMER, ON_STATUS_ENABLE, ON_STATUS_HP_RATE,
    /* 0x10 */ ON_STATUS_CLEAR_TIMER, ON_STATUS_CLEAR_TIMER, ON_STATUS_SHOW, NO_STATUS_HANDLER,
    /* 0x14 */ ON_STATUS_CLEAR_TIMER, ON_STATUS_CLEAR_TIMER, ON_STATUS_MANIPULATE, ON_STATUS_RETURN_CONTROL,
    /* 0x18 */ ON_STATUS_CLEAR_TIMER, ON_STATUS_ENABLE, NO_STATUS_HANDLER, ON_STATUS_HP_RATE,
    /* 0x1C */ NO_STATUS_HANDLER, NO_STATUS_HANDLER, NO_STATUS_HANDLER, ON_STATUS_IMPRISONED,
};

// stack header for a pushed constant, by its length in bytes minus one
s32 g_BattleOpcodeConstHeaders[3] = {WIDTH_BYTE, WIDTH_HALF, WIDTH_WORD};
BattleActionEntry g_BattlePendingActions[PENDING_ACTION_CAPACITY];
s32 g_BattlePendingActionReadIdx;
s32 g_BattlePendingActionWriteIdx;
s32 g_BattleBacklogState;
s32 g_BattleBacklogTime;
s32 g_BattleFrameCount;
volatile s32 g_BattleDialogAnswer;
ActiveCharCommandMenu g_BattleOriginalAttackCmd[NUM_PARTY];
ActiveCharCommandMenu g_BattleFallbackAttackCmd[NUM_PARTY];
s32 g_BattleIncomingItemReadIdx;
s32 g_BattleIncomingItemWriteIdx;
s16 g_BattleIncomingItemQueue[ITEM_RETURN_QUEUE_SIZE];
BattleReservedItem g_BattleReservedItems[NUM_ITEM_RESERVATIONS];
s8 g_BattleStringBuffer[2048];
u16 g_BattleStringOffsets[64];
s32 g_BattleStringBufferPos;
s32 g_BattleStringSlot;
BattleCallbackEvent g_BattleCallbackEvent[NUM_EVENT_QUEUES][BATTLE_EVENT_QUEUE_SIZE];
s32 g_BattleEventQueueReadIdx[NUM_EVENT_QUEUES];
s32 g_BattleEventQueueWriteIdx[NUM_EVENT_QUEUES];
s32 g_BattlePassFlags;
BattleTargetMask g_BattlePassTargetMasks[NUM_BATTLE_ACTOR];
BattleTargetMask g_BattleNextPassTargetMasks[NUM_BATTLE_ACTOR];
s8 g_BattleReflectTargets[12];
BattleTargetMask g_BattleReflectedMask; // permanent Reflect already used in this attack
s32 g_BattleHitFormulaOffs[LEN(g_BattleFormulaModifierFlagsTable)];
volatile s32 g_BattleTimerBufferIndex;
s32 g_BattleGlobalTimerAccum[2];
s32 g_BattleVarTimerAccum[2][NUM_BATTLE_ACTOR];
s32 g_BattleConstTimerAccum[2][NUM_BATTLE_ACTOR];
s32 g_BattleVarTimerFrac[NUM_BATTLE_ACTOR];
s32 g_BattleConstTimerFrac[NUM_BATTLE_ACTOR];
s32 g_BattleHpChangeFrac[NUM_BATTLE_ACTOR];
u8* g_BattleScript;
BattleScriptVm* g_BattleScriptVm;
s32 g_BattleScriptActionPriority;
s32 g_BattleScriptArg;
u16 g_BattleTimeStopped;
BattleItemEntry g_BattleItemList[342];
u8 g_BattleItemMenuRowCount;

static s32 BattleSetOrGetBacklogState(s32 state);
static s32 BattleIsSceneBusy(void);
static s32 BattleAskNextSquareRound(void);
static void BattleTurnOrderAdd(s32 unitSlot);

// Frames and turn scheduling
//
// In Wait and Recommended modes, two overlapping turns at command priority
// start the delay that BattleIsTimeStopped checks. Active mode skips this delay.
void BattleUpdateBacklogState(s32 isBusy) {
    s32 state;

    if (g_BattleWork.atbWaitMode != 0) {
        if (isBusy != 0) {
            if (g_BattleWork.currentQueuePriority == PRIORITY_COMMAND) {
                state = BACKLOG_RUNNING;
                if (g_BattleWork.nextOrderToExecute[PRIORITY_COMMAND] !=
                    g_BattleWork.nextOrderToAssign[PRIORITY_COMMAND]) {
                    state = BACKLOG_RUNNING | BACKLOG_WAITING;
                }
                BattleQueueEvent(EVENT_QUEUE_VSYNC, 0, VSYNC_EVENT_SET_BACKLOG, state);
            }
        } else if (BattleSetOrGetBacklogState(-1) != 0) {
            BattleQueueEvent(EVENT_QUEUE_VSYNC, 0, VSYNC_EVENT_SET_BACKLOG, 0);
        }
    }
}

// Plays the queued actions of g_BattleActionQueue and one more frame, the only one if the queue is empty
void BattleRunFrame(void) {
    s32 i;
    s32 unitSlot;

    BattleUpdateBacklogState(g_BattleActionQueueIndex);
    if (g_BattleActionQueueIndex != 0) {
        BattleActionQueueAlloc()->actorSlot = -1;
    }
    SysShowEngineError();
    for (i = 0; i < LEN(g_BattleActionQueue); i++) {
        unitSlot = g_BattleActionQueue[i].actorSlot;
        if (unitSlot == -1) {
            break;
        }
        if (unitSlot >= START_ENEMY && unitSlot < NUM_BATTLE_ACTOR) {
            g_BattleData.actors[unitSlot].idleActionId = g_BattleState.combatant[unitSlot].idleActionId;
        }
    }
    BattleQueue1Execute();
    BattleActionQueueReset();
    for (i = START_ENEMY; i < NUM_BATTLE_ACTOR; i++) {
        g_BattleData.actors[i].idleActionId = g_BattleState.combatant[i].idleActionId;
    }
}

void BattleRunFrameIfActionQueued(void) {
    if (g_BattleActionQueueIndex) {
        BattleRunFrame();
    }
}

static void BattleClearTargetKillFlags(s32 targetSlot) {
    s32 i;

    for (i = 0; i < LEN(g_BattleQueueTargets); i++) {
        BattleQueueTargetEntry* entry = &g_BattleQueueTargets[i];
        if (entry->targetSlot == targetSlot) {
            entry->flags &= ~TARGET_ENTRY_KILL;
        }
    }
}

static void BattleReplaceTargetHurtAnim(s32 targetSlot, s32 oldAnim, s32 newAnim, s32 killOnly) {
    s32 i = 0;

    for (; i < LEN(g_BattleQueueTargets); i++) {
        BattleQueueTargetEntry* entry = &g_BattleQueueTargets[i];
        if (entry->targetSlot != targetSlot || entry->hurtAnimId != oldAnim) {
            continue;
        }
        if (killOnly != 1 || (entry->flags & TARGET_ENTRY_KILL)) {
            entry->hurtAnimId = newAnim;
        }
    }
}

// Shows a party member's HP and MP as they were right after the hit
void BattleCommitImpactHpMp(s32 targetIndex, s16 index) {
    u32 targetSlot;

    if (index < 0) {
        return;
    }

    targetSlot = g_BattleImpacts[index].targetSlot;
    if (targetSlot >= NUM_PARTY) {
        return;
    }

    if (g_BattleState.combatant[targetSlot].maxHP >= g_BattleImpacts[index].currentHp) {
        g_BattleWork.turn[targetSlot].prevHP = g_BattleImpacts[index].currentHp;
    }

    if (g_BattleState.combatant[targetSlot].maxMP >= g_BattleImpacts[index].currentMp) {
        g_BattleWork.turn[targetSlot].prevMP = g_BattleImpacts[index].currentMp;
    }
}

// Ends a round of the Battle Square: picks a random scene for the next one, saves the party's HP and MP, and then
// asks the player whether to go on. Returns 0xFFFF if there is no scene, after the eighth round or if the player stops
s32 BattleSquareSelectNextScene(void) {
    u16 result = 0xFFFF;
    s32 mask = 0;
    s32 type;
    s32 next;
    s32 i;
    s32 j;

    for (i = 0; i < LEN(g_BattleData.activeEncounter.setup.battleSquareSceneIDs); i++) {
        if (g_BattleData.activeEncounter.setup.battleSquareSceneIDs[i] != 0xFFFF) {
            mask |= 1 << i;
        }
    }

    if (!mask) {
        return result;
    }

    SysLoadYamadaFile(BATTLE_CO, (void*)BATTLE_LOAD_ADDR, NULL);
    SystemCdWaitCallback(BattleRunFrame);
    SysGzipSetDataBlock((u8*)BATTLE_LOAD_ADDR);

    while ((type = SysGzipGetType()) != 0xFFFF) {
        u8* dst = (u8*)(BATTLE_UNPACK_ADDR + type * 0x8000);
        SysGzipPackDecompressNextBlock(dst);

        if (type == 1) {
            SysLoadUncompressImg(dst);
        }
    }

    next = SysGetHighestBitNumber(SysSelectRandomBit(mask));

    for (i = 0; i < NUM_PARTY; i++) {
        s32 id = Savemap.partyID[i];

        for (j = 0; j < NUM_CHARACTERS; j++) {
            if (Savemap.party[j].char_id == id) {
                Savemap.party[j].curHP = g_BattleState.combatant[i].curHP;
                Savemap.party[j].curMP = g_BattleState.combatant[i].curMP;
                break;
            }
        }
    }

    g_BattleData.squareRoundsWon++;
    if (g_BattleData.squareRoundsWon < 8) {
        if (BattleAskNextSquareRound()) {
            result = g_BattleData.activeEncounter.setup.battleSquareSceneIDs[next];
        } else {
            g_BattleState.cycleFlags |= BATTLE_END_ESCAPED;
        }
    }
    return result;
}

// Returns the state when called with a negative number
static s32 BattleSetOrGetBacklogState(s32 state) {
    if (state >= 0) {
        g_BattleBacklogState = state;
        g_BattleBacklogTime = 0;
        return 0;
    }
    return g_BattleBacklogState;
}

static s32 BattleIsTimeStopped(void) {
    s32 isStopped = 0;
    if (g_BattleBacklogState == (BACKLOG_RUNNING | BACKLOG_WAITING)) {
        g_BattleBacklogTime += g_BattleWork.battleSpeed;
    }
    if (g_BattleWork.atbWaitMode == 2) { // Wait
        switch (g_BattleMenuModalWidgetId) {
        case WIDGET_STATUS:
        case WIDGET_ENEMY_SKILL:
        case WIDGET_ITEM:
        case WIDGET_MAGIC:
        case WIDGET_SUMMON:
        case 8: // a widget that is not used
        case WIDGET_LIMIT:
        case WIDGET_CAIT_SITH_SLOTS:
        case WIDGET_TIFA_SLOTS:
            isStopped = 1;
            break;
        }
    }
    isStopped |= BattleIsSceneBusy();
    isStopped |= (g_BattleState.setupFlags & (BATTLE_MODE_STOP_TIME | BATTLE_MODE_PAUSED)) ? 1 : 0;
    if (g_BattleBacklogTime > 0x4000) {
        isStopped = 1;
    }
    return isStopped;
}

void BattleVSyncUpdate(void) {
    const u16 escapePadKeys = PAD_L1 | PAD_R1;
    u16 padKeys = g_Pad0Keys;
    s32 i;

    BattleProcessEventQueue(EVENT_QUEUE_VSYNC);
    g_BattleTimeStopped |= 1;

    if (!BattleIsTimeStopped()) {
        g_BattleTimeStopped &= ~1;

        if (g_BattleWork.escapeCounter1 && g_BattleWork.escapeCounter1 == g_BattleWork.escapeCounter2) {
            if ((padKeys & escapePadKeys) == escapePadKeys) {
                g_BattleWork.escapeHoldTicks++;
            }

            g_BattleWork.escapeTicks++;
            g_BattleWork.escapeSubCounter += g_BattleWork.battleSpeed;

            // Each time the counter exceeds 8192, if L1+R1 were held for more than half the
            // ticks, lower escapeCounter1 (25% chance unless preemptive/side attack)
            if (g_BattleWork.escapeSubCounter > 0x2000) {
                g_BattleWork.escapeSubCounter -= 0x2000;

                if (g_BattleWork.escapeTicks < g_BattleWork.escapeHoldTicks * 2 &&
                    (g_BattleWork.frameRnd < 0x4000 || g_BattleWork.encounterType == SETUP_PREEMPTIVE ||
                     g_BattleWork.encounterType == SETUP_SIDE_ATTACK)) {
                    g_BattleWork.escapeCounter1--;
                }

                g_BattleWork.escapeTicks = 0;
                g_BattleWork.escapeHoldTicks = 0;
            }
        }

        BattleAdvanceTimers();

        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            // Only units that can act fill their gauge: present party members and AI-controlled enemies
            s32 atbFillMask =
                (g_BattleData.unitPresentMask | ENEMY_TEAM_MASK) & (g_BattleData.aiControlledMask | PARTY_TEAM_MASK);
            BattleTurnWork* turnWork;
            s32 atbIncrement;
            s32 atbGauge;

            if (!((atbFillMask >> i) & 1)) {
                continue;
            }

            turnWork = &g_BattleWork.turn[i];
            atbIncrement = turnWork->atbIncrement;
            atbGauge = turnWork->atbGauge;
            if (atbGauge == ATB_FULL) {
                continue;
            }

            if (turnWork->limitSpeedFlag & 1) {
                atbIncrement *= 4;
            }

            if ((g_BattleWork.manipulatedUnitMask >> i) & 1) {
                atbIncrement = 0;
            }

            atbGauge += atbIncrement;
            if (atbGauge > ATB_FULL) {
                atbGauge = ATB_FULL;
            }

            turnWork->atbGauge = atbGauge;
            if (atbGauge != ATB_FULL) {
                continue;
            }

            // A party member with UNIT_AI_CONTROLLED set will also meet this condition
            if (i >= NUM_PARTY || (g_BattleState.combatant[i].stateFlags & UNIT_AI_CONTROLLED)) {
                BattleQueuePendingAction(i, CMD_DEFERRED, 0, 0);
            } else if ((g_BattleWork.disabledUnitMask >> i) & 1) {
                BattleQueuePendingAction(i, BattleGetAttackCommandId(i), 0, 0);
            } else {
                BattleTurnOrderAdd(i);
                g_BattleWork.activeUnitCmdMask |= 1 << i;
            }

            turnWork->limitSpeedFlag &= ~1;
            g_BattleBacklogState |= BACKLOG_WAITING;
        }
    }

    BattleUpdatePartyGauges();

    for (i = 0; i < NUM_PARTY; i++) {
        ActiveCharacterData* charData = &g_ActiveCharacters[i];
        s32 targetGauge = g_BattleWork.party[i].limitBarUI;
        s32 curGauge = charData->limitGauge >> 8;

        // In the final duel the Limit gauge fills by itself
        if (g_BattleState.setupFlags & BATTLE_MODE_LIMIT_ONLY) {
            targetGauge = (g_BattleFrameCount * LIMIT_GAUGE_FULL) / g_BattleState.setupParam;
            if (targetGauge > LIMIT_GAUGE_FULL) {
                targetGauge = LIMIT_GAUGE_FULL;
            }
        }

        if (curGauge >= targetGauge) {
            continue;
        }

        curGauge += 4;
        if (curGauge > targetGauge) {
            curGauge = targetGauge;
        }

        if (curGauge == LIMIT_GAUGE_FULL) {
            BattleEnableLimitToPlayerWithSpeed(i);
            BattleQueueEvent(EVENT_QUEUE_FRAME, i, FRAME_EVENT_LIMIT_BREAK_TEXT, 0);
        }

        charData->limitGauge = curGauge << 8;
    }

    for (i = 0; i < NUM_PARTY; i++) {
        g_ActiveCharacters[i].atbGauge = g_BattleWork.turn[i].atbGauge;
    }

    BattleProcessIncomingItems();
}

// Each priority has its own wrapping byte counter. The table can reuse
// any free slot. When full, it drops the action without issuing an order.
static void BattleScheduleAction(BattleActionEntry* action) {
    s32 priority;
    s32 slot;

    priority = action->priority;
    for (slot = 0; slot < LEN(g_BattleWork.actionQueue); slot++) {
        if (g_BattleWork.actionQueue[slot].priority == PRIORITY_EMPTY) {
            action->orderInPriority = g_BattleWork.nextOrderToAssign[priority];
            g_BattleWork.actionQueue[slot] = *action;
            g_BattleWork.nextOrderToAssign[priority]++;
            g_BattleWork.pendingActionPriority = priority;
            // Defend starts here. Reactions and counters leave the stance alone.
            if (action->priority >= PRIORITY_AI) {
                g_BattleState.combatant[action->unitSlot].stateFlags &= ~UNIT_DEFENDING;
                if ((action->cmdIndex & CMD_INDEX_MASK) == CMD_DEFEND) {
                    g_BattleState.combatant[action->unitSlot].stateFlags |= UNIT_DEFENDING;
                }
            }
            return;
        }
    }
}

// Bypass the pending ring. Dispatch still waits for this priority and order.
void BattleQueueImmediateAction(s32 unitSlot, s32 priority, s32 cmdIndex, s32 attackIndex, s32 targetMask) {
    BattleActionEntry battleAction;

    battleAction.unitSlot = unitSlot;
    battleAction.priority = priority;
    battleAction.cmdIndex = cmdIndex;
    battleAction.attackIndex = attackIndex;
    battleAction.targetMask = targetMask;
    BattleScheduleAction(&battleAction);
}

static s32 BattleAddMessageToStringBuffer(u8* src, u16* args);
static s32 BattleUnitGetPendingConstTicks(s32 unitSlot);
static s32 BattleUnitGetManipulatorSlot(s32 unitSlot);
static void BattleTurnOrderRemove(s32 unitSlot);
static void BattleAddUnitReservedItem(s16 unitSlot, s16 itemId);

// Per-frame battle update, called from BattleUpdateRender
void BattleFrameUpdate(void) {
    const u16 escapePadKeys = PAD_L1 | PAD_R1;
    s32 isEscaping = (g_Pad0Keys & escapePadKeys) == escapePadKeys;
    s32 stopMask = 0;
    s32 errorCode = g_EngineErrorCode;
    s32 i;

    g_BattleFrameCount += 1;

    // Shows the engine error in the battle banner
    if (errorCode >= 0x100) {
        u16 msgArgs[2];
        s32 textId = g_EngineErrorTimer++ / 32 % 3 + BATTLE_TEXT_DATA_ERROR_START;
        s32 strId;

        msgArgs[0] = g_BattleSceneID;
        msgArgs[1] = (u8)errorCode;

        strId = BATTLE_STRING(BattleAddMessageToStringBuffer(SysGetKernBattleTextPtr(textId), msgArgs));
        BattleBannerSetMessage(strId);
        return;
    }

    g_BattleWork.frameRnd = SysRandomTwoBytes();
    BattleProcessEventQueue(EVENT_QUEUE_FRAME);

    // Players whose ATB gauge isn't increasing (stop, sleep, paralyze, etc)
    for (i = 0; i < NUM_PARTY; i++) {
        s32 mask = 1 << i;
        if ((g_BattleState.playerUnitMask & mask) && !g_BattleWork.turn[i].atbIncrement) {
            stopMask |= mask;
        }
    }

    if (!g_BattleState.cycleFlags && isEscaping) {
        if (!(g_BattleData.flags & EVENT_BATTLE_NO_ESCAPE) && (stopMask != g_BattleState.playerUnitMask) &&
            g_BattleData.pincerClearedSide < 2) {
            if ((g_BattleWork.escapeCounter2 != g_BattleWork.escapeCounter1) && !g_BattleWork.escapeCounter1) {
                g_BattleState.cycleFlags |= BATTLE_END_ESCAPED;
                for (i = 0; i < NUM_PARTY; i++) {
                    g_BattleState.combatant[i].idleActionOverride = IDLE_ESCAPING;
                }
            }
            g_BattleWork.escapeCounter2 = g_BattleWork.escapeCounter1;
        } else {
            BattleBannerSetMessage(BATTLE_TEXT_CANNOT_ESCAPE);
        }
    }

    if (g_BattleWork.bannerFramesLeft) {
        BattleBannerSetMessage(g_BattleWork.bannerStringId);
        g_BattleWork.bannerFramesLeft--;
    }

    // Advance the ring even if the schedule has no free slot.
    while (g_BattlePendingActionReadIdx != g_BattlePendingActionWriteIdx) {
        BattleScheduleAction(&g_BattlePendingActions[g_BattlePendingActionReadIdx]);
        g_BattlePendingActionReadIdx++;
        g_BattlePendingActionReadIdx &= LEN(g_BattlePendingActions) - 1;
    }

    // Set the idle action if the player unit is dead, low on HP, suffering a status effect, or attempting to flee
    for (i = 0; i < NUM_PARTY; i++) {
        ActiveCharacterData* charData = &g_ActiveCharacters[i];
        BattleUnit* unit = &g_BattleState.combatant[i];
        u8 idleActionId = unit->idleActionOverride;
        s32 isLowHp = charData->hp * 4;

        // below 25% HP
        isLowHp = isLowHp < charData->maxHp;

        if (g_BattleData.actors[i].displayStatus & STATUS_DEATH) {
            idleActionId = IDLE_DEAD;
        } else if (!g_BattleState.cycleFlags && !idleActionId) {
            const s32 statusMask = STATUS_SLEEP | STATUS_POISON | STATUS_SILENCE | STATUS_D_SENTENCE |
                                   STATUS_PARALYSIS | STATUS_DARKNESS | STATUS_DUAL_DRAIN;

            if (isLowHp || g_BattleData.actors[i].displayStatus & statusMask) {
                idleActionId = IDLE_WEAK;
            }

            if (isEscaping && !((stopMask >> i) & 1)) {
                idleActionId = IDLE_ESCAPING;
            }
        }

        unit->idleActionId = idleActionId;
    }

    // Remaining Death Sentence and Slow-numb counts, 0xFF when the status isn't active
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        BattleTurnWork* turnWork = &g_BattleWork.turn[i];
        s32 constTicks = 0xFF;

        if (g_BattleData.actors[i].displayStatus & STATUS_D_SENTENCE) {
#ifdef KEEP_DEATH_SENTENCE_TIMER_UNSET
            constTicks = turnWork->statusTimers[TIMER_D_SENTENCE];
            if (constTicks != 0xFF) {
                constTicks -= BattleUnitGetPendingConstTicks(i);
            }
#else
            constTicks = turnWork->statusTimers[TIMER_D_SENTENCE] - BattleUnitGetPendingConstTicks(i);
#endif
            if (constTicks < 0) {
                constTicks = 0;
            }
        }
        g_BattleData.actors[i].deathSentenceCount = constTicks;

        constTicks = 0xFF;
        if (g_BattleData.actors[i].displayStatus & STATUS_SLOW_NUMB) {
            constTicks = turnWork->statusTimers[TIMER_SLOW_NUMB] - BattleUnitGetPendingConstTicks(i);
            if (constTicks < 0) {
                constTicks = 0;
            }
        }
        g_BattleData.actors[i].slowNumbCount = constTicks;
    }

    for (i = 0; i < NUM_PARTY; i++) {
        g_BattleData.actors[i].idleActionId = g_BattleState.combatant[i].idleActionId;
    }
}

// Pending actions go into a global queue and are drained once a frame in BattleFrameUpdate
void BattleQueuePendingAction(s16 unitSlot, s16 cmdIndex, s16 attackIndex, u16 targetMask) {
    BattleActionEntry* entry;

    if (g_BattlePendingActionReadIdx == ((g_BattlePendingActionWriteIdx + 1) & (LEN(g_BattlePendingActions) - 1))) {
        return;
    }

    if (HostTestAction(&cmdIndex, &attackIndex)) {
        s32 i;

        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            g_BattleState.combatant[i].curHP = g_BattleState.combatant[i].maxHP;
            g_BattleState.combatant[i].curMP = g_BattleState.combatant[i].maxMP;
        }
    }
    entry = &g_BattlePendingActions[g_BattlePendingActionWriteIdx];
    entry->priority = (cmdIndex == CMD_LIMIT) ? PRIORITY_LIMIT : PRIORITY_COMMAND;
    entry->unitSlot = unitSlot;
    entry->cmdIndex = cmdIndex;
    entry->attackIndex = attackIndex;
    entry->targetMask = targetMask;

    // Item commands reserve what the menu already removed, in case the action is canceled.
    switch (cmdIndex) {
    case CMD_THROW:
    case CMD_ITEM:
    case CMD_W_ITEM:
        BattleAddUnitReservedItem(unitSlot, attackIndex);
        break;
    }

    BattleTurnOrderRemove(BattleUnitGetManipulatorSlot(unitSlot));
    g_BattleWork.activeUnitCmdMask &= ~(1 << unitSlot);
    g_BattleWork.turnReadyUnitMask |= 1 << unitSlot;
    g_BattlePendingActionWriteIdx = (g_BattlePendingActionWriteIdx + 1) & (LEN(g_BattlePendingActions) - 1);
}

void BattleInitTurnWorkHPMP(void) {
    s32 i;

    for (i = 0; i < LEN(g_BattleWork.turn); i++) {
        g_BattleWork.turn[i].prevHP = g_BattleState.combatant[i].curHP;
        g_BattleWork.turn[i].prevMP = g_BattleState.combatant[i].curMP;
    }
}

// The party member who manipulates unitSlot, or unitSlot itself if nobody does
static s32 BattleUnitGetManipulatorSlot(s32 unitSlot) {
    s32 i;

    if (unitSlot >= START_ENEMY && ((g_BattleWork.manipulatedUnitMask >> unitSlot) & 1)) {
        for (i = 0; i < LEN(g_BattleWork.party); i++) {
            if (g_BattleWork.party[i].manipulatedSlot == unitSlot) {
                unitSlot = i;
                break;
            }
        }
    }
    return unitSlot;
}

void BattleUpdateUnitMasks(void) {
    u16 targetableActors = 0;
    s16 coveredEnemies = 0;
    u16 aiControlledActors = 0;
    u16 petrifiedActors = 0;
    u16 downedActors = 0;
    s32 frontCoverFlags;
    s32 enemyFrontRow;
    s32 i;
    s32 j;
    s32 k;
    s32 actorMask;
    u16 enemyMask;
    u32 stateFlags;
    s32 status;
    u16 row;

    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        actorMask = 1 << i;
        stateFlags = g_BattleState.combatant[i].stateFlags;
        status = g_BattleState.combatant[i].status;

        if (stateFlags & UNIT_TARGETABLE) {
            targetableActors |= actorMask;
        }
        if (stateFlags & UNIT_AI_CONTROLLED) {
            aiControlledActors |= actorMask;
        }
        if (status & STATUS_PETRIFY) {
            petrifiedActors |= actorMask;
        }
        if (status & STATUS_DEATH) {
            downedActors |= actorMask;
        }
        if (status & STATUS_IMPRISONED &&
            (g_BattleWork.imprisonedType == IMPRISONED_STOP || g_BattleWork.imprisonedType == IMPRISONED_STOP_POSE)) {
            downedActors |= actorMask;
        }
    }

    enemyFrontRow = 0xFFFF;
    g_BattleWork.petrifiedMask = petrifiedActors;
    g_BattleData.targetableMask = targetableActors;
    g_BattleData.aiControlledMask = aiControlledActors;
    g_BattleData.downedActors = downedActors;

    for (j = 0; j < NUM_ENEMY; j++) {
        frontCoverFlags = 0;
        enemyMask = 1 << (j + START_ENEMY);
        if (targetableActors & enemyMask) {
            row = g_BattleState.combatant[j + START_ENEMY].formationRow;
            g_BattleState.combatant[j + START_ENEMY].stateFlags &= ~(UNIT_BEHIND_COVER | UNIT_BACK_ROW);
            for (k = 0; k < NUM_ENEMY; k++) {
                if (((targetableActors >> (k + START_ENEMY)) & 1) &&
                    g_BattleState.combatant[k + START_ENEMY].formationRow < row) {
                    frontCoverFlags |= g_BattleData.activeEncounter.formation[k].coverFlags;
                }
            }

            if (g_BattleData.activeEncounter.formation[j].coverFlags & frontCoverFlags) {
                coveredEnemies |= enemyMask;
                g_BattleState.combatant[j + START_ENEMY].stateFlags |= UNIT_BEHIND_COVER;
            }

            if (row < enemyFrontRow) {
                enemyFrontRow = row;
            }
        }
    }

    for (i = 0; i < NUM_ENEMY; i++) {
        if ((targetableActors >> (i + START_ENEMY)) & 1 &&
            g_BattleState.combatant[i + START_ENEMY].formationRow != enemyFrontRow) {
            g_BattleState.combatant[i + START_ENEMY].stateFlags |= UNIT_BACK_ROW;
        }
    }

    g_BattleData.shortRangeTargetMask = targetableActors ^ coveredEnemies;
    g_BattleData.longRangeTargetMask = targetableActors;
    actorMask = g_BattleState.presentMask &
                ((~downedActors & ALLY_TEAM_MASK) | ((aiControlledActors | targetableActors) & ENEMY_TEAM_MASK));
    g_BattleData.unitPresentMask = actorMask;

    if (g_BattleWork.encounterType == SETUP_PINCER) {
        actorMask &= ENEMY_TEAM_MASK;
        // Zones 0 and 2 are the two sides
        for (i = 0; i < 2; i++) {
            if (!(actorMask & g_BattleData.unitZoneMask[i * 2])) {
                break;
            }
        }
        g_BattleData.pincerClearedSide = i;
    }
}

void BattleAnswerDialog(s32 isYes) { g_BattleDialogAnswer = isYes ? DIALOG_YES : DIALOG_NO; }

// Asks whether to go on in the Battle Square. Returns 1 for yes
static s32 BattleAskNextSquareRound(void) {
    s32 isYes;
    s32 i;

    isYes = 0;
    g_BattleDialogAnswer = 0;
    g_BattleState.setupFlags |= BATTLE_MODE_PAUSED;
    for (i = 0; i < NUM_PARTY; i++) {
        BattleQueueEvent(EVENT_QUEUE_VSYNC, i, VSYNC_EVENT_CLOSE_MENU, 0);
    }
    for (i = 0; i < 4; i++) {
        BattleRunFrame();
    }
    g_BattleMenuModalWidgetId = WIDGET_HANDICAP;
    BattleMenuWidgetOpen(-1, -1, WIDGET_HANDICAP);
    while (g_BattleDialogAnswer == 0) {
        BattleRunFrame();
    }
    if (g_BattleDialogAnswer & DIALOG_CONFIRMED) {
        BattleHandicapApply();
        isYes = 1;
    }
    return isYes;
}

// Asks whether to leave the fight to the other party. Returns 1 for yes
s32 BattleAskOtherParty(void) {
    s32 isYes;
    s32 i;

    isYes = 0;
    g_BattleDialogAnswer = 0;
    g_BattleState.setupFlags |= BATTLE_MODE_PAUSED;
    for (i = 0; i < NUM_PARTY; i++) {
        BattleQueueEvent(EVENT_QUEUE_VSYNC, i, VSYNC_EVENT_CLOSE_MENU, 0);
    }
    for (i = 0; i < 4; i++) {
        BattleRunFrame();
    }
    g_BattleMenuModalWidgetId = WIDGET_OTHER_PARTY_PROMPT;
    BattleMenuWidgetOpen(-1, -1, WIDGET_OTHER_PARTY_PROMPT);
    while (g_BattleDialogAnswer == 0) {
        BattleRunFrame();
    }
    g_BattleState.setupFlags &= ~BATTLE_MODE_PAUSED;
    for (i = 0; i < NUM_PARTY; i++) {
        BattleQueueEvent(EVENT_QUEUE_VSYNC, i, VSYNC_EVENT_CHECK_TURN, 0);
    }
    if (g_BattleDialogAnswer & DIALOG_CONFIRMED) {
        isYes = 1;
    }
    return isYes;
}

static s32 BattleIsSceneBusy(void) {
    s32 isBusy;

    isBusy = 1;
    if (g_BattlePhase >= BATTLE_PHASE_RUNNING && g_BattlePhase <= BATTLE_PHASE_ENDED &&
        !(g_BattleWaitFlags & BATTLE_WAIT_SCRIPT)) {
        if (g_BattleMenuLocked) {
            isBusy = 1;
        } else {
            isBusy = 0;
        }
    }
    return isBusy;
}

void BattleGiveApToEquippedMateria(s16 partyId, u16 ap) { SysGiveApToEquippedMateria(partyId, ap); }

// Waits until the messages on the screen are gone
void BattleActionWaitMessages(void) {
    while (g_BattleWaitFlags & BATTLE_WAIT_MESSAGE) {
        BattleQueue1Execute();
    }
}

u8 BattleSetModelRootBone(s32 unitSlot, s32 boneIndex) {
    if (boneIndex != -1) {
        g_BattleModels[unitSlot].boneIndices[0] = boneIndex;
    }
    return g_BattleModels[unitSlot].boneIndices[0];
}

void BattleUnusedNop(void) {}

// Party commands and the order in which the player gets control of ready units

void BattleInitCharCmdState(s32 unitSlot) {
    g_BattleOriginalAttackCmd[unitSlot] = g_ActiveCharacters[unitSlot].commandMenu[0];
    g_BattleFallbackAttackCmd[unitSlot] = g_BattleOriginalAttackCmd[unitSlot];

    g_BattleFallbackAttackCmd[unitSlot].id = CMD_ATTACK;
    g_BattleFallbackAttackCmd[unitSlot].initialCursorAction =
        g_BattleWork.turn[unitSlot].miscFlags & BATTLE_MISC_LONG_RANGE ? CURSOR_ACTION_TARGET
                                                                       : CURSOR_ACTION_TARGET_IN_REACH;
    g_BattleFallbackAttackCmd[unitSlot].targetFlags = g_BattleWork.setup[unitSlot].targetFlags;
}

s32 BattleGetAttackCommandId(s32 unitSlot) { return g_BattleOriginalAttackCmd[unitSlot].id; }

// The enemy that unitSlot manipulates, or unitSlot itself if there is none
static s32 BattleUnitGetManipulatedSlot(s32 unitSlot) {
    s32 manipulatedSlot;

    if (unitSlot < NUM_PARTY) {
        manipulatedSlot = g_BattleWork.party[unitSlot].manipulatedSlot;
        if ((manipulatedSlot >= START_ENEMY) && ((g_BattleWork.manipulatedUnitMask >> manipulatedSlot) & 1)) {
            unitSlot = manipulatedSlot;
        }
    }
    return unitSlot;
}

static void BattleTurnOrderAdd(s32 unitSlot) {
    u32 i;

    if (g_BattleState.cycleFlags) {
        return;
    }
    for (i = 0; i < LEN(g_BattleTurnOrder); i++) {
        if (g_BattleTurnOrder[i] == unitSlot) {
            return;
        }
        if (g_BattleTurnOrder[i] == 0xFF) {
            g_BattleTurnOrder[i] = unitSlot;
            return;
        }
    }
}

static void BattleTurnOrderRemove(s32 unitSlot) {
    u32 i;

    for (i = 0; i < LEN(g_BattleTurnOrder); i++) {
        if (g_BattleTurnOrder[i] == unitSlot) {
            for (; i < LEN(g_BattleTurnOrder) - 1; i++) {
                g_BattleTurnOrder[i] = g_BattleTurnOrder[i + 1];
                if (g_BattleTurnOrder[i] == 0xFF) {
                    break;
                }
            }
            return;
        }
    }
}

s16 BattleTurnOrderGetFirst(void) {
    s32 first;
    s32 unitSlot;

    unitSlot = -1;
    first = g_BattleTurnOrder[0];
    if (first != 0xFF) {
        first = -1; // never read, but the code differs without it
        unitSlot = BattleUnitGetManipulatedSlot(g_BattleTurnOrder[0]);
    }
    return unitSlot;
}

void BattleTurnOrderPass(void) {
    u8 unitSlot = g_BattleTurnOrder[0];
    if (unitSlot != 0xFF) {
        BattleTurnOrderRemove(unitSlot);
        BattleTurnOrderAdd(unitSlot);
    }
}

void BattleEnableLimitToPlayerWithSpeed(s32 unitSlot) {
    if (g_BattleWork.party[unitSlot].limitLevel != LIMIT_LEVEL_DISABLED) {
        g_BattleData.limitReadyMask |= (1 << unitSlot);
        g_BattleWork.turn[unitSlot].limitSpeedFlag |= 1;
        g_BattleWork.turn[unitSlot].menuListFlags |= MENU_LIST_DIRTY_COMMAND;
    }
}

static void BattleDisableLimitSpeed(s32 unitSlot) {
    g_BattleWork.turn[unitSlot].limitSpeedFlag &= ~1;
    g_BattleWork.turn[unitSlot].menuListFlags |= MENU_LIST_DIRTY_COMMAND;
}

static s32 BattleRefreshMagicMenu(s32 unitSlot, u32 status, s32 first, s32 count);
static void BattleRefreshCmdMenu(s32 unitSlot, u32 status);

static inline void BattleRefreshSpellList(s32 unitSlot, u32 status, u8 flags, s32 disabledBit, s32 first, s32 count) {
    g_BattleWork.turn[unitSlot].menuListFlags = flags & ~disabledBit;
    if (BattleRefreshMagicMenu(unitSlot, status, first, count)) {
        g_BattleWork.turn[unitSlot].menuListFlags |= disabledBit;
    }
}

// The command window asks each submenu for its cached availability.
// Clear this list's dirty bit before refreshing the lists it depends on.
void BattleRefreshMenu(s32 unitSlot, s32 menuType) {
    u8 menuListFlags;
    u32 status;

    if (unitSlot >= NUM_PARTY) {
        return;
    }

    menuListFlags = g_BattleWork.turn[unitSlot].menuListFlags;
    if (!((menuListFlags >> menuType) & 1)) {
        return;
    }

    status = g_BattleData.actors[unitSlot].status;
    menuListFlags &= ~(1 << menuType);
    g_BattleWork.turn[unitSlot].menuListFlags = menuListFlags;

    switch (menuType) {
    case MENU_LIST_COMMAND:
        BattleRefreshCmdMenu(unitSlot, status);
        break;

    case MENU_LIST_MAGIC:
        BattleRefreshSpellList(unitSlot, status, menuListFlags, MENU_LIST_DISABLED_MAGIC, MAGIC_START, NUM_MAGICS);
        break;

    case MENU_LIST_SUMMON:
        BattleRefreshSpellList(unitSlot, status, menuListFlags, MENU_LIST_DISABLED_SUMMON, SUMMON_START, NUM_SUMMONS);
        break;

    case MENU_LIST_ENEMY_SKILL:
        BattleRefreshSpellList(unitSlot, status, menuListFlags, MENU_LIST_DISABLED_ENEMY_SKILL, ENEMY_SKILL_START,
                               NUM_ENEMY_SKILLS);
        break;
    }
}

// Refreshes the menu option flags for a range of magic.
// Returns 1 if none can be cast (menu option is disabled).
static s32 BattleRefreshMagicMenu(s32 unitSlot, u32 status, s32 first, s32 count) {
    // The menu uses the last MP update. BattleCheckActionBlocked charges live MP later.
    s32 displayedMp = g_BattleWork.turn[unitSlot].prevMP;
    MagicRecord* magic = &g_ActiveCharacters[unitSlot].enabledMagic[first];
    s32 noneCastable = 1;
    s32 isNotSilenced = !(status & STATUS_SILENCE);
    s32 isNotFrog = !(status & STATUS_FROG);
    s32 i;

    for (i = 0; i < count; i++) {
        s32 optionFlags = MENU_OPTION_DISABLED;

        if (magic[i].id != MAGIC_NONE) {
            // Spell IDs are relative to the list, even after sorting.
            s32 attackId = magic[i].id + first;
            s32 targetFlags = g_AttackTable[attackId].targetFlags;
            s32 summonDepleted = 0;

            // For magic, allAttacksLeft counts multi-target uses. For summons
            // it counts casts. Enemy skills have neither restriction.
            if (attackId < MAGIC_END) {
                if (targetFlags & TARGET_TOGGLE_MULTIPLE) {
                    if (magic[i].allAttacksLeft == 0 && magic[i].quadraAttacksLeft == 0) {
                        targetFlags &= ~(TARGET_MULTIPLE_DEFAULT | TARGET_TOGGLE_MULTIPLE);
                    }
                    if (targetFlags & TARGET_TOGGLE_MULTIPLE) {
                        optionFlags |= MENU_OPTION_MULTI_TARGET;
                    }
                }
                // Quadra forces multiple targets even without a remaining All use.
                if (magic[i].quadraAttacksLeft) {
                    optionFlags |= MENU_OPTION_MULTI_TARGET;
                    targetFlags &= ~TARGET_TOGGLE_MULTIPLE;
                    targetFlags |= TARGET_MULTIPLE_DEFAULT;
                }
            } else if (attackId < SUMMON_END && magic[i].allAttacksLeft == 0) {
                summonDepleted = 1;
            }

            magic[i].targetFlags = targetFlags;

            // Frogs can still cast Toad
            if (displayedMp >= magic[i].mpCost && !summonDepleted && isNotSilenced &&
                (isNotFrog || attackId == ATTACK_ID_TOAD)) {
                optionFlags &= ~MENU_OPTION_DISABLED;
                noneCastable = 0;
            }
        }

        magic[i].menuOptionFlags = optionFlags;
    }

    return noneCastable;
}

// The first slot alternates between Limit, the equipped attack and the
// fallback attack. Limit-only battles override Frog here.
static void BattleRefreshCmdMenu(s32 unitSlot, u32 status) {
    ActiveCharCommandMenu* cmd = &g_ActiveCharacters[unitSlot].commandMenu[0];
    s32 isFrog;
    s32 i;

    const s32 multipleTargetMask = TARGET_MULTIPLE_DEFAULT | TARGET_TOGGLE_MULTIPLE;

    cmd->menuOptionFlags = MENU_OPTION_NONE;
    isFrog = (status & STATUS_FROG) != 0;

    if ((g_BattleData.limitReadyMask & (1 << unitSlot) && !isFrog) ||
        g_BattleState.setupFlags & BATTLE_MODE_LIMIT_ONLY) {
        cmd->id = CMD_LIMIT;
        cmd->initialCursorAction = g_BattleCommandTable[CMD_LIMIT].initialCursorAction;
        cmd->targetFlags = g_BattleCommandTable[CMD_LIMIT].targetFlags;
        cmd->materiaEffectFlags = 0;
    } else if (cmd->allCount && !isFrog) {
        cmd->id = g_BattleOriginalAttackCmd[unitSlot].id;
        cmd->initialCursorAction = g_BattleOriginalAttackCmd[unitSlot].initialCursorAction;
        cmd->targetFlags = g_BattleOriginalAttackCmd[unitSlot].targetFlags;
        cmd->materiaEffectFlags = g_BattleOriginalAttackCmd[unitSlot].materiaEffectFlags;
    } else {
        cmd->id = g_BattleFallbackAttackCmd[unitSlot].id;
        cmd->initialCursorAction = g_BattleFallbackAttackCmd[unitSlot].initialCursorAction;
        cmd->targetFlags = g_BattleFallbackAttackCmd[unitSlot].targetFlags;
        cmd->materiaEffectFlags = g_BattleFallbackAttackCmd[unitSlot].materiaEffectFlags;
    }

    for (i = 1; i < NUM_BATTLE_COMMANDS; i++) {
        s32 id = cmd[i].id;
        u8 optionFlags;

        if (id == CMD_NONE) {
            continue;
        }

        optionFlags = cmd[i].menuOptionFlags;
        optionFlags &= ~(MENU_OPTION_DISABLED | MENU_OPTION_MULTI_TARGET);

        switch (id) {
        case CMD_MAGIC:
        case CMD_W_MAGIC:
            BattleRefreshMenu(unitSlot, MENU_LIST_MAGIC);
            if (g_BattleWork.turn[unitSlot].menuListFlags & MENU_LIST_DISABLED_MAGIC) {
                optionFlags |= MENU_OPTION_DISABLED;
            }
            break;
        case CMD_SUMMON:
        case CMD_W_SUMMON:
            BattleRefreshMenu(unitSlot, MENU_LIST_SUMMON);
            if (g_BattleWork.turn[unitSlot].menuListFlags & MENU_LIST_DISABLED_SUMMON) {
                optionFlags |= MENU_OPTION_DISABLED;
            }
            break;
        case CMD_ENEMY_SKILL:
            BattleRefreshMenu(unitSlot, MENU_LIST_ENEMY_SKILL);
            if (g_BattleWork.turn[unitSlot].menuListFlags & MENU_LIST_DISABLED_ENEMY_SKILL) {
                optionFlags |= MENU_OPTION_DISABLED;
            }
            break;
        case CMD_ITEM:
        case CMD_W_ITEM:
            if (g_BattleStartFXFlags & START_FX_NO_ITEM_COMMAND) {
                optionFlags |= MENU_OPTION_DISABLED;
            }
            break;

        case CMD_STEAL:
        case CMD_MUG:
            if (cmd[i].allCount == 0) {
                cmd[i].initialCursorAction = CURSOR_ACTION_TARGET_IN_REACH;
            }
            break;
        }

        // As a frog only Attack (the first command), Magic, Item, W-Magic and W-Item are left
        if (isFrog) {
            switch (id) {
            case CMD_MAGIC:
            case CMD_W_MAGIC:
            case CMD_ITEM:
            case CMD_W_ITEM:
                break;
            default:
                optionFlags |= MENU_OPTION_DISABLED;
                break;
            }
        }

        // Without "All" uses left it has a single target
        if ((cmd[i].targetFlags & TARGET_TOGGLE_MULTIPLE) && cmd[i].allCount == 0) {
            cmd[i].targetFlags &= ~multipleTargetMask;
        }

        if ((cmd[i].targetFlags & multipleTargetMask) == multipleTargetMask) {
            optionFlags |= MENU_OPTION_MULTI_TARGET;
        }

        cmd[i].menuOptionFlags = optionFlags;
    }
}

static void BattleEnableEnemySkill(s32 unitSlot, s32 magicId) {
    MagicRecord* magic;

    magic = &g_ActiveCharacters[unitSlot].enabledMagic[magicId];

    magic->menuOptionFlags = MENU_OPTION_DISABLED;
    magic->targetFlags = g_AttackTable[magicId].targetFlags;
    magic->mpCost = g_AttackTable[magicId].mpCost;
    magic->id = magicId - ENEMY_SKILL_START;
}

// Item reservations. A queued command holds its item until it runs or the
// unit gives it up. Released items go back through g_BattleIncomingItemQueue.

void BattleResetReservedItems(void) {
    s32 i;

    for (i = 0; i < LEN(g_BattleReservedItems); i++) {
        g_BattleReservedItems[i].unitSlot = -1;
        g_BattleReservedItems[i].itemId = ITEM_RESERVATION_EMPTY;
    }
}

// Only consume the first match. W-Item can reserve the same ID twice.
static void BattleRemoveUnitReservedItem(s16 unitSlot, s16 itemId) {
    s32 i;

    for (i = 0; i < LEN(g_BattleReservedItems); i++) {
        if (g_BattleReservedItems[i].unitSlot == unitSlot && g_BattleReservedItems[i].itemId == itemId) {
            g_BattleReservedItems[i].unitSlot = -1;
            g_BattleReservedItems[i].itemId = ITEM_RESERVATION_EMPTY;
            return;
        }
    }
}

static void BattleAddUnitReservedItem(s16 unitSlot, s16 itemId) {
    s32 i;

    for (i = 0; i < LEN(g_BattleReservedItems); i++) {
        if (g_BattleReservedItems[i].itemId == ITEM_RESERVATION_EMPTY) {
            g_BattleReservedItems[i].unitSlot = unitSlot;
            g_BattleReservedItems[i].itemId = itemId;
            return;
        }
    }
}

// Move every remaining reservation for this unit to the return queue.
// No full check: 16 writes to an empty ring make it look empty again.
void BattleReleaseUnitReservedItems(s16 unitSlot) {
    s32 i;
    s16 itemId;

    for (i = 0; i < LEN(g_BattleReservedItems); i++) {
        itemId = g_BattleReservedItems[i].itemId;
        if ((itemId != ITEM_RESERVATION_EMPTY) && (g_BattleReservedItems[i].unitSlot == unitSlot)) {
            g_BattleIncomingItemQueue[g_BattleIncomingItemWriteIdx++] = itemId;
            g_BattleIncomingItemWriteIdx &= LEN(g_BattleIncomingItemQueue) - 1;
            g_BattleReservedItems[i].unitSlot = -1;
            g_BattleReservedItems[i].itemId = ITEM_RESERVATION_EMPTY;
        }
    }
}

// Adds the items in g_BattleIncomingItemQueue to the battle item list: one more of an
// item already listed (up to 99), otherwise a new entry in the first empty slot. Materia are left out
void BattleProcessIncomingItems(void) {
    BattleItemEntry* inventory;
    BattleItemEntry* newStack;
    s16 itemId;
    s32 firstEmptySlot;
    s32 requiredRows;
    s32 i;

    while (g_BattleIncomingItemWriteIdx != g_BattleIncomingItemReadIdx) {
        inventory = g_BattleItemList;
        firstEmptySlot = -1;
        itemId = g_BattleIncomingItemQueue[g_BattleIncomingItemReadIdx++];

        if (itemId < MATERIA_ID_START) {
            requiredRows = 0;

            // A matching stack wins over an earlier hole, even at 99.
            for (i = 0; i < MAX_INVENTORY_COUNT; i++) {
                if (inventory[i].id == itemId) {
                    if (inventory[i].count < MAX_INVENTORY_STACK) {
                        inventory[i].count++;
                    }
                    break;
                }

                if (inventory[i].id == ITEM_NONE && firstEmptySlot == -1) {
                    firstEmptySlot = i;
                }
            }

            if (i == MAX_INVENTORY_COUNT && firstEmptySlot != -1) {
                newStack = &g_BattleItemList[firstEmptySlot];
                newStack->count = 1;
                newStack->targetFlags = TARGET_ENABLE_SELECTION | TARGET_START_ENEMY_ROW;
                newStack->id = itemId;

                if (itemId < INV_TYPE_ITEM_END) {
                    newStack->targetFlags = g_ItemTable[itemId].targetFlags;
                    newStack->restrictionMask = g_ItemTable[itemId].restrictionMask;
                } else if (itemId < INV_TYPE_WEAPON_END) {
                    newStack->targetFlags = g_WeaponTable[itemId - INV_TYPE_WEAPON_START].targetFlags;
                    newStack->restrictionMask = g_WeaponTable[itemId - INV_TYPE_WEAPON_START].restrictionMask;
                } else if (itemId < INV_TYPE_ARMOR_END) {
                    newStack->restrictionMask = g_ArmorTable[itemId - INV_TYPE_ARMOR_START].restrictionMask;
                } else if (itemId < INV_TYPE_ACCESSORY_END) {
                    newStack->restrictionMask = g_AccessoryTable[itemId - INV_TYPE_ACCESSORY_START].restrictionMask;
                }

                newStack->restrictionMask &= BATTLE_ITEM_RESTRICT_MASK;
                // Bug: one row too few for an even slot (a row has two items), the list can't be scrolled to it
                requiredRows = (firstEmptySlot + 1) / 2;
            }

            g_BattleItemListDirty = -1;
            if (g_BattleItemMenuRowCount < requiredRows) {
                g_BattleItemMenuRowCount = requiredRows;
            }
        }

        g_BattleIncomingItemReadIdx &= LEN(g_BattleIncomingItemQueue) - 1;
    }
}

// Returns ITEM_NONE when nothing can be thrown or the picked item isn't a weapon
static s32 BattlePickRandomThrowItem(void) {
    u16 candidates[MAX_INVENTORY_COUNT];
    s32 count;
    s32 i;
    s32 itemId;
    s32 pick;
    s32 slotId;
    s32 flags;

    itemId = ITEM_NONE;
    count = 0;
    for (i = 0; i < MAX_INVENTORY_COUNT; i++) {
        slotId = g_BattleItemList[i].id;
        flags = g_BattleItemList[i].restrictionMask;
        if (slotId != ITEM_NONE && !(flags & (ITEM_RESTRICT_SELL | ITEM_RESTRICT_THROW))) {
            candidates[count] = slotId;
            count++;
        }
    }
    // Validate the weapon range after the roll, without retrying a bad pick.
    if (count != 0) {
        pick = candidates[SysGetRandomByteRange(count)];
        if (pick >= INV_TYPE_WEAPON_START && pick < INV_TYPE_WEAPON_END) {
            BattleQueueEvent(EVENT_QUEUE_VSYNC, 0, VSYNC_EVENT_REMOVE_ITEM, pick);
            itemId = pick;
        }
    }
    return itemId;
}

static s32 BattleGetRndMasterCommand(s32 _) {
    static const u8 masterCommands[] = {CMD_STEAL,     CMD_SENSE,      CMD_THROW, CMD_MORPH,
                                        CMD_DEATHBLOW, CMD_MANIPULATE, CMD_MIME};
    return masterCommands[SysGetRandomByteRange(LEN(masterCommands))];
}

static s32 BattleGetRndMasterMagic(s32 _) {
    return SysGetRandomByteRange(NUM_MAGICS - 2); // Ignore last two magic entries, they are empty
}

static s32 BattleGetRndMasterSummon(s32 _) { return SysGetRandomByteRange(NUM_SUMMONS) + SUMMON_START; }

// COUNTER_ANY_COMMAND, COUNTER_ANY_MAGIC and COUNTER_ANY_SUMMON
s32 (*const g_BattleRndMasterJmpTbl[3])(s32) = {
    BattleGetRndMasterCommand,
    BattleGetRndMasterMagic,
    BattleGetRndMasterSummon,
};

// CounterActionKind order. CMD_NONE takes the command from the linked materia.
const u8 g_BattleAutoActionKindTable[NUM_COUNTER_KINDS] = {CMD_MAGIC, CMD_NONE, CMD_ATTACK};

// Read the target flags before converting a summon to its command-relative index.
u8 BattleGetRndAutoBattleAction(s32 unitSlot, s32 kind, s32 actionId, BattleAutoAction* autoAction) {
    u8 targetFlags;

    autoAction->cmdIndex = g_BattleAutoActionKindTable[kind];
    autoAction->attackIndex = -1;

    targetFlags = (TARGET_ENABLE_SELECTION | TARGET_START_ENEMY_ROW);
    if (autoAction->cmdIndex != CMD_ATTACK) {
        autoAction->attackIndex = actionId;

        // Master materia: a random command, spell or summon
        if (actionId >= COUNTER_ANY_COMMAND) {
            autoAction->attackIndex = g_BattleRndMasterJmpTbl[actionId - COUNTER_ANY_COMMAND](unitSlot);
        }

        if (autoAction->cmdIndex == CMD_MAGIC) {
            targetFlags = g_AttackTable[autoAction->attackIndex].targetFlags;
            if (autoAction->attackIndex >= SUMMON_START) {
                autoAction->cmdIndex = CMD_SUMMON;
                autoAction->attackIndex -= SUMMON_START;
            }
        } else {
            autoAction->cmdIndex = autoAction->attackIndex;
            autoAction->attackIndex = -1;
            targetFlags = g_BattleCommandTable[autoAction->cmdIndex].targetFlags;
        }
    }
    return targetFlags;
}

// Each matching materia rolls independently in the order MAIN equipped it.
void BattleAddAutoBattleActionByChance(s32 unitSlot, s32 trigger) {
    BattleAutoAction autoAction;
    s32 chancePercent;
    s32 targetMask;
    s32 priority;
    s32 i;
    s32 kind; // CounterActionKind

    const s32 inactionStatuses = STATUS_SLEEP | STATUS_CONFUSE | STATUS_STOP | STATUS_FROG | STATUS_PETRIFY |
                                 STATUS_BERSERK | STATUS_PARALYSIS | STATUS_IMPRISONED;

    if (trigger != COUNTER_TRIGGER_FINAL_ATTACK && (g_BattleState.combatant[unitSlot].status & inactionStatuses)) {
        return;
    }
    if (unitSlot >= NUM_PARTY) {
        return;
    }
    if (g_BattleState.combatant[unitSlot].stateFlags & UNIT_AI_CONTROLLED) {
        return;
    }

    // The original tests UNIT_AI_CONTROLLED a second time.
    if (!(g_BattleState.combatant[unitSlot].stateFlags & UNIT_AI_CONTROLLED)) {
        ActiveCharEnabledCounter* counters = g_ActiveCharacters[unitSlot].enabledCounters;
        for (i = 0; i < LEN(g_ActiveCharacters[unitSlot].enabledCounters); i++) {
            s32 counterGroupStart = COUNTER_TYPE_BASE(trigger);
            for (kind = 0; kind < LEN(g_BattleAutoActionKindTable); kind++) {
                if (counters[i].counterType != counterGroupStart + kind) {
                    continue;
                }

                chancePercent = counters[i].chanceOrUses;
                if (!chancePercent) {
                    continue;
                }

                // A Final Attack charge is spent before queuing. Even a guaranteed
                // action advances the RNG before a possible Master materia roll.
                if (trigger == COUNTER_TRIGGER_FINAL_ATTACK) {
                    chancePercent = 100;
                    counters[i].chanceOrUses--;
                }

                if (SysGetRandomByteRange(100) >= chancePercent) {
                    continue;
                }

                if (BattleGetRndAutoBattleAction(unitSlot, kind, counters[i].actionId, &autoAction) &
                    TARGET_START_ENEMY_ROW) {
                    targetMask = g_BattleState.combatant[unitSlot].attackerMask;
                } else {
                    targetMask = 1 << unitSlot;
                }

                switch (trigger) {
                case COUNTER_TRIGGER_FINAL_ATTACK:
                    priority = PRIORITY_REACTION;
                    targetMask &= ALLY_TEAM_MASK; // Party side only
                    break;
                case COUNTER_TRIGGER_SNEAK_ATTACK:
                    priority = PRIORITY_COUNTER;
                    g_BattleWork.turn[unitSlot].miscFlags |= BATTLE_MISC_SNEAK_ATTACK;
                    targetMask = 0;
                    break;
                case COUNTER_TRIGGER_HIT:
                    priority = PRIORITY_COUNTER;
                    break;
                }

                BattleQueueImmediateAction(unitSlot, priority, autoAction.cmdIndex, autoAction.attackIndex, targetMask);
            }
        }
    }
}

// Battle messages and AI script selection

#ifdef SEPARATE_BATTLE_MESSAGE_COPY
s32 BattleCopyMessageWithArgs(u8* dst, const u8* src, const u16* args) {
    s32 len = 0;
    u8 value;

    while (1) {
        value = *src++;
        len++;
        *dst++ = value;
        if (value == TEXT_END) {
            break;
        }
        if (value == TEXT_BACK_REF) {
            *dst++ = *src++;
            len++;
        } else if (value >= BATTLE_MSG_ARG_START && value <= BATTLE_MSG_ARG_END) {
            u8 curr = *src++;
            u8 next = *src++;

            if (curr == 0xFF && next == 0xFF) {
                u16 arg = *args++;
                curr = arg >> 8;
                next = arg;
            }
            *dst++ = curr;
            *dst++ = next;
            len += 2;
        }
    }
    return len;
}
#endif

// Copies a message with its arguments into the string buffer. Returns its slot, see BATTLE_STRING
static s32 BattleAddMessageToStringBuffer(u8* src, u16* args) {
    u8 buf[0x100];
    s32 len;
    s32 slot;
    s32 i;
#ifndef SEPARATE_BATTLE_MESSAGE_COPY
    u8 value;
#endif

#ifdef SEPARATE_BATTLE_MESSAGE_COPY
    len = BattleCopyMessageWithArgs(buf, src, args);
#else
    len = 0;
    while (1) {
        value = *src++;
        buf[len++] = value;
        if (value == TEXT_END) {
            break;
        }
        if (value == TEXT_BACK_REF) {
            buf[len++] = *src++;
        } else if (value >= BATTLE_MSG_ARG_START && value <= BATTLE_MSG_ARG_END) {
            u8 curr = *src++;
            u8 next = *src++;

            if (curr == 0xFF && next == 0xFF) {
                u16 arg = *args++;
                curr = arg >> 8;
                next = arg;
            }
            buf[len++] = curr;
            buf[len++] = next;
        }
    }
#endif
    if (g_BattleStringBufferPos + len > LEN(g_BattleStringBuffer)) {
        g_BattleStringBufferPos = 0;
    }
    slot = g_BattleStringSlot++;
    g_BattleStringOffsets[slot] = g_BattleStringBufferPos;
    g_BattleStringSlot &= LEN(g_BattleStringOffsets) - 1;
    for (i = 0; i < len; i++) {
        g_BattleStringBuffer[g_BattleStringBufferPos + i] = buf[i];
    }
    g_BattleStringBufferPos += len;
    return slot;
}

s8* BattleGetStringPtrFromStringBuffer(s32 slot) { return &g_BattleStringBuffer[g_BattleStringOffsets[slot]]; }

// The offset argument starts as a table index. A missing unit passes -1.
// Both offsets are in bytes. The first selects a unit's or formation's
// table, the second is relative to that table. Either can be absent (0xFFFF).
static u8* BattleGetAiScript(u16* table, s32 offset, s32 scriptType) {
    u8* script = NULL;
    u16* scriptTable;

    if (offset != -1) {
        offset = table[offset];
        if (offset != 0xFFFF) {
            scriptTable = table + (offset >> 1);
            offset = scriptTable[scriptType];
            if (offset != 0xFFFF) {
                script = (u8*)scriptTable + offset;
            }
        }
    }
    return script;
}

// Runs one of a unit's AI scripts (BattleAiScriptType); its actions are queued at `priority`
void BattleRunUnitScript(s32 unitSlot, s32 scriptType, s32 priority) {
    u8* script = NULL;
    s32 presetIdx = -1;
    s32 remapped;
    s32 i;
    struct {
        u8 modelScale;
        u8 idleActionId; // saved, but not compared below
        u8 hurtActionId;
        u8 unused[2];
    } snapshot[NUM_BATTLE_ACTOR];

    g_BattleWork.activeScriptMask |= 1 << scriptType;

    if (unitSlot >= START_ENEMY) {
        s32 enemyIndex = unitSlot - START_ENEMY;
        s32 enemyTypeIndex = g_BattleData.activeEncounter.formation[enemyIndex].enemyTypeIndex;
        script = BattleGetAiScript((u16*)g_BattleWork.aiScriptBuffer, enemyTypeIndex, scriptType);
    } else if (unitSlot < NUM_PARTY) {
        presetIdx = g_BattleData.actors[unitSlot].charId;
        if (presetIdx != -1) {
            remapped = g_BattlePartyScriptOverride[presetIdx];
            if (remapped != 0xFF) {
                presetIdx = remapped;
            }
        }
        script = BattleGetAiScript(g_PartyAIScripts, presetIdx, scriptType);
    }

    if (script) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            snapshot[i].modelScale = g_BattleState.combatant[i].modelScale;
            snapshot[i].idleActionId = g_BattleState.combatant[i].idleActionId;
            snapshot[i].hurtActionId = g_BattleState.combatant[i].hurtActionId;
        }
        BattleInitScriptContext(unitSlot, priority);
        BattleOpcodeCycle(unitSlot, script, presetIdx);
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if (snapshot[i].modelScale != g_BattleState.combatant[i].modelScale) {
                BattleActionQueueAdd(i, QUEUE_ENTRY_SCALE, g_BattleState.combatant[i].modelScale, 16);
            }
            if (snapshot[i].hurtActionId != g_BattleState.combatant[i].hurtActionId) {
                BattleReplaceTargetHurtAnim(i, snapshot[i].hurtActionId, g_BattleState.combatant[i].hurtActionId, 0);
            }
        }
    }
}

void BattleExecFormationAIScripts(void) {
    u8* script;
    s32 i;

    BattleInitScriptContext(-1, PRIORITY_REACTION);
    for (i = 0; i < NUM_AI_SCRIPTS; i++) {
        if ((g_BattleWork.activeScriptMask >> i) & 1) {
            g_BattleWork.activeScriptMask &= ~(1 << i);
            script = BattleGetAiScript(g_BattleWork.formationAI.scriptOffsets, g_BattleState.sceneID & 3, i);
            if (script != NULL) {
                BattleOpcodeCycle(FORMATION_SCRIPT_SLOT, script, -1);
            }
        }
    }
}

// Counts the kill and runs the victim's KO script and Final Attack
// byTimer: the unit lost its last HP to Dual Drain or IMPRISONED_DRAIN, not to an action
void BattleProcessUnitKilled(s32 attackerSlot, s32 victimSlot, s32 byTimer) {
    s32 clearKillMark;
    u8 nextAssignedOrder;

    clearKillMark = 0;
    if (victimSlot >= START_ENEMY) {
        // Count an enemy only once
        if (!(g_BattleWork.turn[victimSlot].miscFlags & BATTLE_MISC_KILL_COUNTED)) {
            g_BattleWork.turn[victimSlot].miscFlags |= BATTLE_MISC_KILL_COUNTED;
            if (attackerSlot < NUM_PARTY) {
                g_BattleWork.party[attackerSlot].killCount++;
            }
        }
    }

    if (!(g_BattleState.combatant[victimSlot].stateFlags & UNIT_KO_PROCESSED)) {
        nextAssignedOrder = g_BattleWork.nextOrderToAssign[PRIORITY_REACTION];
        g_BattleState.combatant[victimSlot].stateFlags |= UNIT_KO_PROCESSED;

        if (attackerSlot >= START_ENEMY) {
            BattleAddAutoBattleActionByChance(victimSlot, COUNTER_TRIGGER_FINAL_ATTACK);
        }

        if (attackerSlot != victimSlot) {
            g_BattleState.combatant[victimSlot].attackerMask = 1 << attackerSlot;
        } else {
            g_BattleState.combatant[victimSlot].attackerMask = 0;
        }

        BattleRunUnitScript(victimSlot, AI_SCRIPT_KO, PRIORITY_REACTION);

        // The default KO action follows only if Final Attack or the KO script queued something, or no action killed
        // the unit
        if ((g_BattleWork.nextOrderToAssign[PRIORITY_REACTION] != nextAssignedOrder) || (byTimer != 0)) {
            if (!(g_BattleState.combatant[victimSlot].stateFlags & UNIT_DEATH_IMMUNE)) {
                g_BattleState.scriptTargetMask = 1 << victimSlot;
                // The original has no declaration here either: the slot is passed without a conversion to s16
                BattleQueueOpcodeAction(victimSlot, CMD_KO, 0);
            }
            clearKillMark = 1;
        }
    }
    if (g_BattleState.combatant[victimSlot].stateFlags & UNIT_DEATH_IMMUNE) {
        clearKillMark = 1;
    }

    if (clearKillMark != 0 && byTimer == 0) {
        BattleClearTargetKillFlags(victimSlot);
    }
}

static void BattleSetPartyScriptOverride(s32 charId, s32 scriptIndex) {
    g_BattlePartyScriptOverride[charId] = scriptIndex;
}

static u16 BattleTakeItemFromSlot(s32 itemIndex) {
    u16 itemId = ITEM_NONE;

    if (g_BattleItemList[itemIndex].count != 0) {
        g_BattleItemList[itemIndex].count--;
        itemId = g_BattleItemList[itemIndex].id;
        if (g_BattleItemList[itemIndex].count == 0) {
            g_BattleItemList[itemIndex].id = ITEM_NONE;
            g_BattleItemList[itemIndex].restrictionMask = ITEM_RESTRICT_BATTLE | ITEM_RESTRICT_THROW;
        }
        g_BattleItemListDirty = -1;
    }
    return itemId;
}

// Event callbacks for VSync, rendering and the main battle loop

// Empties the ATB gauge and clears the turn-ready bit of the unit in control of unitSlot:
// its manipulator if it is a manipulated enemy, otherwise unitSlot itself.
void BattleUnitResetAtbGauge(s32 unitSlot, s32 param) {
    unitSlot = BattleUnitGetManipulatorSlot(unitSlot);
    g_BattleWork.turn[unitSlot].atbGauge = 0;
    g_BattleWork.turnReadyUnitMask &= ~(1 << unitSlot);
}

void BattleUnitCloseCommandMenu(s32 unitSlot, s32 param) { BattleTurnOrderRemove(unitSlot); }

void BattleUnitResetLimit(s32 unitSlot, s32 param) {
    if (unitSlot < NUM_PARTY) {
        BattleDisableLimitSpeed(unitSlot);
        g_ActiveCharacters[unitSlot].limitGauge = 0;
        g_BattleData.limitReadyMask &= ~(1 << unitSlot);
    }
}

void BattleUnitChkClearActiveTurn(s32 unitSlot, s32 param) {
    BattleTurnOrderRemove(unitSlot);
    if ((g_BattleWork.activeUnitCmdMask >> unitSlot) & 1) {
        if (g_BattleWork.turn[unitSlot].atbGauge == ATB_FULL) {
            BattleTurnOrderAdd(unitSlot);
            return;
        }
        g_BattleWork.activeUnitCmdMask &= ~(1 << unitSlot);
    }
}

void BattleUnitResetAtbLimitTurn(s32 unitSlot, s32 param) {
    BattleUnitResetAtbGauge(unitSlot, param);
    BattleUnitResetLimit(unitSlot, param);
    BattleTurnOrderRemove(unitSlot);
    g_BattleWork.activeUnitCmdMask &= ~(1 << unitSlot);
    g_BattleWork.disabledUnitMask &= ~(1 << unitSlot);
}

// An item stolen, got by Morph, or given back by a defeated enemy
void BattleReceiveItem(s32 unitSlot, s32 itemId) { BattleAddUnitReservedItem(BATTLE_UNIT_NONE, itemId); }

void BattleUnitResetTurn(s32 unitSlot, s32 param) {
    BattleUnitResetAtbGauge(unitSlot, param);
    BattleTurnOrderRemove(unitSlot);
    g_BattleWork.activeUnitCmdMask &= ~(1 << unitSlot);
}

void BattleUnitSetBacklogState(s32 unitSlot, s32 param) { BattleSetOrGetBacklogState(param); }

void BattleUnitSetDisabledTurn(s32 unitSlot, s32 param) {
    BattleTurnOrderRemove(unitSlot);
    g_BattleWork.disabledUnitMask |= 1 << unitSlot;
    if ((g_BattleWork.activeUnitCmdMask >> unitSlot) & 1) {
        BattleQueuePendingAction(unitSlot, BattleGetAttackCommandId(unitSlot), 0, 0);
    }
}

void BattleUnitClrDisabledTurn(s32 unitSlot, s32 param) { g_BattleWork.disabledUnitMask &= ~(1 << unitSlot); }

void BattleUnitSetManipulated(s32 unitSlot, s32 isManipulated) {
    if (isManipulated) {
        BattleUnitResetAtbLimitTurn(unitSlot, isManipulated);
        g_BattleWork.manipulatedUnitMask |= 1 << unitSlot;
        return;
    }

    g_BattleWork.manipulatedUnitMask &= ~(1 << unitSlot);
    if ((g_BattleWork.activeUnitCmdMask >> unitSlot) & 1) {
        BattleTurnOrderRemove(unitSlot);
        BattleQueuePendingAction(unitSlot, CMD_DEFERRED, 0, 0);
    }
}

// Enemies pick among sellable slots. A stack of 99 has the same weight as a single item.
void BattleUnitStealRndPartyItem(s32 unitSlot, s32 param) {
    s32 eligibleSlots = 0;
    u16 itemId = ITEM_NONE;
    s32 selection;
    s32 i;

    for (i = 0; i < MAX_INVENTORY_COUNT; i++) {
        if (g_BattleItemList[i].id != ITEM_NONE && !(g_BattleItemList[i].restrictionMask & ITEM_RESTRICT_SELL)) {
            eligibleSlots++;
        }
    }

    if (eligibleSlots == 0) {
        return;
    }

    // The frame roll picks a zero-based position among those slots.
    selection = g_BattleWork.frameRnd % eligibleSlots;
    for (i = 0; i < MAX_INVENTORY_COUNT; i++) {
        if (g_BattleItemList[i].id != ITEM_NONE && !(g_BattleItemList[i].restrictionMask & ITEM_RESTRICT_SELL) &&
            --selection < 0) {
            itemId = BattleTakeItemFromSlot(i);
            break;
        }
    }

    if (itemId != ITEM_NONE) {
        BattleQueueEvent(EVENT_QUEUE_FRAME, unitSlot, FRAME_EVENT_ITEM_STOLEN, itemId);
    }
}

void BattleUnitAddMenuListFlags(s32 unitSlot, s32 menuListFlags) {
    g_BattleWork.turn[unitSlot].menuListFlags |= menuListFlags;
}

void BattleUnitAddEnemySkill(s32 unitSlot, s32 param) {
    BattleEnableEnemySkill(unitSlot, param);
    g_BattleWork.turn[unitSlot].menuListFlags |= MENU_LIST_DIRTY_COMMAND | MENU_LIST_DIRTY_ENEMY_SKILL;
}

void BattleUnitFlushEnemyTurnMasks(s32 unitSlot, s32 param) {
    g_BattleWork.disabledUnitMask &= ~ENEMY_TEAM_MASK;
    g_BattleWork.manipulatedUnitMask &= ~ENEMY_TEAM_MASK;
    g_BattleWork.activeUnitCmdMask &= ~ENEMY_TEAM_MASK;
    g_BattleWork.turnReadyUnitMask &= ~ENEMY_TEAM_MASK;
}

void BattleTurnSchedUpdateParty(s32 unitSlot, s32 param) {
    s32 i;

    for (i = 0; i < NUM_PARTY; i++) {
        if (!((g_BattleWork.disabledUnitMask >> i) & 1)) {
            if ((g_BattleWork.turnReadyUnitMask >> i) & 1) {
                g_BattleWork.turnReadyUnitMask &= ~(1 << i);
                g_BattleWork.activeUnitCmdMask |= 1 << i;
            }
        }
    }
}

void BattleSearchAndRemoveItemFromSlot(s32 unitSlot, s32 itemId) {
    s32 i;

    for (i = 0; i < MAX_INVENTORY_COUNT; i++) {
        if (g_BattleItemList[i].id == itemId) {
            if (!(g_BattleItemList[i].restrictionMask & (ITEM_RESTRICT_SELL | ITEM_RESTRICT_THROW))) {
                BattleTakeItemFromSlot(i);
            }
            return;
        }
    }
}

void BattleFrameEventNop(void) {}

void BattleSetLimitBreakStringToDisplay(s32 unitSlot, s32 param) {
    u16 msgArgs = g_BattleData.actors[unitSlot].charId;
    u8* text = SysGetKernBattleTextPtr(BATTLE_TEXT_LIMIT_BREAK);

    g_BattleWork.bannerStringId = BATTLE_STRING(BattleAddMessageToStringBuffer(text, &msgArgs));
    g_BattleWork.bannerFramesLeft = 15;
}

void BattleUnitSetStolenItem(s32 unitSlot, s32 itemId) {
    BattleQueueEvent(EVENT_QUEUE_MAIN, unitSlot, MAIN_EVENT_ITEM_STOLEN_TEXT, itemId);
    g_BattleState.combatant[unitSlot].stolenItem = itemId;
}

void BattleClearStatusBit(s32 unitSlot, s32 param) {
    u32 mask = ~(1 << g_StatusBitTable[param]);
    g_BattleState.combatant[unitSlot].status &= mask;
}

void BattleExpireDeathSentence(s32 unitSlot, s32 param) {
    BattleQueueImmediateAction(unitSlot, PRIORITY_FOLLOW_UP, CMD_MAGIC, ATTACK_ID_DEATH_SENTENCE, 0);
}

void BattleChangeSlownumbToPetrify(s32 unitSlot, s32 param) {
    if (g_BattleState.combatant[unitSlot].status & STATUS_SLOW_NUMB) {
        g_BattleState.combatant[unitSlot].status &= ~STATUS_SLOW_NUMB;
        g_BattleState.combatant[unitSlot].status |= STATUS_PETRIFY;
    }
}

void BattleTickPoison(s32 unitSlot, s32 param) {
    if (g_BattleState.combatant[unitSlot].status & STATUS_POISON) {
        g_BattleWork.turn[unitSlot].statusTimers[TIMER_POISON] = 10;
        BattleQueueImmediateAction(unitSlot, PRIORITY_FOLLOW_UP, CMD_POISON_TICK, 0, 0);
    }
}

void BattleStatusTimerNop(void) {}

void BattleMainEventNop(void) {}

void BattleHudResetLimit(s32 unitSlot, s32 param) {
    if (unitSlot < NUM_PARTY) {
        g_BattleWork.party[unitSlot].limitBarUI = 0;
        g_BattleWork.party[unitSlot].limitBar = 0;
        BattleQueueEvent(EVENT_QUEUE_VSYNC, unitSlot, VSYNC_EVENT_RESET_LIMIT, 0);
    }
}

void BattleUnitQueueEnemySkill(s32 unitSlot, s32 param) {
    BattleQueueEvent(EVENT_QUEUE_VSYNC, unitSlot, VSYNC_EVENT_ENEMY_SKILL, param);
}

void BattleRemovePlayersFromBattle(s32 unitSlot, s32 mask) {
    s32 i;
    s32 j;

    for (i = 0; i < NUM_PARTY; i++) {
        s32 bit = 1 << i;
        if (!(mask & bit)) {
            continue;
        }

        g_BattleState.presentMask &= ~bit;
        g_BattleState.playerUnitMask &= ~bit;

        Savemap.partyID[i] = -1;

        g_BattleData.actors[i].charId = -1;
        g_BattleState.combatant[i].actorId = -1;
        g_BattleState.combatant[i].unitLetterIndex = -1;
        g_BattleState.combatant[i].status = 0;
        g_BattleState.combatant[i].stateFlags = 0;
        g_BattleWork.turn[i].hpChangeRate = 0;

        for (j = 0; j < NUM_STATUS_TIMERS; j++) {
            g_BattleWork.turn[i].statusTimers[j] = 0;
        }

        for (j = 0; j < LEN(g_BattleWork.actionQueue); j++) {
            if (g_BattleWork.actionQueue[j].unitSlot == i) {
                g_BattleWork.actionQueue[j].unitSlot = ACTION_CANCELED_SLOT;
            }
        }

        BattleUnitCalcSpeed(i);
        BattleReleaseUnitReservedItems(i);
        BattleQueueEvent(EVENT_QUEUE_VSYNC, i, VSYNC_EVENT_RESET_TURN, 0);
    }
}

void BattleSetItemWasStolenStringToDisplay(s32 unitSlot, s32 itemId) {
    u16 msgArgs = itemId;
    BattleAddStringToDisplay(unitSlot, BATTLE_TEXT_ITEM_STOLEN, 1, &msgArgs);
}

void BattleUnitQueueMenuListFlags(s32 unitSlot, s32 param) {
    BattleQueueEvent(EVENT_QUEUE_VSYNC, unitSlot, VSYNC_EVENT_MENU_LIST_FLAGS, param);
}

void BattleUnitMarkSensed(s32 unitSlot, s32 param) { g_BattleWork.turn[unitSlot].miscFlags |= BATTLE_MISC_SENSED; }

void BattleUnitPlayAttackEffect(s32 unitSlot, s32 param) {
    BattleQueueEffect(unitSlot, ANIM_SELF_EFFECT, CMD_MAGIC, g_AttackTable[param].attackEffectID, 0,
                      TARGET_ENTRY_HIT | TARGET_ENTRY_STATUS, g_BattleState.combatant[unitSlot].status);
}

void BattleUnitSetMenuMaxHpMp(s32 unitSlot, s32 param) {
    if (unitSlot < NUM_PARTY) {
        if (param != 0) {
            g_ActiveCharacters[unitSlot].maxHp = g_BattleState.combatant[unitSlot].maxHP;
            g_ActiveCharacters[unitSlot].maxMp = g_BattleState.combatant[unitSlot].maxMP;
        } else {
            g_ActiveCharacters[unitSlot].maxHp = g_BattleWork.party[unitSlot].maxHP;
            g_ActiveCharacters[unitSlot].maxMp = g_BattleWork.party[unitSlot].maxMP;
        }
    }
}

void BattleMainEventLastNop(void) {}

s32 BattleGetNextEventQueueIndex(s32 index) { return (index + 1) & (BATTLE_EVENT_QUEUE_SIZE - 1); }

void BattleEventQueueInit(void) {
    s32 i;
    s32 j;

    for (i = 0; i < NUM_EVENT_QUEUES; i++) {
        for (j = BATTLE_EVENT_QUEUE_SIZE - 1; j >= 0; j--) {
            g_BattleCallbackEvent[i][j].unitSlot = CALLBACK_SLOT_EMPTY;
        }
        g_BattleEventQueueReadIdx[i] = 0;
        g_BattleEventQueueWriteIdx[i] = 0;
    }
}

void BattleQueueEvent(s32 queue, s32 unitSlot, s32 callbackId, s32 param) {
    s32 index = g_BattleEventQueueWriteIdx[queue];
    BattleCallbackEvent* event = &g_BattleCallbackEvent[queue][index];

    if (event->unitSlot != CALLBACK_SLOT_EMPTY) {
        return;
    }
    event->param = param;
    event->callbackId = callbackId;
    event->unitSlot = unitSlot;
    g_BattleEventQueueWriteIdx[queue] = BattleGetNextEventQueueIndex(index);
}

void BattleProcessEventQueue(s32 queue) {
    BattleCallbackEvent* event;
    s32 i;

    while ((event = &g_BattleCallbackEvent[queue][i = g_BattleEventQueueReadIdx[queue]])->unitSlot !=
           CALLBACK_SLOT_EMPTY) {
        g_BattleEventHandlerTables[queue][event->callbackId](event->unitSlot, event->param);
        event->unitSlot = CALLBACK_SLOT_EMPTY;
        g_BattleEventQueueReadIdx[queue] = BattleGetNextEventQueueIndex(i);
    }
}

// Keep these sections in one translation unit. PsyQ shares static helpers and emits functions in this order.
#include "battle_commands.inc"
#include "battle_action_effects.inc"
#include "battle_action_resolve.inc"
#include "battle_impact.inc"
#include "battle_formulas.inc"
#include "battle_status_timers.inc"

// Hit rolls. The formula script chooses which tests to run against the current target.
static void BattleApplyTargetFacing(void);
static s32 BattleApplyFuryHitChanceReduction(s32 hitChance);
static s32 BattleGetRndPercent(void);

#define HIT_CHANCE_UNSET (-1)
#define HIT_CHANCE_AUTO 255
#define AUTO_HIT_AFFINITIES (AFFINITY_DEATH | AFFINITY_SURE_HIT | AFFINITY_NULLIFY | AFFINITY_ABSORB)

void BattleRollPhysicalHit(void) {
    BattleUnit* attacker = &g_BattleState.combatant[g_CurrentAction->actorSlot];
    s32 attackerDefPercent;
    s32 targetDefPercent;
    s32 baseHitChance;
    s32 luckyRoll;
    s32 hitChance;
    s32 dexterity;

    const u32 vulnerableStatusMask = STATUS_DEATH | STATUS_SLEEP | STATUS_CONFUSE | STATUS_STOP | STATUS_PETRIFY |
                                     STATUS_MANIPULATE | STATUS_PARALYSIS;

    BattleResolveAttackFacing();

    hitChance = HIT_CHANCE_UNSET;
    if (g_CurrentAction->facingFlags & FACING_BACK_ATTACK) {
        hitChance = HIT_CHANCE_AUTO;
    }

    if (g_CurrentAction->affinityFlags & AUTO_HIT_AFFINITIES) {
        hitChance = HIT_CHANCE_AUTO;
    }

    // Queue the three cures before luck can override a forced hit.
    if (g_CurrentAction->targetStatus & vulnerableStatusMask) {
        if (g_CurrentAction->targetStatus & STATUS_SLEEP) {
            g_CurrentAction->targetStatusChanges[STATUS_CURE] |= STATUS_SLEEP;
        }
        if (g_CurrentAction->targetStatus & STATUS_CONFUSE) {
            g_CurrentAction->targetStatusChanges[STATUS_CURE] |= STATUS_CONFUSE;
        }
        if (g_CurrentAction->targetStatus & STATUS_MANIPULATE) {
            g_CurrentAction->targetStatusChanges[STATUS_CURE] |= STATUS_MANIPULATE;
        }
        hitChance = HIT_CHANCE_AUTO;
    }

    if (g_CurrentAction->hitFlags & ACTION_COVERED) {
        hitChance = HIT_CHANCE_AUTO;
    }

    dexterity = BattleApplyStatMult(g_CurrentAction->actorSlot, attacker->dexterity, STAT_MULT_DEXTERITY);
    baseHitChance = g_CurrentAction->targetAttackPercent + dexterity / 4;
    attackerDefPercent = BattleCalcDefPercent(g_CurrentAction->actorSlot);
    targetDefPercent = BattleCalcDefPercent(g_CurrentAction->targetSlot);

    // The attacker's own Df% improves accuracy. Only the target's Df% subtracts.
    if (hitChance == HIT_CHANCE_UNSET) {
        hitChance = (baseHitChance + attackerDefPercent) - targetDefPercent;
        hitChance = BattleApplyFuryHitChanceReduction(hitChance);
    }

    // A threshold of 1 still misses every ordinary roll.
    if (hitChance <= 0) {
        hitChance = 1;
    }

    // Both sides use one roll. The attacker wins ties. Only a party member
    // facing an enemy can evade this way, even against a forced hit.
    luckyRoll = SysGetRandomByteRange(100);
    if (luckyRoll < (g_BattleState.combatant[g_CurrentAction->actorSlot].luck >> 2)) {
        hitChance = HIT_CHANCE_AUTO;
    } else if (g_CurrentAction->actorSlot >= START_ENEMY && (g_CurrentAction->targetSlot < NUM_PARTY) &&
               (luckyRoll < (g_BattleState.combatant[g_CurrentAction->targetSlot].luck >> 2))) {
        hitChance = 0;
    }

    // Strict comparison. Even 100 misses on a roll of 0xFFFF.
    if (BattleGetRndPercent() < hitChance) {
        BattleApplyTargetFacing();
        return;
    }

    g_CurrentAction->hitFlags |= ACTION_MISS;
}

void BattleRollMagicalHit(void) {
    s32 hitChance = g_CurrentAction->targetAttackPercent;
    s32 halfTargetLevel = g_BattleState.combatant[g_CurrentAction->targetSlot].level >> 1;
    s32 levelAdjustment = g_CurrentAction->characterLevel - halfTargetLevel;
    // Both bytes are consumed even when a check below guarantees the hit.
    s32 evadeRoll = SysGetRandomByteRange(100);
    s32 hitRoll = SysGetRandomByteRange(100) + 1;

    const u32 vulnerableStatusMask =
        STATUS_DEATH | STATUS_SLEEP | STATUS_CONFUSE | STATUS_STOP | STATUS_PETRIFY | STATUS_PARALYSIS;

    if (hitChance >= HIT_CHANCE_AUTO) {
        return;
    }

    if (g_CurrentAction->affinityFlags & AUTO_HIT_AFFINITIES) {
        return;
    }

    // Auto-hit if the ability is reflectable and the target has Reflect
    if (!(g_CurrentAction->attackFlags & ATTACK_NO_REFLECT) && (g_CurrentAction->targetStatus & STATUS_REFLECT)) {
        return;
    }

    // Auto-hit if the ability inflicts no status and the target has a vulnerable status
    if (!g_CurrentAction->statusChanges[STATUS_INFLICT] && (g_CurrentAction->targetStatus & vulnerableStatusMask)) {
        return;
    }

    // Fury affects At% before the level adjustment.
    hitChance = BattleApplyFuryHitChanceReduction(hitChance);

    // Evade rolls 0..99, accuracy rolls 1..100. Equality favors a miss
    // on the accuracy check and a hit on the evasion check.
    if (evadeRoll >= g_BattleState.combatant[g_CurrentAction->targetSlot].magEvade &&
        hitRoll < hitChance + levelAdjustment) {
        return;
    }

    g_CurrentAction->hitFlags |= ACTION_MISS;
}

static void BattleRollCriticalHit(void) {
    s32 critChance;
    s32 attackerSlot;
    s32 targetSlot;
    s32 adjustedLuck;

    attackerSlot = g_CurrentAction->actorSlot;
    targetSlot = g_CurrentAction->targetSlot;
    if (!(g_CurrentAction->hitFlags & ACTION_MISS)) {
        critChance = HIT_CHANCE_AUTO;
        if (!(g_CurrentAction->attackerStatus & STATUS_LUCKY_GIRL)) {
            adjustedLuck = (g_CurrentAction->characterLevel + g_BattleState.combatant[attackerSlot].luck) -
                           g_BattleState.combatant[targetSlot].level;
            // Negative adjusted luck rounds toward zero before the weapon bonus.
            critChance = adjustedLuck / 4;
            if (attackerSlot < NUM_PARTY) {
                critChance += g_BattleWork.setup[attackerSlot].criticalHitChance;
            }
        }
        // Equality succeeds here. Lucky Girl still consumes the roll.
        if (critChance >= BattleGetRndPercent()) {
            g_CurrentAction->damageFlags |= DAMAGE_CRITICAL;
        }
    }
}

// A zero At% skips the divisibility test entirely.
static void BattleRollLevelHit(void) {
    if ((g_CurrentAction->attackPercent != 0) &&
        ((g_CurrentAction->targetLevel % g_CurrentAction->attackPercent) != 0)) {
        g_CurrentAction->hitFlags |= ACTION_MISS;
    }
}

void BattleRollManipulateHit(void) {
    s32 targetSlot = g_CurrentAction->targetSlot;
    s32 success = 0;
    u16 msgArgs[2];
    s32 chance;
    s32 i;

    // fails if a party member is already manipulating the target
    for (i = 0; i < NUM_PARTY; i++) {
        if (g_BattleWork.party[i].manipulatedSlot == targetSlot) {
            break;
        }
    }

    if (i == NUM_PARTY && targetSlot >= START_ENEMY && g_CurrentAction->actorSlot < NUM_PARTY &&
        g_BattleWork.party[g_CurrentAction->actorSlot].manipulatedSlot == 0 &&
        !(g_CurrentAction->targetStatus & STATUS_MANIPULATE) && g_BattleWork.turn[targetSlot].atbIncrement &&
        !(g_CurrentAction->affinityFlags & AFFINITY_NULLIFY)) {
        chance = 50 + g_CurrentAction->characterLevel - g_CurrentAction->targetLevel;
        if (chance < 0) {
            chance = 0;
        }

        // Mega-all adjustment: reduce accuracy if 2 or more enemies targeted
        if (g_CurrentAction->targetCount >= 2) {
            chance = (chance * 4) / 5;
        }

        if (g_CurrentAction->quadraHitsLeft) {
            chance = chance >> 1;
        }

        if (g_CurrentAction->affinityFlags & AFFINITY_SURE_HIT) {
            chance = 255;
        }

        if (g_BattleWork.turn[g_CurrentAction->actorSlot].accessoryEffectId == ACCESSORY_EFFECT_HYPNO_CROWN &&
            chance < 100) {
            chance = 100;
        }

        if (SysGetRandomByteRange(100) < chance) {
            success = 1;
        }
    }

    if (success) {
        msgArgs[0] = targetSlot;
        msgArgs[1] = 0xFFFF;

        if (g_BattleWork.turn[targetSlot].nameLetterIndex != 0xFF) {
            msgArgs[1] = g_BattleWork.turn[targetSlot].nameLetterIndex;
        }

        g_BattleWork.party[g_CurrentAction->actorSlot].manipulatedSlot = targetSlot;
        BattleAddStringToDisplay(g_CurrentAction->actorSlot, BATTLE_TEXT_MANIPULATED, 1, msgArgs);
        g_CurrentAction->endTextId = -1;
    } else {
        g_CurrentAction->hitFlags |= ACTION_MISS;
    }
}

void BattleUpperFunc03(void) {}

s32 BattleCalcDefPercent(s32 unitSlot) {
    s32 evade;

    if (unitSlot < START_ENEMY) {
        evade = g_BattleState.combatant[unitSlot].dexterity / 4 + g_BattleState.combatant[unitSlot].physEvade;
    } else {
        evade = g_BattleState.combatant[unitSlot].physEvade;
    }
    return BattleApplyStatMult(unitSlot, evade, STAT_MULT_PHYS_EVADE);
}

void BattleResolveAttackFacing(void) {
    s32 actorGroup = 0;
    s32 targetGroup = 0;
    s32 flagsDiffer = 0;
    s32 actorSlot = g_CurrentAction->actorSlot;
    s32 actorBitMask = 1 << actorSlot;
    s32 targetSlot = g_CurrentAction->targetSlot;
    s32 targetBitMask = 1 << targetSlot;
    s32 prevFacingReversedMask;
    s32 facingReversedMask;
    s32 flipActor;
    s32 i;

    // Branchless calculation of a mask if the actor's facing is reversed, 0 otherwise
    facingReversedMask = actorBitMask & -((g_BattleState.combatant[actorSlot].stateFlags & UNIT_FACING_REVERSED) != 0);
    if (g_BattleState.combatant[targetSlot].stateFlags & UNIT_FACING_REVERSED) {
        facingReversedMask |= targetBitMask;
    }
    prevFacingReversedMask = facingReversedMask;

    for (i = 0; i < NUM_ZONES; i++) {
        if (g_BattleData.unitZoneMask[i] & actorBitMask) {
            actorGroup = i;
        }
        if (g_BattleData.unitZoneMask[i] & targetBitMask) {
            targetGroup = i;
        }
    }

    if (actorGroup == 1) {
        flipActor = 0;

        switch (targetGroup) {
        case 0:
            flipActor = 1;
            /* fallthrough */
        case 2:
            if (facingReversedMask & actorBitMask) {
                flipActor ^= 1;
            }
            if (flipActor) {
                facingReversedMask ^= actorBitMask;
            }
            break;
        }
    }

    if (actorBitMask & facingReversedMask) {
        flagsDiffer ^= 1;
    }
    if (targetBitMask & facingReversedMask) {
        flagsDiffer ^= 1;
    }

    if ((actorGroup != targetGroup) && (flagsDiffer == 0)) {
        facingReversedMask ^= targetBitMask;
        g_CurrentAction->facingFlags |= FACING_BACK_ATTACK;
    }

    // Store only the changed bits back to facingReversedMask
    facingReversedMask ^= prevFacingReversedMask;
    if (facingReversedMask & actorBitMask) {
        g_BattleState.combatant[g_CurrentAction->actorSlot].stateFlags ^= UNIT_FACING_REVERSED;
    }
    if (facingReversedMask & targetBitMask) {
        g_CurrentAction->facingFlags |= FACING_TURN_TARGET;
    }
}

static void BattleApplyTargetFacing(void) {
    if (g_CurrentAction->facingFlags & FACING_TURN_TARGET) {
        g_BattleState.combatant[g_CurrentAction->targetSlot].stateFlags ^= UNIT_FACING_REVERSED;
    }
}

// Fury subtracts a truncated 30% penalty below the automatic hit threshold.
static s32 BattleApplyFuryHitChanceReduction(s32 hitChance) {
    if ((hitChance < HIT_CHANCE_AUTO) && (g_CurrentAction->attackerStatus & STATUS_FURY)) {
        hitChance -= (hitChance * 3) / 10;
    }
    return hitChance;
}

static s32 BattleUnitIsOnPartyTeam(s32 unitSlot) {
    s32 status = g_BattleState.combatant[unitSlot].status;
    s32 count = unitSlot < START_ENEMY;

    if (status & STATUS_CONFUSE) {
        count++;
    }
    if (status & STATUS_MANIPULATE) {
        count++;
    }

    return count & 1;
}

// Rolls for each of the enemy's four items whose rate has the given kind (ITEM_RATE_STEAL or ITEM_RATE_DROP)
// until one is successful, with a chance of (rate * rateScale / 256 + 1) / 64. Returns ITEM_NONE if none is
u16 BattlePickEnemyItem(SceneEnemy* enemyArg, s32 rateKind, s32 guaranteed, s32 rateScale) {
    SceneEnemy* enemy = enemyArg; // the original has this copy too, it orders the first moves
    u16 itemId = ITEM_NONE;
    s32 i;

    for (i = 0; i < LEN(enemy->dropItemIDs); i++) {
        s32 chance;

        if ((enemy->dropItemRates[i] & ~0x3F) != rateKind) {
            continue;
        }

        chance = enemy->dropItemRates[i] & 0x3F;
        if (guaranteed) {
            chance = 256;
        } else {
            chance = chance * rateScale / 256;
        }

        if (chance >= (SysGetRandomByteFromTable() & 0x3F)) {
            itemId = enemy->dropItemIDs[i];
            break;
        }
    }
    return itemId;
}

void BattleAddStringToDisplay(s32 unitSlot, s32 textId, s32 delay, u16* args) {
    s32 msgId = BattleAddMessageToStringBuffer(SysGetKernBattleTextById(textId), args);
    BattleActionQueueAdd(unitSlot, QUEUE_ENTRY_MESSAGE, delay, BATTLE_STRING(msgId));
}

void BattleQueueMessage(s32 stringId) { BattleActionQueueAdd(BATTLE_UNIT_NONE, QUEUE_ENTRY_MESSAGE, 1, stringId); }

void BattleQueueShowStatus(s32 unitSlot) { BattleActionQueueAdd(unitSlot, QUEUE_ENTRY_SHOW_STATUS, 0, 0); }

// A quarter of the HP or less is left
static s32 BattleUnitIsNearDeath(s32 unitSlot) {
    return g_BattleState.combatant[unitSlot].curHP <= g_BattleState.combatant[unitSlot].maxHP / 4;
}

void BattleQueueEffect(s32 unitSlot, s32 animId, s32 actionId, s32 attackEffectId, s32 param, s32 flags,
                       s32 statusMask) {
    BattleActionQueueEntry* action;
    BattleQueueTargetEntry* target;

    action = BattleActionQueueAlloc();
    target = BattleQueueTargetAlloc();
    action->type = QUEUE_ENTRY_ACTION;
    action->cameraId = CAM_SCRIPT_IDLE;
    action->actorSlot = unitSlot;
    action->animId = animId;
    action->cmdIndex = actionId;
    action->attackEffectId = attackEffectId;
    action->reserved4 = 0;
    action->param = param;

    target->targetSlot = unitSlot;
    target->sourceSlot = unitSlot;
    target->hurtAnimId = ANIM_NO_REACTION;
    target->flags = flags;
    target->targetStatus = statusMask;
    BattleEndQueueTargets();
}

// Returns the index of an attack in the scene's list
s32 BattleGetSceneAttackIndex(s32 attackId) {
    s32 i;
    u16* p;

    for (i = 0, p = g_BattleWork.attackIDs; i < LEN(g_BattleWork.attackIDs); i++) {
        if (*p == attackId) {
            break;
        }
        p++;
    }
    if (i == LEN(g_BattleWork.attackIDs)) {
        SysSetEngineErrorCode(BATTLE_ERROR_NO_ATTACK);
    }
    return i;
}

// Applies the stat multiplier for the given value and returns it
// statIndex: BattleStatMultIndex
static s32 BattleApplyStatMult(s32 unitSlot, s32 value, s32 statIndex) {
    s32 mult = g_BattleWork.turn[unitSlot].statMults[statIndex];

    return value + ((value * mult) / 100);
}

// Adds deltaPct to each stat multiplier in statMask (1 << BattleStatMultIndex), up to +-100
static void BattleAddStatMult(s32 unitSlot, s32 deltaPct, s32 statMask) {
    s32 i;

    for (i = 0; i < NUM_STAT_MULTS; i++) {
        if ((statMask >> i) & 1) {
            s32 value = g_BattleWork.turn[unitSlot].statMults[i] + deltaPct;

            if (value > 100) {
                value = 100;
            }
            if (value < -100) {
                value = -100;
            }
            g_BattleWork.turn[unitSlot].statMults[i] = value;
        }
    }
}

// There are rows only in the normal, preemptive and back attack setups
static u32 BattleCanChangeRow(void) {
    u32 result = 0;

    switch (g_BattleWork.encounterType) {
    case SETUP_DEFAULT:
    case SETUP_PREEMPTIVE:
    case SETUP_BACK_ATTACK:
        result = 1;
    }
    return result;
}

// Keep each order number until dispatch so later actions in this tier can still run.
void BattleCancelQueuedActions(s32 unitSlot, s32 minPriority) {
    s32 i;

    for (i = 0; i < LEN(g_BattleWork.actionQueue); i++) {
        if (g_BattleWork.actionQueue[i].unitSlot == unitSlot) {
            u8 priority = g_BattleWork.actionQueue[i].priority;
            if (priority != PRIORITY_EMPTY && priority >= minPriority) {
                g_BattleWork.actionQueue[i].unitSlot = ACTION_CANCELED_SLOT;
            }
        }
    }
}

#include "battle_ai.inc"

// successorSlot takes the place of sourceSlot, like the next form of a boss
void BattleTransferUnitState(s32 successorSlot, s32 sourceSlot) {
    s32 i;

    g_BattleWork.turn[sourceSlot].successorSlot = successorSlot;
    g_BattleWork.turn[sourceSlot].statusProtectionMask |= STATUS_DEATH;

    g_BattleState.combatant[successorSlot].curHP = g_BattleState.combatant[sourceSlot].curHP;
    g_BattleState.combatant[successorSlot].curMP = g_BattleState.combatant[sourceSlot].curMP;
    g_BattleState.combatant[successorSlot].status = g_BattleState.combatant[sourceSlot].status;
    g_BattleState.combatant[successorSlot].prevStatus = g_BattleState.combatant[sourceSlot].prevStatus;

    g_BattleWork.turn[successorSlot].hpChangeRate = g_BattleWork.turn[sourceSlot].hpChangeRate;
    g_BattleWork.turn[successorSlot].reflectsLeft = g_BattleWork.turn[sourceSlot].reflectsLeft;
    g_BattleWork.turn[successorSlot].miscFlags = g_BattleWork.turn[sourceSlot].miscFlags;

    for (i = 0; i < NUM_STATUS_TIMERS; ++i) {
        g_BattleWork.turn[successorSlot].statusTimers[i] = g_BattleWork.turn[sourceSlot].statusTimers[i];
    }

    for (i = 0; i < NUM_STAT_MULTS; ++i) {
        g_BattleWork.turn[successorSlot].statMults[i] = g_BattleWork.turn[sourceSlot].statMults[i];
    }

    BattleUnitCalcSpeed(successorSlot);
    BattleQueueShowStatus(successorSlot);
}

// The kernel's table holds the ids below LIMIT_START
static AttackData* BattleGetAttackData(s32 id) {
    AttackData* attack;
    s32 i;

    attack = NULL;
    if (id < SCENE_ATTACK_START) {
        attack = &g_AttackTable[id];
    } else {
        for (i = 0; i < LEN(g_BattleWork.attackIDs); i++) {
            if (g_BattleWork.attackIDs[i] == id) {
                attack = &g_BattleWork.attacks[i];
                break;
            }
        }
    }
    return attack;
}

// Random choices. The script opcode that selects a bit draws from the set bits of its mask.
static u8 BattleGetRndByte(void) { return SysGetRandomByteFromTable(); }

u16 BattleGetRndU16(void) { return SysRandomTwoBytes(); }

// 1..100, but 100 only if all 16 random bits are set
static s32 BattleGetRndPercent(void) { return ((BattleGetRndU16() * 99) / 0xFFFF) + 1; }

// unused
static s32 BattleApplyRndVariance(s32 value) { return (value * (BattleGetRndByte() + 4096 - 255)) >> 12; }

static s32 BattleOpcodeCountActiveBits(u16 mask) {
    s32 count = 0;

    while (mask != 0) {
        if (mask & 1) {
            count++;
        }
        mask >>= 1;
    }
    return count;
}

// Returns the value of a randomly selected set bit in mask
s32 BattleOpcodeGetRndBit(u16 mask) {
    u16 bit = 0;

    // Count the set bits in mask
    s32 n = BattleOpcodeCountActiveBits(mask);
    if (n != 0) {
        // Get a random index within the range of set bits
        n = BattleGetRndByte() % n;

        // Loop through each bit of mask until we find the random one
        for (bit = 1; bit != 0; bit <<= 1) {
            // Count down on each set bit, stop at the chosen one
            if (mask & bit && --n < 0) {
                break;
            }
        }
    }
    return bit;
}
