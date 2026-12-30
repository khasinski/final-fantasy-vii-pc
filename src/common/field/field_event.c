//! PSYQ=3.3 CC1=2.6.3 COMM=true

#include <game.h>
#include <libetc.h>
#include "field/field_private.h"
#include <field/field_opcodes.h>

// The versions of the scripts that this code reads, and the numbers of SystemError for all others
#define EVENT_DATA_VERSION 2
#define EVENT_VERSION 5
#define ERROR_DATA_TOO_OLD 10
#define ERROR_EVENT_TOO_OLD 11
#define ERROR_TOO_NEW 12

#define OPCODES_PER_UPDATE 8 // that an entity runs at most before it is the turn of the next one

#ifndef NO_EVENT_DEBUGGER
// upper and lower case hex digits
char g_FieldDebugDigits[32] = {
    '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F',
    '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'a', 'b', 'c', 'd', 'e', 'f',
};
#endif
s32 (*g_FieldOpcodes[256])(void) = {
    /* 0x00 */ OpcodeFuncRet,    OpcodeFuncReq,          OpcodeFuncReqsw,     OpcodeFuncReqew,
    /* 0x04 */ OpcodeFuncPreq,   OpcodeFuncPrqsw,        OpcodeFuncPrqew,     OpcodeFuncRetto,
    /* 0x08 */ OpcodeFuncJoin,   OpcodeFuncSplit,        OpcodeFuncSptye,     OpcodeFuncGptye,
    /* 0x0C */ OpcodeFuncBad,    OpcodeFuncBad,          OpcodeFuncDskcg,     OpcodeFuncSpcal,
    /* 0x10 */ OpcodeFuncSkip,   OpcodeFuncLskip,        OpcodeFuncBack,      OpcodeFuncLback,
    /* 0x14 */ OpcodeFuncIf,     OpcodeFuncLif,          OpcodeFuncIf2,       OpcodeFuncLif2,
    /* 0x18 */ OpcodeFuncIf2u,   OpcodeFuncLif2u,        OpcodeFuncBad,       OpcodeFuncBad,
    /* 0x1C */ OpcodeFuncBad,    OpcodeFuncBad,          OpcodeFuncBad,       OpcodeFuncBad,
    /* 0x20 */ OpcodeFuncMgame,  OpcodeFuncTutor,        OpcodeFuncBtmd2,     OpcodeFuncBtrlt,
    /* 0x24 */ OpcodeFuncWait,   OpcodeFuncNfade,        OpcodeFuncBlink,     OpcodeFuncBgmovie,
    /* 0x28 */ OpcodeFuncKawai,  OpcodeFuncKawiw,        OpcodeFuncPmova,     OpcodeFuncSlip,
    /* 0x2C */ OpcodeFuncBgdph,  OpcodeFuncBgscr,        OpcodeFuncWclsEx,    OpcodeFuncWsizw,
    /* 0x30 */ OpcodeFuncKeyEx,  OpcodeFuncKeyon,        OpcodeFuncKeyof,     OpcodeFuncUc,
    /* 0x34 */ OpcodeFuncPdira,  OpcodeFuncPtura,        OpcodeFuncWspcl,     OpcodeFuncWnumb,
    /* 0x38 */ OpcodeFuncSttim,  OpcodeFuncGoldPlus,     OpcodeFuncGoldMinus, OpcodeFuncChgld,
    /* 0x3C */ OpcodeFuncHmpmx,  OpcodeFuncHmpmx,        OpcodeFuncMhmmx,     OpcodeFuncHmpmx,
    /* 0x40 */ OpcodeFuncMes,    OpcodeFuncMpara,        OpcodeFuncMpra2,     OpcodeFuncMpnam,
    /* 0x44 */ OpcodeFuncBad,    OpcodeFuncMpPlus,       OpcodeFuncBad,       OpcodeFuncMpMinus,
    /* 0x48 */ OpcodeFuncAsk,    OpcodeFuncMenu,         OpcodeFuncMenu2,     OpcodeFuncBtltb,
    /* 0x4C */ OpcodeFuncBad,    OpcodeFuncHpPlus,       OpcodeFuncBad,       OpcodeFuncHpMinus,
    /* 0x50 */ OpcodeFuncWsize,  OpcodeFuncWmove,        OpcodeFuncWmode,     OpcodeFuncWrest,
    /* 0x54 */ OpcodeFuncWclse,  OpcodeFuncWrow,         OpcodeFuncGwcol,     OpcodeFuncSwcol,
    /* 0x58 */ OpcodeFuncStitm,  OpcodeFuncDlitm,        OpcodeFuncCkitm,     OpcodeFuncSmtra,
    /* 0x5C */ OpcodeFuncDmtra,  OpcodeFuncCmtra,        OpcodeFuncShake,     OpcodeFuncWait1,
    /* 0x60 */ OpcodeFuncMjump,  OpcodeFuncScrlo,        OpcodeFuncScrlc,     OpcodeFuncScrla,
    /* 0x64 */ OpcodeFuncScr2d,  OpcodeFuncScrcc,        OpcodeFuncScr2dc,    OpcodeFuncScrlw,
    /* 0x68 */ OpcodeFuncScr2dl, OpcodeFuncMpdsp,        OpcodeFuncVwoft,     OpcodeFuncFade,
    /* 0x6C */ OpcodeFuncFadew,  OpcodeFuncIdlck,        OpcodeFuncLstmp,     OpcodeFuncScrlp,
    /* 0x70 */ OpcodeFuncBatle,  OpcodeFuncBtlon,        OpcodeFuncBtlmd,     OpcodeFuncPgtdr,
    /* 0x74 */ OpcodeFuncGetpc,  OpcodeFuncPxyzi,        OpcodeFuncPlusEx,    OpcodeFuncPls2Ex,
    /* 0x78 */ OpcodeFuncMinsEx, OpcodeFuncMns2Ex,       OpcodeFuncIncEx,     OpcodeFuncInc2Ex,
    /* 0x7C */ OpcodeFuncDecEx,  OpcodeFuncDec2Ex,       OpcodeFuncTlkon,     OpcodeFuncRdmsd,
    /* 0x80 */ OpcodeFuncSet,    OpcodeFuncSet2,         OpcodeFuncBiton,     OpcodeFuncBitof,
    /* 0x84 */ OpcodeFuncBitxr,  OpcodeFuncPlus,         OpcodeFuncPlus2,     OpcodeFuncMinus,
    /* 0x88 */ OpcodeFuncMins2,  OpcodeFuncMul,          OpcodeFuncMul2,      OpcodeFuncDiv,
    /* 0x8C */ OpcodeFuncDiv2,   OpcodeFuncRemai,        OpcodeFuncRema2,     OpcodeFuncAnd,
    /* 0x90 */ OpcodeFuncAnd2,   OpcodeFuncOr,           OpcodeFuncOr2,       OpcodeFuncXor,
    /* 0x94 */ OpcodeFuncXor2,   OpcodeFuncInc,          OpcodeFuncInc2,      OpcodeFuncDec,
    /* 0x98 */ OpcodeFuncDec2,   OpcodeFuncRandm,        OpcodeFuncLbyte,     OpcodeFuncHbyte,
    /* 0x9C */ OpcodeFunc2byte,  OpcodeFuncSetx,         OpcodeFuncGetx,      OpcodeFuncSrchx,
    /* 0xA0 */ OpcodeFuncPc,     OpcodeFuncChar,         OpcodeFuncDfanm,     OpcodeFuncAnime,
    /* 0xA4 */ OpcodeFuncVisi,   OpcodeFuncXyzi,         OpcodeFuncXyi,       OpcodeFuncXyz,
    /* 0xA8 */ OpcodeFuncMove,   OpcodeFuncCmove,        OpcodeFuncMova,      OpcodeFuncTura,
    /* 0xAC */ OpcodeFuncAnimw,  OpcodeFuncFmove,        OpcodeFuncAnime,     OpcodeFuncAnimEx,
    /* 0xB0 */ OpcodeFuncCanim,  OpcodeFuncCanmEx,       OpcodeFuncMsped,     OpcodeFuncDir,
    /* 0xB4 */ OpcodeFuncTurnr,  OpcodeFuncTurn,         OpcodeFuncDira,      OpcodeFuncGtdir,
    /* 0xB8 */ OpcodeFuncGetaxy, OpcodeFuncGetai,        OpcodeFuncAnimEx,    OpcodeFuncCanim,
    /* 0xBC */ OpcodeFuncCanmEx, OpcodeFuncAsped,        OpcodeFuncBad,       OpcodeFuncCc,
    /* 0xC0 */ OpcodeFuncJump,   OpcodeFuncAxyzi,        OpcodeFuncLader,     OpcodeFuncOfst,
    /* 0xC4 */ OpcodeFuncOfstw,  OpcodeFuncTalkr,        OpcodeFuncSlidr,     OpcodeFuncSolid,
    /* 0xC8 */ OpcodeFuncPrtyp,  OpcodeFuncPrtym,        OpcodeFuncPrtye,     OpcodeFuncPrtyq,
    /* 0xCC */ OpcodeFuncMembq,  OpcodeFuncMmbPlusMinus, OpcodeFuncMmblk,     OpcodeFuncMmbuk,
    /* 0xD0 */ OpcodeFuncLine,   OpcodeFuncLinon,        OpcodeFuncMpjpo,     OpcodeFuncSline,
    /* 0xD4 */ OpcodeFuncSin,    OpcodeFuncCos,          OpcodeFuncTlkr2,     OpcodeFuncSldr2,
    /* 0xD8 */ OpcodeFuncPmjmp,  OpcodeFuncPmjmp2,       OpcodeFuncAkao2,     OpcodeFuncFcfix,
    /* 0xDC */ OpcodeFuncCcanm,  OpcodeFuncAnimb,        OpcodeFuncTurnw,     OpcodeFuncMppal2,
    /* 0xE0 */ OpcodeFuncBgon,   OpcodeFuncBgoff,        OpcodeFuncBgrol,     OpcodeFuncBgrol2,
    /* 0xE4 */ OpcodeFuncBgclr,  OpcodeFuncStpal,        OpcodeFuncLdpal,     OpcodeFuncCppal,
    /* 0xE8 */ OpcodeFuncRtpal,  OpcodeFuncAdpal,        OpcodeFuncMppal,     OpcodeFuncStpls,
    /* 0xEC */ OpcodeFuncLdpls,  OpcodeFuncCppal2,       OpcodeFuncRtpal2,    OpcodeFuncAdpal2,
    /* 0xF0 */ OpcodeFuncMusic,  OpcodeFuncSe,           OpcodeFuncAkao,      OpcodeFuncMusvt,
    /* 0xF4 */ OpcodeFuncMusvm,  OpcodeFuncMulck,        OpcodeFuncBmusc,     OpcodeFuncChmph,
    /* 0xF8 */ OpcodeFuncPmvie,  OpcodeFuncMovie,        OpcodeFuncMvief,     OpcodeFuncMvcam,
    /* 0xFC */ OpcodeFuncFmusc,  OpcodeFuncCmusc,        OpcodeFuncChmst,     OpcodeFuncGmovr,
};
#ifndef NO_EVENT_DEBUGGER
char g_FieldDebugActorLabel[8] = "Actor:";
#endif

