//! PSYQ=3.3 CC1=2.6.3 COMM=true
#include "battle_version.h"
#include "battle/battle_private.h"
#ifdef FF7_RETAIL
#include "../../retail/battle/battle_files.h"
#define LBA_ENEMY6_SEFFECT LBA_ENEMY6_SEFFECT_LZS
#define SIZE_ENEMY6_SEFFECT SIZE_ENEMY6_SEFFECT_LZS
#define LBA_ENEMY6_FAN2 LBA_ENEMY6_FAN2_SND
#define SIZE_ENEMY6_FAN2 SIZE_ENEMY6_FAN2_SND
#define LBA_ENEMY6_OVER2 LBA_ENEMY6_OVER2_SND
#define SIZE_ENEMY6_OVER2 SIZE_ENEMY6_OVER2_SND
#else
#include "disc_files.h"
#endif
#include <inline_c.h>
#include <libetc.h>
#include <host/start.h>

// The target that the current action of the queue has come to
#define CURRENT_QUEUE_TARGET (g_BattleQueueTargets[g_BattleActionQueue[g_BattleActionQueuePos].targetIndex])

// g_BattleEnemyFiles and g_BattlePlayerFiles are one table: the last three stages, 17 files of the party's models,
// then the enemies. Its indexes are also the modelId of the enemies.
#define FIRST_ENEMY_FILE 20
#define MODEL_ID_SOUL_FIRE (FIRST_ENEMY_FILE + 138)

SVECTOR g_BattleOrigin = {0, 0, 0, 0};
VECTOR g_BattleCameraUp = {0, -FP12_ONE, 0, 0};
VECTOR g_BattleWorldScale = {FP12_ONE, FP12_ONE, FP12_ONE, 0};
MATRIX g_BattleIconMatrix = {
    {
        {FP12_ONE},
        {0, FP12_ONE},
        {0, 0, FP12_ONE},
    },
    {0},
};
#ifdef FF7_RETAIL
#include "../../retail/battle/battle_scene_files.inc"
#else
s32 g_BattleCameraFiles[18] = {
    DISC_FILE_SECTORS(STAGE1_CAMDAT0_LZS), DISC_FILE_SECTORS(STAGE1_CAMDAT0_LZS), DISC_FILE_SECTORS(STAGE1_CAMDAT1_LZS),
    DISC_FILE_SECTORS(STAGE1_CAMDAT2_LZS), DISC_FILE_SECTORS(STAGE1_CAMDAT2_LZS), DISC_FILE_SECTORS(STAGE1_CAMDAT2_LZS),
    DISC_FILE_SECTORS(STAGE1_CAMDAT2_LZS), DISC_FILE_SECTORS(STAGE1_CAMDAT2_LZS), DISC_FILE_SECTORS(STAGE1_CAMDAT0_LZS),
};
s32 g_BattleStageFiles[174] = {
    DISC_FILE_SECTORS(STAGE1_STAGE00_LZS), DISC_FILE_SECTORS(STAGE1_STAGE01_LZS), DISC_FILE_SECTORS(STAGE1_STAGE02_LZS),
    DISC_FILE_SECTORS(STAGE1_STAGE03_LZS), DISC_FILE_SECTORS(STAGE1_STAGE04_LZS), DISC_FILE_SECTORS(STAGE1_STAGE05_LZS),
    DISC_FILE_SECTORS(STAGE1_STAGE06_LZS), DISC_FILE_SECTORS(STAGE1_STAGE07_LZS), DISC_FILE_SECTORS(STAGE1_STAGE08_LZS),
    DISC_FILE_SECTORS(STAGE1_STAGE09_LZS), DISC_FILE_SECTORS(STAGE1_STAGE10_LZS), DISC_FILE_SECTORS(STAGE1_STAGE11_LZS),
    DISC_FILE_SECTORS(STAGE1_STAGE12_LZS), DISC_FILE_SECTORS(STAGE1_STAGE13_LZS), DISC_FILE_SECTORS(STAGE1_STAGE14_LZS),
    DISC_FILE_SECTORS(STAGE1_STAGE15_LZS), DISC_FILE_SECTORS(STAGE1_STAGE16_LZS), DISC_FILE_SECTORS(STAGE1_STAGE17_LZS),
    DISC_FILE_SECTORS(STAGE1_STAGE18_LZS), DISC_FILE_SECTORS(STAGE1_STAGE19_LZS), DISC_FILE_SECTORS(STAGE1_STAGE20_LZS),
    DISC_FILE_SECTORS(STAGE1_STAGE21_LZS), DISC_FILE_SECTORS(STAGE1_STAGE22_LZS), DISC_FILE_SECTORS(STAGE1_STAGE23_LZS),
    DISC_FILE_SECTORS(STAGE1_STAGE24_LZS), DISC_FILE_SECTORS(STAGE1_STAGE25_LZS), DISC_FILE_SECTORS(STAGE1_STAGE26_LZS),
    DISC_FILE_SECTORS(STAGE1_STAGE27_LZS), DISC_FILE_SECTORS(STAGE1_STAGE28_LZS), DISC_FILE_SECTORS(STAGE1_STAGE29_LZS),
    DISC_FILE_SECTORS(STAGE1_STAGE30_LZS), DISC_FILE_SECTORS(STAGE1_STAGE31_LZS), DISC_FILE_SECTORS(STAGE1_STAGE32_LZS),
    DISC_FILE_SECTORS(STAGE1_STAGE33_LZS), DISC_FILE_SECTORS(STAGE1_STAGE34_LZS), DISC_FILE_SECTORS(STAGE1_STAGE35_LZS),
    DISC_FILE_SECTORS(STAGE1_STAGE36_LZS), DISC_FILE_SECTORS(STAGE1_STAGE37_LZS), DISC_FILE_SECTORS(STAGE1_STAGE38_LZS),
    DISC_FILE_SECTORS(STAGE1_STAGE39_LZS), DISC_FILE_SECTORS(STAGE1_STAGE40_LZS), DISC_FILE_SECTORS(STAGE1_STAGE41_LZS),
    DISC_FILE_SECTORS(STAGE1_STAGE42_LZS), DISC_FILE_SECTORS(STAGE1_STAGE43_LZS), DISC_FILE_SECTORS(STAGE1_STAGE44_LZS),
    DISC_FILE_SECTORS(STAGE1_STAGE45_LZS), DISC_FILE_SECTORS(STAGE1_STAGE46_LZS), DISC_FILE_SECTORS(STAGE1_STAGE47_LZS),
    DISC_FILE_SECTORS(STAGE1_STAGE48_LZS), DISC_FILE_SECTORS(STAGE1_STAGE49_LZS), DISC_FILE_SECTORS(STAGE2_STAGE50_LZS),
    DISC_FILE_SECTORS(STAGE2_STAGE51_LZS), DISC_FILE_SECTORS(STAGE2_STAGE52_LZS), DISC_FILE_SECTORS(STAGE2_STAGE53_LZS),
    DISC_FILE_SECTORS(STAGE2_STAGE54_LZS), DISC_FILE_SECTORS(STAGE2_STAGE55_LZS), DISC_FILE_SECTORS(STAGE2_STAGE56_LZS),
    DISC_FILE_SECTORS(STAGE2_STAGE57_LZS), DISC_FILE_SECTORS(STAGE2_STAGE58_LZS), DISC_FILE_SECTORS(STAGE2_STAGE59_LZS),
    DISC_FILE_SECTORS(STAGE2_STAGE60_LZS), DISC_FILE_SECTORS(STAGE2_STAGE61_LZS), DISC_FILE_SECTORS(STAGE2_STAGE62_LZS),
    DISC_FILE_SECTORS(STAGE2_STAGE63_LZS), DISC_FILE_SECTORS(STAGE2_STAGE64_LZS), DISC_FILE_SECTORS(STAGE2_STAGE65_LZS),
    DISC_FILE_SECTORS(STAGE2_STAGE66_LZS), DISC_FILE_SECTORS(STAGE2_STAGE67_LZS), DISC_FILE_SECTORS(STAGE2_STAGE68_LZS),
    DISC_FILE_SECTORS(STAGE2_STAGE69_LZS), DISC_FILE_SECTORS(STAGE2_STAGE70_LZS), DISC_FILE_SECTORS(STAGE2_STAGE71_LZS),
    DISC_FILE_SECTORS(STAGE2_STAGE72_LZS), DISC_FILE_SECTORS(STAGE2_STAGE73_LZS), DISC_FILE_SECTORS(STAGE2_STAGE74_LZS),
    DISC_FILE_SECTORS(STAGE2_STAGE75_LZS), DISC_FILE_SECTORS(STAGE2_STAGE76_LZS), DISC_FILE_SECTORS(STAGE2_STAGE77_LZS),
    DISC_FILE_SECTORS(STAGE2_STAGE78_LZS), DISC_FILE_SECTORS(STAGE2_STAGE79_LZS), DISC_FILE_SECTORS(STAGE2_STAGE80_LZS),
    DISC_FILE_SECTORS(STAGE2_STAGE81_LZS), DISC_FILE_SECTORS(STAGE2_STAGE82_LZS), DISC_FILE_SECTORS(STAGE2_STAGE83_LZS),
    DISC_FILE_SECTORS(STAGE2_STAGE84_LZS), DISC_FILE_SECTORS(STAGE2_STAGE85_LZS), DISC_FILE_SECTORS(STAGE2_STAGE86_LZS),
};
s32 g_BattleEnemyFiles[6] = {
    DISC_FILE_SECTORS(STAGE2_STAGE87_LZS),
    DISC_FILE_SECTORS(STAGE2_STAGE88_LZS),
    DISC_FILE_SECTORS(STAGE2_STAGE89_LZS),
};
s32 g_BattlePlayerFiles[98] = {
    DISC_FILE_SECTORS(ENEMY6_CLOUD_LZS),    DISC_FILE_SECTORS(ENEMY6_BARRETT_LZS),
    DISC_FILE_SECTORS(ENEMY6_TIFA_LZS),     DISC_FILE_SECTORS(ENEMY6_EARITH_LZS),
    DISC_FILE_SECTORS(ENEMY6_RED13_LZS),    DISC_FILE_SECTORS(ENEMY6_YUFI_LZS),
    DISC_FILE_SECTORS(ENEMY6_KETCY_LZS),    DISC_FILE_SECTORS(ENEMY6_VINSENT_LZS),
    DISC_FILE_SECTORS(ENEMY6_CID_LZS),      DISC_FILE_SECTORS(ENEMY6_CLOUD_LZS),
    DISC_FILE_SECTORS(ENEMY6_SEFIROS_LZS),  DISC_FILE_SECTORS(ENEMY6_BARRETT2_LZS),
    DISC_FILE_SECTORS(ENEMY6_BARRETT3_LZS), DISC_FILE_SECTORS(ENEMY6_BARRETT4_LZS),
    DISC_FILE_SECTORS(ENEMY6_VINSENT2_LZS), DISC_FILE_SECTORS(ENEMY6_VINSENT3_LZS),
    DISC_FILE_SECTORS(ENEMY6_HICLOUD_LZS),  DISC_FILE_SECTORS(ENEMY1_ENEMY000_LZS),
    DISC_FILE_SECTORS(ENEMY1_ENEMY001_LZS), DISC_FILE_SECTORS(ENEMY1_ENEMY002_LZS),
    DISC_FILE_SECTORS(ENEMY1_ENEMY003_LZS), DISC_FILE_SECTORS(ENEMY1_ENEMY004_LZS),
    DISC_FILE_SECTORS(ENEMY1_ENEMY005_LZS), DISC_FILE_SECTORS(ENEMY1_ENEMY006_LZS),
    DISC_FILE_SECTORS(ENEMY1_ENEMY007_LZS), DISC_FILE_SECTORS(ENEMY1_ENEMY008_LZS),
    DISC_FILE_SECTORS(ENEMY1_ENEMY009_LZS), DISC_FILE_SECTORS(ENEMY1_ENEMY010_LZS),
    DISC_FILE_SECTORS(ENEMY1_ENEMY011_LZS), DISC_FILE_SECTORS(ENEMY1_ENEMY012_LZS),
    DISC_FILE_SECTORS(ENEMY1_ENEMY013_LZS), DISC_FILE_SECTORS(ENEMY1_ENEMY014_LZS),
    DISC_FILE_SECTORS(ENEMY1_ENEMY015_LZS), DISC_FILE_SECTORS(ENEMY1_ENEMY016_LZS),
    DISC_FILE_SECTORS(ENEMY1_ENEMY017_LZS), DISC_FILE_SECTORS(ENEMY1_ENEMY018_LZS),
    DISC_FILE_SECTORS(ENEMY1_ENEMY019_LZS), DISC_FILE_SECTORS(ENEMY1_ENEMY020_LZS),
    DISC_FILE_SECTORS(ENEMY1_ENEMY021_LZS), DISC_FILE_SECTORS(ENEMY1_ENEMY022_LZS),
    DISC_FILE_SECTORS(ENEMY1_ENEMY023_LZS), DISC_FILE_SECTORS(ENEMY1_ENEMY024_LZS),
    DISC_FILE_SECTORS(ENEMY1_ENEMY025_LZS), DISC_FILE_SECTORS(ENEMY1_ENEMY026_LZS),
    DISC_FILE_SECTORS(ENEMY1_ENEMY027_LZS), DISC_FILE_SECTORS(ENEMY1_ENEMY028_LZS),
    DISC_FILE_SECTORS(ENEMY1_ENEMY029_LZS), DISC_FILE_SECTORS(ENEMY1_ENEMY030_LZS),
    DISC_FILE_SECTORS(ENEMY1_ENEMY031_LZS),
};
Yamada g_BattleEventFiles[29] = {
    {DISC_FILE_SECTORS(MAGIC_VAHAMUT1_LZS)}, {DISC_FILE_SECTORS(MAGIC_ALEX1_LZS)},
    {DISC_FILE_SECTORS(MAGIC_ODIN1_LZS)},    {DISC_FILE_SECTORS(MAGIC_TUPON1_LZS)},
    {DISC_FILE_SECTORS(MAGIC_KUJATA1_LZS)},  {DISC_FILE_SECTORS(MAGIC_VAHA2_1_LZS)},
    {DISC_FILE_SECTORS(MAGIC_VAHA2_2_LZS)},  {DISC_FILE_SECTORS(MAGIC_VAHA0_1_LZS)},
    {DISC_FILE_SECTORS(MAGIC_VAHA0_2_LZS)},  {DISC_FILE_SECTORS(MAGIC_VAHA0_3_LZS)},
    {DISC_FILE_SECTORS(MAGIC_VAHA0_4_LZS)},  {DISC_FILE_SECTORS(MAGIC_KNIGHT1_LZS)},
    {DISC_FILE_SECTORS(MAGIC_KNIGHT2_LZS)},  {DISC_FILE_SECTORS(MAGIC_KNIGHT3_LZS)},
    {DISC_FILE_SECTORS(MAGIC_KNIGHT4_LZS)},  {DISC_FILE_SECTORS(MAGIC_KNIGHT5_LZS)},
    {DISC_FILE_SECTORS(MAGIC_KNIGHT6_LZS)},  {DISC_FILE_SECTORS(MAGIC_KNIGHT7_LZS)},
    {DISC_FILE_SECTORS(MAGIC_KNIGHT8_LZS)},  {DISC_FILE_SECTORS(MAGIC_KNIGHT9_LZS)},
    {DISC_FILE_SECTORS(MAGIC_KNIGHT10_LZS)}, {DISC_FILE_SECTORS(MAGIC_KNIGHT11_LZS)},
    {DISC_FILE_SECTORS(MAGIC_KNIGHT12_LZS)}, {DISC_FILE_SECTORS(MAGIC_KNIGHT13_LZS)},
    {DISC_FILE_SECTORS(MAGIC_KNIGHT14_LZS)}, {DISC_FILE_SECTORS(MAGIC_KNIGHT15_LZS)},
    {DISC_FILE_SECTORS(MAGIC_TIFATIFA_LZS)}, {DISC_FILE_SECTORS(MAGIC_LASTBOSS_LZS)},
    {DISC_FILE_SECTORS(MAGIC_VAHA0_5_LZS)},
};
#endif
s32 g_UltimaWeaponColorOffsets[34] = {
    836,  856,  876,  896,  916,  936,  956,  976,  996,  1016, 1036, 1056, 1076, 1096, 1116, 1136, 1156,
    1176, 1196, 1216, 1236, 1256, 1276, 1296, 1316, 1336, 1356, 1376, 1396, 1416, 1436, 1456, 1476, 1496,
};
u16 g_UltimaWeaponBrightness = 1;
u16 g_UltimaWeaponLastBrightness = 1;
ShortVectorXYZ g_BattlePartyPositions[NUM_SETUP][NUM_PARTY] = {
    {
        {-1600, 0, 1700},
        {0, 0, 1700},
        {1600, 0, 1700},
    },
    {
        {-1600, 0, 1700},
        {0, 0, 1700},
        {1600, 0, 1700},
    },
    {
        {-1600, 0, -1700},
        {0, 0, -1700},
        {1600, 0, -1700},
    },
    {
        {-1000, 0, 2500},
        {0, 0, -2500},
        {1000, 0, 2500},
    },
    {
        {-1600, 0, -200},
        {0, 0, 200},
        {1600, 0, -200},
    },
    {
        {-1000, 0, 3500},
        {0, 0, -3500},
        {1000, 0, 3500},
    },
    {
        {-1000, 0, 4500},
        {0, 0, -4500},
        {1000, 0, 4500},
    },
    {
        {-1000, 0, -2500},
        {0, 0, 2500},
        {1000, 0, -2500},
    },
    {
        {-1600, 0, 1700},
        {0, 0, 1700},
        {1600, 0, 1700},
    },
};
ShortVectorXYZ g_BattlePairPositions[NUM_SETUP][2] = {
    {
        {-1000, 0, 1700},
        {1000, 0, 1700},
    },
    {
        {-1000, 0, 1700},
        {1000, 0, 1700},
    },
    {
        {-1000, 0, -1700},
        {1000, 0, -1700},
    },
    {
        {0, 0, 2500},
        {0, 0, -2500},
    },
    {
        {-1000, 0, -200},
        {1000, 0, 200},
    },
    {
        {0, 0, 3500},
        {0, 0, -3500},
    },
    {
        {0, 0, 4500},
        {0, 0, -4500},
    },
    {
        {0, 0, 2500},
        {0, 0, -2500},
    },
    {
        {-1000, 0, 1700},
        {1000, 0, 1700},
    },
};
s16 g_BattlePartyRotations[NUM_SETUP][NUM_PARTY] = {
    {0}, {0}, {2048, 2048, 2048}, {0, 2048}, {0, 2048}, {0, 2048}, {0, 2048}, {2048, 0, 2048}, {0},
};
s16 g_BattlePairRotations[NUM_SETUP][2] = {
    {0}, {0}, {2048, 2048}, {0, 2048}, {0, 2048}, {0, 2048}, {0, 2048}, {0, 2048}, {0},
};
AkaoCmd g_BattleMenuSoundCmd;
DR_MODE* g_BattlePrimEnd0;
DR_MODE* g_BattlePrimEnd1;
ColorFade g_BattleStageTint;
u8 g_BattleActorsReady;
BattleEnemyModelFiles g_BattleEnemyModelFiles;
u8 g_BattleVictoryHandled;
BattleModelSub g_BattleStageBones[10];
s16 g_BattleReflectTargetMask;
s16 g_BattleCameraScriptId;
u8 g_BattleModelFadeFrames;
u8 g_BattleSequenceImpact;
u8 g_BattleStageHideFlags;
BattleModelFile* g_BattleModelFiles[7];
u8 g_BattleActionTargetCount;
u8 g_BattlePartyCount;
BattleTargetEffectSettings g_BattleTargetEffects[78];
u8 g_BattleGraphReset;
u8 g_BattleDefeatHandled;
u8 g_BattleEscapeHandled;
u8 g_BattleBackgroundB;
BattleImpactData g_BattleImpacts[128];
s16 g_BattleMBarrierTargetMask;
u8 g_BattleBackgroundG;
u8 g_BattleBackgroundR;
u16 g_BattleVictoryMusicPending;
u8 g_BattleSetupType;
MATRIX g_BattleCameraMatrix;
s32 g_BattleFrameScanlines;
BattleQueueTargetEntry g_BattleQueueTargets[0x80];
s16 g_BattleEffectModelStartRotY;
s32 g_BattleStartFlag;
u8 g_BattlePlayerModelData[NUM_PARTY * PLAYER_MODEL_SIZE];
u8 g_BattleEnemyModelData[135168];
u16 g_BattlePresentMaskCopy;
u16 g_BattleLimitReadyMaskCopy;
u8 g_BattleRenderCounter;
ModelScreenPos g_BattleModelScreenPos[NUM_BATTLE_ACTOR];
ShortVectorXYZ g_BattleEffectModelStartPos;
s16 g_BattleHitTargetMask;
u8 g_BattleEffectOnlyAction;
DB* g_CurrentDb;
u8 g_BattleTargetSlots[78];
u8 g_BattleCdromBusy;
s32 g_BattleVsyncCount;
u8 g_BattleGameOverMusicStarted;
u8 g_BattleActionQueuePos;
BattleStageFile g_BattleStage;
s16 g_BattleKilledTargetMask;
s16 g_BattleProjection;
u16 g_BattleStatusChangedMask;
s8 g_BattleLoadVsyncMode;
u8* g_BattleStageFirstPart;
u8 g_BattleSkipScreenClear;
u8 g_BattleScreenFadeActive;
u8 g_BattleStartTimer;
s16 g_BattleBarrierTargetMask;
u8 g_BattleIdleAnimIds[NUM_BATTLE_ACTOR];
BattleActionQueueEntry g_BattleActionQueue[0x40];
BattleModelSub g_BattlePartyAnchors[NUM_PARTY];
u8 g_BattleIndexedImpactCount;
s16 g_BattleStageTimers[2];
u16 g_BattleGameOverMusicPending;
u8 g_BattlePhase;
ShortVectorXYZ g_BattleHomePositions[NUM_BATTLE_ACTOR];
BattleActionTarget g_BattleActionTargets[78];
u8 g_BattleOpeningCamera;
u8 g_BattlePlayerWeaponData[NUM_PARTY][0x100C];
u8 g_BattleLoadStep;
BattleWorldView g_BattleWorldView;

