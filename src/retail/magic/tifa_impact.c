//! PSYQ=3.3 CC1=2.6.3
#include "tifa.h"

extern s32 g_MagicImpactCrownModel[];
extern s32 g_MagicImpactDomeModel[];

// Where Meteor Strike throws the target down: a low crown that opens upwards.
void MagicDrawImpactCrown(void) {
    SVECTOR rot;
    MATRIX mat;
    VECTOR scale;
    TifaBlastEffect* effect = &CURRENT_EFFECT->blast;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    PLACE_MODEL(rot, mat, scale, effect->pos, effect->scale);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicImpactCrownModel, MODEL_SEMI_TRANS, 0x80, BLEND_ADD, 0);
    if (effect->frame >= effect->fadeStart) {
        SCRATCH_MODEL->color = 0x80 - FADE_PROGRESS(effect, 0x80);
    }
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= effect->duration) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->scale += effect->scaleVel;
        effect->scaleVel -= effect->scaleVel / 6;
        effect->frame++;
    }
}

// The turning half sphere over it.
void MagicDrawImpactDome(void) {
    SVECTOR rot;
    MATRIX mat;
    VECTOR scale;
    TifaBlastEffect* effect = &CURRENT_EFFECT->blast;

    rot.vx = 0;
    rot.vy = effect->rotY;
    rot.vz = 0;
    RotMatrix(&rot, &mat);
    mat.t[0] = effect->pos.vx;
    mat.t[1] = effect->pos.vy;
    mat.t[2] = effect->pos.vz;
    scale.vx = scale.vy = scale.vz = effect->scale;
    scale.vy += effect->scale >> 2;
    ScaleMatrix(&mat, &scale);
    CompMatrix(&g_BattleWorldView.m, &mat, &mat);
    SetRotMatrix(&mat);
    SetTransMatrix(&mat);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicImpactDomeModel, MODEL_SEMI_TRANS, 0x80, BLEND_ADD, effect->clut);
    if (effect->frame >= effect->fadeStart) {
        SCRATCH_MODEL->color = 0x80 - FADE_PROGRESS(effect, 0x80);
    }
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= effect->duration) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->scale += effect->scaleVel;
        effect->scaleVel -= effect->scaleVel / 6;
        effect->rotY += effect->rotYVel;
        effect->rotYVel -= effect->rotYVel / 6;
        effect->frame++;
    }
}
