//! PSYQ=3.3 CC1=2.6.3

#include "effect.h"
#include "hit_draw.h"

#ifndef SHOCKWAVE_FRAMES
#define SHOCKWAVE_FRAMES 30
#endif

extern EffectPosSlot g_BattleEffectSlots[];
VECTOR g_MagicShockwaveScale;
extern ModelRenderDesc g_MagicShockwave;

// An open funnel of light that stands on the ground, turns, grows and fades.
void MagicDrawShockwave(void) {
    SVECTOR rotation;
    MATRIX view;
    MATRIX world;
    EffectPosSlot* effect = CURRENT_EFFECT;

    rotation.vx = 0;
    rotation.vy = effect->frame << 6;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &world);
    g_MagicShockwaveScale.vx = g_MagicShockwaveScale.vz = effect->frame * 256 + 0x3000;
    g_MagicShockwaveScale.vy = effect->frame * 256 + 0x2000;
    ScaleMatrix(&world, &g_MagicShockwaveScale);
    world.t[0] = effect->pos.vx;
    world.t[1] = effect->pos.vy;
    world.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicShockwave.color = 0x80 - effect->frame * 4;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicShockwave, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == SHOCKWAVE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