POLY_FT4 g_PosCursorPrims[2];
s16 g_PosCursorX;
s16 g_PosCursorY;
u8 g_PosCursorPrimId;

static void FieldInitDefaultValues(void);
static void FieldEventRunInit(void);

void FieldEventInit(FieldState* fieldState, FieldEntity* fieldEntities, FieldScriptHeader* fieldScripts) {
    g_FieldStatePtr = fieldState;
    g_FieldEntityPtr = fieldEntities;
    g_FieldScripts = fieldScripts;
    g_FieldDebugErrorShown = 0;
    g_FieldEventReinit = 1;
    g_DebugCtrlPageOn = 0;
    if ((fieldState->activeKeysRaw >> 16) & PAD_SELECT) {
        g_FieldDebugErrorShown = 1;
        g_FieldDebugRunMode = DEBUG_RUN_STOP;
    }
    if (fieldScripts->eventDataVersion < EVENT_DATA_VERSION) {
        SystemError('K', ERROR_DATA_TOO_OLD);
    }
    if (fieldScripts->eventDataVersion > EVENT_DATA_VERSION || fieldScripts->eventVersion > EVENT_VERSION) {
        SystemError('K', ERROR_TOO_NEW);
    }
    if (fieldScripts->eventVersion < EVENT_VERSION) {
        SystemError('K', ERROR_EVENT_TOO_OLD);
    }
    DialogResetAll();
    FieldInitDefaultValues();
    FieldEventRunInit();
    if (!g_FieldMusicLock) {
        FieldEventClearAkaoStruct();
        g_AkaoCmd.opcode = AKAO_CLEAR_SAVED_MUSIC0;
        AkaoExec();
    }
}

