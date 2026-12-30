//! PSYQ=3.6 CC1=2.7.2 COMM=true
//! PREVIEWS,JP: PSYQ=3.3 CC1=2.7.2 COMM=true
// The start of the overlay, the main loop of a battle, and the queue of the commands that the units have been given.
#include "battle_version.h"
#include "battle/battle_private.h"

typedef struct {
    u8 animId;
    u8 formulaIds;
    u16 flags; // BattleActionFlags
} BattleCmdDefault;
// Steps that a battle command is made of, in the order of g_BattleActionHandlers
typedef enum {
    CMD_OP_RESOLVE_MAGIC_INDEX,
    CMD_OP_RESOLVE_SUMMON_INDEX,
    CMD_OP_USE_ITEM,
    CMD_OP_RESOLVE_ENEMY_SKILL_INDEX,
    CMD_OP_CHANGE_ROW,
    CMD_OP_DEFEND,
    CMD_OP_RESOLVE_LIMIT_INDEX,
    CMD_OP_RESOLVE_ENEMY_ATTACK,
    CMD_OP_SHOW_MESSAGE,
    CMD_OP_EXECUTE,
    CMD_OP_SELECT_TARGETS,
    CMD_OP_TARGET_SELF,
    CMD_OP_LOAD_ATTACK,
    CMD_OP_LOAD_ITEM,
    CMD_OP_LOAD_WEAPON,
    CMD_OP_QUEUE_CURRENT_EFFECT,
    CMD_OP_4X_CUT,
    CMD_OP_RUN_SCRIPT,
    CMD_OP_2X_CUT,
    CMD_OP_POISON_TICK,
    CMD_OP_WAIT_MESSAGES,
    CMD_OP_ENEMY_DEATH,
    CMD_OP_SENSE,
    CMD_OP_MIME,
    CMD_OP_FLASH,
    CMD_OP_SETUP_THROW,
    CMD_OP_MANIPULATE,
    CMD_OP_DEATHBLOW,
    CMD_OP_MORPH,
    CMD_OP_SETUP_COIN_THROW,
    CMD_OP_SET_WEAPON_TARGETS,
    CMD_OPCODE_DELIM, // ends each command
} BattleCommandOp;
// W-Magic, W-Summon and W-Item, and the commands they run as
typedef struct {
    s32 from;
    s32 to;
} BattleDoubleCommand;

s32 g_BattleFocusedUnit = -1;
u8 g_BattleTurnFlags[12] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}; // unused
u8 g_BattleTurnOrder[0x10] = {255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255};
u8 g_BattlePartyScriptOverride[12] = {255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255};
s32 g_BattleCmdOpcodeOffs[38];
u8 g_BattlePartyIDs[8];
SavePartyMember g_BattleSquareSavedMember;
s32 g_BattleStartMessage;
#ifdef MIME_CHAINED_TURNS
s32 g_BattleMimedActionsLeft;
#endif

