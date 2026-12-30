//! PSYQ=3.3 CC1=2.6.3
#include "quasar.h"

// Repeats its last four pictures until it has faded out.
void MagicDrawBolt(void) {
    MagicQuasarEffect* effect = CURRENT_EFFECT;
    VECTOR unusedScale; // here the scale is a global, MagicDrawBolt of atomic.c has it in this place
    MATRIX matrix;
    MATRIX unused; // the original reserves this space
    MATRIX view;
    s16 level = effect->frame >= 47 ? 55 - effect->frame : 8;
    s16 picture;
    s16 count;

    RotMatrix(&effect->velocity, &matrix);
    MulMatrix0(&g_MagicDirection, &matrix, &matrix);
    g_MagicBoltScale.vy = effect->scale;
    g_MagicBoltScale.vx = g_MagicBoltScale.vz = 0x2000;
    ScaleMatrix(&matrix, &g_MagicBoltScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicBolt.frames = effect->kind == 0 ? &g_MagicBoltFrames : &g_MagicThinBoltFrames;
    picture = g_MagicBoltOrder[effect->kind][effect->step];
    g_MagicBolt.color.r = g_MagicBolt.color.g = g_MagicBolt.color.b = level * 16;
    g_MagicBolt.frameIndex = picture;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicBolt, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        count = effect->kind == 0 ? 20 : 12; // entries of g_MagicBoltOrder[kind]
        if (++effect->step == count) {
            effect->step -= 4;
        }
        if (++effect->frame == 55) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawBall(void) {
    MagicQuasarEffect* effect = CURRENT_EFFECT;
    s16 level = effect->frame >= 7 ? 15 - effect->frame : 8;

    BattleSetBillboardMatrix(&effect->pos, effect->scale, 0);
    g_MagicBall.color.r = g_MagicBall.color.g = g_MagicBall.color.b = level << 4;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBall, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (++effect->frame == 15) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawRing(void) {
    SVECTOR rotation;
    MATRIX view;
    MATRIX matrix;
    MagicQuasarEffect* effect = CURRENT_EFFECT;

    rotation.vx = 0;
    rotation.vy = effect->frame << 8;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    g_MagicRingScale.vx = g_MagicRingScale.vy = g_MagicRingScale.vz = (effect->frame << 8) + 0x1000;
    ScaleMatrix(&matrix, &g_MagicRingScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicRing.color = 128 - effect->frame * 6;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicRing, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == 20) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Leaves a ring where it reaches the ground.
void MagicDrawRock(void) {
    SVECTOR rotation;
    MATRIX view;
    MATRIX matrix;
    MagicQuasarEffect* effect = CURRENT_EFFECT;
    MagicQuasarEffect* child;
    s16 level = effect->frame >= 12 ? 20 - effect->frame : 8;

    rotation.vx = 0;
    rotation.vy = effect->frame << 9;
    rotation.vz = effect->frame << 8;
    RotMatrixYXZ(&rotation, &matrix);
    g_MagicRockScale.vx = g_MagicRockScale.vy = g_MagicRockScale.vz = effect->scale;
    ScaleMatrix(&matrix, &g_MagicRockScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicRock.model = g_MagicRockModels[effect->kind];
    g_MagicRock.color = level << 4;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicRock, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->scale += 128;
        if (effect->pos.vy > -100) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRing)];
            child->pos.vx = effect->pos.vx;
            child->pos.vy = 0;
            child->pos.vz = effect->pos.vz;
            effect->startFrame = EFFECT_DONE;
        }
        if (++effect->frame == 20) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