static void FieldEventOpcodeCycle(void);
static void ResetPositionCursorPrimitives(void);
static void UpdatePositionCursor(OT_TYPE* ot);

void FieldEventUpdate(OT_TYPE* ot) {
    if (g_FieldEventReinit) {
        DialogResetTextAll();
        ResetPositionCursorPrimitives();
#ifndef NO_EVENT_DEBUGGER
        FieldDebugInitBuffers();
        InitFieldDebugPages();
        g_FieldDebugErrorShown = 0;
        g_DebugCtrlPageOn = 0;
#endif
        g_FieldEventReinit = 0;
#ifndef NO_EVENT_DEBUGGER
        if (g_FieldScripts->eventVersion < EVENT_VERSION) {
            SystemError('K', ERROR_EVENT_TOO_OLD);
        }
        if (g_FieldScripts->eventDataVersion < EVENT_DATA_VERSION) {
            SystemError('K', ERROR_DATA_TOO_OLD);
        }
        if (g_FieldScripts->eventDataVersion > EVENT_DATA_VERSION || g_FieldScripts->eventVersion > EVENT_VERSION) {
            SystemError('K', ERROR_TOO_NEW);
        }
#endif
    }
#ifndef NO_EVENT_DEBUGGER
    if (g_FieldDebugRunMode != DEBUG_RUN_STOP) {
        if (g_FieldDebugRunMode != DEBUG_RUN_STEP || g_DebugStepRequest != 0) {
            FieldEventOpcodeCycle();
        }
    }
#else
    FieldEventOpcodeCycle();
#endif
    if (g_WindowCount) {
        SystemMenuDrawDialog(g_WindowData, NUM_WINDOWS, ot, g_FieldStatePtr->renderBuffer ^ 1);
    }
    UpdatePositionCursor(ot);
}

