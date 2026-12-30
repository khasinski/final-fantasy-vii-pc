//! PSYQ=3.3 CC1=2.6.3 COMM=true

#include <game.h>
#include <libetc.h>
#include "field/field_private.h"
#include "disc_files.h"

// Fades out a copy of the screen in the vertical blank while the next part of the game loads.
#define START_BG_FADE(type)                                                                                            \
    SysFadeCopyScreen();                                                                                               \
    g_FieldState.fadeType = type;                                                                                      \
    g_BgFadeMode = type;                                                                                               \
    g_FieldState.fadeAdjust = 0;                                                                                       \
    g_VSyncFlag = 0;                                                                                                   \
    g_VSyncRenderMode = VSYNC_RENDER_BG_FADE

// Retail: map 0 is a dummy, maps 1 to 64 are the exits to the world map
#define NUM_WORLD_EXITS 64

#ifndef FF7_RETAIL                           // see field_files.c
Yamada g_WorldTexturesFile = {733, 0x4469E}; // not on this disc
u32 g_FieldFileInfo[13 * 6] = {
    DISC_FILE(FIELD_STARTMAP_DAT), DISC_FILE(FIELD_STARTMAP_MIM), DISC_FILE(FIELD_STARTMAP_BSX),
    DISC_FILE(FIELD_BLACKBG1_DAT), DISC_FILE(FIELD_BLACKBG1_MIM), DISC_FILE(FIELD_BLACKBG1_BSX),
    DISC_FILE(FIELD_BLACKBG9_DAT), DISC_FILE(FIELD_BLACKBG9_MIM), DISC_FILE(FIELD_BLACKBG9_BSX),
    DISC_FILE(FIELD_MD1STIN_DAT),  DISC_FILE(FIELD_MD1STIN_MIM),  DISC_FILE(FIELD_MD1STIN_BSX),
    DISC_FILE(FIELD_MD1_1_DAT),    DISC_FILE(FIELD_MD1_1_MIM),    DISC_FILE(FIELD_MD1_1_BSX),
    DISC_FILE(FIELD_MD1_2_DAT),    DISC_FILE(FIELD_MD1_2_MIM),    DISC_FILE(FIELD_MD1_2_BSX),
    DISC_FILE(FIELD_NRTHMK_DAT),   DISC_FILE(FIELD_NRTHMK_MIM),   DISC_FILE(FIELD_NRTHMK_BSX),
    DISC_FILE(FIELD_NMKIN_1_DAT),  DISC_FILE(FIELD_NMKIN_1_MIM),  DISC_FILE(FIELD_NMKIN_1_BSX),
    DISC_FILE(FIELD_ELEVTR1_DAT),  DISC_FILE(FIELD_ELEVTR1_MIM),  DISC_FILE(FIELD_ELEVTR1_BSX),
    DISC_FILE(FIELD_NMKIN_2_DAT),  DISC_FILE(FIELD_NMKIN_2_MIM),  DISC_FILE(FIELD_NMKIN_2_BSX),
    DISC_FILE(FIELD_NMKIN_3_DAT),  DISC_FILE(FIELD_NMKIN_3_MIM),  DISC_FILE(FIELD_NMKIN_3_BSX),
    DISC_FILE(FIELD_NMKIN_4_DAT),  DISC_FILE(FIELD_NMKIN_4_MIM),  DISC_FILE(FIELD_NMKIN_4_BSX),
    DISC_FILE(FIELD_NMKIN_5_DAT),  DISC_FILE(FIELD_NMKIN_5_MIM),  DISC_FILE(FIELD_NMKIN_5_BSX),
};
#endif

FieldRenderData g_FieldRenderData[2];

