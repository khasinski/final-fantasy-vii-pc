//! PSYQ=3.3
#include "music.h"
#include <savevars.h>

static inline void CondorSetMusicCmd(s32 index) {
    u32 offset;

    offset = CondorAlign(CONDOR_MUSIC_OFFSETS[index]);
    g_AkaoCmd.opcode = AKAO_PLAY_MUSIC;
    g_CondorSoundParam1 = (uintptr_t)(CONDOR_SOUNDS + offset);
}

// The first piece. CondorSetMusicCmd gives other code for it.
static inline void CondorSetBattleMusicCmd(u8* file) {
    u32 offset;

    offset = CondorAlign(*(u32*)file);
    g_AkaoCmd.opcode = AKAO_PLAY_MUSIC;
    g_CondorSoundParam1 = (uintptr_t)(file + offset);
}

static inline void CondorStopScreen(void) {
    DrawSync(0);
    g_AkaoCmd.opcode = AKAO_STOP_MUSIC;
    AkaoExec();
    SetDispMask(0);
}

void CondorMainLoop(void) {
    s32 running;
    SaveWork* save;

    g_CondorScaleDivisor = 10;
    g_CondorBattleState = CONDOR_BATTLE_PLACING;
    save = &Savemap;
    g_CondorStageId = Savemap.memory_bank_1[BANK1_CONDOR_STAGE];
    if (g_CondorStageId >= CONDOR_STAGES) {
        g_CondorStageId = 0;
    }
    g_CondorResult = 0;
    g_CondorKindSet = Savemap.memory_bank_1[BANK1_CONDOR_KIND_SET];
    g_CondorFunds = Savemap.gil;

    CondorLoadStageAssets(CONDOR_GEOM_X, CONDOR_GEOM_Y, 1);
    CondorInitStageUnits();
    CondorInitBattle();
    CondorSetMusicCmd(CONDOR_MUSIC_PLACING);
    AkaoExec();

    running = 1;
    while (running != 0) {
        CondorRunFrame(CondorPollInput(&g_CondorViewMatrix, &g_CondorMapMatrix));
        if (g_CondorResult >= CONDOR_END_LOST) {
            running = 0;
        }
    }

    DrawSync(0);
    SetDispMask(0);

    save->memory_bank_1[BANK1_CONDOR_ALLIES] = g_CondorAllyCount;
    save->memory_bank_1[BANK1_CONDOR_ENEMIES] = g_CondorEnemyCount;
    save->memory_bank_1[BANK1_CONDOR_DEFEATED] = g_CondorEnemiesSent - g_CondorEnemyCount;
    save->memory_bank_1[BANK1_CONDOR_LOST] = g_CondorResult == CONDOR_END_LOST;
    save->gil = g_CondorFunds;
}

// Keeps the soldiers that the player has placed for the start of the battle.
static inline void CondorSavePlaced(void) {
    s16 i;
    CondorUnit* unit;
    CondorSavedUnit* saved;

    unit = g_CondorUnits;
    saved = g_CondorSavedUnits;
    for (i = 0; i < CONDOR_ALLIES; i++, unit++) {
        if (unit->flags != 0) {
            saved->x = unit->pos.vx;
            saved->y = CONDOR_MAP_HEIGHT - unit->pos.vy;
            saved->type = unit->type;
            saved->dir = unit->dir;
            saved++;
        }
    }
    saved->x = -1;
}

