//! PSYQ=3.3 CC1=2.6.3
#include "kaen2.h"

void MagicDrawBlast(void) {
    MagicFlameEffect* effect = CURRENT_DETACHED;

    BattleSetBillboardMatrix(&effect->pos, effect->picture == BLAST_MOUTH ? 0x2000 : 0x3000, 0);
    g_MagicBlast.frames = g_MagicBlastFrames[effect->picture];
    g_MagicBlast.frameIndex = effect->frame;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicBlast, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        if (effect->picture == BLAST_FLAME) {
            effect->pos.vx += effect->velocity.vx;
            effect->pos.vy += effect->velocity.vy;
            effect->pos.vz += effect->velocity.vz;
            effect->velocity.vx -= effect->velocity.vx / 8;
            effect->velocity.vy -= effect->velocity.vy / 8;
            effect->velocity.vz -= effect->velocity.vz / 8;
        }
        if (++effect->frame == g_MagicBlastFrames[effect->picture]->frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
