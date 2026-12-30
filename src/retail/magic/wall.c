//! PSYQ=3.3 CC1=2.6.3
#include "wall.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR rotation;
    s16 target;
    s16 pad16[5];
} HOST_SLOT MagicBarrierEffect;

extern MagicBarrierEffect g_BattleEffectSlots[];
extern ModelRenderDesc g_MagicBarrier;
extern ModelRenderDesc g_MagicEcho;

// Dims the wall by g_MagicBarrierFade as well and places it.
#define PLACE_WALL()                                                                                                   \
    fade += ((FP12_ONE - fade) * g_MagicBarrierFade) >> 12;                                                              \
    RotMatrixYXZ(&effect->rotation, &matrix);                                                                          \
    matrix.t[0] = effect->pos.vx;                                                                                      \
    matrix.t[1] = effect->pos.vy;                                                                                      \
    matrix.t[2] = effect->pos.vz;                                                                                      \
    ScaleMatrix(&matrix, &scale);                                                                                      \
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);                                                                \
    SetRotMatrix(&matrix);                                                                                             \
    SetTransMatrix(&matrix);                                                                                           \
    SetFarColor(0, 0, 0)

#define SPAWN_WALL(callback)                                                                                           \
    child = &g_BattleEffectSlots[BattleEffectRegister(callback)];                                                      \
    child->rotation = effect->rotation;                                                                                \
    child->pos = effect->pos

// The barrier shrinks to its size as it appears, stays and fades.
void MagicDrawBarrier(void) {
    MagicBarrierEffect* effect = CURRENT_EFFECT;
    s32 frame;
    s32 size;
    s32 fade;
    VECTOR scale;
    MATRIX matrix;

    if (effect->frame < 16) {
        size = -(effect->frame << 13) / 16 + 0x3000;
    } else {
        size = 0x1000;
    }
    scale.vx = scale.vy = scale.vz = (size * g_MagicBarrierScale) >> 12;
    frame = effect->frame;
    if (frame < 8) {
        fade = 0x1000 - (frame << 9);
    } else {
        frame -= 8;
        if (frame < 16) {
            fade = 0;
        } else {
            frame -= 16;
            if (frame < 8) {
                fade = frame << 9;
            }
        }
    }
    PLACE_WALL();
    g_MagicBarrier.color = fade;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBarrier, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame >= 32) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Two of these follow the barrier: they shrink all the time and fade out as they reach its size.
void MagicDrawEcho(void) {
    MagicBarrierEffect* effect = CURRENT_EFFECT;
    s32 frame;
    s32 size;
    s32 fade;
    VECTOR scale;
    MATRIX matrix;

    size = -(effect->frame << 13) / 16 + 0x3000;
    scale.vx = scale.vy = scale.vz = (size * g_MagicBarrierScale) >> 12;
    frame = effect->frame;
    if (frame < 8) {
        fade = 0x1000 - (frame << 9);
    } else {
        frame -= 8;
        if (frame < 8) {
            fade = frame << 9;
        }
    }
    PLACE_WALL();
    g_MagicEcho.color = fade;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicEcho, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame >= 16) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The barrier, two echoes of it and the hit
void MagicUpdateBarrier(void) {
    MagicBarrierEffect* effect = CURRENT_EFFECT;
    MagicBarrierEffect* child;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        SPAWN_WALL(MagicDrawBarrier);
    }
    if (effect->frame == 4) {
        SPAWN_WALL(MagicDrawEcho);
    }
    if (effect->frame == 8) {
        SPAWN_WALL(MagicDrawEcho);
    }
    if (effect->frame == 16) {
        BattleQueueTargetImpact(effect->target);
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

// It stands in front of the target.
void MagicSpawnBarrier(s32 target, s32 caster) {
    MagicBarrierEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateBarrier)];
    BattleModel* model = &g_BattleModels[target];

    BattleGetPartPosition(target, model->boneIndices[0], &effect->pos);
    effect->pos.vx -= (rsin(model->rootRot.vy) * model->collisionRadius) >> 12;
    effect->pos.vz -= (rcos(model->rootRot.vy) * model->collisionRadius) >> 12;
    effect->rotation = model->rootRot;
    effect->target = target;
}
