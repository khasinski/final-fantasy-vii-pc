//! PSYQ=3.3 G=0 COMM=true

#include "main/main_private.h"
#include <host/enhancements.h>
#include <host/start.h>
#include "main/cd.h"
#include "battle/battle.h"
#include <savevars.h>
#include "unzip.h"
#include <kernel.h>
#include <libapi.h>
#include <libetc.h>
#include <libspu.h>
#include "main/main_calls.h"

// Where the packed modules and the sound banks are loaded
#define INSTR2_DAT_ADDR ((void*)PSX_RAM(0x800E0000))
#define INSTR_ALL_ADDR ((void*)PSX_RAM(0x800F0000))
#define MODULE_PACKED_ADDR ((void*)PSX_RAM(0x80180000))
#define SOUND_EFFECT_ADDR ((void*)PSX_RAM(0x801B0000))
#define WORLD_PRELOAD_ADDR PSX_RAM(0x801B0000)
#define INSTR_DAT_ADDR ((void*)PSX_RAM(0x801BC800))
#define NEXT_MODULE_PACKED_ADDR ((void*)PSX_RAM(0x801C0000))

#ifdef RETAIL_GAME
#include "../../retail/main/module_files.inc"
#else
Yamada yama_sound_instr_all = {231, 483232};
Yamada yama_sound_effect = {467, 51200};
Yamada yama_sound_instr_dat = {492, 8192};
Yamada yama_sound_instr2_all = {496, 251120};
Yamada yama_sound_instr2_dat = {619, 8192};
Yamada yama_field_field = {51800, 73519};
Yamada yama_world_world = {700, 28};
Yamada yama_field_ending = {53274, 23468};
Yamada yama_mini_condor = {124990, 39601};
Yamada yama_mini_snobo = {124800, 74789};
Yamada yama_mini_snobo2 = {126030, 74120};
Yamada yama_field_dschange = {53271, 5996};
Yamada yama_mini_chocobo = {123600, 36672};
Yamada yama_mini_jet = {125430, 14056};
Yamada yama_mini_submar = {125360, 30239};
Yamada yama_mini_highway = {123000, 34143};
#endif

void AkaoPlaySoundEffect(u16 soundId) {
    g_AkaoCmd.opcode = AKAO_STOP_ALL_SOUNDS;
    AkaoExec();
    g_AkaoCmd.opcode = AKAO_PLAY_SOUND;
    g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
    g_AkaoCmd.params[1] = soundId;
    AkaoExec();
}

static void RunBattle(void) {
    g_AkaoCmd.opcode = AKAO_SAVE_STATE;
    AkaoExec();
    if (!(Savemap.memory_bank_4[97] & 0x30)) { // nothing in C sets these bits
        AkaoPlaySoundEffect(SFX_BATTLE_SWIRL);
    }
    g_BattleParams.sceneId = g_FieldState.eventCmdParam;
    g_BattleParams.mode = g_FieldState.battleParamsMode;
    g_BattleParams.mode = g_BattleModeFlags | g_BattleParams.mode;
    SysRunBattleModules();
    g_BattleModeFlags = 0;
}

static void LoadInstr2(void) {
    SystemLoadFileBySector(yama_sound_instr2_dat.loc, yama_sound_instr2_dat.len, INSTR2_DAT_ADDR, NULL);

    while (1) {
        if (SystemCdromReadChain() == CDOP_IDLE) {
            break;
        }
    }

    SystemLoadFileBySector(yama_sound_instr2_all.loc, yama_sound_instr2_all.len, MODULE_ADDR, NULL);

    while (1) {
        if (SystemCdromReadChain() == CDOP_IDLE) {
            break;
        }
    }

    AkaoLoadInstr2(MODULE_ADDR, INSTR2_DAT_ADDR);
}

