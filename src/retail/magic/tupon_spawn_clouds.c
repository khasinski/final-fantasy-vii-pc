//! PSYQ=3.3 CC1=2.6.3
#include "tupon.h"

extern TuponEffect g_BattleEffectSlots[];

#define CLOUD_FRAMES 16

// A cloud that turns from pale yellow to dark green as it flies to its place on the ground, on a way bent by a sine.
// Its velocity is the whole way.
void MagicDrawCloud(void) {
    TuponEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 t;
    s32 index;

    if (frame < CLOUD_FRAMES) {
        t = (frame << 12) / CLOUD_FRAMES;
        g_MagicCloudPos->vx = effect->pos.vx + ((effect->velocity.vx * t) >> 12);
        g_MagicCloudPos->vy = effect->pos.vy + ((effect->velocity.vy * t) >> 12);
        g_MagicCloudPos->vz = effect->pos.vz + ((effect->velocity.vz * t) >> 12);
        g_MagicCloudPos->vy += (((effect->velocity.vz * rsin(t / 2)) >> 12) * 5) >> 5;
        g_MagicCloudPos->vz -= (((effect->velocity.vy * rsin(t / 2)) >> 12) * 5) >> 5;
        index = (t * 16) >> 12;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    MagicSetSpriteMatrix(g_MagicCloudPos, effect->scale, 0);
    g_MagicCloudSprite.frames = g_MagicCloudFrames[index];
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicCloudSprite, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Throws two clouds per frame for 40 frames onto the ground around the targets, in a circle of radius 2000.
void MagicSpawnClouds(void) {
    TuponEffect* effect = CURRENT_EFFECT;
    TuponEffect* child;
    s32 i;
    s32 angle;
    s32 radius;

    if (!g_BattlePaused) {
        for (i = 0; i < 2; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCloud)];
            child->pos = g_MagicOriginPos;
            angle = rand() & 0xFFF;
            radius = rand() % 2000;
            child->velocity.vx = ((radius * rsin(angle)) >> 12) - g_MagicOriginPos.vx;
            child->velocity.vy = -g_MagicOriginPos.vy;
            child->velocity.vz = ((radius * rcos(angle)) >> 12) + SUMMON_DISTANCE - g_MagicOriginPos.vz;
            child->scale = rand() % 0x1000 + 0x2000;
        }
        effect->frame++;
        if (effect->frame >= 40) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
