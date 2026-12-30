//! PSYQ=3.3 CC1=2.6.3
#include "slipl.h"
#include "draw_model.h"

extern s32 g_MagicStar[];
extern BattleSpriteDesc g_MagicSpark;
extern MATRIX g_MagicSparkMatrix;

// Turns about itself and grows as it spirals inwards and up.
void MagicDrawStar(void) {
    MagicSleepEffect* effect = CURRENT_EFFECT;
    ModelRenderDesc* model = SCRATCH_MODEL;
    SVECTOR rotation;
    SVECTOR orbit;
    SVECTOR offset;
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    s32 frame;

    rotation.vx = 0x800;
    rotation.vy = effect->spin + 0x400;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    orbit.vx = 0;
    orbit.vy = effect->angle;
    orbit.vz = 0;
    RotMatrixYXZ(&orbit, &view);
    offset.vx = effect->radius;
    offset.vy = 0;
    offset.vz = 0;
    ApplyMatrix(&view, &offset, (VECTOR*)matrix.t);
    matrix.t[0] += effect->pos.vx;
    matrix.t[1] += effect->pos.vy;
    matrix.t[2] += effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    scale.vx = scale.vy = scale.vz = effect->size;
    ScaleMatrix(&view, &scale);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SET_MODEL_DESC(model, g_MagicStar, MODEL_SEMI_TRANS, 0x80, BLEND_ADD, 0);
    frame = effect->frame;
    if (frame < 6) {
        SCRATCH_MODEL->color -= (6 - frame) * 21;
    } else if (frame >= HIT_FRAME) {
        SCRATCH_MODEL->color -= (frame - HIT_FRAME) * 7;
    }
    g_MagicPrimBuffer = BattleModelAddPrims(model, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= STAR_LAST_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame == HIT_FRAME) {
            BattleQueueTargetImpact(effect->target);
        }
        effect->spin -= 0x100;
        if (effect->frame >= 32) {
            effect->spin += (effect->frame - 32) * 11;
        }
        effect->angle -= 0x100;
        effect->radius -= effect->radiusStep;
        if (effect->radius <= 0) {
            effect->radius = 0;
        }
        effect->pos.vy -= effect->rise;
        if (effect->frame >= HIT_FRAME) {
            effect->pos.vy -= effect->rise;
        }
        effect->size += effect->growth;
        if (effect->frame >= HIT_FRAME) {
            effect->size += effect->growth >> 1;
        }
        effect->frame++;
    }
}

void MagicDrawSpark(void) {
    MagicSleepEffect* effect = CURRENT_EFFECT;

    g_MagicSpark.u = effect->frame * 32;
    g_MagicSparkMatrix.m[0][0] = effect->radiusStep;
    g_MagicSparkMatrix.m[1][1] = effect->rise;
    BattleSetMatrixPosition(&effect->pos, -(effect->radiusStep >> 4), &g_MagicSparkMatrix);
    SetRotMatrix(&g_MagicSparkMatrix);
    SetTransMatrix(&g_MagicSparkMatrix);
    g_MagicPrimBuffer = BattleEffectSpriteAdd(&g_MagicSpark, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame >= 7) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdateSparks(void) {
    MagicSleepEffect* effect;
    MagicSleepEffect* spark;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame >= 9) {
        for (i = 0; i < 2; i++) {
            spark = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSpark)];
            spark->pos.vx = effect->pos.vx + rand() % effect->radiusStep - effect->radius;
            spark->pos.vy = effect->pos.vy + rand() % effect->radiusStep - effect->radius;
            spark->pos.vz = effect->pos.vz + rand() % effect->radiusStep - effect->radius;
            spark->radiusStep = spark->rise = effect->rise;
        }
    }
    if (effect->frame >= 31) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}