#ifdef RETAIL_GAME
// Runs the world map. After a battle its packed module is in memory already, see SysLoadNextModule.
void HandleWorld(void) {
    if (g_PrevGameState == GAMESTATE_BATTLE) {
        while (SystemCdromReadChain()) {
        }
        SysGzipBinDecompress(NEXT_MODULE_PACKED_ADDR, MODULE_ADDR);
    } else {
        while (SystemCdromReadChain()) {
        }
        SystemLoadFileBySector(yama_world_world.loc, yama_world_world.len, MODULE_PACKED_ADDR, NULL);
        while (SystemCdromReadChain()) {
        }
        SysGzipBinDecompress(MODULE_PACKED_ADDR, MODULE_ADDR);
    }
    if (g_WorldMapExitAction != WORLD_EXIT_TITLE) {
        if (g_PrevGameState == GAMESTATE_BATTLE) {
            g_WorldMapExitAction = WORLD_EXIT_BATTLE;
        } else {
            g_WorldMapExitAction = WORLD_EXIT_FIELD;
        }
        g_WorldFieldId = g_FieldCurrentMap;
    }
    if (g_FieldCurrentMap != g_FieldPreloadedMapId || g_FieldCurrentMap == 0) {
        g_RenderBufferIndex = WORLD_Main(&g_WorldMapExitAction, &g_WorldFieldId, &g_WorldBattleParams, NULL);
    } else {
        // The field has already read the packed textures of the map.
        g_RenderBufferIndex =
            WORLD_Main(&g_WorldMapExitAction, &g_WorldFieldId, &g_WorldBattleParams, WORLD_PRELOAD_ADDR);
        g_FieldPreloadedMapId = 0;
        g_FieldPreloadState = PRELOAD_NONE;
    }
    g_FieldCurrentMap = g_FieldState.eventCmdParam;
}
#else
void HandleWorld(void) {}
#endif

// Fades the last picture of the previous screen while the next one loads.
void SysBgFadeRender(void) {
    if (g_BgFadeMode) {
        g_RenderBufferIndex++;
        g_RenderBufferIndex &= 1;
        SysFadeBgUpdate();
        PutDispEnv(&g_DispEnvs[g_RenderBufferIndex]);
        PutDrawEnv(&g_DrawEnvs[g_RenderBufferIndex]);
        HostFieldWidescreenPreserve(0);
        HostFieldWidescreenPreserve(232);
        DrawOTag(&g_FadeOT[g_RenderBufferIndex]);
    }
}

static void VSyncCallbackFunc(void) {
    switch (g_VSyncRenderMode) {
    case VSYNC_RENDER_NONE:
        break;
    case VSYNC_RENDER_BG_FADE:
        SysBgFadeRender();
        break;
    case VSYNC_RENDER_BATTLE:
        BattleMenuVsyncUpdate();
        break;
    case VSYNC_RENDER_SWIRL:
        SysBattleSwirlRender();
        break;
    case VSYNC_RENDER_BATTLE_RESULT:
        SysMenuDrawBattleResult();
        break;
    }
    if (!g_BattlePaused && !g_SavemapBusy) {
        Savemap.game_timer_fraction += 1092; // 65536 / 1092 = ~60. BUG: slow on PAL, with 50 frames a second
        if (Savemap.game_timer_fraction >> 16) {
            Savemap.time++;
            Savemap.game_timer_fraction &= 0xFFFF;
        }
        Savemap.countdown_timer_fraction += 1092;
        if (Savemap.countdown_timer_fraction >> 16) {
            if (!(Savemap.memory_bank_1[BANK1_COUNTDOWN] & 2)) { // else it counts up
                if (Savemap.countdown_timer_seconds != 0) {
                    Savemap.countdown_timer_seconds--;
                }
            } else {
                Savemap.countdown_timer_seconds++;
            }
            Savemap.countdown_timer_fraction &= 0xFFFF;
        }
    }
    g_VSyncFlag = 1;
}

static void SysInitBase(void) {
#ifndef RETAIL_GAME
    SetMem(2);
#endif
    StopCallback();
    ResetCallback();
    ResetGraph(0);
    SpuInit();
    g_VSyncRenderMode = VSYNC_RENDER_NONE;
    VSyncCallback(VSyncCallbackFunc);
    SetGraphDebug(0);
    SetDispMask(0);
    InitGeom();
#ifdef RETAIL_PAL_VIDEO
    SetVideoMode(MODE_PAL);
#endif
}

static void SysInitDispenvDrawenv(void) {
    SetDefDispEnv(&g_DispEnvs[0], 0, 232, 320, 240);
    SetDefDispEnv(&g_DispEnvs[1], 0, 0, 320, 240);
    SetDefDrawEnv(&g_DrawEnvs[0], 0, 8, 320, 224);
    SetDefDrawEnv(&g_DrawEnvs[1], 0, 240, 320, 224);
    g_DrawEnvs[0].dtd = 1;
    g_DrawEnvs[1].dtd = 1;
    g_DrawEnvs[0].isbg = 0;
    g_DrawEnvs[1].isbg = 0;
#ifdef RETAIL_PAL_VIDEO
    g_DispEnvs[0].screen.y = 24;
    g_DispEnvs[1].screen.y = 24;
#endif
    PutDispEnv(&g_DispEnvs[0]);
    PutDrawEnv(&g_DrawEnvs[0]);
}