// Entry point of the overlay
void BATTLE_Main(void) {
    const s32 visibleStatusMask = ~(STATUS_DEATH_FORCE | STATUS_RESIST | STATUS_LUCKY_GIRL | STATUS_IMPRISONED);
    void (*fnBattleSetup)(s32);
    void (*fnBattleStart)(void);
    void (*fnBattleRunFrame)(void);
    s32 mask;
    s32 battleCount;
    s32 done;
    s32 sceneId;
    u16 prevMask;
    s32 i;

    // Save a copy of the party members who entered the fight
    for (i = 0; i < LEN(Savemap.partyID); i++) {
        g_BattlePartyIDs[i] = Savemap.partyID[i];
    }

    sceneId = g_BattleParams.sceneId;
    g_EngineErrorCode = -1;
#ifdef MIME_CHAINED_TURNS
    g_BattleMimedActionsLeft = 0;
#endif
    g_BattleData.flags = g_BattleParams.mode;
    battleCount = 0;

    // Outer loop takes care of multi-scene battles
    while (sceneId != 0xFFFF) {
        battleCount++;
        g_BattleSceneID = sceneId;
        g_BattleParams.mode = 0;

        // Chained battles keep running battle frames while BATINI loads
        if (battleCount != 1) {
            fnBattleStart = BattleNextStartSeq;
            fnBattleRunFrame = BattleRunFrame;
            fnBattleSetup = BattleInitSetup;
        } else {
            fnBattleStart = BattleNormalStartSeq;
            fnBattleRunFrame = NULL;
            fnBattleSetup = BattleInitMain;
        }

        // Load the Battle init entry point
        SysLoadYamadaFile(BATTLE_BATINI, (void*)BATTLE_LOAD_ADDR, NULL);
        SystemCdWaitCallback(fnBattleRunFrame);
        SysGzipBinDecompress((GzHeader*)BATTLE_LOAD_ADDR, (u8*)BATTLE_UNPACK_ADDR);

        fnBattleSetup(sceneId);
        g_BattleState.setupFlags &= ~BATTLE_MODE_PAUSED;

        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            g_BattleData.actors[i].status = g_BattleState.combatant[i].status & visibleStatusMask;
            g_BattleData.actors[i].displayStatus = g_BattleData.actors[i].status;
            g_BattleWork.turn[i].menuListFlags |= MENU_LIST_DIRTY_ALL;
        }

        fnBattleStart();

        for (i = START_ENEMY; i < NUM_BATTLE_ACTOR; i++) {
            if (g_BattleState.combatant[i].rootBoneIndex != 0xFF) {
                BattleSetModelRootBone(i, g_BattleState.combatant[i].rootBoneIndex);
            }
            g_BattleWork.turn[i].savedDeathType = g_BattleData.actors[i].deathType;
        }

        for (i = 0; i < NUM_PARTY; i++) {
            if (g_BattleWork.turn[i].atbIncrement) {
                BattleQueueEvent(EVENT_QUEUE_VSYNC, i, VSYNC_EVENT_CHECK_TURN, 0);
            }
        }

        done = 0;
        g_BattleState.cycleFlags = 0;
        prevMask = g_BattleData.unitPresentMask;
        BattleRunFrameIfActionQueued();

        // Main loop
        while (g_BattleState.cycleFlags == 0 || !done) {
            // Only the reactions still run once the battle is over
            done = BattleExecuteQueuedActions(
                (g_BattleState.cycleFlags & (BATTLE_END_SCRIPT | BATTLE_END_ESCAPED | BATTLE_END_SIDE_GONE))
                    ? PRIORITY_REACTION + 1
                    : NUM_PRIORITIES);
            g_BattleWork.pendingActionPriority = -1;

            for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                g_BattleData.actors[i].status = g_BattleState.combatant[i].status & visibleStatusMask;
            }

            BattleRunFrame();
            BattleProcessTimers();
            BattleProcessEventQueue(EVENT_QUEUE_MAIN);

            while (BattleProcessStatusChanges()) {
                // Spin until all status changes have been processed
            }

            BattleReleaseUnitReservedItems(BATTLE_UNIT_NONE);

            for (i = 0; i < NUM_PARTY; i++) {
                g_BattleWork.party[i].limitBarUI = g_BattleWork.party[i].limitBar;
            }

            for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                g_BattleData.actors[i].status = g_BattleState.combatant[i].status & visibleStatusMask;
                g_BattleData.actors[i].displayStatus = g_BattleData.actors[i].status;
            }

            BattleRunFrameIfActionQueued();
            BattleProcessEventQueue(EVENT_QUEUE_MAIN);
            BattleUpdateUnitMasks();
            BattleInitTurnWorkHPMP();

            if (g_BattleWork.pendingActionPriority != -1) {
                done = 0;
            }

            for (i = 0; i < NUM_PARTY; i++) {
                if (g_BattleWork.party[i].curMP != g_BattleState.combatant[i].curMP) {
                    BattleQueueEvent(EVENT_QUEUE_VSYNC, i, VSYNC_EVENT_MENU_LIST_FLAGS, MENU_LIST_DIRTY_ALL);
                }
                g_BattleWork.party[i].curMP = g_BattleState.combatant[i].curMP;
            }

            // Flag a side with no unpetrified units left
            g_BattleState.cycleFlags &= ~(BATTLE_END_SIDE_GONE | BATTLE_END_DEFEAT);
            mask = g_BattleData.unitPresentMask & ~g_BattleWork.petrifiedMask;
            if (!(mask & ALLY_TEAM_MASK)) {
                g_BattleState.cycleFlags |= BATTLE_END_DEFEAT | BATTLE_END_SIDE_GONE;
            } else if (!(mask & ENEMY_TEAM_MASK)) {
                g_BattleState.cycleFlags |= BATTLE_END_SIDE_GONE;
            }

            // The countdown timer ran out
            if ((g_BattleData.flags & EVENT_BATTLE_COUNTDOWN) && !Savemap.countdown_timer_seconds) {
                g_BattleState.cycleFlags |= BATTLE_END_TIME_OUT | BATTLE_END_SIDE_GONE;
                g_BattleParams.mode |= EVENT_BATTLE_COUNTDOWN;
                g_BattleData.activeEncounter.setup.flags &= ~SETUP_VICTORY_POSE;
            }

            if ((g_BattleState.setupFlags & BATTLE_MODE_KEEP_ENEMY_HP) &&
                (g_BattleWork.nextOrderToAssign[PRIORITY_REACTION] ==
                 g_BattleWork.nextOrderToExecute[PRIORITY_REACTION])) {
                s32 enemyMask = g_BattleData.unitPresentMask & prevMask & ENEMY_TEAM_MASK;
                if ((prevMask & ENEMY_TEAM_MASK) != enemyMask && enemyMask && BattleAskOtherParty()) {
                    break;
                }
                prevMask = g_BattleData.unitPresentMask;
            }
            if (g_BattleState.cycleFlags & BATTLE_END_ESCAPE_EFFECT) {
                break;
            }
        }

        if ((g_BattleData.flags & EVENT_BATTLE_SQUARE) && (g_BattleState.cycleFlags & BATTLE_END_ESCAPED)) {
            g_BattleState.cycleFlags = (g_BattleState.cycleFlags & ~BATTLE_END_ESCAPED) | BATTLE_END_DEFEAT;
        }

        // Load the next scene if this is a multi-part battle
        sceneId = 0xFFFF;
        if (!(g_BattleState.cycleFlags &
              (BATTLE_END_DEFEAT | BATTLE_END_ESCAPED | BATTLE_END_ESCAPE_EFFECT | BATTLE_END_TIME_OUT))) {
            sceneId = g_BattleData.activeEncounter.setup.nextSceneID;
            if (g_BattleData.flags & EVENT_BATTLE_SQUARE) {
                sceneId = BattleSquareSelectNextScene();
            }
        }
    }

    // Load the Battle results entry point
    SysLoadYamadaFile(BATTLE_BATRES, (void*)BATTLE_LOAD_ADDR, NULL);
    SystemCdWaitCallback(BattleRunFrame);
    SysGzipBinDecompress((GzHeader*)BATTLE_LOAD_ADDR, (u8*)BATTLE_UNPACK_ADDR);

    BattleResultsMain();

    // Restore the saved party members in the Savemap at the end
    for (i = 0; i < LEN(Savemap.partyID); i++) {
        Savemap.partyID[i] = g_BattlePartyIDs[i];
    }

    g_GameState = GAMESTATE_FIELD;
}

