//! PSYQ=3.3 CC1=2.6.3

#include "fireball.h"

extern VECTOR g_MagicFireballScale;
extern SVECTOR g_MagicFireballRotation;
extern ModelRenderDesc g_MagicFireball;
extern s32* g_MagicFireballModels[FLIGHT_FRAMES];
extern SpriteRenderDesc g_MagicFireballGlow;

// The ball on its way to the target. When it arrives, an explosion comes somewhere near.
void MagicDrawFireball(void) {
    MATRIX direction;
    MATRIX world;
    MATRIX view;
    SVECTOR forward; // unused: left over, MagicDrawSpike in quake_crack.c gets `direction` from it
    VECTOR scale = g_MagicFireballScale;
    MagicFireballEffect* effect = CURRENT_EFFECT;
    MagicFireballEffect* child;

    BattleMatrixFromDirection(&effect->velocity, &direction);
    RotMatrixYXZ(&g_MagicFireballRotation, &world);
    MulMatrix0(&direction, &world, &world);
    ScaleMatrix(&world, &scale);
    world.t[0] = effect->pos.vx;
    world.t[1] = effect->pos.vy;
    world.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicFireball.model = g_MagicFireballModels[effect->frame % FLIGHT_FRAMES];
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicFireball, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    BattleSetBillboardMatrix(&effect->pos, 0x1000, 0);
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicFireballGlow, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (++effect->frame == FLIGHT_FRAMES) {
            child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawExplosion)];
            child->pos.vx = effect->pos.vx + rand() % 800 - 400;
            child->pos.vy = effect->pos.vy + rand() % 800 - 400;
            child->pos.vz = effect->pos.vz + rand() % 800 - 400;
            child->shape = 0;
            effect->startFrame = EFFECT_DONE;
        }
    }
}
