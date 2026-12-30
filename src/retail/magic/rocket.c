//! PSYQ=3.3 CC1=2.6.3
#define FLIGHT_FRAMES 20
#include "napalm.h"

extern VECTOR g_MagicMissileScale;
extern ModelRenderDesc g_MagicMissile;
extern SVECTOR g_MagicMissileAngles;
extern SpriteRenderDesc g_MagicFlame;

#define PUFF_DRIFTS(type) ((type) <= PUFF_LAUNCH)
#include "napalm_puff.c"

// A spark that is thrown up and leaves puffs behind.
void MagicUpdateSpark(void) {
    MagicNapalmEffect* effect = CURRENT_EFFECT;
    MagicNapalmEffect* puff;

    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vy += 40;
        puff = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuff)];
        puff->pos.vx = effect->pos.vx;
        puff->pos.vy = effect->pos.vy;
        puff->pos.vz = effect->pos.vz;
        puff->velocity.vx = effect->velocity.vx >> 1; // not read: only the puffs of the launch drift
        puff->velocity.vy = effect->velocity.vy >> 1;
        puff->velocity.vz = effect->velocity.vz >> 1;
        puff->type = PUFF_SPARK;
        effect->frame++;
        if (effect->frame == 10) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The missile with its flame. It rises, falls on the target and leaves a glowing trail.
void MagicDrawMissile(void) {
    MATRIX heading;
    MATRIX world;
    MATRIX view;
    MagicNapalmEffect* effect = CURRENT_EFFECT;
    MagicNapalmEffect* puff;

    BattleMatrixFromDirection(&effect->velocity, &heading);
    RotMatrix(&g_MagicMissileAngles, &world);
    MulMatrix0(&heading, &world, &world);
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
    if (!g_BattlePaused) {
        puff = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuff)];
        puff->pos.vx = effect->pos.vx;
        puff->pos.vy = effect->pos.vy;
        puff->pos.vz = effect->pos.vz;
        puff->type = PUFF_TRAIL;
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vy += 30;
        effect->frame++;
        if (effect->frame == FLIGHT_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