const BattleCmdDefault g_BattleCmdDefaults[38] = {
    {0, 0, 0},
    {ANIM_ATTACK, FORMULA_IDS(1, DMG_FORMULA_PHYSICAL), 0}, // CMD_ATTACK
    {ANIM_MAGIC, 0, 0}, // CMD_MAGIC
    {ANIM_SUMMON, 0, 0}, // CMD_SUMMON
    {ANIM_USE_ITEM_ON_ENEMY, FORMULA_IDS(3, DMG_FORMULA_ITEM), 0}, // CMD_ITEM
    {ANIM_STEAL, 0, ACTION_NO_DAMAGE | ACTION_STEAL}, // CMD_STEAL
    {ANIM_SENSE, 0, ACTION_NO_DAMAGE | ACTION_LONG_REACH | 0x400}, // CMD_SENSE; nothing tests 0x400
    {ANIM_USE_ITEM_ON_ENEMY, FORMULA_IDS(0, DMG_FORMULA_COIN), 0}, // CMD_COIN
    {ANIM_USE_ITEM_ON_ENEMY, FORMULA_IDS(0, DMG_FORMULA_THROW), 0}, // CMD_THROW
    {ANIM_MORPH, FORMULA_IDS(11, DMG_FORMULA_PHYSICAL), ACTION_MORPH}, // CMD_MORPH
    {ANIM_DEATHBLOW, FORMULA_IDS(1, DMG_FORMULA_PHYSICAL), 0}, // CMD_DEATHBLOW
    {ANIM_MANIPULATE, FORMULA_IDS(9, DMG_FORMULA_NONE), 0}, // CMD_MANIPULATE
    {0, 0, 0}, // CMD_MIME
    {ANIM_ENEMY_SKILL, 0, 0}, // CMD_ENEMY_SKILL
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {ANIM_MUG, FORMULA_IDS(1, DMG_FORMULA_PHYSICAL), ACTION_STEAL}, // CMD_MUG
    {0, FORMULA_IDS(1, DMG_FORMULA_PHYSICAL), ACTION_NO_DAMAGE}, // CMD_CHANGE
    {0, 0, 0}, // CMD_DEFEND
    {0, 0, 0}, // CMD_LIMIT
    {ANIM_MAGIC, 0, 0}, // CMD_W_MAGIC
    {ANIM_SUMMON, 0, 0}, // CMD_W_SUMMON
    {ANIM_USE_ITEM_ON_ENEMY, 0, 0}, // CMD_W_ITEM
    {ANIM_SLASH_ALL, FORMULA_IDS(1, DMG_FORMULA_PHYSICAL), 0}, // CMD_SLASH_ALL
    {ANIM_2X_CUT, FORMULA_IDS(1, DMG_FORMULA_PHYSICAL), ACTION_KEEP_CAMERA}, // CMD_2X_CUT
    {ANIM_FLASH, FORMULA_IDS(1, DMG_FORMULA_PHYSICAL), ACTION_NO_DAMAGE}, // CMD_FLASH
    {ANIM_4X_CUT, FORMULA_IDS(1, DMG_FORMULA_PHYSICAL), ACTION_KEEP_CAMERA}, // CMD_4X_CUT
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0}, // CMD_ENEMY_ATTACK
    {0, 0, 0}, // CMD_SHOW_MESSAGE
    {0, 0, 0}, // CMD_RUN_SCRIPT
    {ANIM_HURT, FORMULA_IDS(0, DMG_FORMULA_MAX_PERCENT), 0}, // CMD_POISON_TICK
    {0, 0, 0}, // CMD_WAIT_MESSAGES
    {0, 0, 0}, // CMD_KO
};