// Runs a frame, or what the input asked for instead.
void CondorRunFrame(s16 input) {
    u8* file;

    switch (input) {
    case 0:
        CondorUpdateFrame();
        break;
    case CONDOR_RESTART:
        CondorStopScreen();
        while (InputReadPadsRaw() != 0) {
            VSync(0);
        }
        CondorInitBattle();
        // The original has the two pieces the wrong way round here. Nothing leads here: that would take a
        // change of the stage in a pause.
        if (g_CondorBattleState == CONDOR_BATTLE_PLACING) {
            u8* sounds = (u8*)CONDOR_SOUNDS;

            CondorSetBattleMusicCmd(sounds);
        } else {
            CondorSetMusicCmd(CONDOR_MUSIC_PLACING);
        }
        AkaoExec();
        break;
    case CONDOR_OTHER_HALF:
        CondorStopScreen();
        if (g_CondorBattleState == CONDOR_BATTLE_PLACING) {
            g_CondorBattleState = CONDOR_BATTLE_GIVEN;
        } else {
            g_CondorBattleState = CONDOR_BATTLE_PLACING;
        }
        CondorInitBattle();
        if (g_CondorBattleState == CONDOR_BATTLE_PLACING) {
            CondorSetMusicCmd(CONDOR_MUSIC_PLACING);
        } else {
            u8* sounds = (u8*)CONDOR_SOUNDS;

            CondorSetBattleMusicCmd(sounds);
        }
        AkaoExec();
        g_CondorUploadTextId = CONDOR_TEXT_PLACING;
        break;
    case CONDOR_START_BATTLE:
        CondorStopScreen();
        CondorSavePlaced();
        file = (u8*)CONDOR_SOUNDS;
        CondorSetBattleMusicCmd(file);
        AkaoExec();
        CondorInitBattle();
        CondorSetBattleMusicCmd(file);
        AkaoExec();
        break;
    default:
        DrawSync(0);
        g_AkaoCmd.opcode = AKAO_STOP_MUSIC;
        AkaoExec();
        break;
    }

    DrawSync(0);
}

// The first line of the picture on the television.
#if defined(RETAIL_JP) || defined(RETAIL_USA) || defined(RETAIL_JP_INT)
#define CONDOR_SCREEN_TOP 8
#else
#define CONDOR_SCREEN_TOP 24
#endif