// Scene startup. Load the stage and actors while the opening camera and screen effect run.
static void BattleResetDisplay(void);
static void BattleStartMenu(void);
static void BattleLoadStage(void);
static void BattleLoadFirstEnemy(void);
static void BattleLoadSeffects(void);

// Prepare the stage before the first rendered frame.
static void BattleEnemyInitBonesAndAnims(void);
static void BattlePlayersInitBonesAndAnims(void);
static void BattleResetState(void);
static void BattleInitStageTransforms(void);
static void BattleParseEnemyModels(void);
static void BattleUpdateRender(void);

void BattleNormalStartSeq(void) {
    s32 i;

    g_CurrentDb = g_Db;
    g_BattleStartFlag = 0;
    g_DbIndex = 0;
    g_BattleProjection = 512;
    BattleLoadStage();
    BattleInitStageTransforms();
    VSync(0);
    // On a fast host the stage can finish loading while the swirl still
    // renders into the display buffer. Keep it visible until the last frame.
    while (g_VSyncRenderMode) {
        VSync(0);
    }
    SetDispMask(0);
    g_BattleBackgroundB = 0;
    g_BattleBackgroundG = 0;
    g_BattleBackgroundR = 0;
    BattleResetDisplay();
    BattleResetState();
    BattleQueue1CameraInit();
    BattleDetachedRegister(BattleOpeningBandsTick);
    BattleUpdateRender();
    BattleUpdateRender();
    BattleStartMenu();
    SetDispMask(1);
    while (1) {
        switch (g_BattlePhase) {
        case BATTLE_PHASE_LOAD_ENEMIES:
            g_BattleStartTimer = 61;
            BattleLoadFirstEnemy();
            BattleUpdateRender();
            g_BattlePhase = BATTLE_PHASE_WAIT_ENEMIES;
            break;
        case BATTLE_PHASE_WAIT_ENEMIES:
            BattleUpdateRender();
            if (g_BattleEnemyModelFiles.count == g_BattleLoadStep && g_BattleCdromBusy == 0) {
                BattleLoadSeffects();
                BattleParseEnemyModels();
                g_BattlePhase = BATTLE_PHASE_INIT_ENEMIES;
            }
            break;
        case BATTLE_PHASE_INIT_ENEMIES:
            BattleUpdateRender();
            BattleEnemyInitBonesAndAnims();
            for (i = START_ENEMY; i < g_BattleEnemyModelFiles.enemyCount + START_ENEMY; i++) {
                g_BattleModels[i].animControlFlags |= ANIM_CTRL_FADE_IN;
            }
            g_BattlePhase = BATTLE_PHASE_WAIT_PLAYERS;
            break;
        case BATTLE_PHASE_WAIT_PLAYERS:
            BattleUpdateRender();
            if (g_BattleLoadStep == 3 && g_BattleCdromBusy == 0) {
                BattlePlayersInitBonesAndAnims();
                g_BattlePhase = BATTLE_PHASE_INTRO;
                g_BattleModels[0].animControlFlags |= ANIM_CTRL_FADE_IN;
                g_BattleModels[1].animControlFlags |= ANIM_CTRL_FADE_IN;
                g_BattleModels[2].animControlFlags |= ANIM_CTRL_FADE_IN;
            }
            break;
        case BATTLE_PHASE_INTRO:
            BattleUpdateRender();
            if (g_BattleStartTimer == 0) {
                g_BattlePhase = BATTLE_PHASE_RUNNING;
                BattleLoadCaitSithPalette();
            }
            break;
        default:
            return;
        }
    }
}

static void BattleSetupEnemyModelFiles(void);

// Start of a battle that directly follows another: the last enemies finish
// dying, then the next ones are loaded in their place.
void BattleNextStartSeq(void) {
    volatile s32 waiting;
    s32 i;

#ifdef BATTLE_POST_JP
    g_BattlePhase = BATTLE_PHASE_ENDED;
#endif
    for (i = START_ENEMY; i < NUM_BATTLE_ACTOR; i++) {
        g_BattleModels[i].specialFlags = (g_BattleModels[i].specialFlags | BATTLE_MODEL_REMOVED) & ~BATTLE_MODEL_LOADED;
    }
    BattleEndPause();
    BattleSetupEnemyModelFiles();
    g_BattleOpeningCamera = NEXT_BATTLE_OPENING_CAMERA;
    g_BattleActionQueue[g_BattleActionQueuePos].cameraId = CAM_SCRIPT_OPENING;
    BattleQueue1CameraInit();
    waiting = 1;
    g_BattleVictoryHandled = 0;
    g_BattleEscapeHandled = 0;
    g_BattleDefeatHandled = 0;
    while (waiting) {
        waiting = 1;
        if (!(g_BattleActorStates[4].flags & ACTOR_DYING) && !(g_BattleActorStates[5].flags & ACTOR_DYING) &&
            !(g_BattleActorStates[6].flags & ACTOR_DYING) && !(g_BattleActorStates[7].flags & ACTOR_DYING) &&
            !(g_BattleActorStates[8].flags & ACTOR_DYING) && !(g_BattleActorStates[9].flags & ACTOR_DYING)) {
            waiting = 0;
        }
        BattleUpdateRender();
    }
    for (i = START_ENEMY; i < NUM_BATTLE_ACTOR; i++) {
        BattleModelResetPose(i);
    }
    g_BattlePhase = BATTLE_PHASE_NEXT_LOAD_ENEMIES;
    while (1) {
        switch (g_BattlePhase) {
        case BATTLE_PHASE_NEXT_LOAD_ENEMIES:
            g_BattleStartTimer = 30;
            BattleLoadFirstEnemy();
            BattleUpdateRender();
            g_BattlePhase = BATTLE_PHASE_NEXT_WAIT_ENEMIES;
            break;
        case BATTLE_PHASE_NEXT_WAIT_ENEMIES:
            BattleUpdateRender();
            if (g_BattleEnemyModelFiles.count == g_BattleLoadStep && g_BattleCdromBusy == 0) {
                BattleParseEnemyModels();
                g_BattlePhase = BATTLE_PHASE_NEXT_INIT_ENEMIES;
            }
            break;
        case BATTLE_PHASE_NEXT_INIT_ENEMIES:
            BattleUpdateRender();
            BattleEnemyInitBonesAndAnims();
            for (i = START_ENEMY; i < g_BattleEnemyModelFiles.enemyCount + START_ENEMY; i++) {
                g_BattleModels[i].animControlFlags |= ANIM_CTRL_FADE_IN;
            }
            g_BattlePhase = BATTLE_PHASE_NEXT_INTRO;
            break;
        case BATTLE_PHASE_NEXT_INTRO:
            BattleUpdateRender();
            if (g_BattleStartTimer == 0) {
                g_BattlePhase = BATTLE_PHASE_RUNNING;
            }
            break;
        default:
            return;
        }
    }
}

// Runs the first frames of the enemies' animations, so that they don't all move in step
static void BattleEnemyPlayInitAnims(void) {
    s32 actor;
    s32 steps;
    s32 i;
    BattleModelFile* file;

    if (g_BattleData.activeEncounter.setup.flags & SETUP_ENEMIES_IN_STEP) {
        return;
    }
    steps = 4;
    for (actor = START_ENEMY + 1; actor < g_BattleEnemyModelFiles.enemyCount + START_ENEMY; actor++) {
        for (i = 0; i < steps; i++) {
            file = g_BattleModelFiles[g_BattleEnemyModelFiles.enemies[actor - START_ENEMY].modelIndex];
            BattleExecuteUnitAnimScript(actor, MODEL_SETTINGS(file)->animScripts, file->animations, file);
        }
        steps += 4;
    }
}

static void BattleResetDisplay(void) {
    BattleInitDisplay(BATTLE_SCREEN_WIDTH, 240, g_BattleProjection, g_BattleBackgroundR, g_BattleBackgroundG,
                      g_BattleBackgroundB);
}

static void BattleStartMenu(void) {
    g_BattleLoadVsyncMode = 4;
    BattleSetVsyncMode(4);
    BattleMenuInit();
    BattleMenuWidgetOpen(-1, -1, WIDGET_STATUS);
    g_VSyncRenderMode = VSYNC_RENDER_BATTLE;
}

static void BattleLoadStageTexture(void);

static void BattleLoadStage(void) {
    BattleSetupEnemyModelFiles();
    SysCdromLoadLzs(g_BattleCameraFiles[g_BattleSetupType * 2 + FILE_SECTOR],
                    g_BattleCameraFiles[g_BattleSetupType * 2 + FILE_SIZE], BATTLE_CAMERA_BUFFER, NULL);
    SysCdromLoadLzs(g_BattleStageFiles[g_BattleData.activeEncounter.setup.stageID * 2 + FILE_SECTOR],
                    g_BattleStageFiles[g_BattleData.activeEncounter.setup.stageID * 2 + FILE_SIZE],
                    BATTLE_UNPACK_BUFFER, NULL);
    BattleLoadStageTexture();
    SysMemCopy(&g_BattleStage, BATTLE_UNPACK_BUFFER, sizeof(g_BattleStage));
    DrawSync(0);
}

static void BattleLoadSecondEnemy(void);
static s32 BattleLoadEnemyModel(s32 slot);
static void BattleLoadEnemyTexture(s32 slot);

// The enemy model files are read one after another into a work buffer. Each
// read's callback loads the texture, copies the model and starts the next read.
static void BattleLoadFirstEnemy(void) {
    SysCdromStartLoadLzs(g_BattleEnemyFiles[g_BattleEnemyModelFiles.modelIds[0] * 2 + FILE_SECTOR],
                         g_BattleEnemyFiles[g_BattleEnemyModelFiles.modelIds[0] * 2 + FILE_SIZE], BATTLE_UNPACK_BUFFER,
                         &BattleLoadSecondEnemy);
    BattleCdromReadChain();
}

static void BattleLoadEnemyFinish(void) {
    BattleLoadEnemyTexture(2);
    BattleLoadEnemyModel(2);
    g_BattleLoadStep = 3;
}

static void BattleLoadThirdEnemy(void) {
    s32 size;

    BattleLoadEnemyTexture(1);
    size = BattleLoadEnemyModel(1);
    g_BattleLoadStep = 2;
    g_BattleModelFiles[ENEMY_MODEL_FILE + 2] = (BattleModelFile*)(size + (u8*)g_BattleModelFiles[ENEMY_MODEL_FILE + 1]);
    if (g_BattleEnemyModelFiles.count >= 3) {
        SysCdromStartLoadLzs(g_BattleEnemyFiles[g_BattleEnemyModelFiles.modelIds[2] * 2 + FILE_SECTOR],
                             g_BattleEnemyFiles[g_BattleEnemyModelFiles.modelIds[2] * 2 + FILE_SIZE],
                             BATTLE_UNPACK_BUFFER, BattleLoadEnemyFinish);
        BattleCdromReadChain();
    }
}

static void BattleLoadSecondEnemy(void) {
    s32 size;

    g_BattleModelFiles[ENEMY_MODEL_FILE] = (BattleModelFile*)g_BattleEnemyModelData;
    BattleLoadEnemyTexture(0);
    size = BattleLoadEnemyModel(0);
    g_BattleLoadStep = 1;
    g_BattleModelFiles[ENEMY_MODEL_FILE + 1] = (BattleModelFile*)(size + (u8*)g_BattleModelFiles[ENEMY_MODEL_FILE]);
    if (g_BattleEnemyModelFiles.count >= 2) {
        SysCdromStartLoadLzs(g_BattleEnemyFiles[g_BattleEnemyModelFiles.modelIds[1] * 2 + FILE_SECTOR],
                             g_BattleEnemyFiles[g_BattleEnemyModelFiles.modelIds[1] * 2 + FILE_SIZE],
                             BATTLE_UNPACK_BUFFER, BattleLoadThirdEnemy);
        BattleCdromReadChain();
    }
}

static void BattleLoadThirdPlayer(void);
static void BattleLoadPlayerFinish(void);

static void BattleLoadSecondPlayer(void) {
    g_BattleModelFiles[g_BattlePlayerModelFiles[0].actor] =
        (BattleModelFile*)(g_BattlePlayerModelData + g_BattlePlayerModelFiles[0].actor * PLAYER_MODEL_SIZE);
    BattleLoadPlayerTexture(g_BattlePlayerModelFiles[0].actor);
    BattleLoadPlayerModel(g_BattlePlayerModelFiles[0].actor);
    if (g_BattlePlayerModelFiles[1].file != NO_PLAYER_MODEL_FILE) {
        SysCdromStartLoadLzs(g_BattlePlayerFiles[g_BattlePlayerModelFiles[1].file * 2 + FILE_SECTOR],
                             g_BattlePlayerFiles[g_BattlePlayerModelFiles[1].file * 2 + FILE_SIZE],
                             BATTLE_UNPACK_BUFFER, BattleLoadThirdPlayer);
        BattleCdromReadChain();
    } else {
        g_BattleLoadStep = 3;
    }
}

static void BattleLoadThirdPlayer(void) {
    g_BattleModelFiles[g_BattlePlayerModelFiles[1].actor] =
        (BattleModelFile*)(g_BattlePlayerModelData + g_BattlePlayerModelFiles[1].actor * PLAYER_MODEL_SIZE);
    BattleLoadPlayerTexture(g_BattlePlayerModelFiles[1].actor);
    BattleLoadPlayerModel(g_BattlePlayerModelFiles[1].actor);
    if (g_BattlePlayerModelFiles[2].file != NO_PLAYER_MODEL_FILE) {
        SysCdromStartLoadLzs(g_BattlePlayerFiles[g_BattlePlayerModelFiles[2].file * 2 + FILE_SECTOR],
                             g_BattlePlayerFiles[g_BattlePlayerModelFiles[2].file * 2 + FILE_SIZE],
                             BATTLE_UNPACK_BUFFER, BattleLoadPlayerFinish);
        BattleCdromReadChain();
    } else {
        g_BattleLoadStep = 3;
    }
}

static void BattleLoadPlayerFinish(void) {
    g_BattleModelFiles[g_BattlePlayerModelFiles[2].actor] =
        (BattleModelFile*)(g_BattlePlayerModelData + g_BattlePlayerModelFiles[2].actor * PLAYER_MODEL_SIZE);
    BattleLoadPlayerTexture(g_BattlePlayerModelFiles[2].actor);
    BattleLoadPlayerModel(g_BattlePlayerModelFiles[2].actor);
    g_BattleLoadStep = 3;
}

static void BattleLoadFirstPlayer(void) {
    BattleSetLoadTimToVram(BATTLE_UNPACK_BUFFER, 0, 0, 0);
    SysCdromStartLoadLzs(g_BattlePlayerFiles[g_BattlePlayerModelFiles[0].file * 2 + FILE_SECTOR],
                         g_BattlePlayerFiles[g_BattlePlayerModelFiles[0].file * 2 + FILE_SIZE], BATTLE_UNPACK_BUFFER,
                         BattleLoadSecondPlayer);
    BattleCdromReadChain();
}

static void BattleLoadSeffects(void) {
    BattleSelectPlayerModelFiles();
    g_BattleModelFiles[FROG_MODEL_FILE] = (BattleModelFile*)g_BattleFrogModel;
    SysCdromStartLoadLzs(DISC_FILE_SECTORS(ENEMY6_SEFFECT), BATTLE_UNPACK_BUFFER, BattleLoadFirstPlayer);
    BattleCdromReadChain();
}

static void BattleInitPlayerModels(void);
static void BattleEnemyModelsUpdateBonesPosClut(void);
static void BattleInitModelsAnimAndColor(s32 first, s32 end);