// The steps of every command, one row for each
const u8 g_BattleCmdOpcodeStream[109] = {
    CMD_OPCODE_DELIM,
    CMD_OP_LOAD_WEAPON, CMD_OP_EXECUTE, CMD_OPCODE_DELIM, // CMD_ATTACK
    CMD_OP_RESOLVE_MAGIC_INDEX, CMD_OP_LOAD_ATTACK, CMD_OP_EXECUTE, CMD_OPCODE_DELIM, // CMD_MAGIC
    CMD_OP_RESOLVE_SUMMON_INDEX, CMD_OP_LOAD_ATTACK, CMD_OP_EXECUTE, CMD_OPCODE_DELIM, // CMD_SUMMON
    CMD_OP_USE_ITEM, CMD_OP_LOAD_ITEM, CMD_OP_EXECUTE, CMD_OPCODE_DELIM, // CMD_ITEM
    CMD_OP_SET_WEAPON_TARGETS, CMD_OP_EXECUTE, CMD_OPCODE_DELIM, // CMD_STEAL
    CMD_OP_SELECT_TARGETS, CMD_OP_SENSE, CMD_OP_EXECUTE, CMD_OPCODE_DELIM, // CMD_SENSE
    CMD_OP_SETUP_COIN_THROW, CMD_OP_EXECUTE, CMD_OPCODE_DELIM, // CMD_COIN
    CMD_OP_SETUP_THROW, CMD_OP_EXECUTE, CMD_OPCODE_DELIM, // CMD_THROW
    CMD_OP_LOAD_WEAPON, CMD_OP_MORPH, CMD_OP_EXECUTE, CMD_OPCODE_DELIM, // CMD_MORPH
    CMD_OP_LOAD_WEAPON, CMD_OP_DEATHBLOW, CMD_OP_EXECUTE, CMD_OPCODE_DELIM, // CMD_DEATHBLOW
    CMD_OP_MANIPULATE, CMD_OP_EXECUTE, CMD_OPCODE_DELIM, // CMD_MANIPULATE
    CMD_OP_MIME, CMD_OPCODE_DELIM, // CMD_MIME
    CMD_OP_RESOLVE_ENEMY_SKILL_INDEX, CMD_OP_LOAD_ATTACK, CMD_OP_EXECUTE, CMD_OPCODE_DELIM, // CMD_ENEMY_SKILL
    CMD_OPCODE_DELIM,
    CMD_OPCODE_DELIM,
    CMD_OPCODE_DELIM,
    CMD_OP_LOAD_WEAPON, CMD_OP_EXECUTE, CMD_OPCODE_DELIM, // CMD_MUG
    CMD_OP_CHANGE_ROW, CMD_OP_TARGET_SELF, CMD_OP_QUEUE_CURRENT_EFFECT, CMD_OPCODE_DELIM, // CMD_CHANGE
    CMD_OP_DEFEND, CMD_OPCODE_DELIM, // CMD_DEFEND
    CMD_OP_RESOLVE_LIMIT_INDEX, CMD_OP_LOAD_ATTACK, CMD_OP_EXECUTE, CMD_OPCODE_DELIM, // CMD_LIMIT
    CMD_OP_RESOLVE_MAGIC_INDEX, CMD_OP_LOAD_ATTACK, CMD_OP_EXECUTE, CMD_OPCODE_DELIM, // CMD_W_MAGIC
    CMD_OP_RESOLVE_SUMMON_INDEX, CMD_OP_LOAD_ATTACK, CMD_OP_EXECUTE, CMD_OPCODE_DELIM, // CMD_W_SUMMON
    CMD_OP_USE_ITEM, CMD_OP_LOAD_ITEM, CMD_OP_EXECUTE, CMD_OPCODE_DELIM, // CMD_W_ITEM
    CMD_OP_LOAD_WEAPON, CMD_OP_EXECUTE, CMD_OPCODE_DELIM, // CMD_SLASH_ALL
    CMD_OP_2X_CUT, CMD_OP_LOAD_WEAPON, CMD_OP_EXECUTE, CMD_OPCODE_DELIM, // CMD_2X_CUT
    CMD_OP_LOAD_WEAPON, CMD_OP_FLASH, CMD_OP_EXECUTE, CMD_OPCODE_DELIM, // CMD_FLASH
    CMD_OP_4X_CUT, CMD_OP_LOAD_WEAPON, CMD_OP_EXECUTE, CMD_OPCODE_DELIM, // CMD_4X_CUT
    CMD_OPCODE_DELIM,
    CMD_OPCODE_DELIM,
    CMD_OPCODE_DELIM,
    CMD_OPCODE_DELIM,
    CMD_OP_RESOLVE_ENEMY_ATTACK, CMD_OP_LOAD_ATTACK, CMD_OP_EXECUTE, CMD_OPCODE_DELIM, // CMD_ENEMY_ATTACK
    CMD_OP_SHOW_MESSAGE, CMD_OPCODE_DELIM, // CMD_SHOW_MESSAGE
    CMD_OP_RUN_SCRIPT, CMD_OPCODE_DELIM, // CMD_RUN_SCRIPT
    CMD_OP_POISON_TICK, CMD_OP_EXECUTE, CMD_OPCODE_DELIM, // CMD_POISON_TICK
    CMD_OP_WAIT_MESSAGES, CMD_OPCODE_DELIM, // CMD_WAIT_MESSAGES
    CMD_OP_ENEMY_DEATH, CMD_OP_QUEUE_CURRENT_EFFECT, CMD_OPCODE_DELIM, // CMD_KO
};

const BattleDoubleCommand g_BattleDoubleCommands[3] = {
    {CMD_W_MAGIC, CMD_MAGIC},
    {CMD_W_SUMMON, CMD_SUMMON},
    {CMD_W_ITEM, CMD_ITEM},
};

#define SCRATCHPAD_WORDS 256

// Runs one queued action: sets up g_CurrentAction, runs the command's opcode handlers, then records
// it for Mime and runs the targets' reactions. Stops early if a handler raises an engine error
void BattleCmdScriptDispatch(BattleActionEntry* entry) {

    ActiveCharCommandMenu* cmdMenu;
    s32 hitMask;
    s32 provokedMask;
    s32 killedMask;
    s32 mask;
    s32 mimeContext;
    s32 offset;
    s32 opcode;
    s32 unitSlot;
    s32 i;

    g_BattleWork.isQueueExecuting = 0;
    SysNextRndTablePos();

    if (entry->priority >= PRIORITY_AI) {
#ifdef RECORD_ACTION_BEFORE_AI
        g_BattleWork.hitReactedUnitMask = 1 << entry->unitSlot;
    }

    g_BattleState.lastActionCmdIndex = entry->cmdIndex & CMD_INDEX_MASK;
    g_BattleState.lastActionRelIndex = entry->attackIndex;
#else
        g_BattleWork.hitReactedUnitMask = 0;
    }
