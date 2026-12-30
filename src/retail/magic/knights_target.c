//! PSYQ=3.3 CC1=2.6.3
#include "knights.h"

// Phases, in frames
#define SINK_FRAMES 39
#define FALL_FRAMES 30
#define FLOAT_FRAMES 955
// Hide the normal model one frame before the dome appears. On the final frame of the
// shatter effect this callback restores the model and its original shadow flags.
#define HIDE_FRAMES (SHARD_SHAKE_FRAMES + SHARD_FLIGHT_FRAMES)

#define FALL_DEPTH 25000 // the target falls no deeper

typedef struct {
    s16 index; // of the unit; EFFECT_DONE at the end, in the place of startFrame
    s16 frame;
    SVECTOR pos;
    s16 angle; // where the floating starts in its wave
    s16 speed;
    s16 height; // where it floats: the root bone is at 0
    s16 pad12[5];
    s16 specialFlags;
    s16 pad1E;
} HOST_SLOT KnightTargetEffect;

extern KnightTargetEffect g_BattleEffectSlots[];
KnightTargetEffect* g_MagicFallingTargets[10];
extern ModelRenderDesc g_MagicShadow;
extern ModelWork* g_MagicShadowWork; // rotation is also the position of the root bone

// A target sinks with the ground, falls, and floats until the stage comes back. It is hidden while the dome breaks and
// then stands in its old place again.
void MagicUpdateFallingTarget(void) {
    KnightTargetEffect* effect = CURRENT_EFFECT;
    BattleModel* model = &g_BattleModels[effect->index];
    KnightTargetEffect* leader;
    s32 frame;
    s32 angle;
    s32 height;
    s32 dx;
    s32 dz;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        effect->pos = model->rootTrans;
        effect->specialFlags = model->specialFlags;
        model->specialFlags |= BATTLE_MODEL_NO_SHADOW;
        BattleGetMatrixPosition(&model->bones[model->boneIndices[0]].m, &g_MagicShadowWork->rotation);
        effect->height = effect->pos.vy - g_MagicShadowWork->rotation.vy;
    }
    if (!((g_MagicFollowers >> effect->index) & 1)) {
        angle = effect->angle;
        height = effect->height;
    } else {
        leader = g_MagicFallingTargets[g_MagicLeaders[effect->index]];
        angle = leader->angle;
        height = leader->height;
    }
    frame = effect->frame;
    if (frame < SINK_FRAMES) {
        dx = model->rootTrans.vx - g_MagicPlace.t[0];
        dz = model->rootTrans.vz - g_MagicPlace.t[2];
        // original bug: MagicGetGroundHeight divides the distance by 48 too
        model->rootTrans.vy = effect->pos.vy + MagicGetGroundHeight(SquareRoot0(dx * dx + dz * dz) / 48);
        if (!(effect->specialFlags & BATTLE_MODEL_NO_SHADOW)) {
            g_MagicShadowWork->rotation.vx = g_MagicShadowWork->rotation.vy = g_MagicShadowWork->rotation.vz = 0;
            RotMatrixYXZ(&g_MagicShadowWork->rotation, &g_MagicShadowWork->matrix);
            if (model->shadowOffsetZ == -1) {
                // original bug: x gets the height too
                g_MagicShadowWork->matrix.t[0] = g_MagicShadowWork->matrix.t[1] = -effect->pos.vy;
                g_MagicShadowWork->matrix.t[2] = 0;
            } else {
                g_MagicShadowWork->matrix.t[0] = model->bones[0].trans.vx;
                g_MagicShadowWork->matrix.t[1] = -effect->pos.vy;
                g_MagicShadowWork->matrix.t[2] = model->bones[0].trans.vz + model->shadowOffsetZ;
            }
            g_MagicShadowWork->scale.vx = model->shadowScaleX;
            g_MagicShadowWork->scale.vy = 0;
            g_MagicShadowWork->scale.vz = model->shadowScaleZ;
            ScaleMatrix(&g_MagicShadowWork->matrix, &g_MagicShadowWork->scale);
            CompMatrix(&model->rootMatrix, &g_MagicShadowWork->matrix, &g_MagicShadowWork->matrix);
            SetRotMatrix(&g_MagicShadowWork->matrix);
            SetTransMatrix(&g_MagicShadowWork->matrix);
            BattleAddDrawModePrim(OT_BACK, BLEND_ADD);
            g_BattlePrim = BattleModelAddPrims(&g_MagicShadow, OT_BACK, 0, g_BattlePrim);
            BattleAddDrawModePrim(OT_BACK, BLEND_SUBTRACT);
        }
    } else if ((frame -= SINK_FRAMES) < FALL_FRAMES) {
        if (frame == 0) {
            effect->speed = 0;
        }
        model->rootTrans.vy += effect->speed;
        if (model->rootTrans.vy > FALL_DEPTH) {
            model->rootTrans.vy = FALL_DEPTH;
        }
        effect->speed += 50;
    } else if ((frame -= FALL_FRAMES) < FLOAT_FRAMES) {
        model->rootTrans.vy = height + ((rsin(angle + frame * 128) * 50) >> 12);
    } else if ((frame -= FLOAT_FRAMES) < HIDE_FRAMES) {
        if (frame == 0) {
            model->rootTrans.vy = height;
            model->specialFlags |= BATTLE_MODEL_HIDDEN;
        }
    } else {
        model->rootTrans = effect->pos;
        model->specialFlags = (model->specialFlags & ~(BATTLE_MODEL_NO_SHADOW | BATTLE_MODEL_HIDDEN)) |
                              (effect->specialFlags & (BATTLE_MODEL_NO_SHADOW | BATTLE_MODEL_HIDDEN));
        effect->index = EFFECT_DONE;
        return;
    }
    effect->frame++;
}

void MagicSpawnFallingTarget(s32 index) {
    KnightTargetEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateFallingTarget)];

    effect->index = index;
    effect->angle = rand() & 0xFFF;
    g_MagicFallingTargets[index] = effect;
}

// Like BattleComputeRelativeMatrix, but it multiplies the rotations in the other order. Not called by any code.
void MagicRelativeMatrix(MATRIX* base, MATRIX* target, MATRIX* out) {
    out->t[0] = target->t[0] - base->t[0];
    out->t[1] = target->t[1] - base->t[1];
    out->t[2] = target->t[2] - base->t[2];
    TransposeMatrix(base, out);
    ApplyMatrixLV(out, (VECTOR*)out->t, (VECTOR*)out->t);
    MulMatrix2(target, out);
}
