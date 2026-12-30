//! PSYQ=3.3 CC1=2.6.3
#include "bushin2.h"

#define RING_A_FRAMES 10
#define RING_B_FRAMES 15
#define BEAM_FRAMES 10

// The ring around a target that is hit. Its growth slows down while it fades. `vel` is its rotation, `fade` how far it
// has grown, from 0 towards 100, and `duration` how slowly it does.
void MagicDrawBushinRingA(void) {
    Bushin2Effect* effect = CURRENT_EFFECT;
    MATRIX local;
    MATRIX view;
    VECTOR scale;
    s32 s;

    RotMatrix(&effect->vel, &local);
    s = (effect->scale * effect->fade) / 100;
    scale.vx = scale.vy = scale.vz = s;
    ScaleMatrix(&local, &scale);
    local.t[0] = effect->pos.vx;
    local.t[1] = effect->pos.vy;
    local.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &local, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicRingModelA.color = effect->frame * (4096 / RING_A_FRAMES);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicRingModelA, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->fade += (100 - effect->fade) / effect->duration;
        if (++effect->frame == RING_A_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// One of the four rings of the last hit: the same, but larger and longer to see. `fade` goes towards 150 here.
void MagicDrawBushinRingB(void) {
    Bushin2Effect* effect = CURRENT_EFFECT;
    MATRIX local;
    MATRIX view;
    VECTOR scale;
    s32 s;

    RotMatrix(&effect->vel, &local);
    s = (effect->scale * effect->fade) / 150;
    scale.vx = scale.vy = scale.vz = s;
    ScaleMatrix(&local, &scale);
    local.t[0] = effect->pos.vx;
    local.t[1] = effect->pos.vy;
    local.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &local, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicRingModelB.color = effect->frame * (4096 / RING_B_FRAMES);
    g_BattlePrim = BattleModelAddPrims(&g_MagicRingModelB, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->fade += (150 - effect->fade) / effect->duration;
        if (++effect->frame == RING_B_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Flies away from the target with its length swelling and shrinking.
void MagicDrawBushinBeam(void) {
    Bushin2Effect* effect = CURRENT_EFFECT;
    MATRIX local;
    MATRIX view;

    BattleMatrixFromDirection(&effect->vel, &local);
    g_MagicBeamScale.vz = (rsin(effect->frame * 204) * effect->scale) >> 12;
    ScaleMatrix(&local, &g_MagicBeamScale);
    local.t[0] = effect->pos.vx;
    local.t[1] = effect->pos.vy;
    local.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &local, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBeamModel, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->vel.vx;
        effect->pos.vy += effect->vel.vy;
        effect->pos.vz += effect->vel.vz;
        if (++effect->frame == BEAM_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