#endif

    if (entry->priority) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            BattleRunUnitScript(i, AI_SCRIPT_BEFORE_ACTION, PRIORITY_REACTION);
        }
    }

    // g_CurrentAction is in the scratchpad
    for (i = 0; i < SCRATCHPAD_WORDS; i++) {
        ((s32*)g_CurrentAction)[i] = 0;
    }

    unitSlot = entry->unitSlot;

    // BattleActionMime queues copies in history order. A skipped command
    // leaves a hole, so take the first unconsumed context for this actor.
    mimeContext = -1;
    if (entry->cmdIndex & CMD_FLAG_MIMED) {
        for (i = 0; i < LEN(g_BattleWork.party[unitSlot].mimeContexts); i++) {
            if (g_BattleWork.party[unitSlot].mimeContexts[i] != MIME_CONTEXT_EMPTY) {
                mimeContext = g_BattleWork.party[unitSlot].mimeContexts[i];
                g_BattleWork.party[unitSlot].mimeContexts[i] = MIME_CONTEXT_EMPTY;
                break;
            }
        }
    }

    entry->cmdIndex &= CMD_INDEX_MASK;
    if (unitSlot < NUM_PARTY && (g_BattleState.combatant[unitSlot].status & STATUS_FROG) &&
        entry->cmdIndex == BattleGetAttackCommandId(unitSlot)) {
        entry->cmdIndex = CMD_ATTACK;
        entry->targetMask = SysSelectRandomBit(entry->targetMask);
    }

    g_CurrentAction->actorSlot = unitSlot;
    g_CurrentAction->queuedCmdIndex = entry->cmdIndex;
    g_CurrentAction->relativeActionIndex = entry->attackIndex;
    g_CurrentAction->allowedTargetsMask = entry->targetMask;
    g_CurrentAction->characterLevel = g_BattleState.combatant[unitSlot].level;
    g_CurrentAction->attackerStatus = g_BattleState.combatant[unitSlot].status;
    g_CurrentAction->queueEntryType = QUEUE_ENTRY_ACTION;
    g_CurrentAction->animId = g_BattleCmdDefaults[g_CurrentAction->queuedCmdIndex].animId;
    g_CurrentAction->formulaIds = g_BattleCmdDefaults[g_CurrentAction->queuedCmdIndex].formulaIds;
    g_CurrentAction->actionFlags = g_BattleCmdDefaults[g_CurrentAction->queuedCmdIndex].flags;
    g_CurrentAction->enabledMagicIndex = MAGIC_SLOT_NONE;
    g_CurrentAction->impactSfxIds[0] = -1;
    g_CurrentAction->impactSfxIds[1] = -1;
    g_CurrentAction->impactSfxIds[2] = -1;
    g_CurrentAction->impactEffectId = -1;
    g_CurrentAction->enemyTypeIndex = -1;
    g_CurrentAction->attackFlags = -1;
    g_CurrentAction->cameraIdSingle = -1;
    g_CurrentAction->cameraIdMulti = -1;
    g_CurrentAction->effectId = -1;
    g_CurrentAction->failReasonTextId = -1;
    g_CurrentAction->endTextId = -1;
    g_CurrentAction->actorMask = 1 << unitSlot;
    g_CurrentAction->sequenceLength = 1;
    g_CurrentAction->statusChangeChance = 255;
    g_CurrentAction->initialTargetMask = g_CurrentAction->allowedTargetsMask;
    g_CurrentAction->displayActionIndex = g_CurrentAction->relativeActionIndex;

    for (i = 0; i < LEN(g_CurrentAction->sequenceActions); i++) {
        g_CurrentAction->sequenceActions[i] = 0xFF;
    }

    if (!g_CurrentAction->initialTargetMask) {
        if (unitSlot < NUM_PARTY) {
            g_CurrentAction->actionFlags |= ACTION_MULTI_TARGET;
        }
    } else if (SysCountActiveBits(g_CurrentAction->initialTargetMask) >= 2) {
        g_CurrentAction->actionFlags |= ACTION_MULTI_TARGET;
    }

    g_CurrentAction->targetFlags = 0xFF;
    if (g_CurrentAction->queuedCmdIndex < LEN(g_BattleCommandTable)) {
        g_CurrentAction->targetFlags = g_BattleCommandTable[g_CurrentAction->queuedCmdIndex].targetFlags;
    }

    if (mimeContext != -1) {
        if (mimeContext >> MIME_QUADRA_SHIFT) {
            BattleSetQuadraMagic(mimeContext >> MIME_QUADRA_SHIFT);
        }
        g_CurrentAction->materiaEffects = mimeContext & MIME_EFFECTS_MASK;
        g_CurrentAction->actionFlags |= ACTION_MIMED;
    }

    if (unitSlot < NUM_PARTY) {
        BattleSetEnabledMagicIndex(unitSlot);

        cmdMenu = g_ActiveCharacters[unitSlot].commandMenu;
        // clang-format off
#ifdef MIME_SKIP_COMMAND_MENU
        // Earlier versions still run the All use and target checks below.
        if (!(g_CurrentAction->actionFlags & ACTION_MIMED))
#endif
            for (i = 0; i < NUM_BATTLE_COMMANDS; i++) {
                if (cmdMenu[i].id != g_CurrentAction->queuedCmdIndex) {
                    continue;
                }

#ifdef MIME_SKIP_COMMAND_MENU
                if (g_BattleWork.currentAction.priority >= PRIORITY_LIMIT) {
#else
                if (g_BattleWork.currentAction.priority >= PRIORITY_LIMIT &&
                    !(g_CurrentAction->actionFlags & ACTION_MIMED)) {
#endif
                    g_CurrentAction->materiaEffects = cmdMenu[i].materiaEffectFlags;
                }
                // clang-format on

                switch (g_CurrentAction->queuedCmdIndex) {
                case CMD_STEAL:
                case CMD_SENSE:
                case CMD_MORPH:
                case CMD_DEATHBLOW:
                case CMD_MANIPULATE:
                case CMD_MUG:
                    // Using these commands on several targets spends one "All" use
                    if (g_CurrentAction->actionFlags & ACTION_MULTI_TARGET) {
                        if (cmdMenu[i].allCount) {
                            cmdMenu[i].allCount--;
                            BattleQueueEvent(EVENT_QUEUE_MAIN, unitSlot, MAIN_EVENT_MENU_LIST_FLAGS,
                                             MENU_LIST_DIRTY_COMMAND);
                        } else {
                            g_CurrentAction->actionFlags |= ACTION_ALL_USED_UP;
                        }
                    }
                    g_CurrentAction->targetFlags = cmdMenu[i].targetFlags;
                    break;
                }

                break;
            }
    }

    if (g_BattleWork.turn[unitSlot].miscFlags & BATTLE_MISC_LUCKY7) {
        g_BattleWork.turn[unitSlot].miscFlags &= ~BATTLE_MISC_LUCKY7;
        if (g_BattleWork.turn[unitSlot].prevHP == LUCKY_7777) {
            g_BattleWork.bannerStringId = BATTLE_TEXT_LUCKY_7777;
            g_BattleWork.bannerFramesLeft = 47;
        }
    }

    // Remap W-Magic / W-Summon / W-Item as their base command
    g_CurrentAction->cmdIndex = g_CurrentAction->queuedCmdIndex;
    for (i = 0; i < LEN(g_BattleDoubleCommands); i++) {
        if (g_CurrentAction->cmdIndex == g_BattleDoubleCommands[i].from) {
            g_CurrentAction->cmdIndex = g_BattleDoubleCommands[i].to;
        }
    }

    if (g_CurrentAction->queuedCmdIndex < LEN(g_BattleCommandTable)) {
        g_CurrentAction->cameraIdSingle =
            g_BattleCommandTable[g_CurrentAction->queuedCmdIndex].cameraMovementSingleTarget;
        g_CurrentAction->cameraIdMulti =
            g_BattleCommandTable[g_CurrentAction->queuedCmdIndex].cameraMovementMultipleTargets;
    }

    if (unitSlot >= START_ENEMY) {
        g_CurrentAction->enemyTypeIndex = g_BattleData.activeEncounter.formation[unitSlot - START_ENEMY].enemyTypeIndex;
    }

    if (g_BattleWork.turn[unitSlot].miscFlags & BATTLE_MISC_SNEAK_ATTACK) {
        s16 msgArgs = unitSlot;
        BattleAddStringToDisplay(unitSlot, BATTLE_TEXT_CAUGHT_BY_SURPRISE, 1, &msgArgs);
        g_BattleWork.turn[unitSlot].miscFlags &= ~BATTLE_MISC_SNEAK_ATTACK;
    }

    // Give up on an engine error
    offset = g_BattleCmdOpcodeOffs[g_CurrentAction->queuedCmdIndex];
    while ((opcode = g_BattleCmdOpcodeStream[offset++]) != CMD_OPCODE_DELIM) {
        g_BattleActionHandlers[opcode]();

        if (g_EngineErrorCode >= 0) {
            return;
        }
    }

    BattleKeepLastTargetKillFlag();

    // Record a party member's command (except Mime itself) for Mime to copy
    if (unitSlot < NUM_PARTY && g_CurrentAction->queuedCmdIndex != CMD_MIME &&
        g_CurrentAction->queuedCmdIndex < LEN(g_BattleCommandTable)) {
        s32 turnCount = g_BattleWork.turn[unitSlot].turnCount;
        s32 j;

        for (j = 0; j < LEN(g_BattleWork.postExecAction); j++) {
            if (entry->priority == PRIORITY_FOLLOW_UP) {
                continue;
            }

            // Mime history reuses the queue's order byte for the actor's turn
            // count. The original range check also accepts commands after W-Item.
            if (g_BattleWork.postExecAction[j].unitSlot == unitSlot &&
                (u8)g_BattleWork.postExecAction[j].orderInPriority == turnCount &&
                g_CurrentAction->queuedCmdIndex >= CMD_W_MAGIC) {
                continue;
            }

            g_BattleWork.postExecAction[j].unitSlot = unitSlot;
            g_BattleWork.postExecAction[j].orderInPriority = turnCount;
            g_BattleWork.postExecAction[j].cmdIndex = g_CurrentAction->queuedCmdIndex;
            g_BattleWork.postExecAction[j].attackIndex = g_CurrentAction->relativeActionIndex;
            g_BattleWork.postExecAction[j].targetMask = g_CurrentAction->initialTargetMask;

            g_BattleWork.postExecContext[j] = g_CurrentAction->materiaEffects;
            if (g_CurrentAction->quadraLevel) {
                g_BattleWork.postExecContext[j] |= g_CurrentAction->quadraLevel << MIME_QUADRA_SHIFT;
            }

            // Mark the next record empty
            if (j + 1 < LEN(g_BattleWork.postExecAction)) {
                g_BattleWork.postExecAction[j + 1].unitSlot = -1;
            }
            break;
        }
    }

    if (g_CurrentAction->actionFlags & ACTION_ADDED_CUT) {
        BattleQueueImmediateAction(unitSlot, PRIORITY_FOLLOW_UP, CMD_ATTACK, 0, g_CurrentAction->initialTargetMask);
    }

    if (g_CurrentAction->cmdIndex == CMD_SENSE) {
        g_CurrentAction->hitMask = 0;
        g_CurrentAction->provokedMask = 0;
    }

    g_BattleState.attackCategoryFlags = g_CurrentAction->attackFlags;
    g_BattleState.lastActionCmdIndex = g_CurrentAction->queuedCmdIndex;
    g_BattleState.lastActionRelIndex = g_CurrentAction->relativeActionIndex;
    g_BattleState.lastActionIndex = g_CurrentAction->absoluteActionIndex;
    g_BattleState.lastActionElements = g_CurrentAction->elements;

    mask = ~(g_BattleWork.escapedUnitMask | g_BattleWork.ejectedUnitMask);
    hitMask = g_CurrentAction->hitMask & mask;
    provokedMask = g_CurrentAction->provokedMask & mask;
    killedMask = g_CurrentAction->killedMask & mask;

    // Run the targets' reaction scripts
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        const s32 noCounterHitStatusMask =
            STATUS_SLEEP | STATUS_STOP | STATUS_PETRIFY | STATUS_MANIPULATE | STATUS_PARALYSIS;

        if ((killedMask >> i) & 1) {
            g_BattleState.combatant[i].attackerMask = 1 << unitSlot;
            BattleProcessUnitKilled(unitSlot, i, 0);
            continue;
        }

        if (!((hitMask >> i) & 1) || ((g_BattleWork.hitReactedUnitMask >> i) & 1) ||
            (g_BattleState.combatant[i].status & noCounterHitStatusMask)) {
            continue;
        }

        g_BattleWork.hitReactedUnitMask |= 1 << i;
        g_BattleState.combatant[i].attackerMask = 1 << unitSlot;
        BattleRunUnitScript(i, AI_SCRIPT_HIT, PRIORITY_REACTION);

        if (!((provokedMask >> i) & 1)) {
            continue;
        }

        if (unitSlot >= START_ENEMY) {
            BattleAddAutoBattleActionByChance(i, COUNTER_TRIGGER_HIT);
        }

        if (g_BattleState.attackCategoryFlags & ATTACK_MAGICAL) {
            g_BattleState.combatant[i].magAttackerMask = 1 << unitSlot;
            BattleRunUnitScript(i, AI_SCRIPT_MAG_HIT, PRIORITY_REACTION);
        } else {
            g_BattleState.combatant[i].physAttackerMask = 1 << unitSlot;
            BattleRunUnitScript(i, AI_SCRIPT_PHYS_HIT, PRIORITY_REACTION);
        }
    }

    BattleCheckAllLucky7s();