static void FieldInitDefaultValues(void) {
    s32 i, j;

    g_FieldStatePtr->eventCmd = EVTCMD_NONE;
    g_FieldStatePtr->eventCmdParam = 0;
    g_FieldStatePtr->eventCmdState = EVTCMDST_IDLE;
    g_FieldStatePtr->modelCount = g_FieldScripts->numModels;
    g_FieldStatePtr->pcModelId = 0;
    g_FieldStatePtr->idleAnimId = ANIM_STAND;
    g_FieldStatePtr->walkAnimId = ANIM_WALK;
    g_FieldStatePtr->runAnimId = ANIM_RUN;
    g_FieldStatePtr->characterLock = 0;
    g_CharacterLock = 0;
    g_FieldStatePtr->suspendWalkAndAnim = 0;
    g_FieldStatePtr->menuDisabled = 0;
    g_FieldStatePtr->reserved0 = 0;
    g_FieldStatePtr->battlesDisabled = 0;
    g_FieldStatePtr->mapJumpDisabled = 0;
    g_FieldStatePtr->scrloSet = 0;
    g_FieldStatePtr->nextFieldMusic = NULL;
    g_FieldStatePtr->nextBattleMusic = NULL;
    g_FieldStatePtr->reserved1 = 0;
    g_FieldStatePtr->battleParamsMode = 0;
    g_FieldStatePtr->defeatAllowed = 0;
    g_FieldStatePtr->encounterTableId = 0;
    g_FieldStatePtr->viewOffsetNumSteps = 0;
    g_FieldStatePtr->viewOffsetCurrentStep = 0;
    g_FieldStatePtr->viewOffsetMode = OMODE_INSTANT;
    g_FieldStatePtr->viewOffsetStart = 0;
    g_FieldStatePtr->viewOffsetTarget = 0;
    g_FieldStatePtr->shakeX.enabled = 0;
    g_FieldStatePtr->shakeY.enabled = 0;
    g_FieldStatePtr->shakeX.segmentActive = 0;
    g_FieldStatePtr->shakeY.segmentActive = 0;
    g_FieldStatePtr->shakeX.amplitude = 0;
    g_FieldStatePtr->shakeY.amplitude = 0;
    g_FieldStatePtr->shakeX.numStepsPerSegment = 0;
    g_FieldStatePtr->shakeY.numStepsPerSegment = 0;
    g_FieldStatePtr->shakeX.currentStep = 0;
    g_FieldStatePtr->shakeY.currentStep = 0;
    g_FieldStatePtr->backgroundMovieEnabled = 0;
    g_FieldStatePtr->cameraScrollMode = SCRL_OFF;
    g_FieldStatePtr->currentFieldScale = g_FieldScripts->scale;

    for (i = 0; i < LEN(g_FieldMapVars); i++) {
        g_FieldMapVars[i] = 0;
    }
    for (i = 0; i < NUM_SCRIPT_PRIORITIES; i++) {
        for (j = 0; j < g_FieldScripts->numEntities; j++) {
            g_SavedFieldScriptPC[j][i] = 0;
            g_FieldScriptSyncState[j][i] = SYNC_NONE;
            g_FieldScriptSyncWaitEntity[j][i] = NO_ENTITY;
            g_FieldSavedScriptIds[j][i] = 0;
        }
    }
    for (i = 0; i < LEN(g_EntityToModel); i++) {
        g_EntityToModel[i] = NO_MODEL;
    }
    for (i = 0; i < g_FieldScripts->numEntities; i++) {
        g_FieldScriptPriority[i] = LOWEST_PRIORITY;
        g_EntityToModel[i] = NO_MODEL;
        g_FieldWaitCounter[i] = 0;
        g_EntitySplitJoinState[i] = SPLIT_JOIN_NONE;
        g_EntityToLine[i] = NO_LINE;
#ifndef NO_EVENT_DEBUGGER
        g_DebugActorTraced[i] = 0;
#endif
    }
    for (i = 0; i < g_FieldScripts->numModels; i++) {
        g_FieldEntityPtr[i].charId = 0;
        g_FieldEntityPtr[i].posX = 0;
        g_FieldEntityPtr[i].posY = 0;
        g_FieldEntityPtr[i].posZ = 0;
        g_FieldEntityPtr[i].posI = 0;
        g_FieldEntityPtr[i].moveEndI = 0;
        g_FieldEntityPtr[i].moveDir = 0;
        g_FieldEntityPtr[i].dir = 0;
        g_FieldEntityPtr[i].turnType = OMODE_INSTANT;
        g_FieldEntityPtr[i].turnSteps = 0;
        g_FieldEntityPtr[i].turnStep = 0;
        g_FieldEntityPtr[i].turnStart = 0;
        g_FieldEntityPtr[i].turnEnd = 0;
        g_FieldEntityPtr[i].offsetX = 0;
        g_FieldEntityPtr[i].offsetY = 0;
        g_FieldEntityPtr[i].offsetZ = 0;
        g_FieldEntityPtr[i].offsetStartX = 0;
        g_FieldEntityPtr[i].offsetStartY = 0;
        g_FieldEntityPtr[i].offsetStartZ = 0;
        g_FieldEntityPtr[i].offsetEndX = 0;
        g_FieldEntityPtr[i].offsetEndY = 0;
        g_FieldEntityPtr[i].offsetEndZ = 0;
        g_FieldEntityPtr[i].offsetSteps = 0;
        g_FieldEntityPtr[i].offsetStep = 0;
        g_FieldEntityPtr[i].offsetType = OMODE_INSTANT;
        g_FieldEntityPtr[i].activeAnimId = ANIM_STAND;
        g_FieldEntityPtr[i].animSpeed = ANIM_SPEED_ONE;
        g_FieldEntityPtr[i].moveEndX = 0;
        g_FieldEntityPtr[i].moveEndY = 0;
        g_FieldEntityPtr[i].moveEndZ = 0;
        g_FieldEntityPtr[i].animCurrentFrame = 0;
        g_FieldEntityPtr[i].animLastFrame = 0;
        g_FieldEntityPtr[i].visible = 0;
        g_FieldEntityPtr[i].moveSpeed = 1024 * g_FieldStatePtr->currentFieldScale / FIELD_SCALE_ONE;
        g_FieldEntityPtr[i].scriptedMoveMode = SMODE_NONE;
        g_FieldEntityPtr[i].actionArg = 0;
        g_FieldEntityPtr[i].actionState = ACTION_START;
        g_FieldEntityPtr[i].requestTalkScript = 0;
        g_FieldEntityPtr[i].requestPushScript = 0;
        g_FieldEntityPtr[i].solidOff = 0;
        g_FieldEntityPtr[i].talkOff = 0;
        g_FieldEntityPtr[i].dirLock = 0;
        g_FieldEntityPtr[i].solidRange = 30 * g_FieldStatePtr->currentFieldScale / FIELD_SCALE_ONE;
        g_FieldEntityPtr[i].talkRange = 80 * g_FieldStatePtr->currentFieldScale / FIELD_SCALE_ONE;
        g_FieldModelAnimId[i] = ANIM_STAND;
        g_FieldModelAnimStatus[i] = ANIMSTATUS_DEFAULT_LOOP;
        g_FieldModelBaseAnimSpeed[i] = ANIM_SPEED_ONE;
        g_FieldModelDefaultAnimSpeed[i] = ANIM_SPEED_ONE;
        g_FieldEntityPtr[i].kawaiState = KAWAI_IDLE;
        g_FieldEntityPtr[i].kawaiOp0 = 0;
        g_FieldEntityPtr[i].kawaiParams = NULL;
        g_FieldEntityPtr[i].blinkOff = 0;
        g_FieldEntityPtr[i].blinkTimer = 0;
    }
    for (i = 0; i < LEN(g_FieldStatePtr->backgroundGroupStates); i++) {
        g_FieldStatePtr->backgroundGroupStates[i] = 0;
    }
    for (i = 0; i < LEN(g_FieldStatePtr->blockedAccesses); i++) {
        g_FieldStatePtr->blockedAccesses[i] = 0;
    }
    for (i = 0; i < LEN(g_FieldPaletteBuffer); i++) {
        for (j = 0; j < LEN(g_FieldPaletteBuffer[0]); j++) {
            g_FieldPaletteBuffer[i][j] = 0;
        }
    }
    for (i = 0; i < LEN(g_FieldLines); i++) {
        g_FieldLines[i].requestTalkScript = 0;
        g_FieldLines[i].requestPushScript = 0;
        g_FieldLines[i].across = 0;
        g_FieldLines[i].touch = 0;
        g_FieldLines[i].touchOn = 0;
        g_FieldLines[i].touchOff = 0;
        g_FieldLines[i].isActive = 0;
        g_FieldLines[i].entityId = 0;
        g_FieldLines[i].slipDisabled = 0;
        g_FieldLines[i].pos.x1 = 0;
        g_FieldLines[i].pos.y1 = 0;
        g_FieldLines[i].pos.z1 = 0;
        g_FieldLines[i].pos.x2 = 0;
        g_FieldLines[i].pos.y2 = 0;
        g_FieldLines[i].pos.z2 = 0;
    }
    g_FieldLineCount = 0;
    for (i = 0; i < LEN(g_CharIdToEntity); i++) {
        g_CharIdToEntity[i] = NO_ENTITY;
    }
    g_EntityForSplitJoin = NO_ENTITY;
    g_PosCursorDisabled = 0;
    Savemap.memory_bank_1[BANK1_MENU_LOCKED_HI] |= MENU_PHS_AND_SAVE >> 8;
}