static void BattleEnemyInitBonesAndAnims(void) {
    BattleEnemyModelsUpdateBonesPosClut();
    BattleInitModelsAnimAndColor(START_ENEMY, NUM_BATTLE_ACTOR);
    BattleEnemyPlayInitAnims();
}

static void BattlePlayersInitBonesAndAnims(void) {
    s32 i;

    BattleInitPlayerModels();
    BattleInitModelsAnimAndColor(0, NUM_PARTY);
    BattleInitModelsAnimAndColor(EFFECT_MODEL_SLOT, EFFECT_MODEL_SLOT); // BUG: an empty range
    if (g_BattleData.activeEncounter.setup.stageID == STAGE_ID_NO_SHADOWS) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            g_BattleModels[i].specialFlags |= BATTLE_MODEL_NO_SHADOW;
        }
    }
}

static void BattleResetState(void) {
    s32 i;

    g_BattlePhase = BATTLE_PHASE_LOAD_ENEMIES;
    g_BattleGraphReset = 0;
    g_BattleScreenFadeActive = 0;
    g_BattleActorsReady = 1;
    g_BattleCameraVariant = 0;
    g_BattleCameraReturning = 1;
    g_BattleActionQueuePos = 0;
    g_BattleSkipScreenClear = 0;
    g_BattleIndexedImpactCount = 0;
    g_BattleActingSlot = 0;
    g_BattleHitActor = 0;
#ifdef BATTLE_POST_JP
    g_BattleEnemyMarkerHiddenOnce = 0;
    g_BattleEnemyMarkerHidden = 0;
#endif
    g_BattleMenuLocked = 0;
    g_BattleVictoryHandled = 0;
    g_BattleEscapeHandled = 0;
    g_BattleDefeatHandled = 0;
    g_BattleGameOverMusicStarted = 0;
    g_BattleMoveDelay = 0;
    g_BattleLimitReadyMaskCopy = 0;
    g_BattleStageHideFlags = 0;
    for (i = 0; i < LEN(g_BattleModels); i++) {
        g_BattleModels[i].ready = 1;
    }
    for (i = 0; i < NUM_PARTY; i++) {
        g_BattlePartyShownStatusMasks[i] = 0;
    }
    g_BattleModels[g_BattleActingSlot].attackEffectId = 0;
    g_BattleModelFadeFrames = 14;
    g_BattleActionQueue[g_BattleActionQueuePos].cameraId = CAM_SCRIPT_OPENING;
    BattleCallbacksReset();
    BattleResetMessages();
}

// Counts an enemy type of the encounter if any enemy of the formation is of it.
static s32 BattleCheckEnemyTypeUsed(s32 enemyType) {
    s32 i;

    for (i = 0; i < NUM_ENEMY; i++) {
        if (g_BattleData.activeEncounter.formation[i].enemyTypeIndex == enemyType) {
            g_BattleEnemyModelFiles.count++;
            return 0;
        }
    }
    return -1;
}

static void BattleSetupEnemyModelFiles(void) {
    s32 i;
    s32 empty;
    s32 last;
    BattleEnemyModelMapping* enemy;

    g_BattleCameraPlacement = 0;
    g_BattleEnemyModelFiles.count = 0;
    g_BattleSetupType = g_BattleData.activeEncounter.setup.type;
    g_BattleOpeningCamera = g_BattleData.activeEncounter.setup.cameraID;
    for (i = 0; i < NUM_ENEMY_TYPES; i++) {
        if (BattleCheckEnemyTypeUsed(i) == -1) {
            g_BattleEnemyModelFiles.modelIds[i] = -1;
        } else {
            g_BattleEnemyModelFiles.modelIds[i] = g_BattleData.activeEncounter.enemyModelIDs[i] + FIRST_ENEMY_FILE;
        }
    }
    g_BattleEnemyModelFiles.enemyCount = 0;
    for (i = 0; i < NUM_ENEMY; i++) {
        if (g_BattleData.activeEncounter.formation[i].enemyTypeIndex != -1) {
            g_BattleEnemyModelFiles.enemyCount++;
        }
    }
    for (i = 0; i < NUM_ENEMY; i++) {
        g_BattleEnemyModelFiles.enemies[i].modelIndex = g_BattleData.activeEncounter.formation[i].enemyTypeIndex;
        g_BattleEnemyModelFiles.enemies[i].position.vx = g_BattleData.activeEncounter.formation[i].x;
        g_BattleEnemyModelFiles.enemies[i].position.vy = g_BattleData.activeEncounter.formation[i].y;
        g_BattleEnemyModelFiles.enemies[i].position.vz = g_BattleData.activeEncounter.formation[i].z;
        g_BattleEnemyModelFiles.enemies[i].flags = g_BattleData.activeEncounter.formation[i].flags;
    }
    if (g_BattleEnemyModelFiles.modelIds[0] == -1) {
        enemy = g_BattleEnemyModelFiles.enemies;
        for (i = 0; i < NUM_ENEMY; i++) {
            if (enemy->modelIndex != -1) {
                enemy->modelIndex--;
            }
            enemy++;
        }
    }
    if (g_BattleEnemyModelFiles.modelIds[1] == -1) {
        enemy = g_BattleEnemyModelFiles.enemies;
        for (i = 0; i < NUM_ENEMY; i++) {
            if (enemy[i].modelIndex != -1) {
                if (enemy[i].modelIndex != 0) {
                    enemy[i].modelIndex--;
                }
            }
        }
    }
    for (i = 0; i < NUM_ENEMY_TYPES; i++) {
        empty = g_BattleEnemyModelFiles.modelIds[0];
        if (empty == -1) {
            g_BattleEnemyModelFiles.modelIds[0] = g_BattleEnemyModelFiles.modelIds[1];
            g_BattleEnemyModelFiles.modelIds[1] = g_BattleEnemyModelFiles.modelIds[2];
            g_BattleEnemyModelFiles.modelIds[2] = empty;
        }
    }
    for (i = 0; i < 2; i++) {
        if (g_BattleEnemyModelFiles.modelIds[1] == -1) {
            last = g_BattleEnemyModelFiles.modelIds[2];
            g_BattleEnemyModelFiles.modelIds[2] = g_BattleEnemyModelFiles.modelIds[1];
            g_BattleEnemyModelFiles.modelIds[1] = last;
        }
    }
    for (i = 0; i < NUM_ENEMY; i++) {
        if (g_BattleEnemyModelFiles.enemies[i].modelIndex != -1) {
            g_BattleEnemyModelFiles.enemies[i].modelIndex += ENEMY_MODEL_FILE;
        }
    }
}

static void BattleInitStageTransforms(void) {
    s32 i;
    BattleStageLayout* layout;

    g_BattleStageTimers[0] = 0;
    g_BattleStageTimers[1] = 16;
    g_BattleWorldView.u.trans.vz = 0;
    g_BattleWorldView.u.trans.vy = 0;
    g_BattleWorldView.u.trans.vx = 0;
    g_BattleWorldView.rot.vz = 0;
    g_BattleWorldView.rot.vy = 0;
    g_BattleWorldView.rot.vx = 0;
    for (i = 0; i < LEN(g_BattleStageBones); i++) {
        g_BattleStageBones[i].rot.vx = g_BattleStageBones[i].rot.vy = g_BattleStageBones[i].rot.vz = 0;
        g_BattleStageBones[i].trans.vx = g_BattleStageBones[i].trans.vy = g_BattleStageBones[i].trans.vz = 0;
    }
    BattleBoneSetParentMatrix(&g_BattleWorldView.m, g_BattleStageBones);
    layout = (BattleStageLayout*)(g_BattleStage.bytes + g_BattleStage.header.offsets[0]);
    switch (layout->type) {
    case STAGE_TYPE_ELEVATOR:
        BattleBoneSetParentMatrix(&g_BattleWorldView.m, &g_BattleStageBones[1]);
        BattleBoneSetParentMatrix(&g_BattleWorldView.m, &g_BattleStageBones[2]);
        BattleBoneSetParentMatrix(&g_BattleWorldView.m, &g_BattleStageBones[3]);
        BattleBoneSetParentMatrix(&g_BattleWorldView.m, &g_BattleStageBones[4]);
        g_BattleStageBones[4].trans.vy = 12500;
        break;
    case STAGE_TYPE_MOVING:
        for (i = 0; i < LEN(g_BattleStageBones); i++) {
            BattleBoneSetParentMatrix(&g_BattleWorldView.m, &g_BattleStageBones[i]);
        }
        g_BattleStageBones[2].trans.vz = 30000;
        g_BattleStageBones[3].trans.vz = 20000;
        g_BattleStageBones[4].trans.vz = 10000;
        g_BattleStageBones[6].trans.vz = -10000;
        g_BattleStageBones[7].trans.vz = -20000;
        g_BattleStageBones[5].trans.vz = 0;
        // BUG: this is the start of section 9, which begins at 0 instead; see BattleDrawStage
        g_BattleStageBones[8].trans.vz = 25536;
        break;
    case STAGE_TYPE_SPINNING:
        BattleBoneSetParentMatrix(&g_BattleWorldView.m, &g_BattleStageBones[6]);
        BattleBoneSetParentMatrix(&g_BattleWorldView.m, &g_BattleStageBones[5]);
        BattleBoneSetParentMatrix(&g_BattleWorldView.m, &g_BattleStageBones[4]);
        /* fallthrough */
    case STAGE_TYPE_TURNING:
        BattleBoneSetParentMatrix(&g_BattleWorldView.m, &g_BattleStageBones[1]);
        BattleBoneSetParentMatrix(&g_BattleWorldView.m, &g_BattleStageBones[2]);
        BattleBoneSetParentMatrix(&g_BattleWorldView.m, &g_BattleStageBones[3]);
        break;
    }
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        g_BattleModels[i].rootTrans.vx = g_BattleModels[i].rootTrans.vy = g_BattleModels[i].rootTrans.vz = 0;
        g_BattleActorStates[i].textureScriptId = 0;
    }
    g_BattleStageTint.color.cd = 31;
    g_BattleStageTint.color.b = 0;
    g_BattleStageTint.color.g = 0;
    g_BattleStageTint.color.r = 0;
    g_BattleStageTint.level = 0;
    if (g_BattleData.activeEncounter.setup.stageID == STAGE_ID_RAIN) {
        BattleInitRain();
    }
}

static void BattlePlayerModifyDefaultPosByFormation(void) {
    s32 i;

    for (i = 0; i < NUM_PARTY; i++) {
        if (g_BattleData.actors[i].backRow & 1) {
            if (g_BattlePartyRotations[g_BattleSetupType][i] == 0) {
                g_BattlePartyPositions[g_BattleSetupType][i].vz += BACK_ROW_DISTANCE;
            } else {
                g_BattlePartyPositions[g_BattleSetupType][i].vz -= BACK_ROW_DISTANCE;
            }
        }
    }
}

// Turns the party members the way their formation faces. In a back attack they have their backs to the enemies
// until their first action, see BattleQueue1InitPlayAnim.
static void BattlePlayerSetDefaultRot(void) {
    s32 i;

    for (i = 0; i < NUM_PARTY; i++) {
        g_BattleModels[i].defaultRotY = g_BattlePartyRotations[g_BattleSetupType][i];
        if (g_BattleSetupType == SETUP_BACK_ATTACK) {
            g_BattleModels[i].rootRot.vy = 0;
#ifdef BATTLE_POST_JP
        } else if (g_BattleParams.sceneId == SCENE_RUBY_WEAPON) {
            g_BattleModels[i].defaultRotY = g_BattleModels[i].rootRot.vy = 0;
#endif
        } else {
            g_BattleModels[i].rootRot.vy = g_BattlePartyRotations[g_BattleSetupType][i];
        }
        g_BattleModels[i].rootRot.vx = g_BattleModels[i].rootRot.vz = 0;
    }
}

static void BattleModelSetTexturePages(s16 actor, s16 page);

static void BattleInitPlayerModels(void) {
    s32 i;
    s32 j;
    BattleModelSettings* settings;
    s32 k;

    for (i = NUM_PARTY - 1; i >= 0; i--) {
        g_BattleActorStates[i].modelFile = i;
    }
    g_BattleModelFiles[FROG_MODEL_FILE]->settings += HostWord(g_BattleModelFiles[FROG_MODEL_FILE]);
    settings = MODEL_SETTINGS(g_BattleModelFiles[FROG_MODEL_FILE]);
    for (j = 0; j < NUM_PLAYER_ANIM_SCRIPTS; j++) {
        settings->animScripts[j] += g_BattleModelFiles[FROG_MODEL_FILE]->settings;
    }
    for (j = 0; j < LEN(settings->textureScripts); j++) {
        settings->textureScripts[j] += g_BattleModelFiles[FROG_MODEL_FILE]->settings;
    }
    g_BattlePartyCount = 0;
    for (i = 0; i < NUM_PARTY; i++) {
        if (g_BattleData.actors[i].charId != -1) {
            g_BattlePartyCount++;
            g_BattleModelFiles[i]->settings += HostWord(g_BattleModelFiles[i]);
        }
    }
    for (i = 0; i < NUM_PARTY; i++) {
        if (g_BattleData.actors[i].charId != -1) {
            settings = MODEL_SETTINGS(g_BattleModelFiles[i]);
            for (j = 0; j < NUM_PLAYER_ANIM_SCRIPTS; j++) {
                settings->animScripts[j] += g_BattleModelFiles[i]->settings;
            }
            for (j = 0; j < LEN(settings->textureScripts); j++) {
                settings->textureScripts[j] += g_BattleModelFiles[i]->settings;
            }
            BattleSavePlayerEffectAnims(i);
        }
    }
    BattlePlayerInitModelWithSettings(0);
    BattlePlayerInitModelWithSettings(1);
    BattlePlayerInitModelWithSettings(2);
    BattleModelSetTexturePages(0, 0);
    BattleModelSetTexturePages(1, 16);
    BattleModelSetTexturePages(2, 17);
    switch (g_BattlePartyCount) {
    case 1:
        BattlePlayerModifyDefaultPosByFormation();
        for (i = 0; i < NUM_PARTY; i++) {
            g_BattleHomePositions[i].vx = 0;
            g_BattleHomePositions[i].vy = g_BattlePartyPositions[g_BattleSetupType][i].vy;
            g_BattleHomePositions[i].vz = g_BattlePartyPositions[g_BattleSetupType][i].vz;
        }
        BattlePlayerSetDefaultRot();
        break;
    case 2:
        k = 0;
        for (i = 0; i < NUM_PARTY; i++) {
            if (g_BattleData.actors[i].charId != -1) {
                if (g_BattleData.actors[i].backRow & 1) {
                    if (g_BattlePairRotations[g_BattleSetupType][k] == 0) {
                        g_BattlePairPositions[g_BattleSetupType][k].vz += BACK_ROW_DISTANCE;
                    } else {
                        g_BattlePairPositions[g_BattleSetupType][k].vz -= BACK_ROW_DISTANCE;
                    }
                }
                k++;
            }
        }
        k = 0;
        for (i = 0; i < NUM_PARTY; i++) {
            if (g_BattleData.actors[i].charId != -1) {
                g_BattleHomePositions[i].vx = g_BattlePairPositions[g_BattleSetupType][k].vx;
                g_BattleHomePositions[i].vy = g_BattlePairPositions[g_BattleSetupType][k].vy;
                g_BattleHomePositions[i].vz = g_BattlePairPositions[g_BattleSetupType][k].vz;
                k++;
            }
        }
        k = 0;
        for (i = 0; i < NUM_PARTY; i++) {
            if (g_BattleData.actors[i].charId != -1) {
                g_BattleModels[i].defaultRotY = g_BattlePairRotations[g_BattleSetupType][k];
                if (g_BattleSetupType == SETUP_BACK_ATTACK) {
                    g_BattleModels[i].rootRot.vy = 0;
                } else {
                    g_BattleModels[i].rootRot.vy = g_BattlePairRotations[g_BattleSetupType][k];
                }
                k++;
                g_BattleModels[i].rootRot.vz = 0;
                g_BattleModels[i].rootRot.vx = 0;
            }
        }
        break;
    default:
        BattlePlayerModifyDefaultPosByFormation();
        for (i = 0; i < NUM_PARTY; i++) {
            g_BattleHomePositions[i].vx = g_BattlePartyPositions[g_BattleSetupType][i].vx;
            g_BattleHomePositions[i].vy = g_BattlePartyPositions[g_BattleSetupType][i].vy;
            g_BattleHomePositions[i].vz = g_BattlePartyPositions[g_BattleSetupType][i].vz;
        }
        BattlePlayerSetDefaultRot();
        break;
    }
    for (i = 0; i < NUM_PARTY; i++) {
        g_BattleIdleAnimIds[i] = g_BattleData.actors[i].idleActionId;
    }
    for (i = 0; i < NUM_PARTY; i++) {
        g_BattleModels[i].rootTrans.vx = g_BattleHomePositions[i].vx;
        g_BattleModels[i].rootTrans.vy = g_BattleHomePositions[i].vy;
        g_BattleModels[i].rootTrans.vz = g_BattleHomePositions[i].vz;
    }
}

void BattlePlayerInitModelWithSettings(u8 actorArg) {
    s16 actor;
    BattleModelFile** file;
    BattleModelSettings* settings;
    s32 i;
    s32 index;

    actor = actorArg;
    if (g_BattleData.actors[actor].charId != -1) {
        index = g_BattleActorStates[actor].modelFile;
        file = &g_BattleModelFiles[index];
        BattleUnitInitBonesAndMatrixes(actorArg, (void*)((*file)->skeletonOffset + (uintptr_t)*file), 0);
        settings = MODEL_SETTINGS(*file);
        g_BattleModels[actor].deathType = settings->deathType;
        g_BattleModels[actor].collisionRadius = settings->collisionRadius;
        g_BattleModels[actor].shadowScaleX = settings->shadowScaleX;
        g_BattleModels[actor].shadowScaleZ = settings->shadowScaleZ;
        g_BattleModels[actor].shadowOffsetZ = settings->shadowOffsetZ;
        g_BattleModels[actor].modelId = settings->modelId;
        g_BattleActorStates[actor].height = settings->height;
        g_BattleActorStates[actor].approachRange = settings->approachRange;
        g_BattleActorStates[actor].iconHeight = settings->iconHeight;
        g_BattleActorStates[actor].textureOffset = 0;
        g_BattleActorStates[actor].cameraHeight = settings->cameraHeight;
        for (i = 0; i < LEN(settings->cameraScale); i++) {
            g_BattleActorStates[actor].cameraScale[i] = settings->cameraScale[i];
        }
        for (i = 0; i < LEN(settings->cameraViews[0]); i++) {
            g_BattleActorStates[actorArg].cameraViews[0][i] = settings->cameraViews[0][i];
            g_BattleActorStates[actorArg].cameraViews[1][i] = settings->cameraViews[1][i];
        }
        actor = actorArg;
        if (g_BattleModels[actor].deathType & DEATH_TYPE_HAS_WEAPON) {
            BattleBoneSetParentMatrix(&g_BattleModels[actor].rootMatrix, g_BattleWeaponModels[actor].bones);
            BattleGetWeaponBoneNumAndInitBones(&g_BattleWeaponModels[actor].numBones, g_BattlePlayerWeaponData[actor],
                                               actor);
        }
        for (index = 0; index < LEN(settings->boneIndices); index++) {
            g_BattleModels[actor].boneIndices[index] = settings->boneIndices[index];
        }
    }
}