#ifdef MIME_CHAINED_TURNS
    // The countdown starts on Mime itself and is global. Any intervening
    // dispatch also consumes a step, even if it belongs to a different unit.
    if (g_BattleMimedActionsLeft) {
        g_BattleMimedActionsLeft--;
        return;
    }

#endif
    if (entry->priority < PRIORITY_FOLLOW_UP) {
        g_BattleWork.turn[unitSlot].turnCount++;
    }
}

static void BattleSetFocusedActor(s32 unitSlot) {
    s32 i;

    if (g_BattleFocusedUnit != -1) {
        if (g_BattleFocusedUnit == unitSlot) {
            return;
        }
        for (i = 0; i < LEN(g_BattleWork.actionQueue); i++) {
            if (g_BattleWork.actionQueue[i].priority == PRIORITY_COMMAND &&
                g_BattleWork.actionQueue[i].unitSlot == g_BattleFocusedUnit) {
                break;
            }
        }
        if (i == LEN(g_BattleWork.actionQueue)) {
            g_BattleWork.turn[g_BattleFocusedUnit].turnCount++;
            BattleReleaseUnitReservedItems(g_BattleFocusedUnit);
            BattleQueueEvent(EVENT_QUEUE_VSYNC, g_BattleFocusedUnit, VSYNC_EVENT_RESET_ATB, 0);
        }
    }
    g_BattleFocusedUnit = unitSlot;
}