static void FieldEventRunInit(void) {
    g_FieldModelCount = 0;
    for (g_CurrentEntity = 0; g_CurrentEntity < g_FieldScripts->numEntities; g_CurrentEntity++) {
        s16 extrasHeaderSize;

        if (g_DebugActorFlags & DEBUG_ANY) {
            FieldDebugStringCopy(g_DebugText, g_FieldDebugActorLabel);
            FieldDebugStringConcat(g_DebugText, GET_ENTITY_NAME(g_CurrentEntity));
            if (g_DebugActorFlags & DEBUG_PAGE) {
                SetStrToDebugRow(DEBUG_PAGE_ACTOR, 0, g_DebugText);
            }
            if (g_DebugActorFlags & DEBUG_WINDOW) {
                DebugPrintToFieldWindow(g_DebugText);
            }
        }

        extrasHeaderSize = g_FieldScripts->numExtras * 4;
        GET_FIELD_SCRIPT_OFFSET(g_FieldScriptPC[g_CurrentEntity], 0,
                                ENTITY_NAME_SIZE * g_FieldScripts->numEntities + ENTITY_SCRIPTS_SIZE * g_CurrentEntity,
                                extrasHeaderSize);

        // Keep executing the init script until we reach 0x00 = RET opcode.
        while ((g_FieldCurrentOpcode = FIELD_SCRIPT_BYTES[g_FieldScriptPC[g_CurrentEntity]]) != 0) {
            g_FieldOpcodes[g_FieldCurrentOpcode]();
        }
        // The main script goes on behind the RET.
        g_FieldScriptPC[g_CurrentEntity]++;
    }
    g_CurrentEntity = 0;
}

void FieldEnablePartyModels(void) {
    s16 i, j, charId, entityId, modelId;

    for (i = 0; i < NUM_PARTY; i++) {
        charId = FIELD_PARTY(i);
        if (charId != CHAR_EMPTY) {
            entityId = g_CharIdToEntity[charId];
            if (entityId != NO_ENTITY) {
                modelId = g_EntityToModel[entityId];
                if (modelId != NO_MODEL && modelId < g_FieldModelLoaderHeader->modelCount) {
                    g_FieldModelLoaderData[modelId].used = 1;
                }
            }
        }
    }

    for (i = 0; i < g_FieldModelLoaderHeader->modelCount; i++) {
        if (!g_FieldModelLoaderData[i].used) {
            for (j = 0; j < g_FieldScripts->numEntities; j++) {
                if (g_EntityToModel[j] == i) {
                    g_EntityToModel[j] = NO_MODEL;
                    g_FieldEntityPtr[i].visible = 0;
                    g_FieldEntityPtr[i].solidOff = 1;
                    g_FieldEntityPtr[i].talkOff = 1;
                }
            }
        }
    }
}

// The debug menu runs the scripts step by step and the page shows the current entity.
#ifdef NO_EVENT_DEBUGGER
#define IS_STEPPING(debugFlags) 0
#else
#define IS_STEPPING(debugFlags)                                                                                        \
    (g_FieldDebugRunMode == DEBUG_RUN_STEP && (debugFlags) & DEBUG_PAGE &&                                             \
     (!(g_DebugActorFlags & DEBUG_TRACED_ONLY) || g_DebugActorTraced[g_CurrentEntity]))
#endif

static void FieldUpdateAnimationState(void);

