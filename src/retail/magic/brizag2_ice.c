//! PSYQ=3.3 CC1=2.6.3
#include "brizag2.h"

extern MagicIceEffect g_BattleEffectSlots[];

#define BASIN_GROW_FRAMES 18
#define BASIN_BREAK_FRAME 36
#define BASIN_FRAMES 50
#define ROCK_FALL_FRAMES 2
#define ROCK_FRAMES 16

// A basin with its rim on the ground. It grows, stands, and breaks when the rock has hit it.
void MagicDrawBasin(void) {
    SVECTOR angles;
    MATRIX matrix;
    VECTOR scale;
    MagicIceEffect* effect = CURRENT_EFFECT;

    angles.vx = 0;
    angles.vy = 0;
    angles.vz = 0;
    RotMatrix(&angles, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    scale.vx = scale.vy = scale.vz = effect->scale;
    ScaleMatrix(&matrix, &scale);
    ICE_WORK->model = g_MagicIceBasin;
    ICE_WORK->otLen = 12;
    ICE_WORK->ot = g_CurrentDb->ot;
    ICE_WORK->prim = g_MagicPrimBuffer;
    ICE_WORK->depthCue = 0;
    SetFarColor(0, 0, 0);
    if (effect->frame < BASIN_BREAK_FRAME) {
        CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        g_MagicPrimBuffer = MagicAddIce(ICE_WORK, 0);
    } else {
        CompMatrix(&g_BattleWorldView.m, &matrix, &ICE_WORK->view);
        ICE_WORK->shards = g_MagicBasinShards;
        g_MagicPrimBuffer = MagicAddShards(ICE_WORK, 0);
    }
    if (effect->frame >= BASIN_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame < BASIN_GROW_FRAMES) {
            effect->scale += effect->growth;
        }
        effect->frame++;
    }
}

// A rock of ice. It falls into the basin and breaks at once.
void MagicDrawRock(void) {
    SVECTOR angles;
    MATRIX matrix;
    VECTOR scale;
    MagicIceEffect* effect = CURRENT_EFFECT;

    angles.vx = 0;
    angles.vy = 0;
    angles.vz = 0;
    RotMatrix(&angles, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy + effect->offset;
    matrix.t[2] = effect->pos.vz;
    scale.vx = scale.vy = scale.vz = effect->scale;
    ScaleMatrix(&matrix, &scale);
    ICE_WORK->model = g_MagicRock;
    ICE_WORK->otLen = 12;
    ICE_WORK->ot = g_CurrentDb->ot;
    ICE_WORK->prim = g_MagicPrimBuffer;
    ICE_WORK->depthCue = 0;
    SetFarColor(0, 0, 0);
    if (effect->frame < ROCK_FALL_FRAMES) {
        CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        g_MagicPrimBuffer = MagicAddIce(ICE_WORK, 0);
    } else {
        CompMatrix(&g_BattleWorldView.m, &matrix, &ICE_WORK->view);
        ICE_WORK->shards = g_MagicRockShards;
        g_MagicPrimBuffer = MagicAddShards(ICE_WORK, 0);
    }
    if (effect->frame >= ROCK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame < ROCK_FALL_FRAMES) {
            effect->offset += effect->speed;
        }
        effect->frame++;
    }
}