static void HandleField(void) {
    if (g_PrevGameState != GAMESTATE_MENU && g_PrevGameState != GAMESTATE_MENU_COMMAND) {
        if (g_PrevGameState != GAMESTATE_BATTLE) {
            SystemLoadFileBySector(yama_field_field.loc, yama_field_field.len, MODULE_PACKED_ADDR, NULL);
            while (1) {
                if (SystemCdromReadChain() == CDOP_IDLE) {
                    break;
                }
            }
            SysGzipBinDecompress(MODULE_PACKED_ADDR, MODULE_ADDR);
        } else {
            while (1) {
                if (SystemCdromReadChain() == CDOP_IDLE) {
                    break;
                }
            }
            SysGzipBinDecompress(NEXT_MODULE_PACKED_ADDR, MODULE_ADDR);
        }
    }
    PartyFromSaveToBank2();
    FIELD_Main();
}

static void ResetFieldPreload(void) {
    g_FieldPreloadState = PRELOAD_NONE;
    g_FieldPreloadedMapId = 0;
}

static void AkaoInit(void) {
    SystemLoadFileBySector(yama_sound_instr_all.loc, yama_sound_instr_all.len, INSTR_ALL_ADDR, NULL);
    do {
    } while (SystemCdromReadChain());
    SystemLoadFileBySector(yama_sound_effect.loc, yama_sound_effect.len, SOUND_EFFECT_ADDR, NULL);
    do {
    } while (SystemCdromReadChain());
    SystemLoadFileBySector(yama_sound_instr_dat.loc, yama_sound_instr_dat.len, INSTR_DAT_ADDR, NULL);
    do {
    } while (SystemCdromReadChain());
    AkaoStart(INSTR_ALL_ADDR, INSTR_DAT_ADDR);
    AkaoLoadEffect(SOUND_EFFECT_ADDR);
}

static void SavePositionToSavemap(void) {
    s32 modelId;
    s32 state;

    state = g_GameState;
    if (state == GAMESTATE_WORLD) {
        Savemap.worldmap_exit_action = WORLD_EXIT_TITLE;
        Savemap.current_module = GAMESTATE_WORLD;
    } else {
        Savemap.worldmap_exit_action = WORLD_EXIT_FIELD;
        Savemap.current_module = GAMESTATE_FIELD;
    }
    Savemap.current_location_id = g_FieldCurrentMap;
    modelId = g_PlayerModelId;
    Savemap.field_x = g_FieldEntity[modelId].posX >> 12;
    Savemap.field_y = g_FieldEntity[modelId].posY >> 12;
    Savemap.field_triangle = g_FieldEntity[modelId].posI;
    Savemap.field_direction = g_FieldEntity[modelId].moveDir;
    Savemap.step_id = g_FieldStepId;
    Savemap.step_offset = g_FieldStepOffset;
}

static void InitFieldFromSavemap(void) {
    s32 exitAction;

    exitAction = Savemap.worldmap_exit_action;
    g_GameState = Savemap.current_module;
    g_WorldMapExitAction = exitAction;
    if (g_GameState == GAMESTATE_NONE) {
        g_GameState = GAMESTATE_FIELD;
    }
    g_FieldCurrentMap = Savemap.current_location_id;
    g_FieldState.prevFieldId = Savemap.current_location_id;
    g_FieldState.pcPosX = Savemap.field_x;
    g_FieldState.pcPosY = Savemap.field_y;
    g_FieldState.pcPosI = Savemap.field_triangle;
    g_FieldState.pcDirection = Savemap.field_direction;
    g_FieldStepId = Savemap.step_id;
    g_FieldStepOffset = Savemap.step_offset;
}

void SysInitNewGame(void) {
    Savemap.memory_bank_4[BANK4_DISC_NUMBER] = 1;
    Savemap.worldmap_exit_action = WORLD_EXIT_FIELD;
    Savemap.current_module = GAMESTATE_FIELD;
#ifdef RETAIL_GAME
    Savemap.current_location_id = 0x74; // MD1STIN
#else
    Savemap.current_location_id = 3; // MD1STIN
#endif
    Savemap.field_x = 0;
    Savemap.field_y = 0;
    Savemap.field_triangle = 0;
    Savemap.field_direction = 0;
    Savemap.step_id = 0;
    Savemap.step_offset = 0;
    HostNewGame(&Savemap.current_module, &Savemap.current_location_id, &Savemap.memory_bank_4[BANK4_DISC_NUMBER]);
}