static void FieldEventOpcodeCycle(void) {
    s32 i, j, count;
    u16 time, seconds;
    s32 talkDone = 0;

    // Update display values for play time and countdown.
    time = Savemap.time / 3600;
    if (time > 255) {
        time = 255;
    }
    Savemap.memory_bank_1[PLAY_HOURS] = time;
    time = Savemap.time % 3600;
    Savemap.memory_bank_1[PLAY_MINUTES] = time / 60;
    seconds = time % 60;
    if (Savemap.memory_bank_1[PLAY_SECONDS] != seconds) {
        Savemap.memory_bank_1[PLAY_SECONDS] = seconds;
        Savemap.memory_bank_1[PLAY_FRAMES] = 0;
    } else {
        Savemap.memory_bank_1[PLAY_FRAMES]++;
    }

    time = Savemap.countdown_timer_seconds / 3600;
    if (time > 255) {
        time = 255;
    }
    Savemap.memory_bank_1[COUNTDOWN_HOURS] = time;
    time = Savemap.countdown_timer_seconds % 3600;
    Savemap.memory_bank_1[COUNTDOWN_MINUTES] = time / 60;
    seconds = time % 60;
    if (Savemap.memory_bank_1[COUNTDOWN_SECONDS] != seconds) {
        Savemap.memory_bank_1[COUNTDOWN_SECONDS] = seconds;
        Savemap.memory_bank_1[COUNTDOWN_FRAMES] = 30;
    } else if (Savemap.memory_bank_1[COUNTDOWN_FRAMES]) {
        Savemap.memory_bank_1[COUNTDOWN_FRAMES]--;
    }

    count = g_FieldScripts->numModels;
    for (i = 0; i < count; i++) {
        if (g_FieldEntityPtr[i].requestTalkScript) {
            if (!g_FieldStatePtr->characterLock && !talkDone) {
                FieldEventRequestRun(g_FieldEntityPtr[i].entityId, 1, SCRIPT_TALK);
                talkDone = 1;
            }
            g_FieldEntityPtr[i].requestTalkScript = 0;
        }
        if (g_FieldEntityPtr[i].requestPushScript) {
            FieldEventRequestRun(g_FieldEntityPtr[i].entityId, 1, SCRIPT_PUSH);
            g_FieldEntityPtr[i].requestPushScript = 0;
        }
    }
    for (i = 0; i < g_FieldLineCount; i++) {
        if (g_FieldLines[i].requestTalkScript) {
            if (!g_FieldStatePtr->characterLock) {
                FieldEventRequestRun(g_FieldLines[i].entityId, 1, SCRIPT_TALK);
            }
            g_FieldLines[i].requestTalkScript = 0;
        }
        if (g_FieldLines[i].requestPushScript) {
            FieldEventRequestRun(g_FieldLines[i].entityId, 1, SCRIPT_PUSH);
            g_FieldLines[i].requestPushScript = 0;
        }
        if (g_FieldLines[i].across) {
            FieldEventRequestRun(g_FieldLines[i].entityId, 1, SCRIPT_ACROSS);
            g_FieldLines[i].across = 0;
        }
        if (g_FieldLines[i].touchOn) {
            FieldEventRequestRun(g_FieldLines[i].entityId, 1, SCRIPT_TOUCH_ON);
            g_FieldLines[i].touchOn = 0;
        }
        if (g_FieldLines[i].touchOff) {
            FieldEventRequestRun(g_FieldLines[i].entityId, 1, SCRIPT_TOUCH_OFF);
            g_FieldLines[i].touchOff = 0;
        }
        if (g_FieldLines[i].touch) {
            FieldEventRequestRun(g_FieldLines[i].entityId, 1, SCRIPT_TOUCH);
        }
    }

    // Loop through all entities in field map and execute up to
    // OPCODES_PER_UPDATE opcodes of each entity's active script.
    count = g_FieldScripts->numEntities;
    do {
        if (g_CurrentEntity >= g_FieldScripts->numEntities) {
            g_CurrentEntity = 0;
        }
        if (g_DebugActorFlags & DEBUG_ANY) {
            DebugUpdateActor(DEBUG_PAGE_ACTOR, g_CurrentEntity);
        }

        // Skip entities involved in a split or join animation
        // (g_EntitySplitJoinState) except the entity whose script
        // runs the opcode SPLIT or JOIN (g_EntityForSplitJoin).
        if (g_EntitySplitJoinState[g_CurrentEntity] == SPLIT_JOIN_NONE || g_EntityForSplitJoin == g_CurrentEntity) {
            for (j = OPCODES_PER_UPDATE; j != 0; j--) {
                if (IS_STEPPING(g_DebugLevel)) {
                    for (i = 1; i < 9; i++) {
                        SetStrToDebugRow(DEBUG_PAGE_WORD, i, "");
                    }
                }
                g_FieldCurrentOpcode = FIELD_SCRIPT_BYTES[g_FieldScriptPC[g_CurrentEntity]];

                // Script can yield early if opcode returns 1.
                if (g_FieldOpcodes[g_FieldCurrentOpcode]()) {
                    if (IS_STEPPING(g_DebugLevel)) {
                        // Bug: g_DebugStepCount goes on, the next entity gets fewer steps.
                        g_CurrentEntity++;
                        goto done; // exits both the opcode and entity loops in step mode
                    }
                    break;
                }
                if (IS_STEPPING(g_DebugLevel)) {
                    if (++g_DebugStepCount >= OPCODES_PER_UPDATE) {
                        g_DebugStepCount = 0;
                        g_CurrentEntity++;
                    }
                    goto done; // leaves both loops in step mode
                }
            }
        }
        g_CurrentEntity++;
        count--;
        if (IS_STEPPING(g_DebugActorFlags)) {
            break;
        }
    } while (count != 0);

done:
#ifndef NO_EVENT_DEBUGGER
    if (g_FieldDebugRunMode == DEBUG_RUN_STEP) {
        g_DebugStepRequest = 0;
    }
#endif
    FieldUpdateAnimationState();
}

