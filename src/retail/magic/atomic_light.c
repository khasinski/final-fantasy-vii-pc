//! PSYQ=3.3 CC1=2.6.3
#include "atomic.h"

#define ORB_FRAMES 30
#define ORB_FADE_FRAMES 8
#define LIGHT_FRAMES 48

extern SpriteRenderDesc g_MagicOrb;
SpriteRenderDesc g_MagicLight;
extern SpriteAnim* g_MagicLightFrames[2];

// Circles around the target and fades out.
void MagicDrawOrb(void) {
    SVECTOR offset;
    SVECTOR unused[2]; // the original reserves this space
    MATRIX matrix;
    s32 flag;
    MagicAtomicEffect* effect = CURRENT_EFFECT;
    s16 level;

    if (effect->frame < ORB_FRAMES - ORB_FADE_FRAMES) {
        level = ORB_FADE_FRAMES;
    } else {
        level = ORB_FRAMES - effect->frame;
    }
    offset.vx = rcos(effect->angle) * 800 >> 12;
    offset.vz = rsin(effect->angle) * 800 >> 12;
    offset.vy = 0;
    RotMatrixYXZ(&effect->velocity, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTransSV(&offset, &offset, &flag);
    BattleSetBillboardMatrix(&offset, effect->scale, 0);
    g_MagicOrb.color.r = g_MagicOrb.color.g = g_MagicOrb.color.b = level << 4;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicOrb, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->angle += 0x100;
        if (++effect->frame == ORB_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The light at one end of the bolt: kind 0 at the ball, 1 at the target. It flickers in size.
void MagicDrawLight(void) {
    MagicAtomicEffect* effect = CURRENT_EFFECT;
    s32 flicker = effect->frame % 2;

    BattleSetBillboardMatrix(&effect->pos, (s16)(flicker * 1024 + (effect->kind == 0 ? 0x1000 : 0x2000)), -800);
    g_MagicLight.frames = g_MagicLightFrames[effect->kind];
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicLight, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == LIGHT_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
