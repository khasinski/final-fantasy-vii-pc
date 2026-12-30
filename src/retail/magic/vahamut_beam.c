//! PSYQ=3.3 CC1=2.6.3
#include "vahamut.h"

// In the scratchpad.
typedef struct {
    VECTOR scale;
    SVECTOR pad10;
    MATRIX matrix;
} MagicHaloWork;

typedef struct {
    SVECTOR vector;
    MATRIX view;
    MATRIX matrix;
} MagicBeamWork;

#define BEAM_LENGTH 15000

extern MagicHaloWork* g_MagicHaloWork;
extern MagicBeamWork* g_MagicBeamWork;

// The pillar of light above the dragon, which gets longer as it comes down, and a storm of clouds that turns and
// flickers around its foot. Both fade.
void MagicDrawPillar(void) {
    VahamutEffect* effect = CURRENT_EFFECT;
    s32 fade;
    s32 height;
    s32 angle;

    fade = (effect->frame << 12) / 55;
    height = ((g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vy + 27500) << 12) / 2000;
    g_MagicPillarScale.vy = height > 0x7FFF ? 0x7FFF : height;
    angle = effect->frame * 128;
    g_MagicPillarAngle.vy = angle;
    RotMatrixYXZ(&g_MagicPillarAngle, SCRATCH_MATRIX);
    ScaleMatrix(SCRATCH_MATRIX, &g_MagicPillarScale);
    SCRATCH_MATRIX->t[0] = g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vx;
    SCRATCH_MATRIX->t[1] = g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vy + 2000;
    SCRATCH_MATRIX->t[2] = g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vz;
    CompMatrix(&g_BattleWorldView.m, SCRATCH_MATRIX, SCRATCH_MATRIX);
    SetRotMatrix(SCRATCH_MATRIX);
    SetTransMatrix(SCRATCH_MATRIX);
    SetFarColor(0, 0, 0);
    g_MagicPillar.color = fade;
    g_BattlePrim = BattleModelAddPrims(&g_MagicPillar, g_CurrentDb->ot, 12, g_BattlePrim);
    MulMatrix0(&g_MagicView, &g_MagicStormMatrix, SCRATCH_MATRIX);
    SetRotMatrix(SCRATCH_MATRIX);
    if (g_MagicStormFlicker) {
        g_MagicStorm.color = fade;
    } else {
        g_MagicStorm.color = fade + ((FP12_ONE - fade) * 256 >> 12);
    }
    g_MagicStormFlicker ^= 1;
    g_BattlePrim = BattleModelAddPrims(&g_MagicStorm, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        if (++effect->frame >= 55) {
            effect->startFrame = EFFECT_DONE;
        }
        effect->pos.vy += effect->rot.vy; // nothing reads it
        RotMatrixY(-160, &g_MagicStormMatrix);
    }
}