void BattleClearFocusedActor(s32 unitSlot) {
    if (g_BattleFocusedUnit == unitSlot) {
        g_BattleFocusedUnit = -1;
    }
}

// Search tiers below priorityLimit, restarting at reactions after a main AI script.
// Return 1 when the scan reaches the cutoff. Consuming a canceled order
// still returns 0, so the caller will run another pass.
s32 BattleExecuteQueuedActions(s32 priorityLimit) {
    s32 restartAtReaction;
    s32 forceEnemyAttack;
    s32 unitSlot;
    s32 priority;
    s32 slot;
    s32 member;

    do {
        restartAtReaction = 0;
        for (priority = PRIORITY_REACTION; priority < priorityLimit; priority++) {
            g_BattleWork.currentQueuePriority = priority;
            if (g_BattleWork.nextOrderToExecute[priority] == g_BattleWork.nextOrderToAssign[priority]) {
                continue;
            }

            // Each tier is a FIFO: find the entry holding this tier's next order
            // number (see BattleScheduleAction for the enqueue side)
            for (slot = 0; slot < LEN(g_BattleWork.actionQueue); slot++) {
                if (g_BattleWork.actionQueue[slot].priority == priority &&
                    (u8)g_BattleWork.actionQueue[slot].orderInPriority == g_BattleWork.nextOrderToExecute[priority]) {
                    g_BattleWork.currentAction = g_BattleWork.actionQueue[slot];
                    g_BattleWork.actionQueue[slot].priority = PRIORITY_EMPTY;
                    break;
                }
            }

            // Advance even if this order is missing. A canceled entry ends
            // the pass. A dead actor can still run a reaction.
            g_BattleWork.nextOrderToExecute[priority]++;

            if (slot == LEN(g_BattleWork.actionQueue)) {
                continue;
            }

            unitSlot = g_BattleWork.currentAction.unitSlot;
            if (unitSlot == ACTION_CANCELED_SLOT) {
                break;
            }

            if (unitSlot != FORMATION_SCRIPT_SLOT) {
                if (g_BattleState.combatant[unitSlot].actorId == -1) {
                    break;
                }

                if (priority > PRIORITY_REACTION && g_BattleState.combatant[unitSlot].status & STATUS_DEATH) {
                    break;
                }

                if (priority >= PRIORITY_LIMIT) {
                    if (g_BattleWork.turn[unitSlot].atbIncrement == 0) {
                        // A second stopped turn for the same actor replaces the first.
                        g_BattleWork.delayedActions[unitSlot] = g_BattleWork.currentAction;
                        break;
                    }

                    BattleSetFocusedActor(unitSlot);
                }
            }

            forceEnemyAttack = 0;
            if (g_BattleWork.currentAction.cmdIndex == CMD_DEFERRED) {
                s32 attackId = 0;

                if (unitSlot >= START_ENEMY) {
                    SceneEnemy* enemy = g_BattleWork.turn[unitSlot].enemy;
                    s32 status = g_BattleState.combatant[unitSlot].status;
                    if (status & STATUS_SILENCE) {
                        if (!(enemy->silenceFlags & 1)) {
                            forceEnemyAttack = 1;
                        }
                    }
                    if (status & STATUS_BERSERK) {
                        forceEnemyAttack = 1;
                    }

                    if (forceEnemyAttack) {
                        attackId = enemy->manipAttackIDs[0];
                    }
                }

                if (g_BattleState.combatant[unitSlot].status & STATUS_MANIPULATE) {
                    break;
                }

                if (forceEnemyAttack) {
                    BattleQueueImmediateAction(unitSlot, PRIORITY_AI, CMD_ENEMY_ATTACK,
                                               BattleGetSceneAttackIndex(attackId), 0);
                } else if (g_BattleState.combatant[unitSlot].stateFlags & UNIT_AI_CONTROLLED) {
                    BattleUpdateBacklogState(1);
                    BattleRunUnitScript(unitSlot, AI_SCRIPT_MAIN, PRIORITY_AI);

                    // The script queued nothing
                    if (g_BattleWork.nextOrderToExecute[PRIORITY_AI] == g_BattleWork.nextOrderToAssign[PRIORITY_AI]) {
                        BattleSetFocusedActor(unitSlot);
                    }
                    restartAtReaction = 1;
                }
            } else {
                if (g_BattleState.setupFlags & BATTLE_MODE_LIMIT_ONLY) {
                    for (member = 0; member < NUM_PARTY; member++) {
                        BattleQueueEvent(EVENT_QUEUE_VSYNC, member, VSYNC_EVENT_CLOSE_MENU, 0);
                    }
                }

                if (unitSlot < NUM_PARTY && g_BattleWork.currentAction.priority >= PRIORITY_LIMIT &&
                    g_BattleState.combatant[unitSlot].status & STATUS_BERSERK) {
                    g_BattleWork.currentAction.cmdIndex = BattleGetAttackCommandId(unitSlot);
                    g_BattleWork.currentAction.attackIndex = 0;
                    g_BattleWork.currentAction.targetMask = 0;
                    BattleCancelQueuedActions(unitSlot, PRIORITY_COMMAND);
                }

                BattleCmdScriptDispatch(&g_BattleWork.currentAction);
            }

            BattleExecFormationAIScripts();
            break;
        }
    } while (restartAtReaction);

    if (priority == priorityLimit) {
        BattleSetFocusedActor(-1);
    }
    return priority == priorityLimit;
}