static void BattleParseEnemyModels(void) {
    s32 i;
    s32 j;
    BattleModelSettings* settings;

    for (i = START_ENEMY; i < g_BattleEnemyModelFiles.enemyCount + START_ENEMY; i++) {
        g_BattleActorStates[i].modelFile = 0;
    }
    for (i = ENEMY_MODEL_FILE; i < g_BattleEnemyModelFiles.count + ENEMY_MODEL_FILE; i++) {
        g_BattleModelFiles[i]->settings += HostWord(g_BattleModelFiles[i]);
    }
    for (i = ENEMY_MODEL_FILE; i < g_BattleEnemyModelFiles.count + ENEMY_MODEL_FILE; i++) {
        settings = MODEL_SETTINGS(g_BattleModelFiles[i]);
        for (j = 0; j < LEN(settings->textureScripts); j++) {
            settings->textureScripts[j] += g_BattleModelFiles[i]->settings;
        }
    }
    for (i = ENEMY_MODEL_FILE; i < g_BattleEnemyModelFiles.count + ENEMY_MODEL_FILE; i++) {
        settings = MODEL_SETTINGS(g_BattleModelFiles[i]);
        for (j = 0; j < NUM_ENEMY_ANIM_SCRIPTS; j++) {
            settings->animScripts[j] += g_BattleModelFiles[i]->settings;
        }
    }
    for (i = START_ENEMY; i < g_BattleEnemyModelFiles.enemyCount + START_ENEMY; i++) {
        BattleEnemyInitModelWithSettings((u8)i);
    }
    for (i = START_ENEMY; i < g_BattleEnemyModelFiles.enemyCount + START_ENEMY; i++) {
        g_BattleIdleAnimIds[i] = g_BattleData.actors[i].idleActionId;
        g_BattleHomePositions[i].vx = g_BattleEnemyModelFiles.enemies[i - START_ENEMY].position.vx;
        g_BattleHomePositions[i].vy = g_BattleEnemyModelFiles.enemies[i - START_ENEMY].position.vy;
        g_BattleHomePositions[i].vz = g_BattleEnemyModelFiles.enemies[i - START_ENEMY].position.vz;
        g_BattleModels[i].rootRot.vx = g_BattleModels[i].rootRot.vz = 0;
        switch (g_BattleSetupType) {
        case SETUP_PREEMPTIVE:
            g_BattleModels[i].defaultRotY = 0x800;
            g_BattleModels[i].rootRot.vy = 0;
            break;
        case SETUP_SIDE_ATTACK:
        case SETUP_SIDE_ATTACK_2:
        case SETUP_SIDE_ATTACK_3:
        case SETUP_SIDE_ATTACK_4:
            if (g_BattleHomePositions[i].vz < 0) {
                g_BattleModels[i].defaultRotY = g_BattleModels[i].rootRot.vy = 0;
            } else {
                g_BattleModels[i].defaultRotY = g_BattleModels[i].rootRot.vy = 0x800;
            }
            break;
        case SETUP_BACK_ATTACK:
        case SETUP_PINCER:
        default:
            if (g_BattleHomePositions[i].vz < 0) {
                g_BattleModels[i].defaultRotY = g_BattleModels[i].rootRot.vy = 0x800;
            } else {
                g_BattleModels[i].defaultRotY = g_BattleModels[i].rootRot.vy = 0;
            }
            break;
        }
    }
}

void BattleEnemyInitModelWithSettings(actorArg) u8 actorArg;
{
    s16 actor;
    s32 model;
    BattleModelFile** file;
    BattleModelSettings* settings;
    s32 i;

    actor = actorArg;
    if (g_BattleActorStates[actor].modelFile == FROG_MODEL_FILE) {
        model = FROG_MODEL_FILE;
    } else {
        model = g_BattleEnemyModelFiles.enemies[actor - START_ENEMY].modelIndex;
    }
    file = g_BattleModelFiles;
    file += model;
    BattleUnitInitBonesAndMatrixes(actorArg, (void*)((*file)->skeletonOffset + (uintptr_t)*file), 1);
    actor = actorArg;
    settings = MODEL_SETTINGS(*file);
    g_BattleModels[actor].deathType = settings->deathType;
    g_BattleModels[actor].collisionRadius = settings->collisionRadius;
    g_BattleModels[actor].shadowScaleX = settings->shadowScaleX;
    g_BattleModels[actor].shadowScaleZ = settings->shadowScaleZ;
    g_BattleModels[actor].shadowOffsetZ = settings->shadowOffsetZ;
    g_BattleModels[actor].colorR = g_BattleModels[actor].colorG = g_BattleModels[actor].colorB = 0;
    g_BattleModels[actor].modelId = g_BattleEnemyModelFiles.modelIds[model - ENEMY_MODEL_FILE];
    if (settings->modelId != 0) {
        g_BattleModels[actor].deathType |= DEATH_TYPE_NO_TURN;
    }
    g_BattleActorStates[actor].height = settings->height;
    g_BattleActorStates[actor].approachRange = settings->approachRange;
    g_BattleActorStates[actor].iconHeight = settings->height - 900;
    g_BattleActorStates[actor].textureOffset = 0;
    g_BattleActorStates[actor].cameraHeight = settings->cameraHeight;
    for (i = 0; i < LEN(settings->cameraScale); i++) {
        g_BattleActorStates[actor].cameraScale[i] = settings->cameraScale[i];
    }
    for (i = 0; i < LEN(settings->cameraViews[0]); i++) {
        g_BattleActorStates[actorArg].cameraViews[0][i] = settings->cameraViews[0][i];
        g_BattleActorStates[actorArg].cameraViews[1][i] = settings->cameraViews[1][i];
    }
    actor = actorArg;
    g_BattleData.actors[actor].deathType = g_BattleModels[actor].deathType & DEATH_TYPE_MASK;
    if (g_BattleModels[actor].deathType & DEATH_TYPE_HAS_WEAPON) {
        BattleBoneSetParentMatrix(&g_BattleModels[actor].rootMatrix, g_BattleWeaponModels[actor].bones);
        BattleGetWeaponBoneNumAndInitBones(
            &g_BattleWeaponModels[actor].numBones,
            (u8*)(g_BattleModelFiles[model]->animations[g_BattleModelFiles[model]->numOffsets - 4] +
                  (uintptr_t)g_BattleModelFiles[model]),
            actor);
    }
    for (model = 0; model < LEN(settings->boneIndices); model++) {
        g_BattleModels[actor].boneIndices[model] = settings->boneIndices[model];
    }
}

static void BattleEnemyModelsUpdateBonesPosClut(void) {
    s32 i;
    s32 j;

    for (i = 0; i < g_BattleEnemyModelFiles.count; i++) {
        for (j = START_ENEMY; j < NUM_BATTLE_ACTOR; j++) {
            if (g_BattleModels[j].modelId == g_BattleEnemyModelFiles.modelIds[i]) {
                if (g_BattleData.activeEncounter.setup.stageID == STAGE_ID_FINAL) {
                    BattleModelSetTexturePages(j, i + 19);
                } else {
                    BattleModelSetTexturePages(j, i + 18);
                }
                break;
            }
        }
    }
    g_BattleModels[EFFECT_MODEL_SLOT].clutOffset = 9 * CLUT_ROW;
    if (g_BattleData.activeEncounter.setup.stageID == STAGE_ID_FINAL) {
        g_BattleModels[4].clutOffset = 0;
    } else {
        g_BattleModels[4].clutOffset = 12 * CLUT_ROW;
    }
    g_BattleModels[5].clutOffset = 15 * CLUT_ROW;
    g_BattleModels[6].clutOffset = 18 * CLUT_ROW;
    g_BattleModels[7].clutOffset = 21 * CLUT_ROW;
    g_BattleModels[8].clutOffset = 24 * CLUT_ROW;
    g_BattleModels[9].clutOffset = 27 * CLUT_ROW;
    for (i = START_ENEMY; i < NUM_BATTLE_ACTOR; i++) {
        BattleBoneSetParentMatrix(&g_BattleModels[i].rootMatrix, &g_BattleModels[i].bones[CURSOR_BONE]);
        g_BattleModels[i].rootTrans.vx = g_BattleHomePositions[i].vx;
        g_BattleModels[i].rootTrans.vy = g_BattleHomePositions[i].vy;
        g_BattleModels[i].rootTrans.vz = g_BattleHomePositions[i].vz;
    }
}

void BattleModelResetPose(u8 actor) {
    s32 i;

    g_BattleModels[actor].rootTrans.vx = g_BattleHomePositions[actor].vx;
    g_BattleModels[actor].rootTrans.vy = g_BattleHomePositions[actor].vy;
    g_BattleModels[actor].rootTrans.vz = g_BattleHomePositions[actor].vz;
    g_BattleModels[actor].scale = FP12_ONE;
    g_BattleActorStates[actor].scaleX = g_BattleActorStates[actor].scaleY = g_BattleActorStates[actor].scaleZ =
        FP12_ONE;
    g_BattleActorStates[actor].flags = 0;
    g_BattleActorStates[actor].status = 0;
    for (i = 0; i < g_BattleModels[actor].numBones; i++) {
        g_BattleModels[actor].bones[i].trans.vy = 0;
    }
}

void BattleLoadPlayerModel(s32 actor) {
    BattleUnpackedFile* data = (BattleUnpackedFile*)BATTLE_UNPACK_BUFFER;
    ActiveCharacterData* player;
    u32 count;

    SysMemCopy(g_BattlePlayerModelData + actor * PLAYER_MODEL_SIZE, data, PLAYER_FILE_TEXTURE(data->offsets));
    player = SysGetPartyPlayerStructureAddressByPartyId(actor);
    count = data->offsets[0];
    SysMemCopy(g_BattlePlayerWeaponData[actor],
               data->bytes + PLAYER_FILE_WEAPON(data->offsets, count, player->weapon.weaponModel & 0xF), 0x1000);
}

static s32 BattleLoadEnemyModel(s32 slot) {
    BattleUnpackedFile* data = (BattleUnpackedFile*)BATTLE_UNPACK_BUFFER;

    SysMemCopy(g_BattleModelFiles[slot + ENEMY_MODEL_FILE], data, MODEL_FILE_TEXTURE(data->offsets));
    return MODEL_FILE_TEXTURE(data->offsets);
}

static void BattleLoadEnemyTexture(s32 slot) {
    BattleUnpackedFile* data = (BattleUnpackedFile*)BATTLE_UNPACK_BUFFER;
    u32 offset;
    s32 i;

    if (g_BattleData.activeEncounter.setup.stageID == STAGE_ID_FINAL) {
        BattleSetLoadTimToVram((u32*)(data->bytes + MODEL_FILE_TEXTURE(data->offsets)), slot + 19, 0, 0);
    } else {
        BattleSetLoadTimToVram((u32*)(data->bytes + MODEL_FILE_TEXTURE(data->offsets)), slot + 18, 0,
                               (slot + ENEMY_MODEL_FILE) * 3);
    }
    for (i = START_ENEMY; i < g_BattleEnemyModelFiles.enemyCount + START_ENEMY; i++) {
        if (g_BattleEnemyModelFiles.enemies[i - START_ENEMY].modelIndex == slot + ENEMY_MODEL_FILE) {
            // MODEL_FILE_TEXTURE in two steps, the macro gives other code
            offset = data->offsets[0] * sizeof(u32);
            BattleStoreUnitClut((u32*)(data->bytes + *(u32*)(data->bytes + offset)), i);
        }
    }
}

void BattleLoadPlayerTexture(s32 actor) {
    BattleUnpackedFile* data;
    s16 texture;
    s32 clutSlot;
    s16 clutOffset;

    switch (actor) {
    case 0:
        texture = 0;
        clutSlot = 0;
        clutOffset = 0;
        break;
    case 1:
        texture = 16;
        clutSlot = 1;
        clutOffset = 3 * CLUT_ROW;
        break;
    case 2:
        texture = 17;
        clutSlot = 2;
        clutOffset = 6 * CLUT_ROW;
        break;
    }
    if (g_BattleData.actors[actor].charId != -1) {
        data = (BattleUnpackedFile*)BATTLE_UNPACK_BUFFER;
        BattleSetLoadTimToVram((u32*)(data->bytes + PLAYER_FILE_TEXTURE(data->offsets)), texture, 0, actor * 3);
        BattleStoreUnitClut((u32*)(data->bytes + PLAYER_FILE_TEXTURE(data->offsets)), clutSlot);
        g_BattleModels[actor].clutOffset = clutOffset;
        BattleBoneSetParentMatrix(&g_BattleModels[actor].rootMatrix, &g_BattleModels[actor].bones[CURSOR_BONE]);
    }
}

static void BattleModelUpdateFades(s16 actor) { BattleModelStartFades(actor); }

void BattleModelSetSemiTransparent(s16 actor) {
    s32 i;

    for (i = 0; i < g_BattleModels[actor].numBones; i++) {
        g_BattleModels[actor].boneFlags[i] |= MODEL_SEMI_TRANS;
    }
    for (i = 0; i < g_BattleWeaponModels[actor].numBones; i++) {
        g_BattleWeaponModels[actor].boneFlags[i] |= MODEL_SEMI_TRANS;
    }
}

static void BattleModelFadeOutTick(void);
static void BattleModelFadeInTick(void);

void BattleModelStartFades(s16 actor) {
    if (g_BattleModels[actor].animControlFlags & ANIM_CTRL_FADE_OUT) {
        g_BattleModels[actor].animControlFlags &= ~ANIM_CTRL_FADE_OUT;
        SCRATCH_S32(0) = BattleMovementRegister(BattleModelFadeOutTick);
        g_BattleMovementSlots[SCRATCH_S32(0)].modelFade.actor = actor;
        g_BattleMovementSlots[SCRATCH_S32(0)].modelFade.framesLeft = g_BattleModelFadeFrames;
        g_BattleModels[actor].blendAlpha = 0;
        g_BattleMovementSlots[SCRATCH_S32(0)].modelFade.stepR = g_BattleModels[actor].colorR / g_BattleModelFadeFrames;
        g_BattleMovementSlots[SCRATCH_S32(0)].modelFade.stepG = g_BattleModels[actor].colorG / g_BattleModelFadeFrames;
        g_BattleMovementSlots[SCRATCH_S32(0)].modelFade.stepB = g_BattleModels[actor].colorB / g_BattleModelFadeFrames;
        g_BattleMovementSlots[SCRATCH_S32(0)].modelFade.stepAlpha = FP12_ONE / g_BattleModelFadeFrames;
        BattleModelSetSemiTransparent(actor);
    }
    if (g_BattleModels[actor].animControlFlags & ANIM_CTRL_FADE_IN) {
        g_BattleModels[actor].animControlFlags &= ~ANIM_CTRL_FADE_IN;
        SCRATCH_S32(0) = BattleMovementRegister(BattleModelFadeInTick);
        g_BattleMovementSlots[SCRATCH_S32(0)].modelFade.actor = actor;
        g_BattleMovementSlots[SCRATCH_S32(0)].modelFade.framesLeft = g_BattleModelFadeFrames;
        g_BattleModels[actor].blendAlpha = FP12_ONE;
        g_BattleMovementSlots[SCRATCH_S32(0)].modelFade.stepR = g_BattleModels[actor].colorR / g_BattleModelFadeFrames;
        g_BattleMovementSlots[SCRATCH_S32(0)].modelFade.stepG = g_BattleModels[actor].colorG / g_BattleModelFadeFrames;
        g_BattleMovementSlots[SCRATCH_S32(0)].modelFade.stepB = g_BattleModels[actor].colorB / g_BattleModelFadeFrames;
        g_BattleMovementSlots[SCRATCH_S32(0)].modelFade.stepAlpha = FP12_ONE / g_BattleModelFadeFrames;
        if (actor == EFFECT_MODEL_SLOT) {
            g_BattleModels[actor].specialFlags &= ~BATTLE_MODEL_HIDDEN;
            BattleModelSetSemiTransparent(EFFECT_MODEL_SLOT);
        }
        if (actor < START_ENEMY || g_BattleEnemyModelFiles.enemies[actor - START_ENEMY].flags & UNIT_VISIBLE) {
            g_BattleModels[actor].specialFlags &= ~BATTLE_MODEL_HIDDEN;
        }
        BattleModelSetSemiTransparent(actor);
    }
}

static void BattleModelFadeOutTick(void) {
    s16 actor = g_BattleMovementSlots[g_BattleMovementCursor].modelFade.actor;

    SCRATCH_S32(2) = actor;
    if (g_BattleMovementSlots[g_BattleMovementCursor].modelFade.framesLeft == 0) {
        g_BattleModels[actor].blendAlpha = 0;
        g_BattleModels[actor].specialFlags |= BATTLE_MODEL_HIDDEN;
        g_BattleMovementSlots[g_BattleMovementCursor].modelFade.id = -1;
        g_BattleActorStates[SCRATCH_S32(2)].fading = 0;
        return;
    }
    g_BattleModels[actor].blendAlpha += g_BattleMovementSlots[g_BattleMovementCursor].modelFade.stepAlpha;
    g_BattleModels[actor].colorR -= g_BattleMovementSlots[g_BattleMovementCursor].modelFade.stepR;
    g_BattleModels[SCRATCH_S32(2)].colorG -= g_BattleMovementSlots[g_BattleMovementCursor].modelFade.stepG;
    g_BattleModels[SCRATCH_S32(2)].colorB -= g_BattleMovementSlots[g_BattleMovementCursor].modelFade.stepB;
    g_BattleActorStates[SCRATCH_S32(2)].fading = 1;
    g_BattleMovementSlots[g_BattleMovementCursor].modelFade.framesLeft--;
}

static void BattleModelFadeInTick(void) {
    s16 actor = g_BattleMovementSlots[g_BattleMovementCursor].modelFade.actor;
    s32 i;

    SCRATCH_S32(2) = actor;
    if (g_BattleMovementSlots[g_BattleMovementCursor].modelFade.framesLeft == 0) {
        g_BattleModels[actor].blendAlpha = 0;
        for (i = 0; i < g_BattleModels[SCRATCH_S32(2)].numBones; i++) {
            g_BattleModels[SCRATCH_S32(2)].boneFlags[i] &= ~MODEL_SEMI_TRANS;
        }
        for (i = 0; i < g_BattleWeaponModels[SCRATCH_S32(2)].numBones; i++) {
            g_BattleWeaponModels[SCRATCH_S32(2)].boneFlags[i] &= ~MODEL_SEMI_TRANS;
        }
        g_BattleMovementSlots[g_BattleMovementCursor].modelFade.id = -1;
        g_BattleActorStates[SCRATCH_S32(2)].fading = 0;
        g_BattleModels[SCRATCH_S32(2)].animControlFlags |= ANIM_CTRL_STATUS_CHANGED;
        return;
    }
    g_BattleModels[actor].blendAlpha -= g_BattleMovementSlots[g_BattleMovementCursor].modelFade.stepAlpha;
    g_BattleModels[actor].colorR += g_BattleMovementSlots[g_BattleMovementCursor].modelFade.stepR;
    g_BattleModels[SCRATCH_S32(2)].colorG += g_BattleMovementSlots[g_BattleMovementCursor].modelFade.stepG;
    g_BattleModels[SCRATCH_S32(2)].colorB += g_BattleMovementSlots[g_BattleMovementCursor].modelFade.stepB;
    g_BattleActorStates[SCRATCH_S32(2)].fading = 1;
    g_BattleMovementSlots[g_BattleMovementCursor].modelFade.framesLeft--;
}

