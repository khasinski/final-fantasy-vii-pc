//! PSYQ=3.6 CC1=2.6.3
#include "snova.h"
#include <libc.h>

// The fields that the timeline seeds in the slots of its child tasks. Each kind uses some of them.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR rotation; // angles, or a velocity for the spirals and the trail
    s16 pulseDuration;
    s16 variant; // the white flashes keep their duration here
    s16 scale;
    s16 duration;
    s16 pad1C[2];
} HOST_SLOT SuperNovaChild;

extern SuperNovaChild g_BattleEffectSlots[];
extern s32 g_BattleStage[];
extern u8 g_SuperNovaBuffer[];
extern u8* g_SuperNovaBanks[2];
extern SuperNovaStar* g_SuperNovaWork;
extern SuperNovaFragment* g_SuperNovaFlight;
extern s16 g_SuperNovaDepths[3];
extern s16 g_SuperNovaFlags[];
extern s16 g_SuperNovaEndState;
extern s16 g_MagicTargets;
extern s16 g_MagicCaster;
extern VECTOR g_SuperNovaStartScale;
extern VECTOR g_SuperNovaEndScale;
extern SVECTOR g_SuperNovaInnerSortRotation;
extern SVECTOR g_SuperNovaOuterSortRotation;

// Textures, by archive and position in it
extern u32* g_SuperNovaTim1_3;
extern u32* g_SuperNovaTim0_0;
extern u32* g_SuperNovaTim1_4;
extern u32* g_SuperNovaTim1_5;
extern u32* g_SuperNovaTim0_1;
extern u32* g_SuperNovaTim0_3;
extern u32* g_SuperNovaTim0_2;
extern u32* g_SuperNovaTim1_0;
extern u32* g_SuperNovaTim3_0;
extern u32* g_SuperNovaTim3_1;
extern u32* g_SuperNovaTim4_0;
extern u32* g_SuperNovaTim4_1;
extern u32* g_SuperNovaTim5_0;
extern u32* g_SuperNovaTim5_1;
extern u32* g_SuperNovaTim5_2;
extern u32* g_SuperNovaTim7_0;
extern u32* g_SuperNovaTim7_1;
extern u32* g_SuperNovaTim7_2;
extern u32* g_SuperNovaTim7_3;
extern u32* g_SuperNovaTim7_4;
extern u32* g_SuperNovaTim7_5;
extern u32* g_SuperNovaTim8_0;
extern u32* g_SuperNovaTim9_0; // archive 13 reuses it for its second texture
extern u32* g_SuperNovaTim9_1;
extern u32* g_SuperNovaTim9_2;
extern u32* g_SuperNovaTim9_3;
extern u32* g_SuperNovaTim9_4;
extern u32* g_SuperNovaTim13_0;
extern u32* g_SuperNovaTim14_0;
extern u32* g_SuperNovaTim14_1;
extern u32* g_SuperNovaTim14_2;
extern u32* g_SuperNovaTim15_0;

extern s32* g_SuperNovaGrowthMesh;
extern s32* g_SuperNovaSpiralMesh;
extern s32* g_SuperNovaShellMesh;
extern s32* g_SuperNovaSecondMesh;
extern s32* g_SuperNovaDetailMesh;
extern s32* g_SuperNovaBaseMesh;
extern s32* g_SuperNovaFragmentMesh0;
extern s32* g_SuperNovaFragmentMesh1;
extern s32* g_SuperNovaFragmentMesh2;
extern s32* g_SuperNovaFragmentFlashMesh;
extern s32* g_SuperNovaMorphMesh;
extern SVECTOR* g_SuperNovaMorphSource;
extern SVECTOR* g_SuperNovaMorphTarget;
extern s32* g_SuperNovaWaveMesh;
extern s32* g_SuperNovaRayMesh;
extern s32* g_SuperNovaSceneryMesh;
extern s32* g_SuperNovaObjectMesh0;
extern s32* g_SuperNovaObjectMesh1;
extern s32* g_SuperNovaShapeMesh;
extern s32* g_SuperNovaCoverMesh;
extern SVECTOR* g_SuperNovaKeyframe0;
extern SVECTOR* g_SuperNovaKeyframe1;
extern SVECTOR* g_SuperNovaKeyframe2;
extern SVECTOR* g_SuperNovaKeyframe3;
extern SVECTOR* g_SuperNovaKeyframe4;
extern SVECTOR* g_SuperNovaKeyframe5;
extern SVECTOR* g_SuperNovaKeyframe6;
extern SVECTOR* g_SuperNovaKeyframe7;
extern s32* g_SuperNovaCoreMesh;
extern s32* g_SuperNovaOrbInnerMesh;
extern s32* g_SuperNovaOrbOuterMesh;
extern s32* g_SuperNovaImpactMesh0;
extern s32* g_SuperNovaImpactMesh1;
extern s32* g_SuperNovaImpactMesh2;
extern s32* g_SuperNovaImpactMesh3;
extern s32* g_SuperNovaBurstMesh;
extern s32* g_SuperNovaInnerMesh;
extern s32* g_SuperNovaOuterMesh;
extern s32* g_SuperNovaBodyMesh;
extern s32* g_SuperNovaDebrisMesh0;
extern s32* g_SuperNovaDebrisMesh1;
extern s32* g_SuperNovaDebrisMesh2;
extern s32* g_SuperNovaSpinMesh;