static void FieldLoadMimDatFiles(void) {
    if (g_FieldPreloadState == PRELOAD_NONE) {
        SysCdromStartLoadLzs(FIELD_FILE_SECTOR(g_FieldCurrentMap, FILE_MIM),
                             FIELD_FILE_SIZE(g_FieldCurrentMap, FILE_MIM), FIELD_TEXTURE_BUFFER, NULL);
        while (SystemCdromReadChain()) {
        }
    } else {
        while (SystemCdromReadChain()) {
        }
        SystemLzsDecompress(FIELD_LOAD_BUFFER, FIELD_TEXTURE_BUFFER);
    }
    SysCdromStartLoadLzs(FIELD_FILE_SECTOR(g_FieldCurrentMap, FILE_DAT), FIELD_FILE_SIZE(g_FieldCurrentMap, FILE_DAT),
                         (u32*)FIELD_DAT_HEADER, NULL);
    while (SystemCdromReadChain()) {
    }
    g_FieldTriggers = FIELD_SECTION(FieldTriggers, g_FieldTriggersP);
    g_FieldEncounters = FIELD_SECTION(FieldEncounters, g_FieldEncountersP);
    g_FieldModelLoaderHeader = FIELD_SECTION(FieldModelLoaderHeader, g_FieldModelsP);
    g_FieldModelLoaderData = (FieldModelLoaderData*)(g_FieldModelLoaderHeader + 1);
}

void StopFieldMapPreload(void) {
    if (g_FieldPreloadState == PRELOAD_READING) {
        SystemCdromAbortLoading();
    }
    g_FieldPreloadedMapId = 0;
    g_FieldPreloadState = PRELOAD_NONE;
}

void PreloadNextFieldMap(FieldEntity* player, FieldGateway* gateways) {
    VECTOR* pos;
    s32 minDistance = 0x7FFFFFFF;
    s32 i;
    s32 dx;
    s32 dy;
    s32 distance;

    pos = (VECTOR*)getScratchAddr(0);
    pos->vx = FROM_FIXED(player->posX);
    pos->vy = FROM_FIXED(player->posY);
    pos->vz = FROM_FIXED(player->posZ);

    if (!g_FieldState.characterLock) {
        for (i = 0; i < LEN(g_FieldTriggers->gateways); i++, gateways++) {
            if (gateways->fieldMapId != NO_GATEWAY) {
                dx = gateways->pos.x1 - pos->vx;
                dy = gateways->pos.y1 - pos->vy;
                distance = dx * dx + dy * dy;
                if (distance < minDistance) {
                    minDistance = distance;
                    g_FieldPreloadMapId = gateways->fieldMapId;
                }
            }
        }
    }

    if (g_FieldState.eventCmd == EVTCMD_LOAD_MOVIE || g_FieldMovieLoaded == 1 ||
        g_FieldState.eventCmd == EVTCMD_ENTERING_BATTLE) {
        StopFieldMapPreload();
        return;
    }
    if (g_FieldPreloadedMapId == g_FieldPreloadMapId) {
        return;
    }
    if (FIELD_FILE_SIZE(g_FieldPreloadMapId, FILE_MIM) >= FIELD_LOAD_BUFFER_SIZE) {
        return;
    }

    StopFieldMapPreload();
    g_FieldPreloadedMapId = g_FieldPreloadMapId;
#ifdef FF7_RETAIL
    if (g_FieldPreloadedMapId > NUM_WORLD_EXITS) {
        SystemLoadFileBySector(FIELD_FILE_SECTOR(g_FieldPreloadedMapId, FILE_MIM),
                               FIELD_FILE_SIZE(g_FieldPreloadedMapId, FILE_MIM), FIELD_LOAD_BUFFER, NULL);
    } else {
        SystemLoadFileBySector(g_WorldTexturesFile.loc, g_WorldTexturesFile.len, FIELD_LOAD_BUFFER, NULL);
    }
#else
    SystemLoadFileBySector(FIELD_FILE_SECTOR(g_FieldPreloadedMapId, FILE_MIM),
                           FIELD_FILE_SIZE(g_FieldPreloadedMapId, FILE_MIM), FIELD_LOAD_BUFFER, NULL);
#endif
    g_FieldPreloadState = PRELOAD_READING;
}