static void BattleInitModelsAnimAndColor(s32 first, s32 end) {
    s32 i;

    for (i = first; i < end; i++) {
        g_BattleModels[i].pulsePhase = 31;
        g_BattleModels[i].specialFlags = BATTLE_MODEL_LOADED;
        g_BattleModels[i].blendAlpha = 0;
        g_BattleModels[i].colorR = 0;
        g_BattleModels[i].colorG = 0;
        g_BattleModels[i].colorB = 0;
        if (i >= START_ENEMY) {
            if (!(g_BattleEnemyModelFiles.enemies[i - START_ENEMY].flags & UNIT_MODEL_ACTIVE)) {
                g_BattleModels[i].specialFlags = 0;
            }
            if (!(g_BattleEnemyModelFiles.enemies[i - START_ENEMY].flags & UNIT_VISIBLE)) {
                g_BattleModels[i].specialFlags |= BATTLE_MODEL_HIDDEN;
            }
        }
        g_BattleModels[i].animControlFlags = 0;
        g_BattleModels[i].animControlFlags |= ANIM_CTRL_RESTART;
        g_BattleModels[i].animId = 0;
        g_BattleModels[i].scale = FP12_ONE;
        g_BattleActorStates[i].scaleX = g_BattleActorStates[i].scaleY = g_BattleActorStates[i].scaleZ = FP12_ONE;
        g_BattleModels[i].ready = 1;
        g_BattleActorStates[i].animSpeed = ANIM_SPEED_NORMAL;
    }
}

// Action playback. The queue orders the animations, their targets and the messages shown between them.
static void BattleQueue1InitPlayAnim(void);
static void BattleClearActionTargets(void);
static void BattleQueue1AddNewTarg(void);
static void BattleQueue1UpdateTargMasks(void);

void BattleQueue1Execute(void) {
    s32 actor;
    s32 effect;

    while (g_BattleActionQueue[g_BattleActionQueuePos].actorSlot != -1) {
        switch (g_BattleActionQueue[g_BattleActionQueuePos].type) {
        case QUEUE_ENTRY_SHOW_STATUS:
            g_BattleModels[g_BattleActionQueue[g_BattleActionQueuePos].actorSlot].animControlFlags |=
                ANIM_CTRL_STATUS_CHANGED;
            g_BattleActorStates[g_BattleActionQueue[g_BattleActionQueuePos].actorSlot].status =
                g_BattleData.actors[g_BattleActionQueue[g_BattleActionQueuePos].actorSlot].status;
            actor = g_BattleActionQueue[g_BattleActionQueuePos].actorSlot;
            if (g_BattleActorStates[actor].status != STATUS_SADNESS &&
                g_BattleActorStates[actor].status != STATUS_FURY) {
                g_BattleModels[actor].rootRot.vy = g_BattleModels[actor].defaultRotY;
            }
            BattleUpdateRender();
            g_BattleActionQueuePos++;
            break;
        case QUEUE_ENTRY_FADE_OUT:
            BattleDetachedRegister(BattleFadeToBlackTick);
            BattleUpdateRender();
            g_BattleActionQueuePos++;
            break;
        case QUEUE_ENTRY_MESSAGE:
            BattleShowMessage(g_BattleActionQueue[g_BattleActionQueuePos].param,
                              (u8)g_BattleActionQueue[g_BattleActionQueuePos].animId,
                              (u8)g_BattleActionQueue[g_BattleActionQueuePos].cmdIndex,
                              (u8)g_BattleActionQueue[g_BattleActionQueuePos].attackEffectId);
            BattleUpdateRender();
            g_BattleActionQueuePos++;
            break;
        case QUEUE_ENTRY_SCALE:
            if (g_BattleActorsReady != 0) {
                g_BattleActorsReady = 0;
                SCRATCH_S32(1) = g_BattleActionQueue[g_BattleActionQueuePos].animId << 8;
                SCRATCH_S32(2) = g_BattleModels[g_BattleActionQueue[g_BattleActionQueuePos].actorSlot].scale;
                effect = BattleEffectRegister(BattleQueuedModelScaleTick);
                // BUG: the step is never negative and always added, so a unit that should shrink grows
                if (SCRATCH_S32(1) < SCRATCH_S32(2)) {
                    g_BattleEffectSlots[effect].modelScale.scaleStep =
                        (SCRATCH_S32(2) - SCRATCH_S32(1)) / g_BattleActionQueue[g_BattleActionQueuePos].param;
                } else {
                    g_BattleEffectSlots[effect].modelScale.scaleStep =
                        (SCRATCH_S32(1) - SCRATCH_S32(2)) / g_BattleActionQueue[g_BattleActionQueuePos].param;
                }
                g_BattleModels[g_BattleActionQueue[g_BattleActionQueuePos].actorSlot].ready = 0;
                g_BattleEffectSlots[effect].modelScale.actor = g_BattleActionQueue[g_BattleActionQueuePos].actorSlot;
                g_BattleEffectSlots[effect].modelScale.framesLeft = g_BattleActionQueue[g_BattleActionQueuePos].param;
                g_BattleActionQueue[g_BattleActionQueuePos].cameraId = CAM_SCRIPT_IDLE;
            }
            BattleUpdateRender();
            if (g_BattleActorsReady != 0) {
                g_BattleActionQueuePos++;
            }
            break;
        case QUEUE_ENTRY_EFFECT_ONLY:
            if (g_BattleActorsReady != 0) {
                g_BattleActorsReady = 0;
                BattleQueue1CameraInit();
                g_BattleActingSlot = CURRENT_QUEUE_TARGET.sourceSlot;
                g_BattleModels[g_BattleActingSlot].ready = 1;
                BattleQueue1InitPlayAnim();
                g_BattleActionTargetCount = 0;
                while (CURRENT_QUEUE_TARGET.targetSlot != -1) {
                    BattleQueue1AddNewTarg();
                    g_BattleActionQueue[g_BattleActionQueuePos].targetIndex++;
                }
                g_BattleEffectOnlyAction = 1;
                BattleQueue1UpdateTargMasks();
            }
            BattleUpdateRender();
            if (g_BattleActorsReady != 0) {
                g_BattleActionQueuePos++;
            }
            break;
        case QUEUE_ENTRY_ACTION:
            if (g_BattleActorsReady != 0) {
                g_BattleActorsReady = 0;
                BattleQueue1CameraInit();
                g_BattleActingSlot = (u8)g_BattleActionQueue[g_BattleActionQueuePos].actorSlot;
                g_BattleModels[g_BattleActingSlot].animControlFlags |= ANIM_CTRL_RESTART;
                g_BattleModels[g_BattleActingSlot].ready = 0;
                BattleQueue1InitPlayAnim();
                g_BattleActionTargetCount = 0;
                while (CURRENT_QUEUE_TARGET.targetSlot != -1) {
                    g_BattleCoveredActor = CURRENT_QUEUE_TARGET.sourceSlot;
                    BattleQueue1AddNewTarg();
                    if (g_BattleActionTargetCount == 1) {
                        g_BattleCameraFocusSlot = g_BattleTargetActor = g_BattleHitActor =
                            CURRENT_QUEUE_TARGET.targetSlot;
                        if (CURRENT_QUEUE_TARGET.hurtAnimId == ANIM_COVER) {
                            g_BattleTargetActor = CURRENT_QUEUE_TARGET.sourceSlot;
                        }
                        g_BattleMultiTarget = 0;
                    } else {
                        g_BattleHitActor = CAM_FOCUS_ALL_TARGETS;
                        g_BattleCameraFocusSlot = CAM_FOCUS_ALL_TARGETS;
                        g_BattleTargetActor = CAM_FOCUS_ALL_TARGETS;
                        g_BattleMultiTarget = 1;
                    }
                    g_BattleActionQueue[g_BattleActionQueuePos].targetIndex++;
                }
                BattleQueue1UpdateTargMasks();
            }
            g_BattleEffectOnlyAction = 0;
            BattleUpdateRender();
            if (g_BattleActorsReady != 0) {
                g_BattleActionQueuePos++;
            }
            break;
        }
    }
    g_BattleActionQueuePos = 0;
    BattleUpdateRender();
}

static void BattleQueue1InitPlayAnim(void) {
    if (g_BattleSetupType == SETUP_BACK_ATTACK && g_BattleActingSlot < START_ENEMY) {
        g_BattleModels[g_BattleActingSlot].defaultRotY = 0x800;
        g_BattleModels[g_BattleActingSlot].rootRot.vy = 0x800;
    }
    if (g_BattleSetupType == SETUP_PREEMPTIVE && g_BattleActingSlot >= START_ENEMY) {
        g_BattleModels[g_BattleActingSlot].defaultRotY = 0x800;
        g_BattleModels[g_BattleActingSlot].rootRot.vy = 0x800;
    }
    g_BattleModels[g_BattleActingSlot].animId = g_BattleActionQueue[g_BattleActionQueuePos].animId;
    g_BattleModels[g_BattleActingSlot].attackEffectId = g_BattleActionQueue[g_BattleActionQueuePos].attackEffectId;
    g_BattleModels[g_BattleActingSlot].currentActionId = g_BattleActionQueue[g_BattleActionQueuePos].cmdIndex;
    HostTestEffect(g_BattleActingSlot, &g_BattleModels[g_BattleActingSlot].currentActionId,
                   &g_BattleModels[g_BattleActingSlot].attackEffectId);
    g_BattleIndexedImpactCount = 0;
    g_BattleKeepTargetFacing = 0;
    g_BattleActorStates[g_BattleActingSlot].actionIndex = g_BattleActionQueue[g_BattleActionQueuePos].param;
    BattleClearActionTargets();
}

static void BattleClearActionTargets(void) {
    s32 i;

    for (i = 0; i < LEN(g_BattleTargetSlots); i++) {
        g_BattleTargetSlots[i] = 0xFF;
        g_BattleActionTargets[i].slot = 0;
        g_BattleActionTargets[i].flags = 0;
        g_BattleActionTargets[i].status = 0;
    }
}

static void BattleQueue1AddNewTarg(void) {
    g_BattleTargetSlots[g_BattleActionTargetCount] = g_BattleActionTargets[g_BattleActionTargetCount].slot =
        CURRENT_QUEUE_TARGET.targetSlot;
    g_BattleActionTargets[g_BattleActionTargetCount].flags = CURRENT_QUEUE_TARGET.flags;
    g_BattleActionTargets[g_BattleActionTargetCount].status = CURRENT_QUEUE_TARGET.targetStatus;
    g_BattleModels[g_BattleActionTargets[g_BattleActionTargetCount].slot].hurtAnimId = CURRENT_QUEUE_TARGET.hurtAnimId;
    g_BattleTargetEffects[g_BattleActionTargetCount].damage = g_BattleImpacts[CURRENT_QUEUE_TARGET.impactIndex].damage;
    g_BattleTargetEffects[g_BattleActionTargetCount].damageFlags =
        g_BattleImpacts[CURRENT_QUEUE_TARGET.impactIndex].damageFlags;
    g_BattleTargetEffects[g_BattleActionTargetCount].impactIndex = CURRENT_QUEUE_TARGET.impactIndex;
    g_BattleTargetEffects[g_BattleActionTargetCount].targetIndex =
        g_BattleActionQueue[g_BattleActionQueuePos].targetIndex;
    if (CURRENT_QUEUE_TARGET.impactIndex == -1) {
        g_BattleTargetEffects[g_BattleActionTargetCount].impactSfxId = -1;
        g_BattleTargetEffects[g_BattleActionTargetCount].impactEffectId = -1;
    } else {
        g_BattleTargetEffects[g_BattleActionTargetCount].impactSfxId =
            g_BattleImpacts[CURRENT_QUEUE_TARGET.impactIndex].impactSfxId;
        g_BattleTargetEffects[g_BattleActionTargetCount].impactEffectId =
            g_BattleImpacts[CURRENT_QUEUE_TARGET.impactIndex].impactEffectId;
    }
    g_BattleActionTargetCount++;
}

static void BattleQueue1UpdateTargMasks(void) {
    s32 i;

    g_BattleCurrentTargetMask = g_BattleHitTargetMask = g_BattleReflectTargetMask = g_BattleKilledTargetMask =
        g_BattleStatusChangedMask = g_BattleBarrierTargetMask = g_BattleMBarrierTargetMask = 0;
    for (i = 0; i < g_BattleActionTargetCount; i++) {
        g_BattleCurrentTargetMask = (1 << g_BattleActionTargets[i].slot) | g_BattleCurrentTargetMask;
        if (g_BattleActionTargets[i].flags & TARGET_ENTRY_HIT) {
            g_BattleHitTargetMask = (1 << g_BattleActionTargets[i].slot) | g_BattleHitTargetMask;
        }
        if (g_BattleActionTargets[i].flags & TARGET_ENTRY_REFLECT) {
            g_BattleReflectTargetMask = (1 << g_BattleActionTargets[i].slot) | g_BattleReflectTargetMask;
        }
        if (g_BattleActionTargets[i].flags & TARGET_ENTRY_KILL) {
            g_BattleKilledTargetMask = (1 << g_BattleActionTargets[i].slot) | g_BattleKilledTargetMask;
        }
        if (g_BattleActionTargets[i].flags & TARGET_ENTRY_STATUS) {
            g_BattleStatusChangedMask = (1 << g_BattleActionTargets[i].slot) | g_BattleStatusChangedMask;
        }
        if (g_BattleActionTargets[i].flags & TARGET_ENTRY_BARRIER) {
            g_BattleBarrierTargetMask = (1 << g_BattleActionTargets[i].slot) | g_BattleBarrierTargetMask;
        }
        if (g_BattleActionTargets[i].flags & TARGET_ENTRY_M_BARRIER) {
            g_BattleMBarrierTargetMask = (1 << g_BattleActionTargets[i].slot) | g_BattleMBarrierTargetMask;
        }
    }
}

// Holds the frame loop while the player has paused the battle.
static void BattleWaitPauseEnd(void) {
#ifdef BATTLE_POST_JP
    volatile s32 waiting; // not used here, see BattleNextStartSeq

#endif
    while (g_SavemapBusy) {
        BattleCdromReadChain();
    }
    g_BattlePaused = 0;
}

void BattleCdromReadChain(void) { g_BattleCdromBusy = SystemCdromReadChain(); }

static void BattleAddSemiTransMode(s32 abr);
static void BattleUpdateScene(void);
static void BattleCommitScreenPositions(void);

// One frame of the battle: draws the scene, runs a step of the battle logic and
// shows the result. The actors are ready for the next action of the queue once
// none of them is moving and no effect is left.
static void BattleUpdateRender(void) {
    s32 i;

    BattleCdromReadChain();
    ClearOTagR(g_CurrentDb->otBackground, LEN(g_CurrentDb->otBackground));
    ClearOTag(g_CurrentDb->otStage, LEN(g_CurrentDb->otStage));
    ClearOTag(g_CurrentDb->otShadow, LEN(g_CurrentDb->otShadow));
    ClearOTagR(g_CurrentDb->ot, LEN(g_CurrentDb->ot));
    ClearOTagR(g_CurrentDb->otFront, LEN(g_CurrentDb->otFront));
    ClearOTag(g_CurrentDb->otBanner, LEN(g_CurrentDb->otBanner));
    ClearOTag(g_CurrentDb->otScreen, LEN(g_CurrentDb->otScreen));
    g_BattlePrim = g_DbIndex == 0 ? (DR_MODE*)BATTLE_PRIMS_0 : (DR_MODE*)BATTLE_PRIMS_1;
    BattleAddSemiTransMode(1);
    BattleUpdateMessages();
    BattleUpdateScene();
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        if (g_BattleModels[i].ready == 0) {
            g_BattleActorsReady = 0;
            break;
        }
        if (g_BattleEffectCount == 0) {
            g_BattleActorsReady = 1;
        } else {
            g_BattleActorsReady = 0;
        }
    }
    BattleFrameUpdate();
    BattleAddSemiTransMode(2);
    BattleBannerUpdate(g_CurrentDb->otBanner);
    if (g_BattleGraphReset == 0) {
        ResetGraph(1);
        g_BattleGraphReset = 1;
    }
    if (g_BattleData.flags & EVENT_BATTLE_COUNTDOWN) {
        BattleDrawCountdownTimer(g_CurrentDb->otBanner, 16, 16, Savemap.countdown_timer_seconds);
    }
    g_BattleFrameScanlines = VSync(1);
    BattleFlushImageQueue();
    BattleCdromReadChain();
    g_BattleVsyncCount = BattleFlipDoubleBuffer();
    SetGeomScreen(g_BattleProjection);
    g_BattleRenderCounter++;
    BattleWaitPauseEnd();
    BattleCommitScreenPositions();
    g_BattleLimitReadyMaskCopy = g_BattleMenuLimitReadyMask;
}

static void BattleRunEffectOnlyAction(s32 pending) {
    if (pending) {
        BattleDispatchModelRunMagic(g_BattleActingSlot);
        g_BattleEffectOnlyAction = 0;
    }
}

static void BattleUpdateIdleAnims(void) {
    s32 i;

    for (i = 0; i < LEN(g_BattleModels); i++) {
        g_BattleIdleAnimIds[i] = g_BattleData.actors[i].idleActionId;
        if (!(g_BattleActorStates[i].flags & ACTOR_HURT) && g_BattleModels[i].animId != g_BattleIdleAnimIds[i] &&
            g_BattleModels[i].ready == 1) {
            g_BattleModels[i].animControlFlags |= ANIM_CTRL_RESTART;
            g_BattleModels[i].animId = g_BattleIdleAnimIds[i];
        }
    }
    g_BattleIdleAnimIds[EFFECT_MODEL_SLOT] = 0;
}

static void BattleAddSemiTransMode(s32 abr) {
    DR_MODE* drMode;

    SetDrawMode(g_BattlePrim, 1, 1, (abr & 3) << 5, 0);
    drMode = g_BattlePrim;
    g_BattlePrim = drMode + 1;
    AddPrim(g_CurrentDb->otShadow, drMode);
}

static void BattleDrawParty(void);
static void BattleDrawEnemies(void);

