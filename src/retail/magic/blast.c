//! PSYQ=3.3 CC1=2.6.3

#include "effect.h"
#include "hit_draw.h"

extern EffectPosSlot g_BattleEffectSlots[];
extern SVECTOR g_MagicBlastRotation;
extern ModelRenderDesc g_MagicBlast;

// A flat ring that spreads and fades in fifteen frames: towards black, or the far colour of the moment (rmissile).
void MagicDrawBlast(void) {
    EffectPosSlot* effect = CURRENT_EFFECT;
    MATRIX world;
    MATRIX view;
    VECTOR scale;

    RotMatrix(&g_MagicBlastRotation, &world);
    scale.vx = scale.vy = scale.vz = effect->frame * 1500;
    ScaleMatrix(&world, &scale);
    world.t[0] = effect->pos.vx;
    world.t[1] = effect->pos.vy;
    world.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
#ifndef BLAST_KEEP_FAR_COLOR
    SetFarColor(0, 0, 0);
#endif
    g_MagicBlast.color = effect->frame * 256;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBlast, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == 15) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
