//! PSYQ=3.3 CC1=2.6.3

#include "fireball.h"

extern SpriteRenderDesc g_MagicExplosion;
extern SpriteAnim* g_MagicExplosionAnimations[];

// One of three explosions. The last one is the smaller muzzle flash.
void MagicDrawExplosion(void) {
    MagicFireballEffect* effect = CURRENT_DETACHED;

    BattleSetBillboardMatrix(&effect->pos, effect->shape == 2 ? 0x2000 : 0x3000, 0);
    g_MagicExplosion.frames = g_MagicExplosionAnimations[effect->shape];
    g_MagicExplosion.frameIndex = effect->frame;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicExplosion, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        if (++effect->frame == g_MagicExplosionAnimations[effect->shape]->frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