static void BattleDrawUnits() {
    s32 i;

    for (i = 0; i < NUM_PARTY; i++) {
        if (g_BattleActorStates[i].flags & ACTOR_DRAW_LAST) {
            BattleDrawEnemies();
            BattleDrawParty();
            return;
        }
    }
    BattleDrawParty();
    BattleDrawEnemies();
}

static void BattleCheckEnd(void);
static void BattleProcessEffectEvents(void);
static void BattleUpdatePartyAnims(void);
static void BattleUpdateEnemyAnims(void);
static void BattleUpdateScreenPositions(void);
static void BattleDrawStage(void);
static void BattleUpdateCameraMatrix(BattleWorldView* view, MATRIX* camera, SVECTOR* cameraPos, SVECTOR* cameraTarget);

static void BattleUpdateScene(void) {
    BattleDrawStage();
    if (g_BattleStartTimer) {
        g_BattleStartTimer--;
    }
    switch (g_BattlePhase) {
    case BATTLE_PHASE_WAIT_PLAYERS:
        BattleUpdateEnemyAnims();
        BattleMovementUpdate();
        BattleDrawEnemies();
        break;
    case BATTLE_PHASE_LOAD_ENEMIES:
    case BATTLE_PHASE_WAIT_ENEMIES:
    case BATTLE_PHASE_INIT_ENEMIES:
        break;
    case BATTLE_PHASE_INTRO:
    case BATTLE_PHASE_RUNNING:
    case BATTLE_PHASE_ENDED:
    default:
        BattleUpdatePartyAnims();
        BattleUpdateEnemyAnims();
        BattleRunEffectOnlyAction(g_BattleEffectOnlyAction);
        BattleMovementUpdate();
        BattleCdromReadChain();
        BattleDrawUnits();
        BattleProcessEffectEvents();
        break;
    }
    BattleCdromReadChain();
    BattleUpdateScreenPositions();
    g_BattlePresentMaskCopy = g_BattleData.unitPresentMask;
    BattleCheckEnd();
    BattleRunCameraScripts(g_BattleCameraScriptId, g_BattleModels[g_BattleActingSlot].attackEffectId);
    BattleSelectCamera(g_BattleCameraScriptId);
    BattleUpdateIdleAnims();
    SetFarColor(0, 0, 0);
    BattleDetachedUpdate();
    BattleEffectUpdate();
    BattleUpdateCameraMatrix(&g_BattleWorldView, &g_BattleCameraMatrix, &g_BattleCameraPos, &g_BattleCameraTarget);
    BattleUpdateModelCluts();
}

static void BattleLoadVictoryMusic(void);
static void BattleLoadGameOverMusic(void);

static void BattleCheckEnd() {
    s32 i;

    if (g_BattleVictoryHandled != BATTLE_END_HANDLED && g_BattleVictoryMusicPending) {
        BattleLoadVictoryMusic();
        g_BattlePhase = BATTLE_PHASE_ENDED;
        BattleEndPause();
        g_BattleVictoryHandled = BATTLE_END_HANDLED;
        g_BattleActionQueue[g_BattleActionQueuePos].cameraId = CAM_SCRIPT_VICTORY;
        BattleQueue1CameraInit();
        for (i = 0; i < NUM_PARTY; i++) {
            g_BattleModels[i].animControlFlags |= ANIM_CTRL_STATUS_CHANGED;
            g_BattleActorStates[i].status = g_BattleData.actors[i].status;
        }
    }
    if (g_BattleDefeatHandled != BATTLE_END_HANDLED && (g_BattleParams.mode & BATTLE_RESULT_DEFEAT)) {
        g_BattlePhase = BATTLE_PHASE_ENDED;
        BattleEndPause();
        g_BattleDefeatHandled = BATTLE_END_HANDLED;
        g_BattleActionQueue[g_BattleActionQueuePos].cameraId = CAM_SCRIPT_IDLE;
        BattleQueue1CameraInit();
    }
    if (!g_BattleGameOverMusicStarted && g_BattleGameOverMusicPending) {
        BattleLoadGameOverMusic();
        g_BattleGameOverMusicStarted = 1;
    }
    if (g_BattleEscapeHandled != BATTLE_END_HANDLED && (g_BattleParams.mode & BATTLE_RESULT_ESCAPED)) {
        for (i = 0; i < NUM_PARTY; i++) {
            g_BattleModels[i].animControlFlags |= ANIM_CTRL_RESTART;
            g_BattleModels[i].animId = g_BattleData.actors[i].idleActionId;
            g_BattleModels[i].animControlFlags |= ANIM_CTRL_STATUS_CHANGED;
            g_BattleActorStates[i].status = g_BattleData.actors[i].status;
        }
        g_BattleEscapeHandled = BATTLE_END_HANDLED;
        g_BattlePhase = BATTLE_PHASE_ENDED;
        BattleEndPause();
        g_BattleActionQueue[g_BattleActionQueuePos].cameraId = CAM_SCRIPT_IDLE;
        BattleQueue1CameraInit();
    }
}

// Place of the unit in g_BattleTargetSlots. BUG: no value for a unit that is not there
s16 BattleFindTargetIndex(s32 actor) {
    s32 i;

    for (i = 0; i < LEN(g_BattleTargetSlots); i++) {
        if (actor == g_BattleTargetSlots[i]) {
            return i;
        }
    }
    return 0;
}

static void BattleInitImpactSlot(s32 target, s32 slot);

static void BattleSpawnTargetImpact(s32 actor) {
    s32 slot = BattleEffectRegister(BattleImpactTick);

    g_BattleEffectSlots[slot].impact.framesLeft = 0;
    g_BattleEffectSlots[slot].impact.target = actor;
    BattleInitImpactSlot(BattleFindTargetIndex(actor), slot);
}

static void BattleSpawnIndexedImpact(s32 actor, s32 target) {
    s32 slot = BattleEffectRegister(BattleImpactTick);

    g_BattleEffectSlots[slot].impact.framesLeft = 0;
    g_BattleEffectSlots[slot].impact.target = actor;
    BattleInitImpactSlot(target, slot);
    if (g_BattleActionTargets[target].flags & TARGET_ENTRY_KILL) {
        g_BattleActorStates[actor].flags |= ACTOR_KILLED_BY_IMPACT;
    } else {
        g_BattleActorStates[actor].flags &= ~ACTOR_KILLED_BY_IMPACT;
    }
}

static void BattleInitImpactSlot(s32 target, s32 slot) {
    g_BattleEffectSlots[slot].impact.damage = g_BattleTargetEffects[target].damage;
    g_BattleEffectSlots[slot].impact.damageFlags = g_BattleTargetEffects[target].damageFlags;
    g_BattleEffectSlots[slot].impact.attacker = g_BattleActingSlot;
    g_BattleEffectSlots[slot].impact.sfxId = g_BattleTargetEffects[target].impactSfxId;
    g_BattleEffectSlots[slot].impact.effectId = g_BattleTargetEffects[target].impactEffectId;
    g_BattleEffectSlots[slot].impact.impactIndex = g_BattleTargetEffects[target].impactIndex;
    g_BattleEffectSlots[slot].impact.noDamage = g_BattleImpactNoDamage;
    g_BattleEffectSlots[slot].impact.targetIndex = g_BattleTargetEffects[target].targetIndex;
}

static void BattleProcessEffectEvents(void) {
    BattleEvent* event;
    s32 actor;
    s32 damaged;
    s32 type;

    for (;;) {
        type = BattleEventQueuePop(&event);
        if (type == 0) {
            return;
        }
        switch (type) {
        case 3:
        case 8:
            break;
        case BATTLE_EVENT_TARGET_IMPACT:
        case BATTLE_EVENT_TARGET_IMPACT_2:
            actor = event->target;
            g_BattleSequenceImpact = 0;
            BattleSpawnTargetImpact(actor);
            g_BattleModels[actor].animControlFlags |= ANIM_CTRL_STATUS_CHANGED;
            g_BattleActorStates[actor].status = g_BattleActionTargets[BattleFindTargetIndex(actor)].status;
            break;
        case BATTLE_EVENT_TARGET_DAMAGE:
            damaged = event->target;
            g_BattleSequenceImpact = 0;
            BattleSpawnTargetImpact(damaged);
            break;
        case BATTLE_EVENT_TARGET_SEQUENCE:
            g_BattleSequenceImpact = 1;
            actor = event->target;
            BattleSpawnIndexedImpact(actor, event->u.hit);
            g_BattleModels[actor].animControlFlags |= ANIM_CTRL_STATUS_CHANGED;
            g_BattleActorStates[actor].status = g_BattleActionTargets[BattleFindTargetIndex(actor)].status;
            g_BattleIndexedImpactCount++;
            break;
        case BATTLE_EVENT_EFFECT_MODEL_START:
            g_BattleEffectModelStartPos.vx = event->pos.vx;
            g_BattleEffectModelStartPos.vy = event->pos.vy;
            g_BattleEffectModelStartPos.vz = event->pos.vz;
            g_BattleEffectModelStartRotY = event->u.rotY;
            BattleEffectRegister(BattleEffectModelTick);
            g_BattleEffectModelState = EFFECT_MODEL_STARTING;
            break;
        case BATTLE_EVENT_EFFECT_MODEL_END:
            g_BattleEffectModelState = EFFECT_MODEL_ENDING;
            break;
        case BATTLE_EVENT_TARGET_REFLECT:
            actor = event->target;
            BattleTriggerReflectFlash(actor);
            g_BattleModels[actor].ready = 1;
            break;
        case BATTLE_EVENT_LOAD_FILE:
            SysCdromStartLoadLzs(g_BattleEventFiles[event->u.file].loc, g_BattleEventFiles[event->u.file].len,
                                 event->buffer, NULL);
            BattleCdromReadChain();
            break;
        }
    }
}

void BattleModelDeactivate(u8 actor) {
    g_BattleModels[actor].ready = 1;
    g_BattleModels[actor].specialFlags &= ~BATTLE_MODEL_LOADED;
    g_BattleActorStates[actor].flags &= ~ACTOR_DYING;
}

static void BattleUpdatePartyAnims(void) {
    s32 actor;
    BattleModelFile* file;

    for (actor = 0; actor < NUM_PARTY; actor++) {
        if (g_BattleData.actors[actor].charId != -1) {
            BattleModelUpdateFades(actor);
            if (!(g_BattleModels[actor].specialFlags & BATTLE_MODEL_INACTIVE)) {
                file = g_BattleModelFiles[g_BattleActorStates[actor].modelFile];
                BattleExecuteUnitAnimScript(actor, MODEL_SETTINGS(file)->animScripts, file->animations, file);
            }
        }
    }
}

void BattleUpdateEnemyAnim(s32 actor) {
    s32 model;
    BattleModelFile* file;

    if (g_BattleActorStates[actor].modelFile == FROG_MODEL_FILE) {
        model = FROG_MODEL_FILE;
    } else {
        model = g_BattleEnemyModelFiles.enemies[actor - START_ENEMY].modelIndex;
    }
    file = g_BattleModelFiles[model];
    BattleExecuteUnitAnimScript(actor, MODEL_SETTINGS(file)->animScripts, file->animations, file);
}

// A script given by another unit may have restarted an enemy that was already
// updated: those get another step.
static void BattleUpdateEnemyAnims(void) {
    s32 i;
    s32 x; // BUG: these two are never set. No harm: BattleUpdateEnemyAnim takes the unit only.
    s32 y;

    for (i = START_ENEMY; i < g_BattleEnemyModelFiles.enemyCount + START_ENEMY; i++) {
        BattleModelUpdateFades(i);
        if (!(g_BattleModels[i].specialFlags & BATTLE_MODEL_REMOVED) &&
            !(g_BattleModels[i].specialFlags & BATTLE_MODEL_INACTIVE)) {
            BattleUpdateEnemyAnim(i);
        }
    }
    for (i = START_ENEMY; i < g_BattleEnemyModelFiles.enemyCount + START_ENEMY; i++) {
        if (!(g_BattleModels[i].specialFlags & BATTLE_MODEL_REMOVED) &&
            !(g_BattleModels[i].specialFlags & BATTLE_MODEL_INACTIVE) &&
            (g_BattleModels[i].animControlFlags & ANIM_CTRL_RESTART) &&
            (g_BattleActorStates[i].flags & ACTOR_LINKED_SCRIPT)) {
            BattleUpdateEnemyAnim(i);
        }
    }
}

static void BattleUpdateScreenPositions(void) {
    s32 screen;
    s32 p;
    s32 flag;
    s32 i;

    if ((Savemap.config & CONFIG_CAMERA_MASK) == CONFIG_CAMERA_FIXED) {
        for (i = 0; i < NUM_PARTY; i++) {
            g_BattlePartyAnchors[i].parentMatrix = g_BattleModels[i].parentMatrix;
            g_BattlePartyAnchors[i].trans.vx = g_BattleModels[i].rootTrans.vx;
            g_BattlePartyAnchors[i].trans.vy = -500;
            g_BattlePartyAnchors[i].trans.vz = g_BattleModels[i].rootTrans.vz;
            g_BattlePartyAnchors[i].rot.vx = g_BattleModels[i].rootRot.vx;
            g_BattlePartyAnchors[i].rot.vy = g_BattleModels[i].rootRot.vy;
            g_BattlePartyAnchors[i].rot.vz = g_BattleModels[i].rootRot.vz;
            RotMatrixYXZ(&g_BattlePartyAnchors[i].rot, &g_BattlePartyAnchors[i].m);
            BattleUpdateMatrixWithSelfAndParentAndSetToGte(&g_BattlePartyAnchors[i]);
            RotTransPers(&g_BattleOrigin, &screen, &p, &flag);
            g_BattleModelScreenPos[i].x = screen;
            g_BattleModelScreenPos[i].y = screen >> 16;
        }
        for (i = START_ENEMY; i < NUM_BATTLE_ACTOR; i++) {
            SetRotMatrix(&g_BattleModels[i].bones[g_BattleModels[i].boneIndices[0]].m);
            SetTransMatrix(&g_BattleModels[i].bones[g_BattleModels[i].boneIndices[0]].m);
            RotTransPers(&g_BattleOrigin, &screen, &p, &flag);
            g_BattleModelScreenPos[i].x = screen;
            g_BattleModelScreenPos[i].y = screen >> 16;
        }
    } else {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            SetRotMatrix(&g_BattleModels[i].bones[g_BattleModels[i].boneIndices[0]].m);
            SetTransMatrix(&g_BattleModels[i].bones[g_BattleModels[i].boneIndices[0]].m);
            RotTransPers(&g_BattleOrigin, &screen, &p, &flag);
            g_BattleModelScreenPos[i].x = screen;
            g_BattleModelScreenPos[i].y = screen >> 16;
        }
    }
}

static void BattleCommitScreenPositions(void) {
    s32 i;

    for (i = 0; i < LEN(g_BattleModelScreenPos); i++) {
        g_BattleModelScreenPos[i].prevX = g_BattleModelScreenPos[i].x;
        g_BattleModelScreenPos[i].prevY = g_BattleModelScreenPos[i].y;
    }
}

// Stage rendering. Scrolling parts and moving backgrounds change their transforms each frame.
static void BattleDrawScrollingStagePart(u8 bone, s32 step, s16 initial, s16 reset);
static void BattleUpdateStageJolt(void);
static void BattleUpdateStageBob(s32 index);
static void BattleDrawStagePart(s32 index, OT_TYPE* ot, s32 otLen, s32 flags);

