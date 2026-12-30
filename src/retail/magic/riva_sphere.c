//! PSYQ=3.3 CC1=2.6.3

#include "riva.h"

extern SVECTOR g_MagicSphereRotation1;
extern SVECTOR g_MagicSphereRotation2;
extern ModelRenderDesc g_MagicSphere;
MovedModelRenderDesc g_MagicBurst;

// Two copies of the sphere turning against each other. They grow for
// SPHERE_GROW_FRAMES, then burst.
void MagicDrawSphere(void) {
    MATRIX matrix;
    VECTOR scale;
    MagicRivaEffect* effect = CURRENT_EFFECT;
    s16 color;
    s32 i;

    if (effect->frame < SPHERE_GROW_FRAMES) {
        color = effect->frame * 240 / SPHERE_GROW_FRAMES;
        if (color < 0) {
            color = 0;
        } else if (color > 255) {
            color = 255;
        }
        g_MagicSphere.color = color;
        RotMatrixYXZ(&g_MagicSphereRotation1, &matrix);
        scale.vx = scale.vy = scale.vz = effect->frame * 0x66 + 0x600;
        ScaleMatrix(&matrix, &scale);
        matrix.t[0] = effect->pos.vx;
        matrix.t[1] = effect->pos.vy;
        matrix.t[2] = effect->pos.vz;
        CompMatrix(&g_MagicView, &matrix, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicSphere, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
        RotMatrixYXZ(&g_MagicSphereRotation2, &matrix);
        scale.vx = scale.vy = scale.vz = effect->frame * 0x88 + 0x800;
        ScaleMatrix(&matrix, &scale);
        CompMatrix(&g_MagicView, &matrix, &matrix);
        SetRotMatrix(&matrix);
        g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicSphere, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    } else {
        if (!g_BattlePaused) {
            for (i = 0; i < g_MagicFaceCount; i++) {
                g_MagicFaceOffsets[i].vx += g_MagicFaceVelocities[i].vx;
                g_MagicFaceOffsets[i].vy += g_MagicFaceVelocities[i].vy;
                g_MagicFaceOffsets[i].vz += g_MagicFaceVelocities[i].vz;
            }
        }
        g_MagicBurst.base.color =
            255 - (effect->frame - SPHERE_GROW_FRAMES) * 255 / (SPHERE_LIFETIME - SPHERE_GROW_FRAMES - 1);
        RotMatrixYXZ(&g_MagicSphereRotation1, &matrix);
        scale.vx = scale.vy = scale.vz = 0x1800;
        ScaleMatrix(&matrix, &scale);
        matrix.t[0] = effect->pos.vx;
        matrix.t[1] = effect->pos.vy;
        matrix.t[2] = effect->pos.vz;
        CompMatrix(&g_MagicView, &matrix, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        g_MagicPrimBuffer = BattleModelAddPrimsMoved(&g_MagicBurst, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
        RotMatrixYXZ(&g_MagicSphereRotation2, &matrix);
        scale.vx = scale.vy = scale.vz = 0x2000;
        ScaleMatrix(&matrix, &scale);
        CompMatrix(&g_MagicView, &matrix, &matrix);
        SetRotMatrix(&matrix);
        g_MagicPrimBuffer = BattleModelAddPrimsMoved(&g_MagicBurst, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    }
    if (!g_BattlePaused) {
        if (++effect->frame < SPHERE_LIFETIME) {
            g_MagicSphereRotation1.vx += 0x10;
            g_MagicSphereRotation1.vy += 0x20;
            g_MagicSphereRotation1.vz += 0x40;
            g_MagicSphereRotation2.vx -= 0x10;
            g_MagicSphereRotation2.vy -= 0x20;
            g_MagicSphereRotation2.vz -= 0x40;
        }
        if (effect->frame == SPHERE_GROW_FRAMES) {
            MagicSetupBurst();
        }
        if (effect->frame >= SPHERE_LIFETIME) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
