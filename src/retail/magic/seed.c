//! PSYQ=3.3 CC1=2.6.3
#include "seed.h"

#define HIT_FRAME 8 // of a seed

extern VECTOR g_MagicSeedScale;
extern ModelRenderDesc g_MagicSeed;
extern ModelRenderDesc g_MagicSmallSeed;

void MagicDrawSeed(void) {
    MATRIX matrix;
    MATRIX view;
    SVECTOR rotation;
    MagicSeedEffect* effect = CURRENT_EFFECT;
    s16 angle;
    s16 speed;

    rotation.vx = effect->pitch;
    rotation.vy = effect->yaw;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    ScaleMatrix(&matrix, &g_MagicSeedScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicSeed.clut = 0;
    g_MagicSeed.color = 0x80;
    if (effect->shape != 0) {
        g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicSeed, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    } else {
        g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicSmallSeed, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    }
    if (!g_BattlePaused) {
        if (effect->frame == HIT_FRAME) {
            angle = rand() & 0xFFF;
            speed = rand() % 6;
            effect->velocity.vx = (rcos(angle) * speed) >> 8;
            effect->velocity.vz = (rsin(angle) * speed) >> 8;
            effect->velocity.vy = -0x100;
            effect->pitch = rand() & 0xFFF;
            effect->yaw = rand() & 0xFFF;
        }
        if (effect->frame > HIT_FRAME) {
            effect->pitch += 0x80;
            effect->velocity.vy += 52;
        }
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (effect->pos.vy > 0) {
            effect->pos.vy = 0;
            effect->velocity.vy = -(effect->velocity.vy >> 1);
        }
        if (++effect->frame == 30) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdatePath(void) {
    MagicSeedEffect* effect = CURRENT_EFFECT;
    MagicSeedEffect* child;
    SVECTOR rotation;
    SVECTOR offset;
    SVECTOR velocity;
    MATRIX facing;
    s32 flag;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame < 15) {
        rotation.vy = ratan2(effect->velocity.vx - effect->pos.vx, effect->velocity.vz - effect->pos.vz);
        rotation.vx = rotation.vz = 0;
        RotMatrixYXZ(&rotation, &facing);
        facing.t[0] = facing.t[1] = facing.t[2] = 0;
        SetRotMatrix(&facing);
        SetTransMatrix(&facing);
        velocity.vx = (effect->velocity.vx - effect->pos.vx) / HIT_FRAME;
        velocity.vy = (effect->velocity.vy - effect->pos.vy) / HIT_FRAME;
        velocity.vz = (effect->velocity.vz - effect->pos.vz) / HIT_FRAME;
        for (i = 0; i < 2; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSeed)];
            offset.vx = rand() % 300 - 150;
            offset.vy = rand() % 300 - 150;
            offset.vz = rand() % 100 - 50;
            RotTransSV(&offset, &offset, &flag);
            child->pos.vx = effect->pos.vx + offset.vx;
            child->pos.vy = effect->pos.vy + offset.vy;
            child->pos.vz = effect->pos.vz + offset.vz;
            child->velocity.vx = velocity.vx;
            child->velocity.vy = velocity.vy;
            child->velocity.vz = velocity.vz;
            child->yaw = rotation.vy;
            child->pitch = -0x400;
            child->shape = rand() % 2;
        }
    }
    if (effect->frame == 15) {
        BattleQueueTargetImpact(effect->target);
    }
    if (effect->frame >= 9 && effect->frame < 28) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuff)];
        // Original bug, also below: g_BattleHitActor instead of the target, wrong if several units are hit
        BattleGetPartPosition(effect->target, FIRST_BONE(g_BattleHitActor), &child->pos);
        child->pos.vx += rand() % 800 - 400;
        child->pos.vy += rand() % 800 - 400;
        child->pos.vz += rand() % 800 - 400;
        child->shape = 0x3000; // never read: a puff has a fixed size
        child->depth = -g_BattleModels[g_BattleHitActor].collisionRadius;
    }
    if (++effect->frame == 40) {
        effect->startFrame = EFFECT_DONE;
    }
}