static void FieldUpdateAnimationState(void) {
    s32 i;
    s32 modelEntryId;
    FieldModelAnimation* anims;
    FieldModel* model;

    for (i = 0; i < g_FieldScripts->numEntities; i++) {
        if (g_EntityToModel[i] != NO_MODEL &&
            (g_FieldStatePtr->pcModelId != g_EntityToModel[i] || g_FieldStatePtr->characterLock)) {
            switch (g_FieldModelAnimStatus[g_EntityToModel[i]]) {
            case ANIMSTATUS_DEFAULT_LOOP:
                if (ENTITY_MODEL(i).activeAnimId != g_FieldModelAnimId[g_EntityToModel[i]]) {
                    ENTITY_MODEL(i).activeAnimId = g_FieldModelAnimId[g_EntityToModel[i]];
                    ENTITY_MODEL(i).animSpeed = g_FieldModelDefaultAnimSpeed[g_EntityToModel[i]];
                    ENTITY_MODEL(i).animCurrentFrame = 0;
                    modelEntryId = g_FieldModelLoaderData[g_EntityToModel[i]].modelEntryIndex;
                    model = &MODEL_LIST(g_FieldModelData)[modelEntryId];
                    anims = GET_ANIMATIONS(model);
                    ENTITY_MODEL(i).animLastFrame =
                        anims[g_FieldEntity[g_EntityToModel[i]].activeAnimId].frameCount - 1;
                } else {
                    modelEntryId = g_FieldModelLoaderData[g_EntityToModel[i]].modelEntryIndex;
                    model = &MODEL_LIST(g_FieldModelData)[modelEntryId];
                    anims = GET_ANIMATIONS(model);
                    ENTITY_MODEL(i).animLastFrame =
                        anims[g_FieldEntity[g_EntityToModel[i]].activeAnimId].frameCount - 1;
                    if ((ENTITY_MODEL(i).animCurrentFrame >> ANIM_FRAME_SHIFT) >= ENTITY_MODEL(i).animLastFrame) {
                        ENTITY_MODEL(i).animCurrentFrame = 0;
                    }
                }
                break;
            case ANIMSTATUS_SCRIPTED_LOOP:
                if ((ENTITY_MODEL(i).animCurrentFrame >> ANIM_FRAME_SHIFT) >= ENTITY_MODEL(i).animLastFrame) {
                    ENTITY_MODEL(i).animCurrentFrame = 0;
                }
                break;
            case ANIMSTATUS_PLAY_ONCE_SYNC:
                if ((ENTITY_MODEL(i).animCurrentFrame >> ANIM_FRAME_SHIFT) >= ENTITY_MODEL(i).animLastFrame) {
                    g_FieldModelAnimStatus[g_EntityToModel[i]] = ANIMSTATUS_PLAY_ONCE_SYNC_DONE;
                    ENTITY_MODEL(i).animCurrentFrame = ENTITY_MODEL(i).animLastFrame << ANIM_FRAME_SHIFT;
                }
                break;
            case ANIMSTATUS_HOLD_FRAME:
            case ANIMSTATUS_PLAY_ONCE_SYNC_DONE:
                ENTITY_MODEL(i).animCurrentFrame = ENTITY_MODEL(i).animLastFrame << ANIM_FRAME_SHIFT;
                break;
            case ANIMSTATUS_PLAY_ONCE_THEN_RESET:
                if ((ENTITY_MODEL(i).animCurrentFrame >> ANIM_FRAME_SHIFT) >= ENTITY_MODEL(i).animLastFrame) {
                    g_FieldModelAnimStatus[g_EntityToModel[i]] = ANIMSTATUS_DEFAULT_LOOP;
                }
                break;
            case ANIMSTATUS_PLAY_ONCE_THEN_HOLD:
                if ((ENTITY_MODEL(i).animCurrentFrame >> ANIM_FRAME_SHIFT) >= ENTITY_MODEL(i).animLastFrame) {
                    g_FieldModelAnimStatus[g_EntityToModel[i]] = ANIMSTATUS_HOLD_FRAME;
                }
                break;
            }
        }
    }
}

u8 FieldEventRequestRun(s16 entityId, s16 priority, s16 scriptId) {
    u16 offset;
    s32 scriptOffset;
    s32 entityDataSize;
    s32 extrasHeaderSize;

    if (g_DebugLevel & DEBUG_ANY) {
        switch (scriptId) {
        case SCRIPT_TALK: // Pressed OK.
            FieldDebugStringCopy(g_DebugMessageBuffer, "Talk=");
            break;
        case SCRIPT_PUSH: // Pushed / within entity's collision radius.
            FieldDebugStringCopy(g_DebugMessageBuffer, "Push=");
            break;
        case SCRIPT_ACROSS: // Across line.
            FieldDebugStringCopy(g_DebugMessageBuffer, "Acrs=");
            break;
        case SCRIPT_TOUCH: // Touching line.
            FieldDebugStringCopy(g_DebugMessageBuffer, "Toch=");
            break;
        case SCRIPT_TOUCH_ON: // Started touching line.
            FieldDebugStringCopy(g_DebugMessageBuffer, "TochON =");
            break;
        case SCRIPT_TOUCH_OFF: // Ended touching line.
            FieldDebugStringCopy(g_DebugMessageBuffer, "TochOFF=");
            break;
        }

        FieldDebugStringConcat(g_DebugMessageBuffer, GET_ENTITY_NAME(entityId));
        FieldDebugPrintValue(g_DebugMessageBuffer, 0, 0);
    }

    // Only request script if active script has lower priority.
    if (g_FieldScriptPriority[entityId] > priority) {
        // Another entity still waits for the end of a script on this priority (REQEW, PRQEW).
        if (g_FieldScriptSyncState[entityId][priority] != SYNC_NONE) {
            return g_FieldScriptSyncState[entityId][priority];
        }

        scriptOffset = scriptId * 2;
        extrasHeaderSize = (s16)(g_FieldScripts->numExtras * 4);
        entityDataSize = entityId * ENTITY_SCRIPTS_SIZE;
        entityDataSize += g_FieldScripts->numEntities * ENTITY_NAME_SIZE;

        GET_FIELD_SCRIPT_OFFSET(offset, scriptOffset, entityDataSize, extrasHeaderSize);

        // Empty event scripts consist of just a RET (0x00) opcode.
        if (FIELD_SCRIPT_BYTES[offset] != 0) {
            // Save position of current active script of lower priority and
            // replace with new script.
            g_FieldSavedScriptIds[entityId][priority] = scriptId;
            g_SavedFieldScriptPC[entityId][g_FieldScriptPriority[entityId]] = g_FieldScriptPC[entityId];
            g_FieldScriptPC[entityId] = offset;
            g_FieldScriptPriority[entityId] = priority;

            // End the scripted movement of the model; only a walk also loses its animation.
            if (g_EntityToModel[entityId] != NO_MODEL) {
                if (ENTITY_MODEL(entityId).scriptedMoveMode == SMODE_WALK) {
                    ENTITY_MODEL(entityId).activeAnimId = ANIM_STAND;
                    ENTITY_MODEL(entityId).animCurrentFrame = 0;
                    ENTITY_MODEL(entityId).animLastFrame = 0;
                }
                ENTITY_MODEL(entityId).scriptedMoveMode = SMODE_NONE;
            }

            g_FieldWaitCounter[entityId] = 0;

            if (g_DebugLevel & DEBUG_ANY) {
                FieldDebugPrintValue("=recieved", 0, 0);
            }
        } else {
            if (g_DebugLevel & DEBUG_ANY) {
                FieldDebugPrintValue("=ret", 0, 0);
            }
        }
        return 1;
    }

    if (g_DebugLevel & DEBUG_ANY) {
        FieldDebugPrintValue("=ignored", 0, 0);
    }
    return 0;
}

