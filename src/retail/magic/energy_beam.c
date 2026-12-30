//! PSYQ=3.3 CC1=2.6.3

#include "energy.h"

extern s16 g_MagicBeamLevel;
extern ModelRenderDesc g_MagicBeam;
extern s32 g_MagicBeamModel[];
extern s32 g_MagicBeamGlowModel[];
extern SVECTOR g_MagicBeamRotation;

// The beam gets thinner while it stretches: it reaches the target in frame 6, goes on beyond it and fades.
void MagicDrawBeam(void) {
    MagicEnergyEffect* effect = CURRENT_EFFECT;
    MATRIX world;
    MATRIX view;
    VECTOR scale;

    RotMatrixYXZ(&g_MagicBeamRotation, &world);
    MulMatrix0(&g_MagicBeamBasis, &world, &world);
    scale.vx = scale.vz = 0x2000 - (effect->frame << 9);
    scale.vy = effect->length * effect->frame / 6;
    ScaleMatrix(&world, &scale);
    world.t[0] = effect->pos.vx;
    world.t[1] = effect->pos.vy;
    world.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicBeam.color = 0x1000 - g_MagicBeamLevel * 256;
    g_MagicBeam.model = g_MagicBeamModel;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBeam, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicBeam.model = g_MagicBeamGlowModel;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBeam, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame >= 7) {
            g_MagicBeamLevel -= 2;
        }
        if (++effect->frame == 10) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
