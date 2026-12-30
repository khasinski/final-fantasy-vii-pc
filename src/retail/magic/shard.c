//! PSYQ=3.3 CC1=2.6.3

#include "effect.h"
#include "hit_draw.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    u8 pad0C[8];
    s16 angle;
    s16 kind; // which model
    u8 pad[8];
} HOST_SLOT MagicShardEffect;

extern MagicShardEffect g_BattleEffectSlots[];
VECTOR g_MagicShardScale;
extern ModelRenderDesc g_MagicShardModel;
extern s32* g_MagicShardModels[];

#ifndef SHARD_FRAMES
#define SHARD_FRAMES 20
#define SHARD_FADE 6
#define SHARD_RISE 200
#endif

// One of four pieces of rubble, spinning as it is carried up and darkens.
void MagicDrawShard(void) {
    MATRIX transform;
    MATRIX view;
    SVECTOR rotation;
    MagicShardEffect* effect = CURRENT_EFFECT;

    rotation.vx = rotation.vy = 0;
    rotation.vz = effect->angle;
    RotMatrix(&rotation, &transform);
#ifdef SHARD_RESET_SCALE
    g_MagicShardScale.vx = g_MagicShardScale.vy = g_MagicShardScale.vz = 0x1000;
#endif
    ScaleMatrix(&transform, &g_MagicShardScale);
    transform.t[0] = effect->pos.vx;
    transform.t[1] = effect->pos.vy;
    transform.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &transform, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicShardModel.color = 128 - effect->frame * SHARD_FADE;
    g_MagicShardModel.model = g_MagicShardModels[effect->kind];
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicShardModel, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vy -= SHARD_RISE;
        effect->angle += 256;
        if (++effect->frame == SHARD_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