static void ResetPositionCursorPrimitives(void) {
    s16 tpage;

    g_PosCursorX = NO_CURSOR_POS;
    g_PosCursorY = NO_CURSOR_POS;
    g_PosCursorPrimId = 0;
    setPolyFT4(&g_PosCursorPrims[0]);
    setPolyFT4(&g_PosCursorPrims[1]);
    setSemiTrans(&g_PosCursorPrims[0], 0);
    setSemiTrans(&g_PosCursorPrims[1], 0);
    setShadeTex(&g_PosCursorPrims[0], 1);
    setShadeTex(&g_PosCursorPrims[1], 1);
    tpage = getTPage(0, 0, MENU_TPAGE_X, MENU_TPAGE_Y);
    g_PosCursorPrims[1].tpage = tpage;
    g_PosCursorPrims[0].tpage = tpage;
    g_PosCursorPrims[1].clut = getClut(MENU_CLUT_X, MENU_CLUT_Y + 1);
    g_PosCursorPrims[0].clut = getClut(MENU_CLUT_X, MENU_CLUT_Y + 1);
    g_PosCursorPrims[0].r0 = 0;
    g_PosCursorPrims[1].r0 = 0;
    g_PosCursorPrims[0].g0 = 0;
    g_PosCursorPrims[1].g0 = 0;
    g_PosCursorPrims[0].b0 = 0;
    g_PosCursorPrims[1].b0 = 0;
}

static void DrawPositionCursor(OT_TYPE* ot);

static void UpdatePositionCursor(OT_TYPE* ot) {
    if (g_FieldStatePtr->pressedKeys & PAD_SELECT) {
        Savemap.memory_bank_4[POS_CURSOR_MODE] ^= 1;
    }
    if ((Savemap.memory_bank_4[POS_CURSOR_MODE] == 1 && !g_FieldStatePtr->characterLock) ||
        Savemap.memory_bank_4[POS_CURSOR_MODE] & 2) {
        DrawPositionCursor(ot);
    }
}

static void DrawPositionCursor(OT_TYPE* ot) {
    s16 x, y;

    if (!g_PosCursorDisabled && ((g_PosCursorX != NO_CURSOR_POS) || (g_PosCursorY != NO_CURSOR_POS))) {
        if (g_PosCursorX > 320) {
            x = 320;
        } else {
            x = g_PosCursorX;
        }
        if (g_PosCursorX < 0) {
            x = 0;
        }
        if (g_PosCursorY > 224) {
            y = 224;
        } else {
            y = g_PosCursorY;
        }
        if (g_PosCursorY < 0) {
            y = 0;
        }
        g_PosCursorPrimId ^= 1;
        // Rotate cursor about the Y axis when player is on right edge of screen.
        if (x > 290) {
            g_PosCursorPrims[g_PosCursorPrimId].u0 = 143;
            g_PosCursorPrims[g_PosCursorPrimId].u1 = 127;
            g_PosCursorPrims[g_PosCursorPrimId].u2 = 143;
            g_PosCursorPrims[g_PosCursorPrimId].u3 = 127;
            g_PosCursorPrims[g_PosCursorPrimId].x0 = x - 16;
            g_PosCursorPrims[g_PosCursorPrimId].x1 = x;
            g_PosCursorPrims[g_PosCursorPrimId].x2 = x - 16;
            g_PosCursorPrims[g_PosCursorPrimId].x3 = x;
        } else {
            g_PosCursorPrims[g_PosCursorPrimId].u0 = 128;
            g_PosCursorPrims[g_PosCursorPrimId].u1 = 144;
            g_PosCursorPrims[g_PosCursorPrimId].u2 = 128;
            g_PosCursorPrims[g_PosCursorPrimId].u3 = 144;
            g_PosCursorPrims[g_PosCursorPrimId].x0 = x;
            g_PosCursorPrims[g_PosCursorPrimId].x1 = x + 16;
            g_PosCursorPrims[g_PosCursorPrimId].x2 = x;
            g_PosCursorPrims[g_PosCursorPrimId].x3 = x + 16;
        }
        // Rotate cursor about the X axis when player is at the top of the screen.
        if (y <= 16) {
            g_PosCursorPrims[g_PosCursorPrimId].v0 = 111;
            g_PosCursorPrims[g_PosCursorPrimId].v1 = 111;
            g_PosCursorPrims[g_PosCursorPrimId].v2 = 95;
            g_PosCursorPrims[g_PosCursorPrimId].v3 = 95;
            g_PosCursorPrims[g_PosCursorPrimId].y0 = y;
            g_PosCursorPrims[g_PosCursorPrimId].y1 = y;
            g_PosCursorPrims[g_PosCursorPrimId].y2 = y + 16;
            g_PosCursorPrims[g_PosCursorPrimId].y3 = y + 16;
        } else {
            g_PosCursorPrims[g_PosCursorPrimId].v0 = 96;
            g_PosCursorPrims[g_PosCursorPrimId].v1 = 96;
            g_PosCursorPrims[g_PosCursorPrimId].v2 = 112;
            g_PosCursorPrims[g_PosCursorPrimId].v3 = 112;
            g_PosCursorPrims[g_PosCursorPrimId].y0 = y - 16;
            g_PosCursorPrims[g_PosCursorPrimId].y1 = y - 16;
            g_PosCursorPrims[g_PosCursorPrimId].y2 = y;
            g_PosCursorPrims[g_PosCursorPrimId].y3 = y;
        }
        addPrim(ot, &g_PosCursorPrims[g_PosCursorPrimId]);
    }
}
