//! PSYQ=3.3 CC1=2.6.3
#include "phoenix.h"
#include "phoenix_work.h"

#define CAMERA_BONE 10 // of the bird: the camera follows it

// The parts of the summon, in frames. MagicUpdateSequence walks through them; what a part starts may outlast it.
#define PICTURE_FRAMES 10 // the ground is drawn into its texture
#define BALL_FRAMES 45    // the ball falls, then waves run over the ground
#define PILLAR_FRAMES 20
#define RISE_FRAMES 20   // the bird begins to rise
#define FOLLOW_FRAMES 25 // the camera follows the bird in the first 15
#define BURST_FRAMES 10
#define RING_FRAMES 20
#define TUNNEL_FRAMES 20
#define LEAVE_FRAMES 45 // the tunnel fades at their end

extern SVECTOR g_MagicGroundCenter; // vy: how far above it the picture is taken
extern RECT g_MagicGroundRect;
extern SVECTOR g_MagicCameraOffsets[2]; // from CAMERA_BONE: of the target and of the eye
extern MagicWork* g_MagicWork;

// Runs the summon. Most parts only start their tasks, in their first frame.
void MagicUpdateSequence(void) {
    MagicPhoenixEffect* effect = CURRENT_EFFECT;
    MagicPhoenixEffect* added;
    BattleEvent* event;
    s32 frame;
    s32 i;

    CompMatrix(&g_BattleWorldView.m, &g_MagicLocal, &g_MagicView);
    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame < PICTURE_FRAMES) {
            if (frame == 0) {
                g_MagicGroundCenter.vy = ReadGeomScreen() * 24;
                MagicRenderGround(&g_MagicGroundCenter, &g_MagicGroundRect);
                MagicBuildGround();
            }
        } else if ((frame -= PICTURE_FRAMES) < BALL_FRAMES) {
            if (frame == 0) {
                added = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBall)];
                added->pos.vx = 0;
                added->pos.vy = -3125;
                added->pos.vz = 0;
                added->velocity.vx = 0;
                added->velocity.vy = 156;
                added->velocity.vz = 0;
                added->scale = 0x1000; // not read, MagicDrawBall has a size of its own
                BattleEffectRegister(MagicDrawGround);
                BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x1F1, 0x1F2, 0x1F3);
            }
        } else if ((frame -= BALL_FRAMES) < PILLAR_FRAMES) {
            if (frame == 0) {
                BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x1F4, 0x1F5, 0x1F6);
            }
            if (frame == 0) {
                added = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPillar)];
                added->pos.vx = 0;
                added->pos.vy = 0;
                added->pos.vz = 0;
            }
            if (frame == PILLAR_FRAMES - 1) {
                event = BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_START);
                event->pos.vx = g_MagicLocal.t[0];
                event->pos.vy = -1000;
                event->pos.vz = g_MagicLocal.t[2];
                event->u.rotY = g_MagicPlaceAngle.vy ^ 0x800;
            }
        } else if ((frame -= PILLAR_FRAMES) < RISE_FRAMES) {
            if (frame == 0) {
                BattleEffectRegister(MagicAddEmbers);
                BattleEffectRegister(MagicAddBeams);
                BattleEffectRegister(MagicRaiseModel);
                BattleEffectRegister(MagicDrawHalo);
            }
        } else if ((frame -= RISE_FRAMES) < FOLLOW_FRAMES) {
            if (frame < 15) {
                // The camera moves along with the bird, on the side of the targets, and looks back at it.
                BattleComputeRelativeMatrix(&g_BattleWorldView.m,
                                            &g_BattleModels[EFFECT_MODEL_SLOT].bones[CAMERA_BONE].m,
                                            &g_MagicWork->matrix);
                SetRotMatrix(&g_MagicLocal);
                SetTransMatrix(&g_MagicWork->matrix);
                RotTrans(&g_MagicCameraOffsets[0], &g_MagicWork->world, &g_MagicWork->flag);
                g_BattleCameraTarget.vx = g_MagicWork->world.vx;
                g_BattleCameraTarget.vy = g_MagicWork->world.vy;
                g_BattleCameraTarget.vz = g_MagicWork->world.vz;
                RotTrans(&g_MagicCameraOffsets[1], &g_MagicWork->world, &g_MagicWork->flag);
                g_BattleCameraPos.vx = g_MagicWork->world.vx;
                g_BattleCameraPos.vy = g_MagicWork->world.vy;
                g_BattleCameraPos.vz = g_MagicWork->world.vz;
            }
        } else if ((frame -= FOLLOW_FRAMES) < BURST_FRAMES) {
            if (frame == 0) {
                BattleEffectRegister(MagicDrawBurst);
                for (i = 0; i < BURST_SPARKS; i++) {
                    g_MagicBurst[i].pos.vx = 0;
                    g_MagicBurst[i].pos.vy = -2000;
                    g_MagicBurst[i].pos.vz = 0;
                    g_MagicBurst[i].scale = rand() % 1024 + 512;
                    g_MagicWork->point.vx = rand() & 0x1FF;
                    g_MagicWork->point.vy = 0;
                    g_MagicWork->point.vz = rand() % 4096;
                    RotMatrixYXZ(&g_MagicWork->point, &g_MagicWork->matrix);
                    g_MagicWork->point.vx = 0;
                    g_MagicWork->point.vy = -(rand() % 200 + 300);
                    g_MagicWork->point.vz = 0;
                    ApplyMatrixSV(&g_MagicWork->matrix, &g_MagicWork->point, &g_MagicBurst[i].velocity);
                }
            }
        } else if ((frame -= BURST_FRAMES) < RING_FRAMES) {
            if (frame == 0) {
                added = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRainbowRing)];
                added->pos.vx = 0;
                added->pos.vy = -3000;
                added->pos.vz = 0;
            }
        } else if ((frame -= RING_FRAMES) < TUNNEL_FRAMES) {
            if (frame == 0) {
                BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x1F7, 0x1F8, 0x1F9);
                added = &g_BattleEffectSlots[BattleEffectRegister(MagicAddRays)];
                added->pos.vx = 0;
                added->pos.vy = -3000;
                added->pos.vz = -1000;
                added = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawTunnel)];
                added->pos.vx = 0;
                added->pos.vy = -3000;
                added->pos.vz = 14000;
                // The place of the outer cylinder
                added->velocity.vx = 0;
                added->velocity.vy = -3000;
                added->velocity.vz = -7000;
                BattleEffectRegister(MagicAddLights);
            }
        } else if ((frame -= TUNNEL_FRAMES) < LEAVE_FRAMES) {
            if (frame == 43) {
                BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_END);
            }
        } else {
            for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                if ((g_MagicTargets >> i) & 1) {
                    BattleQueueTargetImpact(i);
                }
            }
            g_BattleStageHideFlags = 0;
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
}
