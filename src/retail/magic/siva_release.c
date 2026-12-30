//! PSYQ=3.6 CC1=2.6.3
#include "siva.h"

extern s32 g_MagicIceShardCursor;
extern VectorWork* g_MagicReleaseWork;
MATRIX g_MagicIceShardMatrices[ICE_SHARD_COUNT];

// Lets go of four ice shards a frame, in all directions within a cone towards the targets.
void MagicUpdateRelease(void) {
    MagicSivaEffect* effect = CURRENT_EFFECT;
    MagicSivaEffect* child;
    s32 rate; // in 1/256; a rate that is not whole adds the fraction in some of the frames

    if (!g_BattlePaused) {
        rate = 4 * ONE_PIECE;
        for (ADD_FRACTION(rate, effect->frame); rate >= ONE_PIECE; rate -= ONE_PIECE) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawIceShard)];
            child->pos.vx = 0;
            child->pos.vy = -3000;
            child->pos.vz = 1000;
            g_MagicReleaseWork->vector.vx = rand() & 0xFFF;
            g_MagicReleaseWork->vector.vy = 0x400;
            g_MagicReleaseWork->vector.vz = rand() % 0x400 - 0x200;
            RotMatrixYXZ(&g_MagicReleaseWork->vector, &g_MagicReleaseWork->matrix);
            g_MagicReleaseWork->vector.vx = rand() % 500 + 1500;
            g_MagicReleaseWork->vector.vz = g_MagicReleaseWork->vector.vy = 0;
            ApplyMatrixSV(&g_MagicReleaseWork->matrix, &g_MagicReleaseWork->vector, &child->velocity);
            BattleMatrixFromDirection(&child->velocity, &g_MagicIceShardMatrices[g_MagicIceShardCursor]);
            child->matrix = &g_MagicIceShardMatrices[g_MagicIceShardCursor];
            g_MagicIceShardCursor = (g_MagicIceShardCursor + 1) % ICE_SHARD_COUNT;
            child->size = rand() % 192 + 64;
        }
        if (++effect->frame >= 30) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
