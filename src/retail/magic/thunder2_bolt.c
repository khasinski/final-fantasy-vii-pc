//! PSYQ=3.3 CC1=2.6.3
#include "thunder2.h"

#define BOLT_LENGTH 2000 // of the picture when it is not scaled

extern SpriteRenderDesc g_MagicBolt;
extern SVECTOR g_MagicBoltAngles;
extern ModelRenderDesc g_MagicFoot;
extern SVECTOR g_MagicFootAngles;

// The bolt from the caster to the ground, where it strikes at the place in velocity, and the light there.
void MagicDrawBolt(void) {
    MATRIX direction;
    MATRIX world;
    MATRIX view;
    SVECTOR offset;
    VECTOR scale;
    s16 distance;
    MagicTailEffect* effect = CURRENT_EFFECT;

    offset.vx = effect->velocity.vx - g_MagicPathStart.vx;
    offset.vy = effect->velocity.vy - g_MagicPathStart.vy;
    offset.vz = effect->velocity.vz - g_MagicPathStart.vz;
    distance = SquareRoot0(offset.vx * offset.vx + offset.vy * offset.vy + offset.vz * offset.vz);
    BattleMatrixFromDirection(&offset, &direction);
    RotMatrix(&g_MagicBoltAngles, &world);
    MulMatrix0(&direction, &world, &world);
    scale.vx = (distance << 12) / BOLT_LENGTH;
    scale.vy = scale.vz = 0x2000;
    ScaleMatrix(&world, &scale);
    world.t[0] = g_MagicPathStart.vx;
    world.t[1] = g_MagicPathStart.vy;
    world.t[2] = g_MagicPathStart.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicBolt.color.r = g_MagicBolt.color.g = g_MagicBolt.color.b = 0x80 - effect->frame * 32;
    g_MagicBolt.frameIndex = effect->type;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicBolt, g_CurrentDb->ot, 12, g_BattlePrim);
    offset.vx = effect->velocity.vx - g_MagicPathStart.vx;
    offset.vy = 0;
    offset.vz = effect->velocity.vz - g_MagicPathStart.vz;
    BattleMatrixFromDirection(&offset, &direction);
    RotMatrixYXZ(&g_MagicFootAngles, &world);
    MulMatrix0(&direction, &world, &world);
    scale.vx = scale.vy = scale.vz = 0x1000 - effect->frame * 0x200;
    ScaleMatrix(&world, &scale);
    world.t[0] = effect->velocity.vx;
    world.t[1] = 0;
    world.t[2] = effect->velocity.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicFoot.color = 0x60 - effect->frame * 24;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicFoot, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == 4) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
