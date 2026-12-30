//! PSYQ=3.3 CC1=2.6.3
#include "hyper.h"

#define PETAL_GROW_FRAMES 20 // then it fades

void MagicDrawPuff(void) {
    MagicJumpEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x2000, 0);
    g_MagicPuff.frameIndex = effect->frame;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicPuff, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->angles.vx;
        effect->pos.vy += effect->angles.vy;
        effect->pos.vz += effect->angles.vz;
        effect->frame++;
        if (effect->frame == g_MagicPuffFrames) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawRing(void) {
    MATRIX world;
    MATRIX view;
    VECTOR scale;
    MagicJumpEffect* effect = CURRENT_EFFECT;

    RotMatrix(&g_MagicRingAngles, &world);
    scale.vx = scale.vy = scale.vz = effect->frame * 1200;
    ScaleMatrix(&world, &scale);
    world.t[0] = effect->pos.vx;
    world.t[1] = effect->pos.vy;
    world.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicRing.color = effect->frame * 200;
    g_MagicRing.model = g_MagicRingModels[effect->type];
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicRing, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame == RING_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// One of eight narrow beams of light that lean to all sides: it gets longer, turns about the y axis and fades.
void MagicDrawPetal(void) {
    MATRIX world;
    MATRIX view;
    SVECTOR angles;
    MagicJumpEffect* effect = CURRENT_EFFECT;

    g_MagicPetal.color = effect->frame >= PETAL_GROW_FRAMES ? (effect->frame - PETAL_GROW_FRAMES) * 200 : 0;
    angles.vx = effect->angles.vx + ((rsin(effect->frame << 9) << 6) >> 12) * effect->type;
    angles.vy = effect->angles.vy;
    angles.vz = 0;
    RotMatrixYXZ(&angles, &world);
    g_MagicPetalScale.vy = effect->height;
    ScaleMatrix(&world, &g_MagicPetalScale);
    world.t[0] = effect->pos.vx;
    world.t[1] = effect->pos.vy;
    world.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicPetal, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame < PETAL_GROW_FRAMES) {
            effect->height += 120;
        }
        effect->angles.vy += effect->turn;
        effect->frame++;
        if (effect->frame == PETAL_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawShards(void) {
    MATRIX world;
    MATRIX spin;
    MATRIX view;
    MagicJumpEffect* effect = CURRENT_EFFECT;

    RotMatrixYXZ(&g_MagicShardsAngles, &world);
    ScaleMatrix(&world, &g_MagicShardsScale);
    world.t[0] = effect->pos.vx;
    world.t[1] = effect->pos.vy;
    world.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    RotMatrixYXZ(&g_MagicShardsAngles, &spin);
    RotMatrixX(effect->frame << 8, &spin);
    SetFarColor(0, 0, 0);
    g_MagicShards.color = 0x80 - effect->frame * 6;
    g_MagicPrimBuffer = MagicAddScatteredPrims(&g_MagicShards, (ScatterBucket*)g_CurrentDb->ot, 12, g_MagicPrimBuffer,
                                               g_MagicShardOffsets, &view, &spin);
    if (!g_BattlePaused) {
        MagicMoveShards();
        effect->frame++;
        if (effect->frame == SHARD_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