void BattleCmdScriptInitTbl(void) {
    s32 next;
    s32* out;
    u32 i;
    u32 delim;

    i = 0;
    next = 0;
    delim = CMD_OPCODE_DELIM;
    out = g_BattleCmdOpcodeOffs;
    for (; i < LEN(g_BattleCmdOpcodeStream); i++) {
        if (i == next) {
            *out++ = i;
        }
        if (g_BattleCmdOpcodeStream[i] == delim) {
            next = i + 1;
        }
    }
}

void BattleCheckAllLucky7s(void) {
    s32 i;

    for (i = 0; i < NUM_PARTY; i++) {
        if (g_BattleState.combatant[i].curHP == LUCKY_7777 && !(g_BattleWork.turn[i].miscFlags & BATTLE_MISC_LUCKY7)) {
            if (g_BattleWork.lucky7777Count++ < 64) {
                g_BattleWork.turn[i].miscFlags |= BATTLE_MISC_LUCKY7;
                BattleQueueImmediateAction(i, PRIORITY_COUNTER, CMD_ATTACK, 0, 0);
            }
        }
    }
}

// Attempts to steal an item from the target and queues the text result for the player
void BattleAttemptStealFromEnemy(void) {
    s32 targetSlot = g_CurrentAction->targetSlot;
    u16 itemId = 0;
    s32 textId = BATTLE_TEXT_NOTHING_TO_STEAL;

    if (g_CurrentAction->targetEnemyTypeIndex != -1) {
        SceneEnemy* enemy = &g_BattleWork.enemy[g_CurrentAction->targetEnemyTypeIndex];
        if (BattlePickEnemyItem(enemy, ITEM_RATE_STEAL, 1, 0) != ITEM_NONE &&
            !(g_BattleWork.turn[targetSlot].miscFlags & BATTLE_MISC_UNSTEALABLE)) {
            s32 levelDiff = g_CurrentAction->characterLevel + 40 - g_CurrentAction->targetLevel;
            if (g_BattleWork.turn[g_CurrentAction->actorSlot].accessoryEffectId == ACCESSORY_EFFECT_SNEAK_GLOVE &&
                levelDiff < 100) {
                levelDiff = 100;
            }
            itemId = BattlePickEnemyItem(enemy, ITEM_RATE_STEAL, 0, levelDiff * 512 / 100);
            if (itemId == ITEM_NONE) {
                textId = BATTLE_TEXT_STEAL_FAILED;
            } else {
                BattleQueueEvent(EVENT_QUEUE_VSYNC, g_CurrentAction->actorSlot, VSYNC_EVENT_RECEIVE_ITEM, itemId);
                textId = BATTLE_TEXT_STOLE_ITEM;
                g_BattleWork.turn[targetSlot].miscFlags |= BATTLE_MISC_UNSTEALABLE;
            }
        }
    }

    BattleAddStringToDisplay(g_CurrentAction->actorSlot, textId, 1, &itemId);
}

void BattleApplyMateriaEffects(s32 effects) {
    if (effects & MATERIA_EFFECT_MP_ABSORB) {
        g_CurrentAction->actionFlags |= ACTION_MP_ABSORB;
    }
    if (effects & MATERIA_EFFECT_HP_ABSORB) {
        g_CurrentAction->actionFlags |= ACTION_HP_ABSORB;
    }
    if (effects & MATERIA_EFFECT_STEAL) {
        g_CurrentAction->actionFlags |= ACTION_STEAL;
    }
    if (effects & MATERIA_EFFECT_ADDED_CUT) {
        g_CurrentAction->actionFlags |= ACTION_ADDED_CUT;
    }
    if (effects & MATERIA_EFFECT_POWER) {
        g_CurrentAction->powerBonusPercent = (effects >> 5) * 10;
    }
}