extern SpriteAnim* g_SuperNovaRisingFrames;
extern SpriteAnim* g_SuperNovaStreakFrames;
extern SpriteAnim* g_SuperNovaPulseFrames0;
extern SpriteAnim* g_SuperNovaGlowFrames;
extern SpriteAnim* g_SuperNovaPulseFrames1;
extern SpriteAnim* g_SuperNovaBillboardFrames0;
extern SpriteAnim* g_SuperNovaBillboardFrames1;
extern SpriteAnim* g_SuperNovaTrailFrames;
extern SpriteAnim* g_SuperNovaLayerFrames;
extern SpriteAnim* g_SuperNovaPairFrames;
extern SpriteAnim* g_SuperNovaParticleFrames;

void MagicFadeFromWhite(void);
void MagicPulseWhite(void);
void MagicDrawSuperNovaStars(void);
void MagicDrawSuperNovaPulse(void);
void MagicSpawnSuperNovaGlows(void);
void MagicSpawnSuperNovaStreaks(void);
void MagicDrawSuperNovaSpin(void);
void MagicDrawSuperNovaPair(void);
void MagicDrawSuperNovaLayer(void);
void MagicSpawnSuperNovaDebris(void);
void MagicDrawSuperNovaCore(void);
void MagicDrawSuperNovaBody(void);
void MagicBreakSuperNovaOuter(void);
void MagicBreakSuperNovaInner(void);
void MagicDrawSuperNovaImpact(void);
void MagicDrawSuperNovaBurst(void);
void MagicDrawSuperNovaWave(void);
void MagicDrawSuperNovaOrb(void);
void MagicDrawSuperNovaShape(void);
void MagicDrawSuperNovaTrail(void);
void MagicDrawSuperNovaScenery(void);
void MagicDrawSuperNovaObject(void);
void MagicDrawSuperNovaBillboard(void);
void MagicDrawSuperNovaFastFlare(void);
void MagicDrawSuperNovaSlowFlare(void);
void MagicDrawSuperNovaRay(void);
void MagicDrawSuperNovaMorph(void);
void MagicDrawSuperNovaFragment(void);
void MagicDrawSuperNovaBase(void);
void MagicDrawSuperNovaDetail(void);
void MagicDrawSuperNovaComposite(void);
void MagicDrawSuperNovaFront(void);
void MagicBreakSuperNovaShell(void);
void MagicDrawSuperNovaSpiral(void);
void MagicDrawSuperNovaGrowth(void);
void MagicDrawSuperNovaRising(void);
void MagicDrawSuperNovaDistant(void);

#define EVENT_FILE_SNOVA0 29 // SNOVA0.LZS through SNOVA15.LZS follow the files of Disc 1
#define FACE_WORK 0x1D800    // the arrays for the breaking meshes lie at the end of a bank

#define SPAWN(task) child = &g_BattleEffectSlots[BattleEffectRegister(task)]
#define SET(vector, x, y, z)                                                                                           \
    (vector).vx = x;                                                                                                   \
    (vector).vy = y;                                                                                                   \
    (vector).vz = z
#define SOUND(op, sound) BattleAkaoCommand(op, AKAO_PAN_CENTER, sound)
#define REQUEST_SCENE(index, bank)                                                                                     \
    {                                                                                                                  \
        event = BattleEventQueuePush(BATTLE_EVENT_LOAD_FILE);                                                          \
        event->buffer = (u32*)g_SuperNovaBanks[bank];                                                               \
        event->u.file = EVENT_FILE_SNOVA0 + (index);                                                                   \
    }
#define PART(index) (void*)(scene + ((s32*)scene)[index])
#define UPLOAD(tim) BattleSetLoadTimToVram(tim, 0, 0, 0)
#define SET_FACE_WORK(bank)                                                                                            \
    {                                                                                                                  \
        u8* work = g_SuperNovaBuffer + (bank) * 0x20000 + FACE_WORK;                                                   \
        g_SuperNovaFaceOrder = (s16*)work;                                                                             \
        g_SuperNovaFaceAge = (s16*)(work + 0x400);                                                                     \
        g_SuperNovaFaceOffset = (SVECTOR*)(work + 0x800);                                                              \
        g_SuperNovaFaceVelocity = (SVECTOR*)(work + 0x1800);                                                           \
    }

