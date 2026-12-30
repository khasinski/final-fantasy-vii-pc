//! PSYQ=3.3 CC1=2.6.3

#include "drain.h"

extern SpriteRenderDesc g_MagicDrop;
extern SpriteAnim* g_MagicDropAnimations[];
extern SpriteRenderDesc g_MagicSwirl;
extern SpriteAnim g_MagicSwirlAnimation;

#define DROP_FRAMES 10
#define SWIRL_FRAMES 20

// A "drop" is a glint that falls from a ball when the ball is back at the caster.
void MagicDrawDrop(void) {
    MagicDrainEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x2000, 0);
    g_MagicDrop.frameIndex = effect->frame % g_MagicDropAnimations[effect->angle]->frameCount;
    g_MagicDrop.frames = g_MagicDropAnimations[effect->angle];
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicDrop, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vy += 100;
        if (++effect->frame == DROP_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A light that spirals up into the orb.
void MagicDrawSwirl(void) {
    MagicDrainEffect* effect = CURRENT_EFFECT;
    SVECTOR pos;

    pos.vx = effect->pos.vx + ((rsin(effect->angle) * effect->radius) >> 12);
    pos.vz = effect->pos.vz + ((rcos(effect->angle) * effect->radius) >> 12);
    pos.vy = effect->pos.vy + effect->height;
    BattleSetBillboardMatrix(&pos, 0x2000, 0);
    g_MagicSwirl.frameIndex = effect->frame % g_MagicSwirlAnimation.frameCount;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSwirl, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->height -= 50;
        effect->angle += 0x80;
        effect->radius -= effect->radius / 10;
        if (++effect->frame == SWIRL_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
