//! PSYQ=3.5
#include "antlion.h"

// Of a target
#define SWALLOW_FRAMES (PIT_OPEN_FRAMES + PIT_STAY_FRAMES) // when the pit starts to close
#define SLIDE_DELAY 15
#define SLIDE_FRAMES 60
#define FADE_FRAMES 15

extern AntlionEffect g_BattleEffectSlots[];
extern ModelRenderDesc g_MagicShadow;
extern ModelWork* g_MagicShadowWork;
extern SVECTOR g_MagicSinkRot;
extern AntlionSinkWork* g_MagicSinkWork;

// Keeps a model on the ground of the pit and draws its shadow, which the engine leaves out here. Its callers skip it in
// a pause, so that the shadow is missing then.
void MagicUpdateSinkingModel(BattleModel* model, AntlionEffect* effect) {
    model->rootTrans.vy = effect->pos.vy + MagicGetPitHeight(&model->rootTrans);
    if (effect->specialFlags & BATTLE_MODEL_NO_SHADOW) {
        return;
    }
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

// Those who are not hit sink and come up again.
void MagicSinkBystander(void) {
    AntlionEffect* effect = CURRENT_EFFECT;
    BattleModel* model = &g_BattleModels[effect->startFrame];
    s32 frame;

    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame == 0) {
            effect->pos = model->rootTrans;
            effect->specialFlags = model->specialFlags;
            model->specialFlags |= BATTLE_MODEL_NO_SHADOW;
        } else if (frame < PIT_FRAMES) {
            MagicUpdateSinkingModel(model, effect);
            if (frame == PIT_FRAMES - 1) {
                model->rootTrans.vy = effect->pos.vy;
                model->specialFlags = (model->specialFlags & ~(BATTLE_MODEL_NO_SHADOW | BATTLE_MODEL_HIDDEN)) |
                                      (effect->specialFlags & (BATTLE_MODEL_NO_SHADOW | BATTLE_MODEL_HIDDEN));
            }
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
        effect->frame++;
    }
}

// A target turns around itself and circles the middle faster and faster on its way there, fades to black and is gone.
// All targets share the angle of the circle, so it grows once for each of them.
void MagicSwallowTarget(void) {
    AntlionEffect* effect = CURRENT_EFFECT;
    BattleModel* model = &g_BattleModels[effect->startFrame];
    BattleWeaponModel* weapon = &g_BattleWeaponModels[effect->startFrame];
    s32 frame;
    s32 time;
    s32 ease;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    frame = effect->frame;
    if (frame == 0) {
        effect->pos = model->rootTrans;
        effect->rot = model->rootRot;
        effect->specialFlags = model->specialFlags;
        model->specialFlags |= BATTLE_MODEL_NO_SHADOW;
    } else {
        time = frame;
        if (time < SWALLOW_FRAMES) {
            MagicUpdateSinkingModel(model, effect);
            if (time >= SLIDE_DELAY) {
                time -= SLIDE_DELAY;
                if (time < SLIDE_FRAMES) {
                    if (time == 0) {
                        BattleQueueTargetImpact(effect->startFrame);
                    }
                    time = (time << 12) / SLIDE_FRAMES;
                    ease = MagicEaseCamera(time, -767);
                    g_MagicSinkRot.vy += (time * 256) >> 12;
                    RotMatrix(&g_MagicSinkRot, &g_MagicSinkWork->mat);
                    g_MagicSinkWork->pos.vx = (effect->pos.vx * (FP12_ONE - ease)) >> 12;
                    g_MagicSinkWork->pos.vy = 0;
                    g_MagicSinkWork->pos.vz = ((effect->pos.vz - g_MagicPlace.t[2]) * (FP12_ONE - ease)) >> 12;
                    ApplyMatrixSV(&g_MagicSinkWork->mat, &g_MagicSinkWork->pos, &g_MagicSinkWork->turned);
                    model->rootTrans.vx = g_MagicSinkWork->turned.vx;
                    model->rootTrans.vz = g_MagicSinkWork->turned.vz + g_MagicPlace.t[2];
                    model->rootRot.vy += 256;
                } else {
                    time -= SLIDE_FRAMES;
                    if (time < FADE_FRAMES) {
                        model->colorR = model->colorG = model->colorB = 0;
                        time = (time << 12) / FADE_FRAMES;
                        model->blendAlpha = time;
                        for (i = 0; i < model->numBones; i++) {
                            model->boneFlags[i] |= MODEL_SEMI_TRANS;
                        }
                        for (i = 0; i < weapon->numBones; i++) {
                            weapon->boneFlags[i] |= MODEL_SEMI_TRANS;
                        }
                        model->rootRot.vy += 256;
                    }
                }
            }
        } else {
            model->rootTrans = effect->pos;
            model->rootRot = effect->rot;
            model->specialFlags |= BATTLE_MODEL_INACTIVE;
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    effect->frame++;
}