static void BattleDrawStage(void) {
    s32 i;
    BattleStageLayout* layout;

    if (!(g_BattleStageHideFlags & STAGE_HIDE_RAIN) && g_BattleData.activeEncounter.setup.stageID == STAGE_ID_RAIN) {
        BattleDrawRain();
    }
    SetFarColor(g_BattleStageTint.color.r, g_BattleStageTint.color.g, g_BattleStageTint.color.b);
    RotMatrixYXZ(&g_BattleStageBones[0].rot, &g_BattleStageBones[0].m);
    BattleUpdateMatrixWithSelfAndParentAndSetToGte(&g_BattleStageBones[0]);
    layout = (BattleStageLayout*)(g_BattleStage.bytes + g_BattleStage.header.offsets[0]);
    switch (layout->type) {
    case STAGE_TYPE_MOVING:
        if (!(g_BattleStageHideFlags & STAGE_HIDE_GROUND)) {
            BattleUpdateStageJolt();
            BattleDrawStagePart(1, g_CurrentDb->ot, 12, 0);
            BattleDrawStagePart(5, g_CurrentDb->ot, 12, 0);
            BattleDrawStagePart(6, g_CurrentDb->ot, 12, 0);
            BattleDrawStagePart(7, g_CurrentDb->ot, 12, 0);
            BattleDrawStagePart(11, g_CurrentDb->ot, 12, 0);
        }
        g_BattleStageFirstPart = STAGE_MODEL(1);
        if (!(g_BattleStageHideFlags & STAGE_HIDE_PARTS)) {
            if (!(g_BattleStageHideFlags & STAGE_HIDE_BACKGROUND)) {
                RotMatrixYXZ(&g_BattleStageBones[1].rot, &g_BattleStageBones[1].m);
                BattleUpdateMatrixWithSelfAndParentAndSetToGte(&g_BattleStageBones[1]);
                BattleDrawStagePart(4, g_CurrentDb->otBackground, 4, 0);
                BattleDrawStagePart(3, g_CurrentDb->otBackground, 4, 0);
                BattleDrawStagePart(2, g_CurrentDb->otBackground, 4, 0);
            }
            BattleDrawScrollingStagePart(2, 1000, 30000, -25536);
            BattleDrawScrollingStagePart(3, 1000, 20000, 30000);
            BattleDrawScrollingStagePart(4, 1000, 10000, 20000);
            BattleDrawScrollingStagePart(5, 1000, 0, 10000);
            BattleDrawScrollingStagePart(6, 1000, -10000, 0);
            BattleDrawScrollingStagePart(7, 1000, -20000, -10000);
            BattleDrawScrollingStagePart(8, 1000, -30000, -20000);
            BattleDrawScrollingStagePart(9, 1000, 25536, -30000);
        }
        break;
    case STAGE_TYPE_TURNING:
        if (!(g_BattleStageHideFlags & STAGE_HIDE_GROUND)) {
            BattleDrawStagePart(1, g_CurrentDb->otStage, 0, 0);
        }
        if (!(g_BattleStageHideFlags & STAGE_HIDE_PARTS)) {
            if (!(g_BattleStageHideFlags & STAGE_HIDE_BACKGROUND)) {
                BattleDrawStagePart(2, g_CurrentDb->otBackground, 4, 0);
                BattleDrawStagePart(3, g_CurrentDb->otBackground, 4, 0);
                BattleDrawStagePart(4, g_CurrentDb->otBackground, 4, 0);
            }
            g_BattleStageBones[1].rot.vy++;
            RotMatrixYXZ(&g_BattleStageBones[1].rot, &g_BattleStageBones[1].m);
            BattleUpdateMatrixWithSelfAndParentAndSetToGte(&g_BattleStageBones[1]);
            BattleDrawStagePart(5, g_CurrentDb->ot, 12, 0);
            g_BattleStageBones[2].rot.vy += 2;
            RotMatrixYXZ(&g_BattleStageBones[2].rot, &g_BattleStageBones[2].m);
            BattleUpdateMatrixWithSelfAndParentAndSetToGte(&g_BattleStageBones[2]);
            BattleDrawStagePart(6, g_CurrentDb->ot, 12, 0);
            g_BattleStageBones[3].rot.vy += 4;
            RotMatrixYXZ(&g_BattleStageBones[3].rot, &g_BattleStageBones[3].m);
            BattleUpdateMatrixWithSelfAndParentAndSetToGte(&g_BattleStageBones[3]);
            BattleDrawStagePart(7, g_CurrentDb->ot, 12, 0);
        }
        g_BattleStageFirstPart = STAGE_MODEL(1);
        break;
    case STAGE_TYPE_NORMAL:
        if (!(g_BattleStageHideFlags & STAGE_HIDE_GROUND)) {
            BattleDrawStagePart(1, g_CurrentDb->otStage, 0, 0);
            for (i = 5; i < layout->firstPart; i++) {
                BattleDrawStagePart(i, g_CurrentDb->otStage, 0, 0);
            }
        }
        g_BattleStageFirstPart = STAGE_MODEL(1);
        if (!(g_BattleStageHideFlags & STAGE_HIDE_PARTS)) {
            if (!(g_BattleStageHideFlags & STAGE_HIDE_BACKGROUND)) {
                BattleDrawStagePart(2, g_CurrentDb->otBackground, 4, 0);
                BattleDrawStagePart(3, g_CurrentDb->otBackground, 4, 0);
                BattleDrawStagePart(4, g_CurrentDb->otBackground, 4, 0);
            }
            for (i = layout->firstPart; i < g_BattleStage.header.numOffsets - 1; i++) {
                BattleDrawStagePart(i, g_CurrentDb->ot, 12, 0);
            }
        }
        break;
    case STAGE_TYPE_ELEVATOR:
        g_BattleStageFirstPart = STAGE_MODEL(1);
        if (!(g_BattleStageHideFlags & STAGE_HIDE_PARTS)) {
            BattleDrawStagePart(1, g_CurrentDb->ot, 12, 0);
            BattleDrawStagePart(7, g_CurrentDb->ot, 12, 0);
            RotMatrixYXZ(&g_BattleStageBones[1].rot, &g_BattleStageBones[1].m);
            BattleUpdateMatrixWithSelfAndParentAndSetToGte(&g_BattleStageBones[1]);
            BattleDrawStagePart(2, g_CurrentDb->ot, 12, 0);
            BattleDrawStagePart(8, g_CurrentDb->ot, 12, 0);
            RotMatrixYXZ(&g_BattleStageBones[2].rot, &g_BattleStageBones[2].m);
            BattleUpdateMatrixWithSelfAndParentAndSetToGte(&g_BattleStageBones[2]);
            if (g_BattleStageBones[2].trans.vy == -12500) {
                g_BattleStageBones[2].trans.vy = 0;
            }
            g_BattleStageBones[2].trans.vy -= 100;
            for (i = 3; i < 6; i++) {
                BattleDrawStagePart(i, g_CurrentDb->ot, 12, 0);
            }
            for (i = 9; i < 11; i++) {
                BattleDrawStagePart(i, g_CurrentDb->ot, 12, 0);
            }
            RotMatrixYXZ(&g_BattleStageBones[4].rot, &g_BattleStageBones[4].m);
            BattleUpdateMatrixWithSelfAndParentAndSetToGte(&g_BattleStageBones[4]);
            if (g_BattleStageBones[4].trans.vy == 0) {
                g_BattleStageBones[4].trans.vy = 12500;
            }
            g_BattleStageBones[4].trans.vy -= 100;
            for (i = 3; i < 6; i++) {
                BattleDrawStagePart(i, g_CurrentDb->ot, 12, 0);
            }
            for (i = 9; i < 11; i++) {
                BattleDrawStagePart(i, g_CurrentDb->ot, 12, 0);
            }
            RotMatrixYXZ(&g_BattleStageBones[3].rot, &g_BattleStageBones[3].m);
            BattleUpdateMatrixWithSelfAndParentAndSetToGte(&g_BattleStageBones[3]);
            BattleDrawStagePart(6, g_CurrentDb->ot, 12, 0);
            BattleUpdateStageBob(0);
            BattleUpdateStageBob(1);
        }
        break;
    case STAGE_TYPE_SPINNING:
        if (!(g_BattleStageHideFlags & STAGE_HIDE_GROUND)) {
            BattleDrawStagePart(1, g_CurrentDb->otBackground, 3, 0);
            BattleDrawStagePart(5, g_CurrentDb->otBackground, 3, 0);
        }
        g_BattleStageFirstPart = STAGE_MODEL(1);
        if (!(g_BattleStageHideFlags & STAGE_HIDE_PARTS)) {
            if (!(g_BattleStageHideFlags & STAGE_HIDE_BACKGROUND)) {
                BattleDrawStagePart(2, g_CurrentDb->otBackground, 4, 0);
                RotMatrixYXZ(&g_BattleStageBones[4].rot, &g_BattleStageBones[4].m);
                BattleUpdateMatrixWithSelfAndParentAndSetToGte(&g_BattleStageBones[4]);
                BattleDrawStagePart(3, g_CurrentDb->otBackground, 4, 0);
                BattleDrawStagePart(4, g_CurrentDb->otBackground, 4, 0);
            }
            g_BattleStageBones[1].rot.vz += 8;
            g_BattleStageBones[1].trans.vy = -2500;
            RotMatrixYXZ(&g_BattleStageBones[1].rot, &g_BattleStageBones[1].m);
            BattleUpdateMatrixWithSelfAndParentAndSetToGte(&g_BattleStageBones[1]);
            BattleDrawStagePart(6, g_CurrentDb->otStage, 0, 0);
            g_BattleStageBones[2].rot.vz += 6;
            g_BattleStageBones[2].trans.vy = -2500;
            RotMatrixYXZ(&g_BattleStageBones[2].rot, &g_BattleStageBones[2].m);
            BattleUpdateMatrixWithSelfAndParentAndSetToGte(&g_BattleStageBones[2]);
            BattleDrawStagePart(7, g_CurrentDb->otStage, 0, 0);
            g_BattleStageBones[3].rot.vz += 4;
            g_BattleStageBones[3].trans.vy = -2500;
            RotMatrixYXZ(&g_BattleStageBones[3].rot, &g_BattleStageBones[3].m);
            BattleUpdateMatrixWithSelfAndParentAndSetToGte(&g_BattleStageBones[3]);
            BattleDrawStagePart(8, g_CurrentDb->otStage, 0, 0);
        }
        break;
    case STAGE_TYPE_NORMAL_SORTED:
        if (!(g_BattleStageHideFlags & STAGE_HIDE_GROUND)) {
            BattleDrawStagePart(1, g_CurrentDb->ot, 12, 0);
            for (i = 5; i < layout->firstPart; i++) {
                BattleDrawStagePart(i, g_CurrentDb->ot, 12, 0);
            }
        }
        g_BattleStageFirstPart = STAGE_MODEL(1);
        if (!(g_BattleStageHideFlags & STAGE_HIDE_PARTS)) {
            if (!(g_BattleStageHideFlags & STAGE_HIDE_BACKGROUND)) {
                BattleDrawStagePart(2, g_CurrentDb->otBackground, 4, 0);
                BattleDrawStagePart(3, g_CurrentDb->otBackground, 4, 0);
                BattleDrawStagePart(4, g_CurrentDb->otBackground, 4, 0);
            }
            for (i = layout->firstPart; i < g_BattleStage.header.numOffsets - 1; i++) {
                BattleDrawStagePart(i, g_CurrentDb->ot, 12, 0);
            }
        }
        break;
    }
}

static void BattleDrawScrollingStagePart(u8 bone, s32 step, s16 initial, s16 reset) {
    RotMatrixYXZ(&g_BattleStageBones[bone].rot, &g_BattleStageBones[bone].m);
    BattleUpdateMatrixWithSelfAndParentAndSetToGte(&g_BattleStageBones[bone]);
    if (g_BattleStageBones[bone].trans.vz == reset) {
        g_BattleStageBones[bone].trans.vz = initial;
    }
    g_BattleStageBones[bone].trans.vz = step + (u16)g_BattleStageBones[bone].trans.vz;
    BattleDrawStagePart(8, g_CurrentDb->ot, 12, 0);
    BattleDrawStagePart(9, g_CurrentDb->ot, 12, 0);
    BattleDrawStagePart(10, g_CurrentDb->ot, 12, 0);
}

// The train jolts: a little every 4 frames, three times as much every 32.
static void BattleUpdateStageJolt(void) {
    g_BattleStageBones[0].trans.vy = 0;
    if (g_BattleStageTimers[0] == 0) {
        g_BattleStageBones[0].trans.vy = -40;
    }
    if (g_BattleStageTimers[1] == 0) {
        g_BattleStageBones[0].trans.vy -= 80;
    }
    g_BattleStageTimers[0] = (g_BattleStageTimers[0] - 1) & 3;
    g_BattleStageTimers[1] = (g_BattleStageTimers[1] - 1) & 31;
}

static void BattleUpdateStageBob(s32 index) {
    if (g_BattleStageTimers[index] < 16) {
        g_BattleStageBones[index].trans.vy -= 25;
    } else {
        g_BattleStageBones[index].trans.vy += 25;
    }
    g_BattleStageTimers[index] = (g_BattleStageTimers[index] - 1) & 31;
}

static void BattleDrawStagePart(s32 index, OT_TYPE* ot, s32 otLen, s32 flags) {
    ModelRenderDesc* desc = (ModelRenderDesc*)getScratchAddr(200);
    s32 offset;
    s32 renderFlags;
    u8 semiTrans;
    s32* model;

    offset = g_BattleStage.header.offsets[index];
    flags |= MODEL_PRIM_PACKET_BITS | MODEL_DEPTH_CUE;
    desc->tpage = 0x20;
    model = (s32*)(g_BattleStage.bytes + (offset & MODEL_OFFSET_MASK));
    semiTrans = offset < 0;
    renderFlags = (semiTrans * MODEL_SEMI_TRANS) | flags;
    desc->clut = 0;
    desc->uvOffset = 0;
    desc->model = model;
    desc->flags = renderFlags;
    desc->color = g_BattleStageTint.level;
    g_BattlePrim = BattleModelAddPrims(desc, ot, otLen, g_BattlePrim);
}

// Actor rendering. Party members can also have a weapon model attached to a bone.
static void BattleDrawWeapon(s16 actor);
static void BattleUpdateUltimaWeaponColor(u8 actor);

static void BattleDrawParty(void) {
    s32 i;
    u8 param;

    for (i = 0; i < NUM_PARTY; i++) {
        if (!(g_BattleModels[i].specialFlags & BATTLE_MODEL_INACTIVE)) {
            param = i;
            BattleUpdateUnitStatus(param);
            BattleDrawModel(i);
            if (g_BattleModels[i].deathType & DEATH_TYPE_HAS_WEAPON) {
                BattleUpdateUltimaWeaponColor(param);
                BattleDrawWeapon(i);
            }
        }
    }
}

static void BattleDrawEnemies(void) {
    s32 i;

    for (i = START_ENEMY; i < g_BattleEnemyModelFiles.enemyCount + START_ENEMY; i++) {
        if (!(g_BattleModels[i].specialFlags & BATTLE_MODEL_LOADED) ||
            (g_BattleModels[i].specialFlags & BATTLE_MODEL_INACTIVE)) {
            continue;
        }
        BattleUpdateUnitStatus(i);
        BattleDrawModel(i);
        if (g_BattleModels[i].deathType & DEATH_TYPE_HAS_WEAPON) {
            BattleDrawWeapon(i);
        }
    }
}

static void BattleUpdateModelMatrixesWithSelfAndParent(s32 actor);
static void BattleUpdateMatrixWithScaleAndSetToGte(MATRIX* m, VECTOR* v);

void BattleDrawModel(s16 actor) {
    s32 i;
    BattleModelSub* shadow = (BattleModelSub*)getScratchAddr(136);
    ModelRenderDesc* desc = (ModelRenderDesc*)getScratchAddr(200);

    if (MODEL_ROOT(g_BattleModels[actor])->parentMatrix == NULL) {
        return; // an empty place in the party: the original reads a matrix from address 0 and draws nothing with it
    }
    SCRATCH_S32(3) = 0;
    if (g_BattleActorStates[actor].flags & ACTOR_DYING) {
        SCRATCH_S32(0) = (g_BattleActorStates[actor].scaleX * g_BattleModels[actor].scale) >> 12;
        SCRATCH_S32(1) = (g_BattleActorStates[actor].scaleY * g_BattleModels[actor].scale) >> 12;
        SCRATCH_S32(2) = (g_BattleActorStates[actor].scaleZ * g_BattleModels[actor].scale) >> 12;
    } else {
        SCRATCH_S32(0) = SCRATCH_S32(1) = SCRATCH_S32(2) = g_BattleModels[actor].scale;
    }
    RotMatrixYXZ(&MODEL_ROOT(g_BattleModels[actor])->rot, &MODEL_ROOT(g_BattleModels[actor])->m);
    BattleUpdateMatrixWithSelfAndParentAndSetToGte(MODEL_ROOT(g_BattleModels[actor]));
    BattleUpdateMatrixWithScaleAndSetToGte(&MODEL_ROOT(g_BattleModels[actor])->m, SCRATCH_VECTOR);
    SetFarColor(g_BattleModels[actor].colorR, g_BattleModels[actor].colorG, g_BattleModels[actor].colorB);
    BattleDrawUnitMarkers((u8)actor);
    for (i = 0; i < g_BattleModels[actor].numBones; i++) {
        RotMatrixYXZ(&g_BattleModels[actor].bones[i].rot, &g_BattleModels[actor].bones[i].m);
    }
    BattleUpdateModelMatrixesWithSelfAndParent(actor);
    for (i = 0; i < g_BattleModels[actor].numBones; i++) {
        if (g_BattleModels[actor].boneModels[i] == NULL) {
            continue;
        }
        gte_SetRotMatrix(&g_BattleModels[actor].bones[i].m);
        gte_SetTransMatrix(&g_BattleModels[actor].bones[i].m);
        if (g_BattleModels[actor].modelId == MODEL_ID_SOUL_FIRE) {
            desc->flags = g_BattleModels[actor].boneFlags[i] | MODEL_PRIM_PACKET_BITS | MODEL_DEPTH_CUE |
                          MODEL_NO_CULL | MODEL_NO_DEPTH_CUE | MODEL_SEMI_TRANS;
        } else {
            desc->flags =
                g_BattleModels[actor].boneFlags[i] | MODEL_PRIM_PACKET_BITS | MODEL_DEPTH_CUE | MODEL_NO_DEPTH_CUE;
        }
        desc->model = g_BattleModels[actor].boneModels[i];
        desc->uvOffset = g_BattleActorStates[actor].textureOffset;
        desc->color = g_BattleModels[actor].blendAlpha;
        desc->tpage = 0x20;
        desc->clut = g_BattleModels[actor].clutOffset;
        if (!(g_BattleModels[actor].specialFlags & BATTLE_MODEL_HIDDEN)) {
            g_BattlePrim = BattleModelAddPrims(desc, g_CurrentDb->ot, 12, g_BattlePrim);
        }
    }
    if (g_BattleModels[actor].specialFlags & BATTLE_MODEL_HIDDEN) {
        return;
    }
    if (g_BattleModels[actor].specialFlags & BATTLE_MODEL_NO_SHADOW) {
        return;
    }
    if (!((g_BattleData.unitPresentMask >> actor) & 1)) {
        SetFarColor(g_BattleModels[actor].colorR >> 2, g_BattleModels[actor].colorR >> 2,
                    g_BattleModels[actor].colorR >> 2);
    } else {
        SetFarColor(0, 0, 0);
    }
    SysMemCopy(shadow + 1, MODEL_ROOT(g_BattleModels[actor]), sizeof(BattleModelSub));
    shadow->parentMatrix = &MODEL_ROOT(g_BattleModels[actor])->m;
    shadow->rot.vx = shadow->rot.vy = shadow->rot.vz = 0;
    SCRATCH_S32(3) = 0;
    if (g_BattleModels[actor].shadowOffsetZ == -1) {
        shadow->trans.vy = 0;
        g_BattleModels[actor].rootTrans.vy = 0;
        shadow->trans.vx = 0;
        shadow->trans.vz = 0;
    } else {
        shadow->trans.vy = 0;
        g_BattleModels[actor].rootTrans.vy = 0;
        shadow->trans.vx = g_BattleModels[actor].bones[0].trans.vx;
        shadow->trans.vz = g_BattleModels[actor].bones[0].trans.vz + g_BattleModels[actor].shadowOffsetZ;
    }
    SCRATCH_S32(0) = SCRATCH_S32(1) = SCRATCH_S32(2) = g_BattleModels[actor].scale;
    RotMatrixYXZ(&MODEL_ROOT(g_BattleModels[actor])->rot, &MODEL_ROOT(g_BattleModels[actor])->m);
    BattleUpdateMatrixWithSelfAndParentAndSetToGte(MODEL_ROOT(g_BattleModels[actor]));
    BattleUpdateMatrixWithScaleAndSetToGte(&MODEL_ROOT(g_BattleModels[actor])->m, SCRATCH_VECTOR);
    SCRATCH_S32(0) = g_BattleModels[actor].shadowScaleX;
    SCRATCH_S32(1) = FP12_ONE;
    SCRATCH_S32(2) = g_BattleModels[actor].shadowScaleZ;
    RotMatrixYXZ(&shadow->rot, &shadow->m);
    BattleUpdateMatrixWithSelfAndParentAndSetToGte(shadow);
    BattleUpdateMatrixWithScaleAndSetToGte(&shadow->m, SCRATCH_VECTOR);
    desc->model = g_BattleShadowModel;
    desc->flags = MODEL_PRIM_PACKET_BITS | MODEL_DEPTH_CUE | MODEL_NO_DEPTH_CUE;
    desc->clut = 0;
    desc->uvOffset = 0;
    desc->color = g_BattleModels[actor].blendAlpha;
    desc->tpage = 0x20;
    g_BattlePrim = BattleModelAddPrims(desc, g_CurrentDb->otShadow, 0, g_BattlePrim);
    SysMemCopy(MODEL_ROOT(g_BattleModels[actor]), shadow + 1, sizeof(BattleModelSub));
}

