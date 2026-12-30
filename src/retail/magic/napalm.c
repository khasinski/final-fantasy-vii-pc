//! PSYQ=3.3 CC1=2.6.3
#include "napalm.h"

extern VECTOR g_MagicMissileScale;
extern ModelRenderDesc g_MagicMissile;
extern SVECTOR g_MagicMissileAngles;
extern SpriteRenderDesc g_MagicFlame;
extern SpriteRenderDesc g_MagicTail;

#define PUFF_DRIFTS(type) ((type) == PUFF_LAUNCH)
#include "napalm_puff.c"

// A spark that is thrown up and leaves puffs behind.
void MagicUpdateSpark(void) {
    MagicNapalmEffect* effect = CURRENT_EFFECT;
    MagicNapalmEffect* puff;

    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vy += 10;
        puff = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuff)];
        puff->pos.vx = effect->pos.vx;
        puff->pos.vy = effect->pos.vy;
        puff->pos.vz = effect->pos.vz;
        puff->type = PUFF_SPARK;
        effect->frame++;
        if (effect->frame == 10) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The missile with its flame and a glowing tail, which is twice as long in every other frame.
void MagicDrawMissile(void) {
    MATRIX world;
    MATRIX view;
    SVECTOR pos;
    SVECTOR step;
    MagicNapalmEffect* effect = CURRENT_EFFECT;
    s16 i;

    g_MagicMissileAngles.vx = -0x400;
    g_MagicMissileAngles.vy = -0x400;
    g_MagicMissileAngles.vz = 0;
    RotMatrix(&g_MagicMissileAngles, &world);
    RotMatrixY(effect->angle, &world);
    ScaleMatrix(&world, &g_MagicMissileScale);
    world.t[0] = effect->pos.vx;
    world.t[1] = effect->pos.vy;
    world.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicMissile, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    BattleSetBillboardMatrix(&effect->pos, 0x2000, 0);
    g_MagicFlame.frameIndex = effect->frame % 3;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicFlame, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    pos.vx = effect->pos.vx;
    pos.vy = effect->pos.vy;
    pos.vz = effect->pos.vz;
    step.vx = -rsin(effect->angle) * ((effect->frame % 2) * 80 + 80) >> 12;
    step.vz = -rcos(effect->angle) * ((effect->frame % 2) * 80 + 80) >> 12;
    for (i = 0; i < 12; i++) {
        BattleSetBillboardMatrix(&pos, 0x2000, 0);
        g_MagicTail.frameIndex = i >> 1;
        g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicTail, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
        pos.vx += step.vx;
        pos.vz += step.vz;
    }
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->frame++;
        if (effect->frame == FLIGHT_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