// A halo that grows at one place of the beam and fades
void MagicDrawHalo(void) {
    VahamutEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 scale;

    if (frame < 5) {
        g_MagicHalo.color = 0;
    } else if ((frame -= 5) < 5) {
        g_MagicHalo.color = (frame << 12) / 5;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    CompMatrix(&g_MagicView, effect->matrix, &g_MagicHaloWork->matrix);
    g_MagicHaloPlace.t[2] = -effect->pos.vz;
    CompMatrix(&g_MagicHaloWork->matrix, &g_MagicHaloPlace, &g_MagicHaloWork->matrix);
    scale = MagicEaseCamera((effect->frame << 12) / 10, 0x3FF);
    g_MagicHaloWork->scale.vx = g_MagicHaloWork->scale.vy = g_MagicHaloWork->scale.vz = scale * 0x1200 >> 12;
    ScaleMatrix(&g_MagicHaloWork->matrix, &g_MagicHaloWork->scale);
    SetRotMatrix(&g_MagicHaloWork->matrix);
    SetTransMatrix(&g_MagicHaloWork->matrix);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicHalo, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// The beam grows out of the mouth, leaves halos on its way and draws itself in from behind at the end.
void MagicDrawBeam(void) {
    VahamutEffect* effect = CURRENT_EFFECT;
    VahamutEffect* child;
    s32 frame;
    s32 reach;
    s32 length;
    s32 t;
    s32 stretch;

    CompMatrix(&g_MagicView, &g_MagicBeamPlace, &g_MagicBeamWork->view);
    if (effect->frame == 0) {
        g_MagicBeamWork->vector.vx = 0x630;
        g_MagicBeamWork->vector.vy = 0;
        g_MagicBeamWork->vector.vz = 0;
        RotMatrixYXZ(&g_MagicBeamWork->vector, &g_MagicBeamPlace);
    }
    frame = effect->frame;
    if (frame < 30) {
        g_MagicBeamHead.color = g_MagicBeam.color = 0;
        t = (frame << 12) / 30;
        length = t * BEAM_LENGTH >> 12;
        reach = length;
        if (!g_BattlePaused && frame % 5 == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawHalo)];
            child->matrix = &g_MagicBeamPlace;
            child->pos.vz = length;
        }
    } else if ((frame -= 30) < 5) {
        reach = BEAM_LENGTH;
        t = (frame << 12) / 5;
        length = (-(t * BEAM_LENGTH) >> 12) + BEAM_LENGTH;
        g_MagicBeamHead.color = g_MagicBeam.color = t;
        if (!g_BattlePaused && frame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawGlow)];
            g_MagicBeamWork->vector.vx = 0;
            g_MagicBeamWork->vector.vy = 0;
            g_MagicBeamWork->vector.vz = -BEAM_LENGTH;
            ApplyMatrixSV(&g_MagicBeamWork->view, &g_MagicBeamWork->vector, &g_MagicBeamWork->vector);
            // Original bug: this place is seen from the camera already, and MagicDrawGlow applies g_MagicView again.
            child->pos.vx = g_MagicBeamWork->vector.vx + g_MagicBeamWork->view.t[0];
            child->pos.vy = g_MagicBeamWork->vector.vy + g_MagicBeamWork->view.t[1];
            child->pos.vz = g_MagicBeamWork->vector.vz + g_MagicBeamWork->view.t[2];
            child->scale = 0x2000;
        }
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    g_MagicBeamHeadPlace.t[2] = -reach + 1000;
    CompMatrix(&g_MagicBeamWork->view, &g_MagicBeamHeadPlace, &g_MagicBeamWork->matrix);
    ScaleMatrix(&g_MagicBeamWork->matrix, &g_MagicBeamHeadScale);
    SetRotMatrix(&g_MagicBeamHeadPlace); // not the matrix that was scaled: the head faces the camera in full size
    SetTransMatrix(&g_MagicBeamWork->matrix);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicBeamHead, g_CurrentDb->ot, 12, g_BattlePrim);
    RotMatrixYXZ(&effect->rot, &g_MagicBeamWork->matrix);
    g_MagicBeamWork->matrix.t[0] = 0;
    g_MagicBeamWork->matrix.t[1] = 0;
    g_MagicBeamWork->matrix.t[2] = -reach;
    CompMatrix(&g_MagicBeamWork->view, &g_MagicBeamWork->matrix, &g_MagicBeamWork->matrix);
    stretch = (length << 12) / 1800;
    g_MagicBeamScale.vz = stretch > 0x7FFF ? 0x7FFF : stretch;
    ScaleMatrix(&g_MagicBeamWork->matrix, &g_MagicBeamScale);
    SetRotMatrix(&g_MagicBeamWork->matrix);
    SetTransMatrix(&g_MagicBeamWork->matrix);
    g_BattlePrim = BattleModelAddPrims(&g_MagicBeam, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        effect->rot.vz += 128;
    }
}