void FIELD_Main(void) {
    RECT clearRect = {0, 0, 480, 472};
    s32 i;

    ClearOTagR(&g_FieldRenderData[0].otFadeDrenv, 1);
    ClearOTagR(&g_FieldRenderData[1].otFadeDrenv, 1);
    SetDrawEnv(&g_FieldRenderData[0].fadeDrenv, &g_DrawEnvs[0]);
    SetDrawEnv(&g_FieldRenderData[1].fadeDrenv, &g_DrawEnvs[1]);
    addPrim(&g_FieldRenderData[0].otFadeDrenv, &g_FieldRenderData[0].fadeDrenv);
    addPrim(&g_FieldRenderData[1].otFadeDrenv, &g_FieldRenderData[1].fadeDrenv);
    SetDefDrawEnv(&g_SceneDrawEnvs[0], 0, 8, 320, 224);
    SetDefDrawEnv(&g_SceneDrawEnvs[1], 0, 240, 320, 224);
    SetDefDrawEnv(&g_BgLayer2EndEnvs[0], 0, 8, 320, 224);
    SetDefDrawEnv(&g_BgLayer2EndEnvs[1], 0, 240, 320, 224);
    SetDefDrawEnv(&g_BgLayer3EndEnvs[0], 0, 8, 320, 224);
    SetDefDrawEnv(&g_BgLayer3EndEnvs[1], 0, 240, 320, 224);
    g_SceneDrawEnvs[0].dtd = 1;
    g_SceneDrawEnvs[1].dtd = 1;
    g_BgLayer2EndEnvs[0].dtd = 1;
    g_BgLayer2EndEnvs[1].dtd = 1;
    g_BgLayer3EndEnvs[0].dtd = 1;
    g_BgLayer3EndEnvs[1].dtd = 1;
    g_SceneDrawEnvs[0].isbg = 0;
    g_SceneDrawEnvs[1].isbg = 0;
    g_BgLayer2EndEnvs[0].isbg = 0;
    g_BgLayer2EndEnvs[1].isbg = 0;
    g_BgLayer3EndEnvs[0].isbg = 0;
    g_BgLayer3EndEnvs[1].isbg = 0;
    ClearOTagR(&g_FieldRenderData[0].otSceneDrenv, 1);
    ClearOTagR(&g_FieldRenderData[1].otSceneDrenv, 1);
    SetDrawEnv(&g_FieldRenderData[0].sceneDrenv, &g_SceneDrawEnvs[0]);
    SetDrawEnv(&g_FieldRenderData[1].sceneDrenv, &g_SceneDrawEnvs[1]);
    addPrim(&g_FieldRenderData[0].otSceneDrenv, &g_FieldRenderData[0].sceneDrenv);
    addPrim(&g_FieldRenderData[1].otSceneDrenv, &g_FieldRenderData[1].sceneDrenv);
    SetDefDrawEnv(&g_BgLayer2StartEnvs[0], 0, 8, 320, 224);
    SetDefDrawEnv(&g_BgLayer2StartEnvs[1], 0, 240, 320, 224);
    g_BgLayer2StartEnvs[0].isbg = 0;
    g_BgLayer2StartEnvs[1].isbg = 0;
    g_BgLayer2StartEnvs[0].dtd = 1;
    g_BgLayer2StartEnvs[1].dtd = 1;
    SetDefDrawEnv(&g_BgLayer3StartEnvs[0], 0, 8, 320, 224);
    SetDefDrawEnv(&g_BgLayer3StartEnvs[1], 0, 240, 320, 224);
    g_BgLayer3StartEnvs[0].isbg = 0;
    g_BgLayer3StartEnvs[1].isbg = 0;
    g_BgLayer3StartEnvs[0].dtd = 1;
    g_BgLayer3StartEnvs[1].dtd = 1;
    SysFadeInitPoly();
    g_FieldState.fadeType = FFT_INSTANT;
    if (g_PrevGameState != GAMESTATE_FIELD && g_PrevGameState != GAMESTATE_BATTLE &&
        g_PrevGameState != GAMESTATE_WORLD && g_PrevGameState != GAMESTATE_MENU &&
        g_PrevGameState != GAMESTATE_MENU_COMMAND) {
        ClearImage(&clearRect, 0, 0, 0);
    }
    while (1) {
        DebugRunEveryLoop();
        g_FieldPreloadedMapId = 0;
        g_FieldPreloadMapId = 0;
        if ((g_PrevGameState == GAMESTATE_FIELD || g_PrevGameState == GAMESTATE_WORLD) &&
            g_FieldState.fadeType == FFT_INSTANT) {
            START_BG_FADE(FFT_SYS_FADE_TO_BLACK_FIELD_CHANGE);
        }
        if (g_PrevGameState != GAMESTATE_MENU && g_PrevGameState != GAMESTATE_MENU_COMMAND) {
            g_FieldScriptsP = &FIELD_DAT_HEADER->scripts;
            g_FieldWalkmeshP = &FIELD_DAT_HEADER->walkmesh;
            g_FieldTilemapP = &FIELD_DAT_HEADER->tilemap;
            g_FieldCameraP = &FIELD_DAT_HEADER->camera;
            g_FieldTriggersP = &FIELD_DAT_HEADER->triggers;
            g_FieldEncountersP = &FIELD_DAT_HEADER->encounters;
            g_FieldModelsP = &FIELD_DAT_HEADER->modelLoader;
            FieldLoadMimDatFiles();
        }
        if (g_PrevGameState == GAMESTATE_BATTLE) {
            g_FieldEventReinit = 1;
            if (g_EncounterTriggered == 1) {
                g_EncounterTriggered = 0;
                g_EncounterCheckTimer = 0;
                g_EncounterDanger = 0;
                g_FieldState.eventCmd = EVTCMD_NONE;
            }
        }
        while (g_VSyncRenderMode) {
            VSync(0); // the callback clears it
        }
        while (DrawSync(1)) {
        }
        if (g_PrevGameState != GAMESTATE_MENU_COMMAND) {
            g_FieldState.fadeType = FFT_INV4_TO_FIELD_SUB;
            g_FieldState.fadeSpeed = 16;
            g_FieldState.fadeAdjust = 256;
            g_FieldState.fadeRed = 0;
            g_FieldState.fadeGreen = 0;
            g_FieldState.fadeBlue = 0;
        }
        if (g_PrevGameState == GAMESTATE_NONE || g_PrevGameState == GAMESTATE_FIELD ||
            g_PrevGameState == GAMESTATE_WORLD || g_PrevGameState == GAMESTATE_HIGHWAY ||
            g_PrevGameState == GAMESTATE_SNOWBOARD1 || g_PrevGameState == GAMESTATE_CHOCOBO ||
            g_PrevGameState == GAMESTATE_FORTCONDOR || g_PrevGameState == GAMESTATE_JET ||
            g_PrevGameState == GAMESTATE_SUBMARINE) {
            g_FieldState.layer2ScrollXSpeed = 0;
            g_FieldState.layer2ScrollYSpeed = 0;
            g_FieldState.layer3ScrollXSpeed = 0;
            g_FieldState.layer3ScrollYSpeed = 0;
            g_FieldState.layer3Depth = 1;
            g_FieldState.layer2Depth = 4095;
            g_CameraScrollEnabled = 0;
            g_CameraScrollX = 0;
            g_CameraScrollY = 0;
            g_FieldState.viewOffset = g_FieldTriggers->viewOffset;
            FieldEventInit(&g_FieldState, g_FieldEntity, FIELD_SECTION(FieldScriptHeader, g_FieldScriptsP));
            g_FieldEntity[g_FieldState.pcModelId].dir = g_FieldState.pcDirection;
            if (!IS_RAINING) {
                g_RainForce = 0;
            } else {
                g_RainForce = 255;
            }
            for (i = 0; i < LEN(g_KawaiPointLightState); i++) {
                g_KawaiPointLightState[i] = POINT_LIGHT_OFF;
            }
            FieldEntityBgTriggerInit(g_FieldTriggers->triggers);
        } else {
            g_FieldState.eventCmdState = EVTCMDST_DONE;
        }
        FieldEnablePartyModels();
        FieldEntityLineClear(g_FieldLines);
        g_BattleModeFlags = 0;
#ifdef RETAIL_AFTER_JP
        FieldArrowsInit(g_FieldRenderData[0].arrows, &g_FieldRenderData[0].arrowsDm);
        FieldArrowsInit(g_FieldRenderData[1].arrows, &g_FieldRenderData[1].arrowsDm);
#endif
        if (g_PrevGameState != GAMESTATE_MENU && g_PrevGameState != GAMESTATE_MENU_COMMAND) {
            FieldLoadMimToVram(0, FIELD_TEXTURE_BUFFER);
        }
        if (g_PrevGameState == GAMESTATE_BATTLE) {
            g_AkaoCmd.opcode = AKAO_RESTORE_STATE;
            AkaoExec();
            g_AkaoCmd.opcode = AKAO_FADE_PLAY_MUSIC;
            g_AkaoCmd.params[1] = 4;
            g_AkaoCmd.params[0] = (uintptr_t)g_FieldState.nextFieldMusic;
            AkaoExec();
        }
        FieldMainLoop();
        while (DrawSync(1)) {
        }
        VSync(1);
        g_DispEnvs[0].isrgb24 = 0;
        g_DispEnvs[1].isrgb24 = 0;
        PutDispEnv(&g_DispEnvs[g_RenderBufferIndex]);
        PutDrawEnv(&g_DrawEnvs[g_RenderBufferIndex]);
        g_PrevGameState = GAMESTATE_FIELD;
        if (g_FieldState.eventCmd == EVTCMD_TITLE_SCREEN || g_FieldState.eventCmd == EVTCMD_GAME_OVER ||
            g_FieldState.eventCmd == EVTCMD_PLAY_ENDING_FMV) {
            break;
        }
        if (g_FieldState.eventCmd == EVTCMD_FIELD_MAP_CHANGE) {
            g_FieldState.prevFieldId = g_FieldCurrentMap;
            g_FieldCurrentMap = g_FieldState.eventCmdParam;
            if (g_FieldCurrentMap != g_FieldPreloadedMapId) {
                StopFieldMapPreload();
            }
#ifdef FF7_RETAIL
            if (g_FieldCurrentMap >= 1 && g_FieldCurrentMap <= NUM_WORLD_EXITS) {
                g_GameState = GAMESTATE_WORLD;
                START_BG_FADE(FFT_SYS_FADE_TO_BLACK_FIELD_CHANGE);
                break;
            }
#endif
        }
        if (g_FieldState.eventCmd == EVTCMD_LOAD_MINIGAME) {
            g_FieldState.prevFieldId = g_FieldCurrentMap;
            g_FieldCurrentMap = g_FieldState.eventCmdParam;
            switch (FIELD_MINIGAME(g_FieldState)) {
            case MINIGAME_HIGHWAY:
                g_GameState = GAMESTATE_HIGHWAY;
                break;
            case MINIGAME_CHOCOBO:
                g_GameState = GAMESTATE_CHOCOBO;
                break;
            case MINIGAME_SNOWBOARD1:
                g_GameState = GAMESTATE_SNOWBOARD1;
                break;
            case MINIGAME_FORTCONDOR:
                g_GameState = GAMESTATE_FORTCONDOR;
                break;
            case MINIGAME_SUBMARINE:
                g_GameState = GAMESTATE_SUBMARINE;
                break;
            case MINIGAME_JET:
                g_GameState = GAMESTATE_JET;
                break;
            case MINIGAME_SNOWBOARD2:
                g_GameState = GAMESTATE_SNOWBOARD2;
                break;
            }
            break;
        }
        if (g_FieldState.eventCmd == EVTCMD_ENTERING_BATTLE || g_FieldState.eventCmd == EVTCMD_CD_CHANGE) {
            break;
        }
        if (g_GameState == GAMESTATE_MENU) {
            START_BG_FADE(FFT_SYS_FADE_TO_BLACK_MENU);
            break;
        }
        if (g_GameState == GAMESTATE_MENU_COMMAND || g_GameState == GAMESTATE_LOAD_INSTR2) {
            break;
        }
    }
    VSync(0);
}