void main(void) {
    char name[9] = "battle.x"; // unused in the original
    RECT rect = {0, 0, 480, 472};
    u16 minigameResult;

#if defined(RETAIL_GAME) && !defined(RETAIL_JP)
    SetMem(8);
#endif
    SysInitBase();
    SysCdromInit();
#ifdef RETAIL_LICENSE_SCREEN
    if (!HostSkipIntro()) {
        SysCdromLoadFile(yama_field_ending.loc, yama_field_ending.len, MODULE_ADDR, NULL);
        ENDING_SceaLoop();
    }
#endif
    SysLoadKernel();
#ifdef RETAIL_GAME
    while (1) {
#ifdef RETAIL_JP
        g_BattleLoadFlags = 0;
#else
        g_FieldState.battleParamsMode = 0;
        g_FieldState.battlesDisabled = 0;
        SysBattleModeReset();
#endif
#else
    do {
        SysBattleModeReset();
        g_BattleLoadFlags = 0;
#endif
        AkaoInit();
        InputInit();
#ifdef RETAIL_GAME
        if (!HostSkipIntro()) {
            SysCdromLoadFile(yama_field_ending.loc, yama_field_ending.len, MODULE_ADDR, NULL);
            ENDING_Loop(0);
        }
#endif
        {
            AkaoCmd* cmd = &g_AkaoCmd;
            cmd->opcode = AKAO_VOLUME_SET;
            cmd->params[0] = AKAO_VOL_MAX;
            AkaoExec();
        }
        ClearImage(&rect, 0, 0, 0);
        HostWidescreenSetScene(0);
        SysMenuInit();
        ResetFieldPreload();
        SysSavemapReset();
#ifdef RETAIL_GAME
        if (HandleTitle() == TITLE_RESULT_NEW_GAME)
#endif
        {
            SysLoadInitialSavemap();
            SysMenuInit();
            SysSavemapReset();
            SysInitNewGame();
        }
        SysMenuLoadPartyLimits();
        while (1) {
            if (Savemap.memory_bank_4[BANK4_DISC_NUMBER] != SYS_GetDiskNo()) {
                SysCdromLoadFile(yama_field_dschange.loc, yama_field_dschange.len, MODULE_ADDR, NULL);
                if (DSCHANGE_WaitDiskLoop(Savemap.memory_bank_4[BANK4_DISC_NUMBER]) == 1) {
                    g_FieldState.eventCmd = EVTCMD_NONE;
#ifdef RETAIL_GAME
                    SysCdromShutdown();
                    AkaoDeinit();
#endif
                    break;
                }
            }
            SysInitDispenvDrawenv();
            g_EncounterTriggered = 0;
            g_EncounterCheckTimer = 0;
            g_EncounterDanger = 0;
            InitFieldFromSavemap();
            g_PrevGameState = GAMESTATE_NONE;
            do {
                HostInterpolationReset();
                HostHdBgReset();
                HostResetWidescreenPicture(0);
            HostResetWidescreenPicture(232);
            HostResetWidescreenPicture(240);
            switch (g_GameState) {
                case GAMESTATE_FIELD:
                    HostWidescreenSetScene(1);
                    HandleField();
                    break;
                case GAMESTATE_BATTLE:
                case GAMESTATE_BROM:
                    HostWidescreenSetScene(1);
                    Savemap.memory_bank_1[BANK1_BATTLES_LO] += 1;
                    if (!Savemap.memory_bank_1[BANK1_BATTLES_LO]) {
                        Savemap.memory_bank_1[BANK1_BATTLES_HI] += 1;
                    }
                    if (g_PartyUpdatedByFieldScript == 1) {
                        SysMenuLoadParty();
                        SysMenuLoadPartyLimits();
                        g_PartyUpdatedByFieldScript = 0;
                    }
                    if (g_PrevGameState == GAMESTATE_FIELD) {
                        if (!g_BattleLock) {
                            if (g_FieldState.nextBattleMusic) {
                                AkaoCmd* cmd = &g_AkaoCmd;
                                cmd->opcode = AKAO_PLAY_MUSIC_SAVE_CURR;
                                cmd->params[0] = (uintptr_t)g_FieldState.nextBattleMusic;
                                AkaoExec();
                            }
                            g_NextModuleDst = NEXT_MODULE_PACKED_ADDR;
                            g_NextModuleLoc = yama_field_field.loc;
                            g_NextModuleLen = yama_field_field.len;
                            RunBattle();
                        HostWidescreenSetScene(0);
                        HostSetSummonActive(0);
                            if (g_BattleParams.mode & BATTLE_RESULT_ESCAPED) {
                                Savemap.memory_bank_1[BANK1_BATTLE_ESCAPES_LO] += 1;
                                if (!Savemap.memory_bank_1[BANK1_BATTLE_ESCAPES_LO]) {
                                    Savemap.memory_bank_1[BANK1_BATTLE_ESCAPES_HI] += 1;
                                }
                            }
                        }
                        if (g_BattleParams.mode & BATTLE_RESULT_DEFEAT) {
                            if (!g_FieldState.defeatAllowed) {
                                g_FieldState.eventCmd = EVTCMD_GAME_OVER;
                                g_BattleParams.mode = 0;
                            }
                        }
                        g_PrevGameState = GAMESTATE_BATTLE;
                        g_GameState = GAMESTATE_FIELD;
                    } else {
                        if (g_WorldBattleParams & WORLD_BATTLE_PREEMPTIVE) {
                            g_BattleModeFlags = EVENT_BATTLE_PREEMPTIVE;
                        } else {
                            g_BattleModeFlags = 0;
                        }
#ifdef WORLD_BATTLE_HAS_TIMER
                        if (g_WorldBattleParams & WORLD_BATTLE_TIMER_FLAG) {
                            g_BattleModeFlags |= EVENT_BATTLE_COUNTDOWN;
                        }
#endif
                        g_NextModuleDst = NEXT_MODULE_PACKED_ADDR;
                        g_FieldState.eventCmdParam = g_WorldBattleParams;
                        g_NextModuleLoc = yama_world_world.loc;
                        g_NextModuleLen = yama_world_world.len;
                        RunBattle();
                        HostWidescreenSetScene(0);
                        HostSetSummonActive(0);
                        if (g_BattleParams.mode & BATTLE_RESULT_ESCAPED) {
                            Savemap.memory_bank_1[BANK1_BATTLE_ESCAPES_LO] += 1;
                            if (!Savemap.memory_bank_1[BANK1_BATTLE_ESCAPES_LO]) {
                                Savemap.memory_bank_1[BANK1_BATTLE_ESCAPES_HI] += 1;
                            }
#ifdef WORLD_BATTLE_HAS_TIMER
                        } else if ((g_BattleParams.mode & BATTLE_RESULT_DEFEAT) ||
                                   (!Savemap.countdown_timer_seconds &&
                                    (g_WorldBattleParams & WORLD_BATTLE_TIMER_FLAG))) {
#else
                        } else if (g_BattleParams.mode & BATTLE_RESULT_DEFEAT) {
#endif
                            g_BattleParams.mode = 0;
                            g_FieldState.eventCmd = EVTCMD_GAME_OVER;
                        } else if (g_WorldBattleParams & WORLD_BATTLE_YUFFIE) {
                            while (g_VSyncRenderMode != VSYNC_RENDER_NONE) {
                                VSync(0); // the callback clears it
                            }
                            g_PrevGameState = GAMESTATE_FIELD;
                            g_GameState = GAMESTATE_FIELD;
                            break;
                        }
                        g_PrevGameState = GAMESTATE_BATTLE;
                        g_GameState = GAMESTATE_WORLD;
                    }
                    break;
#ifdef RETAIL_GAME
                case GAMESTATE_WORLD:
                    HostWidescreenSetScene(1);
                    SavePositionToSavemap();
                    HandleWorld();
                    HostWidescreenSetScene(0);
                    switch (g_WorldMapExitAction) {
                    case WORLD_EXIT_FIELD:
                        g_PrevGameState = GAMESTATE_WORLD;
                        g_GameState = GAMESTATE_FIELD;
                        break;
                    case WORLD_EXIT_BATTLE:
                        g_PrevGameState = GAMESTATE_WORLD;
                        g_GameState = GAMESTATE_BATTLE;
                        break;
                    case WORLD_EXIT_TITLE:
                        g_FieldState.eventCmd = EVTCMD_TITLE_SCREEN;
                        break;
                    }
                    break;
#endif
                case GAMESTATE_LOAD_INSTR2:
                    LoadInstr2();
                    g_FieldState.eventCmdState = EVTCMDST_DONE;
                    g_PrevGameState = GAMESTATE_LOAD_INSTR2;
                    g_GameState = GAMESTATE_FIELD;
                    break;
                case GAMESTATE_MENU:
                    while (g_VSyncRenderMode != VSYNC_RENDER_NONE) {
                        VSync(0); // the callback clears it
                    }
                    while (DrawSync(1)) {
                    }
                    HostWidescreenSetScene(0);
                    SavePositionToSavemap();
                    if (g_PartyUpdatedByFieldScript == 1) {
                        SysMenuLoadParty();
                        SysMenuLoadPartyLimits();
                        g_PartyUpdatedByFieldScript = 0;
                    }
                    switch (g_FieldState.eventCmd) {
                    case EVTCMD_CHAR_NAME_ENTRY:
                        HandleNameMenu(g_FieldState.eventCmdParam);
                        break;
                    case EVTCMD_PARTY_SELECT:
                        HandlePartySelectMenu(g_FieldState.eventCmdParam);
                        SysMenuLoadParty();
                        SysMenuLoadPartyLimits();
                        break;
                    case EVTCMD_SHOP:
                        HandleShopMenu(g_FieldState.eventCmdParam);
                        break;
                    case EVTCMD_PARTY_MENU:
                        if (g_FieldState.eventCmdParam == 1) {
                            SysMenuShow(g_MenuTutorial);
                        } else {
                            SysMenuShow(NULL);
                            g_FieldState.eventCmd = EVTCMD_NONE;
                        }
                        break;
                    case EVTCMD_SAVE_SCREEN:
                        HandleSaveMenu();
                        break;
                    case EVTCMD_BACKUP_MATERIA:
                        HandleBackupCharacterMateria(g_FieldState.eventCmdParam);
                        break;
                    case EVTCMD_RESTORE_MATERIA:
                        HandleRestoreCharacterMateria(g_FieldState.eventCmdParam);
                        break;
                    }
                    PartyFromSaveToBank2();
                    g_FieldState.eventCmdState = EVTCMDST_DONE;
                    g_PrevGameState = GAMESTATE_MENU;
                    g_GameState = GAMESTATE_FIELD;
                    break;
                case GAMESTATE_MENU_COMMAND:
                    SavePositionToSavemap();
                    switch (g_FieldState.eventCmd) {
                    case EVTCMD_YUFFIE_STEALS_MATERIA:
                        HandleStealBestMateria();
                        break;
                    case EVTCMD_YUFFIE_RETURNS_MATERIA:
                        HandleReturnStolenMateria();
                        break;
                    case EVTCMD_REMOVE_CHARS_MATERIA_ACCESSORY:
                        HandleUnequipCharacterMateria(g_FieldState.eventCmdParam);
                        break;
                    case EVTCMD_SCALE_PARTY_HP:
                        HandleScalePartyHp();
                        break;
                    case EVTCMD_MASTER_MATERIA_CHECK:
                        HandleMasterMateriaCheck(g_FieldState.eventCmdParam);
                        break;
                    case EVTCMD_ADD_MASTER_MATERIA:
                        HandleAddMasterMateria(g_FieldState.eventCmdParam);
                        break;
                    case EVTCMD_JENOVA_SYNTH_COPY_LEVELS:
                        SnapshotPartyLevels();
                        break;
                    }
                    if (g_FieldState.eventCmd != EVTCMD_LOAD_INSTR2) {
                        PartyFromSaveToBank2();
                    }
                    g_FieldState.eventCmdState = EVTCMDST_DONE;
                    g_PrevGameState = GAMESTATE_MENU_COMMAND;
                    g_GameState = GAMESTATE_FIELD;
                    break;
                case GAMESTATE_CHANGE_DISK:
                    HostWidescreenSetScene(0);
                    if (Savemap.memory_bank_4[BANK4_DISC_NUMBER] != SYS_GetDiskNo()) {
                        SysCdromLoadFile(yama_field_dschange.loc, yama_field_dschange.len, MODULE_ADDR, NULL);
                        if (DSCHANGE_WaitDiskLoop(Savemap.memory_bank_4[BANK4_DISC_NUMBER]) == 1) {
                            g_FieldState.eventCmd = EVTCMD_TITLE_SCREEN;
                            break;
                        }
                    }
                    SysInitDispenvDrawenv();
                    g_FieldState.eventCmdState = EVTCMDST_DONE;
                    g_PrevGameState = GAMESTATE_CHANGE_DISK;
                    g_GameState = GAMESTATE_FIELD;
                    break;
                case GAMESTATE_HIGHWAY:
                    HostWidescreenSetScene(1);
                    SystemLoadFileBySector(yama_mini_highway.loc, yama_mini_highway.len, MODULE_PACKED_ADDR, NULL);
                    while (SystemCdromReadChain()) {
                    }
                    SysGzipBinDecompress(MODULE_PACKED_ADDR, MODULE_ADDR);
                    MINI_Highway();
                    HostWidescreenSetScene(0);
                    g_PrevGameState = GAMESTATE_HIGHWAY;
                    g_GameState = GAMESTATE_FIELD;
                    g_FieldState.eventCmd = EVTCMD_FIELD_MAP_CHANGE;
                    break;
                case GAMESTATE_CHOCOBO:
                    HostWidescreenSetScene(0);
                    SystemLoadFileBySector(yama_mini_chocobo.loc, yama_mini_chocobo.len, MODULE_PACKED_ADDR, NULL);
                    while (SystemCdromReadChain()) {
                    }
                    SysGzipBinDecompress(MODULE_PACKED_ADDR, MODULE_ADDR);
                    MINI_Chocobo();
                    HostWidescreenSetScene(0);
                    g_PrevGameState = GAMESTATE_CHOCOBO;
                    g_GameState = GAMESTATE_FIELD;
                    g_FieldState.eventCmd = EVTCMD_FIELD_MAP_CHANGE;
                    break;
                case GAMESTATE_SNOWBOARD1:
                    HostWidescreenSetScene(1);
                    SystemLoadFileBySector(yama_mini_snobo.loc, yama_mini_snobo.len, MODULE_PACKED_ADDR, NULL);
                    while (SystemCdromReadChain()) {
                    }
                    SysGzipBinDecompress(MODULE_PACKED_ADDR, MODULE_ADDR);
                    MINI_Snobo();
                    HostWidescreenSetScene(0);
                    g_PrevGameState = GAMESTATE_SNOWBOARD1;
                    g_GameState = GAMESTATE_FIELD;
                    g_FieldState.eventCmd = EVTCMD_FIELD_MAP_CHANGE;
                    break;
                case GAMESTATE_SNOWBOARD2:
                    HostWidescreenSetScene(1);
                    SystemLoadFileBySector(yama_mini_snobo2.loc, yama_mini_snobo2.len, MODULE_PACKED_ADDR, NULL);
                    while (SystemCdromReadChain()) {
                    }
                    SysGzipBinDecompress(MODULE_PACKED_ADDR, MODULE_ADDR);
                    MINI_Snobo2();
                    HostWidescreenSetScene(0);
                    g_PrevGameState = GAMESTATE_SNOWBOARD2;
                    g_GameState = GAMESTATE_FIELD;
                    g_FieldState.eventCmd = EVTCMD_FIELD_MAP_CHANGE;
                    break;
                case GAMESTATE_FORTCONDOR:
                    HostWidescreenSetScene(0);
                    SystemLoadFileBySector(yama_mini_condor.loc, yama_mini_condor.len, MODULE_PACKED_ADDR, NULL);
                    while (SystemCdromReadChain()) {
                    }
                    SysGzipBinDecompress(MODULE_PACKED_ADDR, MODULE_ADDR);
                    MINI_Condor();
                    g_PrevGameState = GAMESTATE_FORTCONDOR;
                    g_GameState = GAMESTATE_FIELD;
                    g_FieldState.eventCmd = EVTCMD_FIELD_MAP_CHANGE;
                    break;
                case GAMESTATE_JET:
                    HostWidescreenSetScene(0);
                    SystemLoadFileBySector(yama_mini_jet.loc, yama_mini_jet.len, MODULE_PACKED_ADDR, NULL);
                    while (SystemCdromReadChain()) {
                    }
                    SysGzipBinDecompress(MODULE_PACKED_ADDR, MODULE_ADDR);
                    minigameResult = MINI_Jet();
                    Savemap.memory_bank_2[98] = minigameResult;
                    Savemap.memory_bank_2[99] = minigameResult >> 8;
                    g_PrevGameState = GAMESTATE_JET;
                    g_GameState = GAMESTATE_FIELD;
                    g_FieldState.eventCmd = EVTCMD_FIELD_MAP_CHANGE;
                    break;
                case GAMESTATE_SUBMARINE:
                    HostWidescreenSetScene(1);
                    SystemLoadFileBySector(yama_mini_submar.loc, yama_mini_submar.len, MODULE_PACKED_ADDR, NULL);
                    while (SystemCdromReadChain()) {
                    }
                    SysGzipBinDecompress(MODULE_PACKED_ADDR, MODULE_ADDR);
                    minigameResult = MINI_Submar(Savemap.memory_bank_4[93]);
                    HostWidescreenSetScene(0);
                    Savemap.memory_bank_4[94] = minigameResult;
                    Savemap.memory_bank_4[95] = minigameResult >> 8;
                    g_PrevGameState = GAMESTATE_SUBMARINE;
                    g_GameState = GAMESTATE_FIELD;
                    g_FieldState.eventCmd = EVTCMD_FIELD_MAP_CHANGE;
                    break;
                }
            } while (g_FieldState.eventCmd != EVTCMD_PLAY_ENDING_FMV && g_FieldState.eventCmd != EVTCMD_GAME_OVER &&
                     g_FieldState.eventCmd != EVTCMD_TITLE_SCREEN);
            HostWidescreenSetScene(0);

#ifdef RETAIL_GAME
            if (g_FieldState.eventCmd == EVTCMD_PLAY_ENDING_FMV) {
                SysCdromLoadFile(yama_field_ending.loc, yama_field_ending.len, MODULE_ADDR, NULL);
                ENDING_Loop(1);
                SysCdromShutdown();
                AkaoDeinit();
                break;
            }
            if (g_FieldState.eventCmd == EVTCMD_GAME_OVER) {
                g_FieldState.eventCmd = EVTCMD_NONE;
                AkaoExec();
                SysCdromLoadFile(yama_field_dschange.loc, yama_field_dschange.len, MODULE_ADDR, NULL);
                DSCHANGE_GameOver();
                {
                    AkaoCmd* cmd = &g_AkaoCmd;
                    cmd->opcode = AKAO_VOLUME_SET;
                    cmd->params[0] = AKAO_VOL_MAX;
                    AkaoExec();
                }
                SysCdromShutdown();
                AkaoDeinit();
                break;
            }
            if (g_FieldState.eventCmd == EVTCMD_TITLE_SCREEN) {
                g_FieldState.eventCmd = EVTCMD_NONE;
                SysCdromShutdown();
                AkaoDeinit();
                break;
            }
        }
    }
#else
            if (g_FieldState.eventCmd == EVTCMD_PLAY_ENDING_FMV) {
                SysCdromLoadFile(yama_field_ending.loc, yama_field_ending.len, MODULE_ADDR, NULL);
                ENDING_Loop(1);
                break;
            }
            if (g_FieldState.eventCmd == EVTCMD_GAME_OVER) {
                if (!Savemap.memory_bank_1[238]) { // nothing in C sets it
                    AkaoExec();
                    SysCdromLoadFile(yama_field_dschange.loc, yama_field_dschange.len, MODULE_ADDR, NULL);
                    DSCHANGE_GameOver();
                }
                {
                    AkaoCmd* cmd = &g_AkaoCmd;
                    cmd->opcode = AKAO_VOLUME_SET;
                    cmd->params[0] = AKAO_VOL_MAX;
                    AkaoExec();
                }
                break;
            }
            if (g_FieldState.eventCmd == EVTCMD_TITLE_SCREEN) {
                g_FieldState.eventCmd = EVTCMD_NONE;
                break;
            }
        }
        SysCdromShutdown();
        AkaoDeinit();
    } while (g_FieldState.eventCmd != EVTCMD_GAME_OVER);

    DrawSync(0);
    g_AkaoCmd.opcode = AKAO_STOP_MUSIC;
    AkaoExec();
    SetDispMask(0);
    VSync(60);
    StopRCnt(RCntCNT0);
    StopRCnt(RCntCNT1);
    StopRCnt(RCntCNT2);
    StopRCnt(RCntCNT3);
    AkaoDeinit();
    SpuQuit();
    ResetGraph(3);
    CdFlush();
    PadStop();
    VSyncCallback(NULL);
    StopCallback();
    _96_remove();
    _96_init();
    LoadExec("cdrom:\\MINT\\MENU.EXE;1", 0x801FFF00, 0);
#endif
}
