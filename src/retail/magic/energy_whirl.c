//! PSYQ=3.3 CC1=2.6.3

#ifndef WHIRL_EFFECT
#include "energy.h"
#define WHIRL_EFFECT MagicEnergyEffect
#endif

extern s16 g_MagicWhirlLevel;
extern ModelRenderDesc g_MagicWhirl;
extern s32 g_MagicWhirlModel[];
extern s32 g_MagicWhirlGlowModel[];

// Two whirls that turn against each other and grow. They throw dust in the first 22 frames, fade in the second half and
// shake the camera all the time.
void MagicDrawWhirl(void) {
    MATRIX world;
    MATRIX view;
    SVECTOR rotation;
    SVECTOR tail; // unused, like the two below: left over, MagicDrawMissile in missile_draw.c has them for its tail
    SVECTOR puff;
    SVECTOR step;
    VECTOR scale;
    WHIRL_EFFECT* effect = CURRENT_EFFECT;
    WHIRL_EFFECT* dust;
    s16 radius;
    s16 angle;
    s16 i;

    rotation.vy = effect->frame * 64;
    rotation.vx = rotation.vz = 0;
    RotMatrix(&rotation, &world);
    scale.vx = scale.vy = scale.vz = effect->frame * 300 + 0x1000;
    ScaleMatrix(&world, &scale);
    world.t[0] = effect->pos.vx;
    world.t[1] = effect->pos.vy;
    world.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
#ifndef WHIRL_KEEP_FAR_COLOR
    SetFarColor(0, 0, 0);
#endif
    g_MagicWhirl.flags = MODEL_NO_CULL | MODEL_SEMI_TRANS;
    g_MagicWhirl.model = g_MagicWhirlModel;
    g_MagicWhirl.color = g_MagicWhirlLevel << 3;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicWhirl, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicWhirl.flags = MODEL_DEPTH_CUE | MODEL_NO_CULL | MODEL_SEMI_TRANS;
    g_MagicWhirl.model = g_MagicWhirlGlowModel;
    g_MagicWhirl.color = 0x1000 - g_MagicWhirlLevel * 512;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicWhirl, g_CurrentDb->ot, 12, g_MagicPrimBuffer);

    rotation.vy = -effect->frame * 64;
    rotation.vx = rotation.vz = 0;
    RotMatrix(&rotation, &world);
    scale.vx = scale.vy = scale.vz = effect->frame * 280 + 0x800;
    ScaleMatrix(&world, &scale);
    world.t[0] = effect->pos.vx;
    world.t[1] = effect->pos.vy;
    world.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicWhirl.flags = MODEL_NO_CULL | MODEL_SEMI_TRANS;
    g_MagicWhirl.model = g_MagicWhirlModel;
    g_MagicWhirl.color = g_MagicWhirlLevel << 3;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicWhirl, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame < 22) {
            radius = effect->frame * 80;
            for (i = 0; i < 6; i++) {
                angle = rand() % 4096;
                dust = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawBattleImpact)];
                dust->pos.vx = effect->pos.vx + ((rcos(angle) * radius) >> 12);
                dust->pos.vz = effect->pos.vz + ((rsin(angle) * radius) >> 12);
                dust->pos.vy = -150;
                dust->picture = 2;
            }
        }
        g_BattleCameraTarget.vy += effect->frame % 2 * 16 - 8;
        if (effect->frame >= 15) {
            g_MagicWhirlLevel--;
        }
        if (++effect->frame == 30) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
