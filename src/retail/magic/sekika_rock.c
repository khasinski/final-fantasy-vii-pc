//! PSYQ=3.3 CC1=2.6.3
#include "sekika.h"

SVECTOR g_MagicShardOffsets[SHARD_COUNT];
SVECTOR g_MagicShardVelocities[SHARD_COUNT];
extern SVECTOR g_MagicRockAngles;
VECTOR g_MagicRockScale;
extern ModelRenderDesc g_MagicRock;
extern s32* g_MagicRockModels[8];

// Starts sparks around the target, from above it downwards.
void MagicUpdateSparks(void) {
    MagicStoneEffect* effect = CURRENT_EFFECT;
    MagicStoneEffect* spark;
    s16 i;

    if (!g_BattlePaused) {
        effect->pos.vy += 190;
        for (i = 0; i < 3; i++) {
            spark = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawOrbitSpark)];
            spark->pos.vx = effect->pos.vx;
            spark->pos.vy = effect->pos.vy;
            spark->pos.vz = effect->pos.vz;
            spark->angle = rand() % 0x1000;
            // Original bug: the 400, added before the shift, makes next to no difference
            spark->radius = (rsin(effect->frame << 7) * 800 + 400) >> 12;
        }
        effect->frame++;
        if (effect->frame == 15) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicInitShards(void) {
    s16 speed;
    s16 angle;
    s16 i;

    for (i = 0; i < SHARD_COUNT; i++) {
        speed = rand() % 180;
        angle = rand() % 0x1000;
        g_MagicShardOffsets[i].vx = g_MagicShardOffsets[i].vy = g_MagicShardOffsets[i].vz = 0;
        g_MagicShardVelocities[i].vx = (rcos(angle) * speed) >> 12;
        g_MagicShardVelocities[i].vz = (rsin(angle) * speed) >> 12;
        g_MagicShardVelocities[i].vy = -rand() % 100 - 100;
    }
}

#include "shards_move.c"

// A rock closes around the target from the top down, and breaks.
void MagicDrawRock(void) {
    MATRIX view;
    MATRIX spin;
    MagicStoneEffect* effect = CURRENT_EFFECT;
    MagicStoneEffect* dust;
    s16 angle;
    s16 speed;
    s16 i;

    RotMatrixYXZ(&g_MagicRockAngles, &view);
    ScaleMatrix(&view, &g_MagicRockScale);
    view.t[0] = effect->pos.vx;
    view.t[1] = effect->pos.vy;
    view.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &view, &view);
    if (effect->frame < BREAK_FRAME) {
        SetRotMatrix(&view);
        SetTransMatrix(&view);
        g_MagicRock.model = g_MagicRockModels[effect->frame < 16 ? effect->frame >> 1 : 7];
        g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicRock, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    } else {
        g_MagicRock.color = 0x80 - (effect->frame - BREAK_FRAME) * 8;
        RotMatrixYXZ(&g_MagicRockAngles, &spin);
        RotMatrixX((effect->frame - BREAK_FRAME) << 8, &spin);
        g_MagicPrimBuffer = MagicAddScatteredPrims(&g_MagicRock, (ScatterBucket*)g_CurrentDb->ot, 12, g_MagicPrimBuffer,
                                                   g_MagicShardOffsets, &view, &spin);
    }
    if (!g_BattlePaused) {
        if (effect->frame == BREAK_FRAME) {
            for (i = 0; i < 24; i++) {
                dust = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDust)];
                dust->pos.vx = effect->pos.vx;
                dust->pos.vy = effect->pos.vy;
                dust->pos.vz = effect->pos.vz;
                angle = rand() % 0x1000;
                speed = rand() % 400;
                dust->velocity.vx = rcos(angle) * speed >> 12;
                dust->velocity.vz = rsin(angle) * speed >> 12;
                dust->velocity.vy = -rand() % 400;
            }
        }
        if (effect->frame >= BREAK_FRAME) {
            // Original bug: the shards are shared, so with several targets they move faster
            MagicMoveShards();
        }
        effect->frame++;
        if (effect->frame == 45) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
