//! PSYQ=3.3 CC1=2.6.3
#include "rakuseki.h"

#define PEBBLE_FRAMES 15

extern SpriteRenderDesc g_MagicPebble;

void MagicDrawPebble(void) {
    MagicRockEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;

    rotation.vx = rotation.vy = 0;
    rotation.vz = effect->frame << 8;
    MagicSetView(&effect->pos, &rotation, 0x1800);
    g_MagicPebble.frameIndex = effect->kind;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicPebble, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->velocity.vy += 40;
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (effect->pos.vy > 0) {
            effect->pos.vy = -effect->pos.vy;
            effect->velocity.vy = -effect->velocity.vy;
        }
        if (++effect->frame == PEBBLE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Six pebbles fly off to all sides, with the given vertical speed.
void MagicSpawnPebbles(MagicRockEffect* rock, s16 speed) {
    MagicRockEffect* effect;
    s16 angle;
    s16 outward;
    s16 i;

    for (i = 0; i < 6; i++) {
        effect = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPebble)];
        effect->pos.vx = rock->pos.vx;
        effect->pos.vy = rock->pos.vy;
        effect->pos.vz = rock->pos.vz;
        outward = rand() % 100 + 100;
        angle = rand() % 4096;
        effect->velocity.vx = (rcos(angle) * outward) >> 12;
        effect->velocity.vz = (rsin(angle) * outward) >> 12;
        effect->velocity.vy = speed;
        effect->kind = rand() % 16;
    }
}
