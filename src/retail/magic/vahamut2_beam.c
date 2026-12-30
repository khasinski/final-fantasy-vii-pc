//! PSYQ=3.3 CC1=2.6.3
#include "vahamut2.h"

extern ScreenRayWork* g_MagicRayWork;
s32 g_MagicRayAngle;
extern ModelRenderDesc g_MagicRingDesc;
extern ScaleWork* g_MagicRingWork;
extern ModelRenderDesc g_MagicBeamDesc;
extern MATRIX g_MagicBeamShape;
extern MATRIX* g_MagicBeamWork;

#define BEAM_LENGTH 31500
#define BEAM_MODEL_LENGTH 9000 // about the straight part; with its round end the model is 12304 long

// A ray around the ball of energy, turning
void MagicDrawRay(void) {
    Vahamut2Ray* ray = (Vahamut2Ray*)CURRENT_EFFECT;
    s32 frame = ray->frame;
    s32 t;
    POLY_G3* prim;

    if (frame < 5) {
        t = (frame << 12) / 5;
        g_MagicRayWork->scale.vx = (ray->width * t) >> 12;
    } else {
        frame -= 5;
        if (frame < 5) {
            g_MagicRayWork->scale.vx = ray->width;
        } else {
            frame -= 5;
            if (frame < 5) {
                t = (frame << 12) / 5;
                g_MagicRayWork->scale.vx = (ray->width * (FP12_ONE - t)) >> 12;
            } else {
                ray->startFrame = EFFECT_DONE;
                return;
            }
        }
    }
    PROJECT_RAY(g_MagicRayWork, ray, prim, G3_CODE_TRANS | 0x808080, G3_CODE_TRANS | 0x808040);
    AddPrim(&g_CurrentDb->ot[(g_MagicRayWork->otz >> 2) - 32], prim);
    if (!g_BattlePaused) {
        ray->frame++;
        ray->rotation.vz += ray->turn;
    }
}

void MagicSpawnRays(void) {
    Vahamut2Effect* effect = CURRENT_EFFECT;
    Vahamut2Ray* ray;
    s32 rate;
    s32 step;

    if (!g_BattlePaused) {
        rate = WITH_FRACTION(0x80, effect->frame);
        while (rate >= ONE_PIECE) {
            ray = (Vahamut2Ray*)&g_BattleEffectSlots[BattleEffectRegister(MagicDrawRay)];
            ray->startFrame = effect->frame;
            ray->pos = g_MagicChargePos;
            ray->rotation.vx = ray->rotation.vy = 0;
            step = (rand() & 0x7FF) + 0x400;
            ray->rotation.vz = g_MagicRayAngle += step;
            ray->turn = rand() % 32 + 32;
            if (rand() & 0x800) {
                ray->turn = -ray->turn;
            }
            ray->width = rand() % 0x1000 + 0x800;
            rate -= ONE_PIECE;
        }
        if (++effect->frame >= 27) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A ring around the beam grows and fades out. Its velocity is its rotation.
void MagicDrawBeamRing(void) {
    Vahamut2Effect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 t;

    if (frame < 10) {
        t = MagicEaseCamera((frame << 12) / 10, 0x1FF);
        g_MagicRingWork->scale.vx = g_MagicRingWork->scale.vy = g_MagicRingWork->scale.vz = ((t * 0x400) >> 12) + 0x400;
        g_MagicRingDesc.color = t;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    RotMatrixYXZ(&effect->velocity, &g_MagicRingWork->matrix);
    g_MagicRingWork->matrix.t[0] = effect->pos.vx;
    g_MagicRingWork->matrix.t[1] = effect->pos.vy;
    g_MagicRingWork->matrix.t[2] = effect->pos.vz;
    ScaleMatrix(&g_MagicRingWork->matrix, &g_MagicRingWork->scale);
    CompMatrix(&g_MagicBeamMatrix, &g_MagicRingWork->matrix, &g_MagicRingWork->matrix);
    CompMatrix(&g_MagicView, &g_MagicRingWork->matrix, &g_MagicRingWork->matrix);
    SetRotMatrix(&g_MagicRingWork->matrix);
    SetTransMatrix(&g_MagicRingWork->matrix);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicRingDesc, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        effect->velocity.vz += 0x80;
    }
}

// The beam shoots out in four frames and leaves rings behind. The last of them sets three quarters of BEAM_LENGTH,
// and it stays that long. Later it swells and covers the picture.
void MagicDrawBeam(void) {
    Vahamut2Effect* effect = CURRENT_EFFECT;
    Vahamut2Effect* child;
    s32 frame = effect->frame;
    s32 length;
    s32 rate;
    s32 z;
    s32 step;
    s32 t;
    s32 size;
    OT_TYPE* ot;
    s32 otLen;

    if (frame < 4) {
        t = (frame << 12) / 4;
        length = (t * BEAM_LENGTH) >> 12;
        g_MagicBeamShape.m[2][2] = -(length << 12) / BEAM_MODEL_LENGTH;
        if (!g_BattlePaused) {
            rate = 2 * ONE_PIECE;
            ADD_FRACTION(rate, frame);
            z = length - 500;
            step = BEAM_LENGTH / 8; // two rings in each of the four frames
            while (rate >= ONE_PIECE) {
                rate -= ONE_PIECE;
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBeamRing)];
                child->pos.vx = 0;
                child->pos.vy = 0;
                child->pos.vz = z;
                child->velocity.vx = 0;
                child->velocity.vy = 0;
                child->velocity.vz = rand() & 0xFFF;
                z -= step;
            }
        }
        otLen = 12;
        ot = g_CurrentDb->ot;
    } else {
        frame -= 4;
        if (frame < 35) {
            otLen = 12;
            ot = g_CurrentDb->ot;
        } else {
            frame -= 35;
            if (frame < 40) {
                t = MagicEaseCamera((frame << 12) / 40, 0x180);
                size = ((t * 0x2B00) >> 12) + 0x500;
                g_MagicBeamShape.m[1][1] = size;
                g_MagicBeamShape.m[0][0] = -size;
                otLen = 0;
                ot = &g_CurrentDb->ot[2];
            } else {
                frame -= 40;
                if (frame < 30) {
                    otLen = 0;
                    ot = &g_CurrentDb->ot[2];
                } else {
                    effect->startFrame = EFFECT_DONE;
                    return;
                }
            }
        }
    }
    // g_MagicBeamMatrix has the first place of the ball, (0, -1500, -7500): add how far it has moved since.
    CompMatrix(&g_MagicBeamMatrix, &g_MagicBeamShape, g_MagicBeamWork);
    g_MagicBeamWork->t[0] += g_MagicChargePos.vx;
    g_MagicBeamWork->t[1] += g_MagicChargePos.vy + 1500;
    g_MagicBeamWork->t[2] += g_MagicChargePos.vz + 7500;
    CompMatrix(&g_MagicView, g_MagicBeamWork, g_MagicBeamWork);
    SetRotMatrix(g_MagicBeamWork);
    SetTransMatrix(g_MagicBeamWork);
    g_BattlePrim = BattleModelAddPrims(&g_MagicBeamDesc, ot, otLen, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}