// The attack clock. Each range subtracts the length of the one before it, so `frame` counts from the start of the
// current range. The archives are requested some frames before the CD wait that makes their parts available.
void MagicRunSuperNova(void) {
    SVECTOR pos;
    SVECTOR rotation;
    MATRIX matrix;
    SuperNovaChild* effect = CURRENT_EFFECT;
    SuperNovaChild* child;
    BattleEvent* event;
    s16 frame;
    s16 step;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    frame = effect->frame - 1;
    if (frame < 20) {
        if (frame == 1) {
            SOUND(AKAO_PLAY_SLOT2, 0x29);
        }
        if (frame == 0) {
            SET_FACE_WORK(1);
            g_BattleModels[g_MagicCaster].animControlFlags |= ANIM_CTRL_FADE_OUT;
            REQUEST_SCENE(0, 0);
        }
        if (frame == 1) {
            SET(pos, 0, 0, -32000);
            // The stage file holds byte offsets of its parts, with a transparency flag in the top bit.
            MagicStartSuperNovaSort((s32*)((u8*)g_BattleStage + (g_BattleStage[7] & 0x7FFFFFFF)), &pos);
        }
        if (frame == 10) {
            u8* scene;
            BattleWaitCdrom();
            scene = g_SuperNovaBanks[0];
            g_SuperNovaTim0_0 = PART(0);
            g_SuperNovaTim0_1 = PART(1);
            g_SuperNovaTim0_2 = PART(2);
            g_SuperNovaTim0_3 = PART(3);
            UPLOAD(g_SuperNovaTim0_0);
            UPLOAD(g_SuperNovaTim0_1);
            UPLOAD(g_SuperNovaTim0_2);
            UPLOAD(g_SuperNovaTim0_3);
            REQUEST_SCENE(1, 1);
        }
        if (frame == 19) {
            u8* scene;
            BattleWaitCdrom();
            scene = g_SuperNovaBanks[1];
            g_SuperNovaTim1_0 = PART(0);
            g_SuperNovaGrowthMesh = PART(1);
            g_SuperNovaSpiralMesh = PART(2);
            g_SuperNovaTim1_3 = PART(3);
            g_SuperNovaTim1_4 = PART(4);
            g_SuperNovaTim1_5 = PART(5);
            g_SuperNovaRisingFrames = PART(6);
            g_SuperNovaStreakFrames = PART(7);
            g_SuperNovaPulseFrames0 = PART(8);
            g_SuperNovaGlowFrames = PART(9);
            g_SuperNovaPulseFrames1 = PART(10);
            UPLOAD(g_SuperNovaTim1_0);
            UPLOAD(g_SuperNovaTim1_3);
            UPLOAD(g_SuperNovaTim1_4);
            UPLOAD(g_SuperNovaTim1_5);
            g_BattleStageHideFlags |= STAGE_HIDE_SCENE;
        }
    } else if ((frame -= 20) < 60) {
        if (frame == 0) {
            SOUND(AKAO_PLAY_SLOT2, 0x1F7);
            SOUND(AKAO_PLAY_SLOT1, 0x2A4);
            BattleEffectRegister(MagicBreakSuperNovaRings);
            MagicSeedSuperNovaSky();
            BattleEffectRegister(MagicDrawSuperNovaSky);
            g_SuperNovaSkyActive = 1;
            SPAWN(MagicDrawSuperNovaBackdrop);
            SET(child->pos, 0, 0, 0);
            SPAWN(MagicDrawSuperNovaDistant);
            SET(child->pos, 3000, 0, 3000);
            child->variant = 0;
            SPAWN(MagicDrawSuperNovaDistant);
            SET(child->pos, -2000, 0, -2000);
            child->variant = 1;
        }
    } else if ((frame -= 60) < 20) {
        if (frame == 19) {
            for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                g_BattleModels[i].specialFlags |= BATTLE_MODEL_INACTIVE;
            }
        }
    } else if ((frame -= 20) < 60) {
        if (frame == 10) {
            SOUND(AKAO_PLAY_SLOT2, 0x2D4);
            SPAWN(MagicDrawSuperNovaRising);
            SET(child->pos, 0, 400, 4000);
        }
    } else if ((frame -= 60) < 75) {
        if (frame == 0) {
            SOUND(AKAO_PLAY_SLOT2, 0x2A8);
            SPAWN(MagicSpawnSuperNovaStreaks);
            child->variant = 0;
        }
        if (frame == 50) {
            SPAWN(MagicSpawnSuperNovaGlows);
            child->variant = 0;
        }
    } else if ((frame -= 75) < 90) {
        if (frame == 0) {
            SOUND(AKAO_PLAY_SLOT1, 0x132);
            SPAWN(MagicDrawSuperNovaPulse);
            SET(child->pos, -700, -400, 4000);
            child->variant = 0;
            child->pulseDuration = 30;
        }
        if (frame == 30) {
            SPAWN(MagicDrawSuperNovaPulse);
            SET(child->pos, 0, 100, 4000);
            child->variant = 1;
            child->pulseDuration = 30;
        }
        if (frame == 0) {
            SPAWN(MagicDrawSuperNovaSpiral);
            SET(child->pos, 0, -5000, -10000);
            SET(child->rotation, -1, 27, -54);
            SET(g_SuperNovaStartScale, 4096, 4096, 0);
            SET(g_SuperNovaEndScale, 4096, 4096, 4096);
            child->duration = 90;
        }
    } else if ((frame -= 90) < 135) {
        if (frame == 0) {
            SOUND(AKAO_PLAY_SLOT0, 0x28C);
        }
        if (frame == 15) {
            SOUND(AKAO_PLAY_SLOT2, 0x132);
        }
        if (frame == 115) {
            SOUND(AKAO_PLAY_SLOT2, 0x130);
        }
        if (frame == 0) {
            SPAWN(MagicDrawSuperNovaGrowth);
            SET(child->pos, 0, 0, -20000);
            SET(child->rotation, 0, 0, 2048);
            SPAWN(MagicDrawSuperNovaSpiral);
            SET(child->pos, -150, -2550, -14900);
            SET(child->rotation, -1, 27, -54);
            SET(g_SuperNovaStartScale, 4096, 4096, 4096);
            SET(g_SuperNovaEndScale, 0, 0, 0);
            child->duration = 90;
        }
        if (frame == 115) {
            g_BattleEffectSlots[BattleEffectRegister(MagicPulseWhite)].variant = 60;
        }
    } else if ((frame -= 135) < 20) {
        if (frame == 0) {
            REQUEST_SCENE(2, 0);
        }
        if (frame == 9) {
            u8* scene;
            BattleWaitCdrom();
            scene = g_SuperNovaBanks[0];
            g_SuperNovaSpiralMesh = PART(0);
            g_SuperNovaShellMesh = PART(1);
            g_SuperNovaSecondMesh = PART(2);
            g_SuperNovaDetailMesh = PART(3);
            g_SuperNovaBaseMesh = PART(4);
            g_SuperNovaFragmentMesh0 = PART(5);
            g_SuperNovaFragmentMesh1 = PART(6);
            g_SuperNovaFragmentMesh2 = PART(7);
            g_SuperNovaFragmentFlashMesh = PART(8);
            g_SuperNovaMorphMesh = PART(9);
            g_SuperNovaMorphSource = PART(10);
            g_SuperNovaMorphTarget = PART(11);
            g_SuperNovaRayMesh = PART(12);
            g_SuperNovaWaveMesh = PART(13);
        }
        if (frame == 10) {
            REQUEST_SCENE(3, 1);
        }
        if (frame == 19) {
            u8* scene;
            BattleWaitCdrom();
            scene = g_SuperNovaBanks[1];
            g_SuperNovaTim3_0 = PART(0);
            g_SuperNovaTim3_1 = PART(1);
            UPLOAD(g_SuperNovaTim3_0);
            UPLOAD(g_SuperNovaTim3_1);
        }
    } else if ((frame -= 20) < 85) {
        if (frame == 0) {
            SOUND(AKAO_PLAY_SLOT1, 0x75);
        }
        if (frame == 30) {
            SOUND(AKAO_PLAY_SLOT2, 0x1B5);
        }
        if (frame == 50) {
            SOUND(AKAO_PLAY_SLOT2, 0x291);
        }
        if (frame == 0) {
            SET_FACE_WORK(0);
            SPAWN(MagicBreakSuperNovaShell);
            SET(child->pos, 0, 0, 0);
            SET(pos, 0, 0, 10000);
            MagicStartSuperNovaSort(g_SuperNovaShellMesh, &pos);
            SPAWN(MagicDrawSuperNovaSpiral);
            SET(child->pos, 0, 0, 12000);
            SET(child->rotation, 0, 0, -240);
            child->duration = 85;
            SET(g_SuperNovaStartScale, 0x3F00, 0x3F00, 0x3F00);
            SET(g_SuperNovaEndScale, 0, 0, 0);
        }
        if (frame == 20) {
            SPAWN(MagicDrawSuperNovaFront);
            SET(child->pos, 500, 200, 4000);
            child->variant = 0;
        }
        if (frame == 50) {
            SPAWN(MagicDrawSuperNovaSlowFlare);
            SET(child->pos, 0, 0, 0);
            child->scale = 0x3000;
        }
        if (frame == 65) {
            REQUEST_SCENE(4, 1);
        }
        if (frame == 84) {
            u8* scene;
            BattleWaitCdrom();
            scene = g_SuperNovaBanks[1];
            g_SuperNovaTim4_0 = PART(0);
            g_SuperNovaTim4_1 = PART(1);
            UPLOAD(g_SuperNovaTim4_0);
            UPLOAD(g_SuperNovaTim4_1);
        }
    } else if ((frame -= 85) < 50) {
        if (frame == 0) {
            SOUND(AKAO_PLAY_SLOT2, 0x6F);
            SPAWN(MagicDrawSuperNovaComposite);
            SET(child->pos, 0, 0, 0);
            SPAWN(MagicDrawSuperNovaFront);
            SET(child->pos, 500, 200, 4000);
            child->variant = 1;
        }
        if (frame == 30) {
            REQUEST_SCENE(5, 1);
        }
        if (frame == 49) {
            u8* scene;
            BattleWaitCdrom();
            scene = g_SuperNovaBanks[1];
            g_SuperNovaTim5_0 = PART(0);
            g_SuperNovaTim5_1 = PART(1);
            g_SuperNovaTim5_2 = PART(2);
            UPLOAD(g_SuperNovaTim5_0);
            UPLOAD(g_SuperNovaTim5_1);
        }
    } else if ((frame -= 50) < 95) {
        if (frame == 40) {
            SOUND(AKAO_PLAY_SLOT2, 0x1B5);
        }
        if (frame == 70 || frame == 75 || frame == 80) {
            SOUND(AKAO_PLAY_SLOT2, 0xFA);
        }
        if (frame == 0) {
            SPAWN(MagicDrawSuperNovaDetail);
            SET(child->pos, 0, 0, 0);
            SET(rotation, 0, 0, 256);
            RotMatrix(&rotation, &matrix);
            SPAWN(MagicDrawSuperNovaBase);
            SET(pos, 2000, 0, 0);
            ApplyMatrixSV(&matrix, &pos, &pos);
            SET(child->pos, pos.vx, pos.vy, pos.vz + 2000);
            for (i = 0; i < 32; i++) {
                SPAWN(MagicDrawSuperNovaFragment);
                child->pos.vx = i * 130 - 580;
                child->pos.vy = rand() % 500 * 2 - 500;
                child->pos.vz = rand() % 2500 * 2 + 1000;
                child->rotation.vx = rand() % 1024;
                child->rotation.vy = rand() % 1024;
                child->rotation.vz = rand() % 1024;
                ApplyMatrixSV(&matrix, &child->pos, &child->pos);
                child->variant = rand() % 3;
                child->duration = ((i * 3) >> 1) + 45;
            }
            SPAWN(MagicDrawSuperNovaSpiral);
            g_SuperNovaFlight = (SuperNovaFragment*)child;
            SET(child->pos, -16492, 0, -4461);
            ApplyMatrixSV(&matrix, &child->pos, &child->pos);
            SET(child->rotation, 25600, 0, 16000);
            ApplyMatrixSV(&matrix, &child->rotation, &child->rotation);
            child->rotation.vx = (child->rotation.vx - child->pos.vx) / 95;
            child->rotation.vy = (child->rotation.vy - child->pos.vy) / 95;
            child->rotation.vz = (child->rotation.vz - child->pos.vz) / 95;
            child->duration = 95;
            SET(g_SuperNovaStartScale, 0x4F00, 0x4F00, 0x7E00);
            SET(g_SuperNovaEndScale, 0x4F00, 0x4F00, 0x7E00);
        }
        if (frame == 94) {
            UPLOAD(g_SuperNovaTim5_2);
        }
    } else if ((frame -= 95) < 140) {
        if (frame == 0) {
            SOUND(AKAO_PLAY_SLOT2, 0x117);
            SOUND(AKAO_PLAY_SLOT1, 0x73);
        }
        if (frame == 70) {
            SOUND(AKAO_PLAY_SLOT0, 0xA3);
        }
        if (frame == 100) {
            SOUND(AKAO_PLAY_SLOT2, 0x82);
        }
        if (frame == 0) {
            SPAWN(MagicDrawSuperNovaMorph);
            SET(child->pos, 0, 0, 0);
            SPAWN(MagicDrawSuperNovaSpiral);
            SET(child->pos, 0, 0, 25000);
            SET(child->rotation, 0, 0, -357);
            child->duration = 100;
            SET(g_SuperNovaStartScale, 4096, 4096, 8192);
            SET(g_SuperNovaEndScale, 4096, 4096, 8192);
        }
        if (frame == 5) {
            SPAWN(MagicDrawSuperNovaFront);
            SET(child->pos, 500, 200, 4000);
            child->variant = 2;
        }
        if (frame >= 100 && frame < 130) {
            SPAWN(MagicDrawSuperNovaRay);
            SET(child->pos, 0, 0, 0);
            child->rotation.vx = 512 - rand() % 1024;
            child->rotation.vy = 0;
            child->rotation.vz = rand() % 4096;
            child->scale = rand() % 7936 + 24576;
        }
        if (frame == 120) {
            SPAWN(MagicDrawSuperNovaFastFlare);
            SET(child->pos, 0, 0, 0);
            child->scale = 0x7F00;
        }
        if (frame == 139) {
            g_BattleEffectSlots[BattleEffectRegister(MagicFadeFromWhite)].variant = 40;
        }
    } else if ((frame -= 140) < 20) {
        if (frame == 0) {
            REQUEST_SCENE(6, 0);
        }
        if (frame == 10) {
            u8* scene;
            BattleWaitCdrom();
            scene = g_SuperNovaBanks[0];
            g_SuperNovaSpiralMesh = PART(0);
            g_SuperNovaSceneryMesh = PART(1);
            g_SuperNovaObjectMesh0 = PART(2);
            g_SuperNovaObjectMesh1 = PART(3);
            g_SuperNovaBillboardFrames0 = PART(4);
            g_SuperNovaBillboardFrames1 = PART(5);
            g_SuperNovaTrailFrames = PART(6);
            REQUEST_SCENE(7, 1);
        }
        if (frame == 19) {
            u8* scene;
            BattleWaitCdrom();
            scene = g_SuperNovaBanks[1];
            g_SuperNovaTim7_0 = PART(0);
            g_SuperNovaTim7_1 = PART(1);
            g_SuperNovaTim7_2 = PART(2);
            g_SuperNovaTim7_3 = PART(3);
            g_SuperNovaTim7_4 = PART(4);
            g_SuperNovaTim7_5 = PART(5);
            UPLOAD(g_SuperNovaTim7_0);
            UPLOAD(g_SuperNovaTim7_1);
            UPLOAD(g_SuperNovaTim7_2);
            UPLOAD(g_SuperNovaTim7_3);
            UPLOAD(g_SuperNovaTim7_4);
            UPLOAD(g_SuperNovaTim7_5);
        }
    } else if ((frame -= 20) < 120) {
        if (frame == 0) {
            SOUND(AKAO_PLAY_SLOT2, 0x23C);
        }
        if (frame == 90) {
            SOUND(AKAO_PLAY_SLOT2, 0x189);
        }
        if (frame == 0) {
            SPAWN(MagicDrawSuperNovaBillboard);
            SET(child->pos, 0, 0, 0);
            child->scale = 0x3000;
            child->variant = 0;
            SPAWN(MagicDrawSuperNovaBillboard);
            SET(child->pos, 1500, 600, 2000);
            child->scale = 0x2000;
            child->variant = 1;
            SPAWN(MagicDrawSuperNovaObject);
            SET(child->pos, -1800, 0, 8000);
            child->scale = 0x4000;
            child->variant = 0;
            SPAWN(MagicDrawSuperNovaObject);
            SET(child->pos, 1800, -600, 12000);
            child->scale = 0x4000;
            child->variant = 1;
            SPAWN(MagicDrawSuperNovaScenery);
            SET(child->pos, -200, 400, 15000);
            SPAWN(MagicDrawSuperNovaSpiral);
            SET(child->pos, 400, 800, 20000);
            SET(child->rotation, -5, -10, -344);
            child->duration = 60;
            SET(g_SuperNovaStartScale, 0x3000, 0x3000, 0x6000);
            SET(g_SuperNovaEndScale, 0, 0, 0);
        }
        if (frame == 2) {
            REQUEST_SCENE(8, 1);
        }
        if (frame == 90) {
            SPAWN(MagicDrawSuperNovaTrail);
            SET(child->pos, 0, 0, 0);
            SET(child->rotation, 300, -300, -300);
            SPAWN(MagicFadeFromWhite);
            child->variant = 20;
        }
        if (frame == 119) {
            u8* scene;
            BattleWaitCdrom();
            scene = g_SuperNovaBanks[1];
            g_SuperNovaTim8_0 = PART(0);
            g_SuperNovaShapeMesh = PART(1);
            g_SuperNovaKeyframe0 = PART(2);
            g_SuperNovaKeyframe1 = PART(3);
            g_SuperNovaKeyframe2 = PART(4);
            g_SuperNovaKeyframe3 = PART(5);
            g_SuperNovaKeyframe4 = PART(6);
            g_SuperNovaKeyframe5 = PART(7);
            g_SuperNovaKeyframe6 = PART(8);
            g_SuperNovaKeyframe7 = PART(9);
            g_SuperNovaCoverMesh = PART(10);
            UPLOAD(g_SuperNovaTim8_0);
        }
    } else if ((frame -= 120) < 22) {
        if (frame == 0) {
            SOUND(AKAO_PLAY_SLOT2, 0x17F);
            SPAWN(MagicDrawSuperNovaShape);
            SET(child->pos, 0, 0, 0);
        }
        if (frame == 2) {
            REQUEST_SCENE(9, 0);
        }
        if (frame == 16) {
            u8* scene;
            BattleWaitCdrom();
            scene = g_SuperNovaBanks[0];
            g_SuperNovaTim9_0 = PART(0);
            g_SuperNovaTim9_1 = PART(1);
            g_SuperNovaTim9_2 = PART(2);
            g_SuperNovaTim9_3 = PART(3);
            g_SuperNovaTim9_4 = PART(4);
            REQUEST_SCENE(10, 1);
        }
        if (frame == 21) {
            u8* scene;
            BattleWaitCdrom();
            scene = g_SuperNovaBanks[1];
            g_SuperNovaCoreMesh = PART(0);
            g_SuperNovaOrbInnerMesh = PART(1);
            g_SuperNovaOrbOuterMesh = PART(2);
            g_SuperNovaImpactMesh0 = PART(3);
            g_SuperNovaImpactMesh1 = PART(4);
            g_SuperNovaImpactMesh2 = PART(5);
            g_SuperNovaImpactMesh3 = PART(6);
            g_SuperNovaWaveMesh = PART(7);
            g_SuperNovaBurstMesh = PART(8);
            UPLOAD(g_SuperNovaTim9_0);
            UPLOAD(g_SuperNovaTim9_1);
            UPLOAD(g_SuperNovaTim9_2);
            UPLOAD(g_SuperNovaTim9_3);
            UPLOAD(g_SuperNovaTim9_4);
        }
    } else if ((frame -= 22) < 365) {
        if (frame == 8) {
            SOUND(AKAO_PLAY_SLOT2, 0x182);
        }
        if (frame == 0) {
            SET_FACE_WORK(1);
            SPAWN(MagicDrawSuperNovaOrb);
            SET(child->pos, 0, 0, 0);
            child->scale = 512;
        }
        if (frame == 8) {
            SPAWN(MagicDrawSuperNovaWave);
            SET(child->pos, 0, 0, 0);
            REQUEST_SCENE(11, 0);
        }
        if (frame == 10) {
            SPAWN(MagicDrawSuperNovaBurst);
            SET(child->pos, 0, 0, 0);
        }
        if (frame == 18) {
            u8* scene;
            SPAWN(MagicDrawSuperNovaImpact);
            SET(child->pos, 0, 0, 0);
            BattleWaitCdrom();
            scene = g_SuperNovaBanks[0];
            g_SuperNovaInnerMesh = PART(0);
            g_SuperNovaOuterMesh = PART(1);
            g_SuperNovaBodyMesh = PART(2);
        }
        if (frame == 65) {
            SPAWN(MagicDrawSuperNovaFront);
            SET(child->pos, 500, 200, 4000);
            child->variant = 3;
            SPAWN(MagicBreakSuperNovaInner);
            SET(child->pos, 0, 0, 900);
            SET(pos, 0, 0, 32000);
            RotMatrix(&g_SuperNovaInnerSortRotation, &matrix);
            ApplyMatrixSV(&matrix, &pos, &pos);
            MagicStartSuperNovaSort(g_SuperNovaInnerMesh, &pos);
        }
        if (frame == 155) {
            SPAWN(MagicDrawSuperNovaFront);
            SET(child->pos, 500, 200, 4000);
            child->variant = 4;
            SPAWN(MagicBreakSuperNovaOuter);
            SET(child->pos, 0, 0, 1650);
            SET(pos, 0, 0, -32000);
            RotMatrix(&g_SuperNovaOuterSortRotation, &matrix);
            ApplyMatrixSV(&matrix, &pos, &pos);
            MagicStartSuperNovaSort(g_SuperNovaOuterMesh, &pos);
        }
        if (frame == 245) {
            SPAWN(MagicDrawSuperNovaBody);
            SET(child->pos, 0, 0, 3500);
        }
        if (frame == 345) {
            g_BattleEffectSlots[BattleEffectRegister(MagicPulseWhite)].variant = 60;
        }
    } else if ((frame -= 365) < 20) {
        if (frame == 0) {
            REQUEST_SCENE(12, 0);
            for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                g_BattleModels[i].specialFlags = g_SuperNovaFlags[i];
                g_BattleModels[i].animControlFlags |= ANIM_CTRL_FADE_IN;
            }
            g_SuperNovaSkyActive = 0;
        }
        if (frame == 10) {
            u8* scene;
            BattleWaitCdrom();
            scene = g_SuperNovaBanks[0];
            g_SuperNovaCoreMesh = PART(0);
            g_SuperNovaDebrisMesh0 = PART(1);
            g_SuperNovaDebrisMesh1 = PART(2);
            g_SuperNovaDebrisMesh2 = PART(3);
            g_SuperNovaLayerFrames = PART(4);
            g_SuperNovaPairFrames = PART(5);
            g_SuperNovaSpinMesh = PART(6);
            g_SuperNovaParticleFrames = PART(7);
            REQUEST_SCENE(13, 1);
        }
        if (frame == 19) {
            u8* scene;
            BattleWaitCdrom();
            scene = g_SuperNovaBanks[1];
            g_SuperNovaTim13_0 = PART(0);
            g_SuperNovaTim9_0 = PART(1);
            UPLOAD(g_SuperNovaTim13_0);
            UPLOAD(g_SuperNovaTim9_0);
        }
    } else if ((frame -= 20) < 240) {
        if (frame == 0) {
            SOUND(AKAO_PLAY_SLOT1, 0);
            SPAWN(MagicDrawSuperNovaCore);
            SET(child->pos, 0, -4000, -8000);
            child->scale = 0x2000;
            BattleEffectRegister(MagicSpawnSuperNovaDebris);
        }
        if (frame >= 140) {
            step = frame - 140;
            if (step == 0) {
                for (i = 0; i < 3; i++) {
                    g_SuperNovaDepths[i] = g_BattleModels[i].rootTrans.vz;
                }
            }
            for (i = 0; i < 3; i++) {
                if ((frame + i) & 1) {
                    g_BattleModels[i].rootTrans.vz = g_SuperNovaDepths[i] + 10 + step * 5;
                } else {
                    g_BattleModels[i].rootTrans.vz = g_SuperNovaDepths[i] - 10 + step * 5;
                }
            }
            if (frame == 239) {
                for (i = 0; i < 3; i++) {
                    g_BattleModels[i].rootTrans.vz = g_SuperNovaDepths[i];
                }
            }
        }
        if (frame == 220) {
            g_BattleEffectSlots[BattleEffectRegister(MagicPulseWhite)].variant = 50;
        }
    } else if ((frame -= 240) < 10) {
        if (frame == 0) {
            REQUEST_SCENE(14, 1);
        }
        if (frame == 9) {
            u8* scene;
            BattleWaitCdrom();
            scene = g_SuperNovaBanks[1];
            g_SuperNovaTim14_0 = PART(0);
            g_SuperNovaTim14_1 = PART(1);
            g_SuperNovaTim14_2 = PART(2);
            UPLOAD(g_SuperNovaTim14_0);
            UPLOAD(g_SuperNovaTim14_1);
            UPLOAD(g_SuperNovaTim14_2);
            for (i = 0; i < 256; i++) {
                g_SuperNovaWork[i].active = 0;
            }
        }
    } else if ((frame -= 10) < 70) {
        if (frame == 0) {
            SOUND(AKAO_PLAY_SLOT2, 0x2AE);
            SOUND(AKAO_PLAY_SLOT1, 0x2B0);
            BattleEffectRegister(MagicDrawSuperNovaLayer);
            BattleEffectRegister(MagicDrawSuperNovaPair);
            BattleEffectRegister(MagicDrawSuperNovaSpin);
            BattleEffectRegister(MagicDrawSuperNovaStars);
            g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
            BattleStartStageFade(4096, 1);
        }
        if (frame == 30) {
            for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                if ((g_MagicTargets >> i) & 1) {
                    BattleQueueTargetImpact(i);
                }
            }
        }
        if (frame == 60) {
            REQUEST_SCENE(15, 1);
        }
        if (frame == 69) {
            u8* scene;
            BattleWaitCdrom();
            scene = g_SuperNovaBanks[1];
            g_SuperNovaTim15_0 = PART(0);
            UPLOAD(g_SuperNovaTim15_0);
            g_SuperNovaEndState = 1;
        }
    }
    effect->frame++;
    if (g_SuperNovaEndState) {
        BattleStartStageFade(0, 30);
        g_BattleMenuLocked = 0;
        g_BattleStageHideFlags &= ~STAGE_HIDE_SCENE;
        effect->startFrame = EFFECT_DONE;
    }
}
