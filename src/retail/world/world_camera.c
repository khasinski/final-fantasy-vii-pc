//! PSYQ=3.3 CC1=2.6.3
#include "world_actor.h"
#include "world_camera.h"
#include "world_movement.h"
#include "world_render.h"
#include "world_sound.h"
#include "world_state.h"
#include "world_terrain.h"
#include <inline_o.h>

#define RISE_MAX 256

void WorldSetPlayerDirection(s16 direction) {
    g_WorldPlayerDirection = direction - HALF_TURN + g_WorldCameraTargetAngle;
}

s32 WorldInputHasNoDelay(void) { return !g_WorldInputDelay; }

// The middle of the screen, the distances of the screen and the camera, and the fog follow the height of the vehicle
void WorldUpdateCameraAndFog(void) {
    s32 level;

    if (g_WorldCameraPreviousView == VIEW_HIGH) {
        level = 120 - ((g_WorldRise * 30) >> 8);
    } else {
        level = 160 - ((g_WorldRise * 70) >> 8);
    }
    g_WorldScreenShift = level;
    g_WorldScreenDistance = 400 - ((g_WorldRise * 200) >> 8);
    g_WorldCameraDistance = 10000 - ((g_WorldRise * 6000) >> 8);
    g_WorldFogDistance = 5000 - ((g_WorldRise * 2500) >> 8);
}

s32 WorldGetFogDistance(void) { return g_WorldFogDistance; }

// Moves the vehicle and the camera while it takes off or lands. Returns the pitch of the camera
s16 WorldUpdateCameraTransition(void) {
    VECTOR position;
    VECTOR previous;
    s32 step;
    s32 rate;
    s32 ground;
    s32 target;
    s32 view;
    s32 pitch;
    s32 distance;
    s32 nextPitch;
    s32 nextDistance;

    if (g_WorldBoarding != 0) {
        if (g_WorldRiseSpeed == 0) {
            if (g_WorldBoarding > 0) {
                WorldSetCamView(VIEW_AIRSHIP);
                g_WorldFlightCeiling =
                    WorldGetModelIdFromPcEntity() == MODEL_HIGHWIND ? HIGHWIND_CEILING : OVERWORLD_CEILING;
            }
            g_WorldBoardingAngle = g_WorldCameraTargetAngle;
            if (g_WorldCameraTargetAngle >= HALF_TURN) {
                g_WorldBoardingAngle = g_WorldCameraTargetAngle - FULL_TURN;
            }
        }
        if (g_WorldRise < RISE_MAX / 2) {
            step = g_WorldRiseSpeed + g_WorldFrameSteps;
        } else {
            rate = g_WorldFrameSteps;
            step = g_WorldRiseSpeed - rate;
        }
        g_WorldRiseSpeed = step;
        if (g_WorldRiseSpeed != 0) {
            g_WorldRise += g_WorldRiseSpeed;
            if (g_WorldRise < 0) {
                g_WorldRise = 0;
            } else if (g_WorldRise > RISE_MAX) {
                g_WorldRise = RISE_MAX;
            }
            WorldUpdateCameraAndFog();
            WorldGetPosFromPcEntity(&position);
            WorldGetPos2FromPcEntity(&previous);
            ground = WorldGetPcEntityOriginalY();
            if (g_WorldBoarding > 0) {
                target = g_WorldFlightCeiling;
            } else {
                target = previous.vy;
            }
            target = ((target - ground) * g_WorldRise) >> 8;
            WorldPlayerSetY(ground + target);
            if ((u32)g_WorldCameraPreviousView < VIEW_BEHIND) {
                g_WorldCameraTargetAngle = (g_WorldRise * g_WorldBoardingAngle) >> 8;
            }
        } else {
            if (g_WorldBoarding < 0) {
                WorldSetCamView(g_WorldCameraPreviousView);
                WorldSetInputOn(0, INPUT_OFF_BOARDING);
            }
            g_WorldBoarding = 0;
        }
    }
    if (g_WorldBoarding >= 0 || g_WorldCameraPreviousView != VIEW_HIGH) {
        view = g_WorldCameraView;
    } else {
        view = VIEW_HIGH;
    }
    pitch = g_WorldCameraTransitionPitch;
    if (pitch == 0) {
        pitch = g_WorldCameraPitches[view] + g_WorldCameraTilt;
    }
    if (g_WorldFrameSteps == 1) {
        nextPitch = ((g_WorldCameraPitch * 7) + pitch) >> 3;
    } else {
        nextPitch = ((g_WorldCameraPitch * 3) + pitch) >> 2;
    }
    distance = g_WorldCameraTransitionDistance;
    g_WorldCameraPitch = nextPitch;
    if (distance == 0) {
        distance = g_WorldCameraDistances[view];
    }
    if (g_WorldFrameSteps == 1) {
        nextDistance = ((g_WorldCameraDistance * 7) + distance) >> 3;
    } else {
        nextDistance = ((g_WorldCameraDistance * 3) + distance) >> 2;
    }
    g_WorldCameraDistance = nextDistance;
    return ((((g_WorldCameraTargetHeight >> 5) + 1750) * g_WorldRise) +
            ((RISE_MAX - g_WorldRise) * g_WorldCameraPitch)) >>
           8;
}

void WorldSetBoarding(s32 direction) { g_WorldBoarding = direction; }

s32 WorldGetBoarding(void) { return g_WorldBoarding; }

// Makes the matrix of a model from its position and rotation. The player is drawn twice as near for
// g_WorldSkippedBattleFrames
void WorldSetModelTransformMatrix(FieldModel* model, SVECTOR* rotation, MATRIX* m, s32 isPlayer) {
    MATRIX local;
    VECTOR trans;
    SVECTOR v;

    local.m[0][0] = local.m[1][1] = local.m[2][2] = 0x1000;
    local.m[0][1] = local.m[0][2] = local.m[1][0] = local.m[1][2] = local.m[2][0] = local.m[2][1] = 0;
    RotMatrixX(rotation->vx, &local);
    RotMatrixZ(rotation->vz, &local);
    RotMatrixY(rotation->vy, &local);
    MulMatrix0(&g_WorldViewRotation, &local, m);
    SetRotMatrix(&g_WorldViewRotation);
    if (g_WorldSkippedBattleFrames > 0 && isPlayer) {
        trans.vx = g_WorldViewOffset.t[0] / 8;
        trans.vy = g_WorldViewOffset.t[1] / 8;
        trans.vz = g_WorldViewOffset.t[2] / 8;
        g_WorldSkippedBattleFrames--;
        if (g_WorldSkippedBattleFrames == 0) {
            PlayMusicTrack(g_WorldPreviousMusic);
        }
    } else {
        trans.vx = g_WorldViewOffset.t[0] / 4;
        trans.vy = g_WorldViewOffset.t[1] / 4;
        trans.vz = g_WorldViewOffset.t[2] / 4;
    }
    TransMatrix(m, &trans);
    SetTransMatrix(m);
    v.vx = model->translationX;
    v.vy = model->translationY;
    v.vz = model->translationZ;
    gte_ldv0(&v);
    gte_rt();
    gte_stlvnl(&trans);
    model->translationX = model->translationY = model->translationZ = 0;
    TransMatrix(m, &trans);
}