static void BattleUpdateModelMatrixesWithSelfAndParent(s32 actor) {
    BattleMatrixScratch* scratch = (BattleMatrixScratch*)getScratchAddr(8);
    BattleModelSub* bone;
    MATRIX* parent;
    s32 i;

    for (i = 0; i < g_BattleModels[actor].numBones; i++) {
        bone = &g_BattleModels[actor].bones[i];
        parent = bone->parentMatrix;
        scratch->parent = parent;
        scratch->matrix = *parent;
        gte_SetRotMatrix(&scratch->matrix);
        gte_ldclmv(&bone->m.m[0][0]);
        gte_rtir();
        gte_stclmv(&bone->m.m[0][0]);
        gte_ldclmv(&bone->m.m[0][1]);
        gte_rtir();
        gte_stclmv(&bone->m.m[0][1]);
        gte_ldclmv(&bone->m.m[0][2]);
        gte_rtir();
        gte_stclmv(&bone->m.m[0][2]);
        gte_SetRotMatrix(&scratch->matrix);
        gte_SetTransMatrix(&scratch->matrix);
        gte_ldv0(&bone->trans);
        gte_rt();
        gte_stlvnl(bone->m.t);
    }
}

void BattleUpdateMatrixWithSelfAndParentAndSetToGte(BattleModelSub* modelSub) {
    BattleMatrixScratch* scratch = (BattleMatrixScratch*)getScratchAddr(8);
    s32 flag;

    scratch->parent = modelSub->parentMatrix;
    scratch->matrix = *scratch->parent;
    MulMatrix2(&scratch->matrix, &modelSub->m);
    SetRotMatrix(&scratch->matrix);
    SetTransMatrix(&scratch->matrix);
    RotTrans(&modelSub->trans, (VECTOR*)modelSub->m.t, &flag);
    SetRotMatrix(&modelSub->m);
    SetTransMatrix(&modelSub->m);
}

static void BattleUpdateMatrixWithScaleAndSetToGte(MATRIX* m, VECTOR* v) {
    ScaleMatrix(m, v);
    SetRotMatrix(m);
    SetTransMatrix(m);
}

static void BattleDrawWeapon(s16 actor) {
    s32 i;
    ModelRenderDesc* desc = (ModelRenderDesc*)getScratchAddr(8);

    SetFarColor(g_BattleModels[actor].colorR, g_BattleModels[actor].colorG, g_BattleModels[actor].colorB);
    SetRotMatrix(&g_BattleModels[actor].rootMatrix);
    SetTransMatrix(&g_BattleModels[actor].rootMatrix);
    for (i = 0; i < g_BattleWeaponModels[actor].numBones; i++) {
        RotMatrixYXZ(&g_BattleWeaponModels[actor].bones[i].rot, &g_BattleWeaponModels[actor].bones[i].m);
    }

    for (i = 0; i < g_BattleWeaponModels[actor].numBones; i++) {
        BattleUpdateMatrixWithSelfAndParentAndSetToGte(&g_BattleWeaponModels[actor].bones[i]);
        if (!g_BattleWeaponModels[actor].boneModels[i]) {
            continue;
        }
        desc->model = g_BattleWeaponModels[actor].boneModels[i];
        desc->flags = g_BattleWeaponModels[actor].boneFlags[i] | MODEL_PRIM_PACKET_BITS | MODEL_DEPTH_CUE;
        desc->uvOffset = 0;
        desc->color = g_BattleModels[actor].blendAlpha;
        desc->tpage = 0x20;
        desc->clut = g_BattleModels[actor].clutOffset;
        if (!(g_BattleModels[actor].specialFlags & BATTLE_MODEL_HIDDEN)) {
            g_BattlePrim = BattleModelAddPrims(desc, g_CurrentDb->ot, 12, g_BattlePrim);
        }
    }
}

// The Ultima Weapon shows its owner's HP: whenever the HP ratio has changed, sets red and green of the
// weapon's vertex colours to the blue value masked with the ratio. Blue stays, so it is white at full HP.
static void BattleUpdateUltimaWeaponColor(u8 actor) {
    u32 mask;
    u32* color;
    s32 i;

    if (g_BattleModels[actor].modelId == 0) {
        if ((SysGetPartyPlayerStructureAddressByPartyId(actor)->weapon.weaponModel & 0xF) == 0xF) {
            g_UltimaWeaponBrightness = BattleMenuGetCloudHpRatio();
            if (g_UltimaWeaponBrightness != g_UltimaWeaponLastBrightness) {
                mask = g_UltimaWeaponBrightness >> 8;
                mask = (mask * 0x101) | 0xFFFF0000;
                for (i = 0; i < LEN(g_UltimaWeaponColorOffsets); i++) {
                    color = (u32*)(g_BattlePlayerWeaponData[actor] + g_UltimaWeaponColorOffsets[i]);
                    color[0] =
                        ((color[0] & 0xFFFF0000) | ((color[0] & 0xFF0000) >> 8) | ((color[0] & 0xFF0000) >> 16)) & mask;
                    color[1] =
                        ((color[1] & 0xFFFF0000) | ((color[1] & 0xFF0000) >> 8) | ((color[1] & 0xFF0000) >> 16)) & mask;
                    color[2] =
                        ((color[2] & 0xFFFF0000) | ((color[2] & 0xFF0000) >> 8) | ((color[2] & 0xFF0000) >> 16)) & mask;
                }
            }
            g_UltimaWeaponLastBrightness = g_UltimaWeaponBrightness;
        }
    }
}

// Gives the models of a unit the texture page that its texture was loaded to
static void BattleModelSetTexturePages(s16 actor, s16 page) {
    s32 i;
    s32* model;

    for (i = 0; i < g_BattleModels[actor].numBones; i++) {
        model = g_BattleModels[actor].boneModels[i];
        if (model != NULL) {
            BattleModelAddTexturePage((BattleModelMesh*)model, page);
        }
    }
}

static void BattleLoadStageTexture(void) {
    BattleUnpackedFile* data = (BattleUnpackedFile*)BATTLE_UNPACK_BUFFER;

    BattleSetLoadTimToVram((u32*)(data->bytes + MODEL_FILE_TEXTURE(data->offsets)), 0, 0, 0);
}

void BattleUnitInitBonesAndMatrixes(s32 actorArg, void* skeleton, s32 isEnemy) {
    s32* offsets = g_BattleStage.header.offsets;
    s16 actor = actorArg;

    if (g_BattleStage.bytes[offsets[0]] == STAGE_TYPE_ELEVATOR) {
        if (isEnemy == 0) {
            BattleBoneSetParentMatrix(&g_BattleStageBones[0].m, MODEL_ROOT(g_BattleModels[actor]));
        } else {
            BattleBoneSetParentMatrix(&g_BattleStageBones[1].m, MODEL_ROOT(g_BattleModels[actor]));
        }
    } else if (actor == EFFECT_MODEL_SLOT) {
        BattleBoneSetParentMatrix(&g_BattleWorldView.m, MODEL_ROOT(g_BattleModels[actor]));
    } else {
        BattleBoneSetParentMatrix(&g_BattleStageBones[0].m, MODEL_ROOT(g_BattleModels[actor]));
    }
    BattleBoneSetParentMatrix(&g_BattleModels[actor].rootMatrix, &g_BattleModels[actor].bones[0]);
    BattleGetModelBoneNumAndInitBones(&g_BattleModels[actor].numBones, skeleton, actor);
}

void BattleBoneSetParentMatrix(MATRIX* parent, BattleModelSub* bone) { bone->parentMatrix = parent; }

void BattleQueue1CameraInit(void) {
    s16 command = g_BattleActionQueue[g_BattleActionQueuePos].cameraId;
    u8 variant;

    if (command == CAM_SCRIPT_KEEP) {
        return;
    }
    g_BattleCameraScriptId = command;
    g_BattleCameraHeld = 0;
    g_BattleCameraPosStates[0].cursor = g_BattleCameraPosStates[1].cursor = g_BattleCameraPosStates[2].cursor =
        g_BattleCameraPosStates[3].cursor = g_BattleCameraTargetStates[0].cursor =
            g_BattleCameraTargetStates[1].cursor = g_BattleCameraTargetStates[2].cursor =
                g_BattleCameraTargetStates[3].cursor = 0xFF;
    BattleCameraResetCallbacks();
    if (g_BattleCameraVariant != CAMERA_VARIANT_RETURN) {
        variant = g_BattleRenderCounter & 3;
        if (variant != CAMERA_VARIANT_RETURN) {
            g_BattleCameraVariant = variant;
        }
    }
}

static void BattleUpdateCameraMatrix(BattleWorldView* view, MATRIX* camera, SVECTOR* cameraPos, SVECTOR* cameraTarget) {
    s32 flag;

    BattleLookAt(camera, cameraPos, cameraTarget, &g_BattleCameraUp);
    RotMatrixYXZ(&view->rot, &view->m);
    TransMatrix(&view->m, &view->u.v);
    MulMatrix2(camera, &view->m);
    SetRotMatrix(camera);
    SetTransMatrix(camera);
    RotTrans(&view->u.trans, (VECTOR*)&view->m.t, &flag);
    BattleUpdateMatrixWithScaleAndSetToGte(&view->m, &g_BattleWorldScale);
}

// Victory and game over music, followed by the sound effects of menus and actors.
static void BattlePlayLoadedMusic(void);

static void BattleLoadVictoryMusic(void) {
    if (!(g_BattleData.flags & EVENT_BATTLE_NO_VICTORY_MUSIC)) {
        SystemLoadFileBySector(DISC_FILE_SECTORS(ENEMY6_FAN2), BATTLE_MUSIC_BUFFER, BattlePlayLoadedMusic);
        BattleCdromReadChain();
        return;
    }
    g_BattleGameOverMusicPending = 0;
    g_BattleVictoryMusicPending = 0;
}

static void BattleLoadGameOverMusic(void) {
    SystemLoadFileBySector(DISC_FILE_SECTORS(ENEMY6_OVER2), BATTLE_MUSIC_BUFFER, BattlePlayLoadedMusic);
    BattleCdromReadChain();
}

static void BattlePlayLoadedMusic(void) {
    g_BattleGameOverMusicPending = 0;
    g_BattleVictoryMusicPending = 0;
    g_AkaoCmd.opcode = ((g_BattleData.flags & EVENT_BATTLE_NO_MUSIC_SAVE) || g_AkaoPrevBgmLanes[0].activeMask)
                           ? AKAO_PLAY_MUSIC
                           : AKAO_PLAY_MUSIC_SAVE_CURR;
    g_AkaoCmd.params[0] = (uintptr_t)BATTLE_MUSIC_BUFFER;
    AkaoExec();
}

void BattleResetSlot2Volume(void) {
    g_AkaoCmd.opcode = AKAO_SET_VOL_BALANCE_SLOT2;
    g_AkaoCmd.params[0] = AKAO_VOL_MAX;
    AkaoExec();
}

void BattleStopAllSounds(void) {
    BattleResetSlot2Volume();
    g_AkaoCmd.opcode = AKAO_STOP_ALL_SOUNDS;
    AkaoExec();
}

void BattleFadeOutMusic(void) {
    g_AkaoCmd.opcode = AKAO_VOL_SLIDE_FROM_CURR;
    g_AkaoCmd.params[0] = 300;
    g_AkaoCmd.params[1] = 0;
    AkaoExec();
}

// The sounds of the menu have a command of their own, so that they never
// disturb one that is being filled in for the battle.
void BattlePlayMenuSound(u16 soundId) {
    AkaoCmd* cmd = &g_BattleMenuSoundCmd;

    cmd->opcode = AKAO_PLAY_MENU_SOUND;
    cmd->params[0] = soundId;
    cmd->params[1] = soundId;
    AkaoDispatchCommand(cmd);
}

void BattlePlaySoundSlot3(u16 soundId) {
    g_AkaoCmd.opcode = AKAO_PLAY_SLOT3;
    g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
    g_AkaoCmd.params[1] = soundId;
    AkaoExec();
}

void BattlePlaySoundCentered(s32 soundId) {
    g_AkaoCmd.opcode = AKAO_PLAY_SOUND;
    g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
    g_AkaoCmd.params[1] = (u16)soundId;
    AkaoExec();
}

void BattlePlaySoundAtActor(s32 sound, s16 actor, s32 pan) {
    if (actor == -1) {
        g_AkaoCmd.params[0] = (u8)pan;
    } else {
        g_AkaoCmd.params[0] = (g_BattleModelScreenPos[actor].prevX / 5 * 2) & 0x7E;
    }
    g_AkaoCmd.opcode = AKAO_PLAY_SOUND;
    g_AkaoCmd.params[1] = (u16)sound;
    AkaoExec();
}

// Test actions: party member 1 uses five Limits in a row. unused
void BattleDebugFillQueue(void) {
    g_BattleActionQueue[0].type = QUEUE_ENTRY_ACTION;
    g_BattleActionQueue[1].type = QUEUE_ENTRY_ACTION;
    g_BattleActionQueue[2].type = QUEUE_ENTRY_ACTION;
    g_BattleActionQueue[3].type = QUEUE_ENTRY_ACTION;
    g_BattleActionQueue[4].type = QUEUE_ENTRY_ACTION;
    g_BattleActionQueue[5].type = QUEUE_ENTRY_ACTION;
    if (g_BattleActionQueue[0].actorSlot == 1) {
        g_BattleActionQueue[0].actorSlot = 1;
        g_BattleActionQueue[1].actorSlot = 1;
        g_BattleActionQueue[2].actorSlot = 1;
        g_BattleActionQueue[3].actorSlot = 1;
        g_BattleActionQueue[4].actorSlot = 1;
        g_BattleActionQueue[5].actorSlot = 1;
        g_BattleActionQueue[6].actorSlot = -1;
        g_BattleActionQueue[1].targetIndex = 2;
        g_BattleActionQueue[2].targetIndex = 4;
        g_BattleActionQueue[3].targetIndex = 6;
        g_BattleActionQueue[4].targetIndex = 8;
        g_BattleActionQueue[5].targetIndex = 10;
        g_BattleActionQueue[0].targetIndex = 0;
        g_BattleActionQueue[0].animId = ANIM_LIMITS;
        g_BattleActionQueue[1].animId = ANIM_LIMITS + 1;
        g_BattleActionQueue[2].animId = ANIM_LIMITS + 2;
        g_BattleActionQueue[3].animId = ANIM_LIMITS + 3;
        g_BattleActionQueue[4].animId = ANIM_LIMITS + 4;
        g_BattleActionQueue[5].animId = ANIM_END_SEQUENCE;
        g_BattleActionQueue[0].cmdIndex = CMD_LIMIT;
        g_BattleActionQueue[1].cmdIndex = CMD_LIMIT;
        g_BattleActionQueue[2].cmdIndex = CMD_LIMIT;
        g_BattleActionQueue[3].cmdIndex = CMD_LIMIT;
        g_BattleActionQueue[4].cmdIndex = CMD_LIMIT;
        g_BattleActionQueue[5].cmdIndex = CMD_LIMIT;
        g_BattleActionQueue[0].attackEffectId = 30;
        g_BattleActionQueue[1].attackEffectId = 30;
        g_BattleActionQueue[2].attackEffectId = 30;
        g_BattleActionQueue[3].attackEffectId = 30;
        g_BattleActionQueue[4].attackEffectId = 30;
        g_BattleActionQueue[5].attackEffectId = 30;
        g_BattleActionQueue[0].cameraId = 0;
        g_BattleActionQueue[1].cameraId = CAM_SCRIPT_KEEP;
        g_BattleActionQueue[2].cameraId = CAM_SCRIPT_KEEP;
        g_BattleActionQueue[3].cameraId = CAM_SCRIPT_KEEP;
        g_BattleActionQueue[4].cameraId = CAM_SCRIPT_KEEP;
        g_BattleActionQueue[5].cameraId = CAM_SCRIPT_KEEP;
        g_BattleImpacts[0].damage = 100;
        g_BattleImpacts[0].damageFlags = 0;
        g_BattleImpacts[0].impactSfxId = -1;
        g_BattleImpacts[0].impactEffectId = -1;
        g_BattleImpacts[1].damage = 200;
        g_BattleImpacts[1].damageFlags = 0;
        g_BattleImpacts[1].impactSfxId = -1;
        g_BattleImpacts[1].impactEffectId = -1;
        g_BattleImpacts[2].damage = 300;
        g_BattleImpacts[2].damageFlags = 0;
        g_BattleImpacts[2].impactSfxId = -1;
        g_BattleImpacts[2].impactEffectId = -1;
        g_BattleImpacts[3].damage = 400;
        g_BattleImpacts[3].damageFlags = 0;
        g_BattleImpacts[3].impactSfxId = -1;
        g_BattleImpacts[3].impactEffectId = -1;
        g_BattleImpacts[4].damage = 500;
        g_BattleImpacts[4].damageFlags = 0;
        g_BattleImpacts[4].impactSfxId = -1;
        g_BattleImpacts[4].impactEffectId = -1;
        g_BattleQueueTargets[0].targetSlot = 4;
        g_BattleQueueTargets[0].hurtAnimId = 1;
        g_BattleQueueTargets[0].impactIndex = 0;
        g_BattleQueueTargets[0].flags = 0;
        g_BattleQueueTargets[1].targetSlot = -1;
        g_BattleQueueTargets[2].targetSlot = 5;
        g_BattleQueueTargets[2].hurtAnimId = 1;
        g_BattleQueueTargets[2].impactIndex = 1;
        g_BattleQueueTargets[2].flags = 0;
        g_BattleQueueTargets[3].targetSlot = -1;
        g_BattleQueueTargets[4].targetSlot = 4;
        g_BattleQueueTargets[4].hurtAnimId = 1;
        g_BattleQueueTargets[4].impactIndex = 2;
        g_BattleQueueTargets[4].flags = 0;
        g_BattleQueueTargets[5].targetSlot = -1;
        g_BattleQueueTargets[6].targetSlot = 6;
        g_BattleQueueTargets[6].hurtAnimId = 1;
        g_BattleQueueTargets[6].impactIndex = 3;
        g_BattleQueueTargets[6].flags = 0;
        g_BattleQueueTargets[7].targetSlot = -1;
        g_BattleQueueTargets[8].targetSlot = 4;
        g_BattleQueueTargets[8].hurtAnimId = 1;
        g_BattleQueueTargets[8].impactIndex = 4;
        g_BattleQueueTargets[8].flags = 0;
        g_BattleQueueTargets[9].targetSlot = -1;
        g_BattleQueueTargets[10].targetSlot = 2;
        g_BattleQueueTargets[10].hurtAnimId = 0;
        g_BattleQueueTargets[10].impactIndex = 0;
        g_BattleQueueTargets[10].flags = 0;
        g_BattleQueueTargets[11].targetSlot = -1;
    }
}

// unused
static void BattleCheckPrimOverflow(void) {
    if (g_DbIndex == 0) {
        g_BattlePrimEnd0 = g_BattlePrim;
        if ((u8*)g_BattlePrim > BATTLE_PRIMS_1) {
            PadStop();
            ResetGraph(1);
            StopCallback();
            SystemError('b', 0);
        }
    } else {
        g_BattlePrimEnd1 = g_BattlePrim;
        if ((u8*)g_BattlePrim > BATTLE_PRIMS_END) {
            PadStop();
            ResetGraph(1);
            StopCallback();
            SystemError('b', 1);
        }
    }
}
