//! PSYQ=3.3 CC1=2.6.3
#include "sailess.h"
#include "draw_model.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 angle;
    s16 facing;
    s16 distance;
    s16 step;
    s16 scale;
    s16 growth;
    s16 target;
    s16 pad1A[3];
} HOST_SLOT MagicDiscEffect;

extern MagicDiscEffect g_BattleEffectSlots[];
extern s32 g_MagicDiscModel[];

// Grows in front of the target in one turn, then moves into its middle and fades. It hits on the way.
void MagicDrawDisc(void) {
    MagicDiscEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    SVECTOR facing;
    SVECTOR offset;
    MATRIX matrix;
    MATRIX turn;
    VECTOR scale;

    rotation.vx = 0;
    rotation.vy = effect->facing;
    rotation.vz = effect->angle;
    RotMatrix(&rotation, &matrix);
    facing.vx = 0;
    facing.vy = effect->facing;
    facing.vz = 0;
    RotMatrix(&facing, &turn);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = -effect->distance;
    ApplyMatrix(&turn, &offset, (VECTOR*)matrix.t);
    matrix.t[0] += effect->pos.vx;
    matrix.t[1] += effect->pos.vy;
    matrix.t[2] += effect->pos.vz;
    scale.vx = scale.vy = scale.vz = effect->scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicDiscModel, 0, 0x80, BLEND_ADD, 0);
    if (effect->frame >= 12) {
        SCRATCH_MODEL->flags = MODEL_SEMI_TRANS;
        SCRATCH_MODEL->color -= (effect->frame - 12) * 8;
    }
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 28) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame == 20) {
            BattleQueueTargetImpact(effect->target);
        }
        if (effect->frame < 8) {
            effect->angle += 0x200;
            effect->scale += effect->growth;
        } else if (effect->frame >= 12) {
            effect->distance -= effect->step;
        }
        effect->frame++;
    }
}

// The disc for one target, sized to it.
void MagicSpawnDisc(s32 target, s32 caster) {
    MagicDiscEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDisc)];
    s32 radius;

    BattleGetPartPosition(target, FIRST_BONE(target), &effect->pos);
    effect->angle = 0;
    effect->facing = g_BattleModels[target].rootRot.vy;
    radius = g_BattleModels[target].collisionRadius + 224;
    if (radius > MAX_UNIT_RADIUS) {
        radius = MAX_UNIT_RADIUS;
    }
    effect->distance = radius;
    effect->step = radius / 16;
    effect->scale = 0;
    if (radius > MAX_UNIT_RADIUS_SMALL) {
        radius = MAX_UNIT_RADIUS_SMALL;
    }
    effect->growth = (radius << 12) / 2000; // it grows for eight frames, and the model has a radius of 250
    effect->target = target;
}