// Prepares everything for a battle or for the placing before it.
void CondorInitBattle(void) {
    s32 scale;
    s16 i;
    u16 page;
    u16 clut;

    if (g_CondorResult == CONDOR_START_BATTLE) {
        g_CondorBattleState = CONDOR_BATTLE_SAVED;
    }
    g_CondorNextSpawnSec = 0;
    g_CondorUnusedTimer = 0;
    g_CondorFrameCount = 0;
    g_CondorAnimTick = 0;
    g_CondorFrameTimer = 0;
    g_CondorMinuteTimer = 0;
    g_CondorSpawnTimer = 0;
    g_CondorResult = 0;
    g_CondorOutcome = 0;
    g_CondorUnusedCount = 0;
    g_CondorWarningTimer = 0;
    g_CondorMessageTimer = 0;
    g_CondorSpeedStep = 2;
    g_CondorDyingActive = 0;
    g_CondorSpawnPending = 0;
    g_CondorColorQueueCount = 0;
    g_CondorBufDirty1 = 0;
    g_CondorBufDirty0 = 0;
    g_CondorNextLight = 0;
    g_CondorLight = 0;
    g_CondorRangeRadius = 0;
    g_CondorUploadPopups = 0;
    g_CondorUploadTextId = CONDOR_NO_TEXT;
    g_CondorCursorHeld = 0;
    g_CondorEnemiesSent = 0;
    g_CondorEnemyCount = 0;
    g_CondorAllyCount = 0;
    g_CondorPanelTiles = 0;
    g_CondorDeployLineLight = 0;
    g_CondorEnemyAdvance = 0;
    setVector(&g_CondorViewAngle, 0, 0, 0);
    setVector(&g_CondorModelAngle, 0, 0, 0);
    setVector(&g_CondorBgTrans, 0, 0, 0);
    setVector(&g_CondorModelTrans, 0, 0, 0x100);
    g_CondorPreviewAngle = 0;
    g_CondorPreviewTilt = 0;
    g_CondorIntroStep = 0;
    g_CondorNotice = 0;
    g_CondorPadPrev = 0;
    g_CondorPauseFlag = 0;
    g_CondorUnusedUnit = -1;
    g_CondorSelectedTarget = -1;
    g_CondorCurUnit = -1;
    g_CondorCursorMoved = 0;
    g_CondorDebugMode = 0;
    g_CondorUnusedLight = 0x100;
    g_CondorSelectionScale = 0x100;
    g_CondorSelectionAngle = 0;
    g_CondorDebugTriIdx = 0;
    g_CondorUnusedFrame = 0;
    g_CondorRepeatTimer = 10;
    g_CondorUiState = CONDOR_UI_MAP;
    g_CondorBannerY = 96;
    g_CondorSubMode = CONDOR_MODE_INTRO;
    scale = g_CondorScreenDist / g_CondorScaleDivisor;
    setVector(&g_CondorViewScale, scale, scale, scale);
    g_CondorUnusedStep = 0;
    g_CondorCanPlace = 0;
    g_CondorListTop = 0;
    g_CondorBlueTint = 0;
    for (i = 0; i < LEN(g_CondorUnitSerials); i++) {
        g_CondorUnitSerials[i] = 1;
    }

    // Both halves of the screen are cleared once, the map covers them later.
    SetDefDrawEnv(&g_CondorBuffers[0].draw, 0, 0, CONDOR_SCREEN_WIDTH, CONDOR_SCREEN_HEIGHT * 2);
    g_CondorBuffers[0].draw.isbg = 1;
    setRGB0(&g_CondorBuffers[0].draw, 0, 0, 0);
    PutDrawEnv(&g_CondorBuffers[0].draw);
    DrawSync(0);
    SetDefDrawEnv(&g_CondorBuffers[1].draw, 0, 0, CONDOR_SCREEN_WIDTH, CONDOR_SCREEN_HEIGHT * 2);
    g_CondorBuffers[1].draw.isbg = 1;
    setRGB0(&g_CondorBuffers[1].draw, 0, 0, 0);
    PutDrawEnv(&g_CondorBuffers[1].draw);
    DrawSync(0);
    g_CondorBuffers[0].draw.isbg = 0;
    g_CondorBuffers[1].draw.isbg = 0;
#if defined(RETAIL_JP) || defined(RETAIL_USA)
    SetDefDrawEnv(&g_CondorBuffers[0].draw, 0, 8, CONDOR_SCREEN_WIDTH, 0xDC);
    SetDefDispEnv(&g_CondorBuffers[0].disp, 0, CONDOR_SCREEN_HEIGHT, CONDOR_SCREEN_WIDTH, CONDOR_SCREEN_HEIGHT);
    SetDefDrawEnv(&g_CondorBuffers[1].draw, 0, CONDOR_SCREEN_HEIGHT + 8, CONDOR_SCREEN_WIDTH, 0xDC);
    SetDefDispEnv(&g_CondorBuffers[1].disp, 0, 0, CONDOR_SCREEN_WIDTH, CONDOR_SCREEN_HEIGHT);
#else
    SetDefDispEnv(&g_CondorBuffers[0].disp, 0, CONDOR_SCREEN_HEIGHT, CONDOR_SCREEN_WIDTH, CONDOR_SCREEN_HEIGHT);
    SetDefDispEnv(&g_CondorBuffers[1].disp, 0, 0, CONDOR_SCREEN_WIDTH, CONDOR_SCREEN_HEIGHT);
    SetDefDrawEnv(&g_CondorBuffers[0].draw, 0, 8, CONDOR_SCREEN_WIDTH, 0xDC);
    SetDefDrawEnv(&g_CondorBuffers[1].draw, 0, CONDOR_SCREEN_HEIGHT + 8, CONDOR_SCREEN_WIDTH, 0xDC);
#endif
    setRECT(&g_CondorBuffers[0].disp.screen, 0, CONDOR_SCREEN_TOP, 0x100, 0xD8);
    setRECT(&g_CondorBuffers[1].disp.screen, 0, CONDOR_SCREEN_TOP, 0x100, 0xD8);

    page = GetTPage(0, 0, CONDOR_PANELS_VRAM_X, 0);
    clut = GetClut(CONDOR_PANELS_VRAM_X, CONDOR_UI_CLUT_Y);
    g_CondorDrawBuf = &g_CondorBuffers[1];
    CondorInitBufPrims(&g_CondorBuffers[0], page, clut, 0);
    CondorInitBufPrims(&g_CondorBuffers[1], page, clut, 1);
    CondorSpawnInitialAllies();
    CondorInitPanels();
    CondorInitMarkers();
    if (g_CondorDrawBuf == &g_CondorBuffers[0]) {
        g_CondorDrawBuf = &g_CondorBuffers[1];
        g_CondorBufIdx = 1;
    } else {
        g_CondorDrawBuf = &g_CondorBuffers[0];
        g_CondorBufIdx = 0;
    }
    ClearOTagR(g_CondorDrawBuf->ot, CONDOR_OT_SIZE);
    SetDispMask(1);
    if (g_CondorBattleState == CONDOR_BATTLE_PLACING) {
        g_CondorUploadTextId = CONDOR_TEXT_PLACING;
    } else {
        g_CondorUploadTextId = CONDOR_TEXT_START;
    }
}
