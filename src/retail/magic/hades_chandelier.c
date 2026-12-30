//! PSYQ=3.3 CC1=2.6.3
#include "hades.h"
#include "draw_model.h"

#define CHANDELIER_FADE_IN 12 // frames

extern s32 g_MagicChandelierModel[];
extern s32 g_MagicChainModel[];

// The chandelier that swings on its chain over the scene, with a fire above each of its four arms.
void MagicDrawChandelier(void) {
    SVECTOR rot;
    SVECTOR pivot;
    MATRIX mat;
    MATRIX swing;
    VECTOR scale;
    HadesChandelierEffect* slot;
    ModelRenderDesc* desc;

    slot = &CURRENT_EFFECT->chandelier;
    rot.vx = 0;
    rot.vy = 612;
    rot.vz = 0;
    RotMatrix(&rot, &mat);
    pivot.vx = 0;
    pivot.vy = 2100;
    pivot.vz = 0;
    rot.vx = slot->tilt;
    rot.vy = 300;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &swing);
    MulMatrix2(&swing, &mat);
    ApplyMatrix(&swing, &pivot, (VECTOR*)mat.t);
    mat.t[1] -= 6600;
    scale.vx = scale.vy = scale.vz = 5718;
    ScaleMatrix(&mat, &scale);
    CompMatrix(&g_MagicWorldMat, &mat, &g_MagicChandelierMat);
    SetRotMatrix(&g_MagicChandelierMat);
    SetTransMatrix(&g_MagicChandelierMat);

    desc = SCRATCH_MODEL;
    SET_MODEL_DESC(desc, g_MagicChandelierModel, MODEL_DEPTH_CUE, 0, BLEND_ADD, 0);
    if (slot->frame < CHANDELIER_FADE_IN) {
        desc->flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
        desc->color = 0x1000 - slot->frame * (0x1000 / CHANDELIER_FADE_IN);
    }
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(desc, g_CurrentDb->ot, 12, g_BattlePrim);
    desc->model = g_MagicChainModel;
    desc->flags = MODEL_DEPTH_CUE | MODEL_NO_CULL;
    g_BattlePrim = BattleModelAddPrims(desc, g_CurrentDb->ot, 12, g_BattlePrim);
    if (g_MagicFinished < 0) {
        slot->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        slot->tilt = (rcos(slot->phase) * 200) >> 12;
        slot->phase += 64;
        slot->frame++;
    }
}

// The chandelier and its four fires.
void MagicSpawnChandelier(void) {
    EffectSlot* slot;
    HadesEffect* child;
    s32 i;

    if (!g_BattlePaused) {
        slot = &CURRENT_EFFECT->base;
        if (slot->frame == 2) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawChandelier)];
            child->chandelier.tilt = 200;
            child->chandelier.phase = 64;
            for (i = 0; i < FIRE_COUNT; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateChandelierFire)];
                child->fire.sideA = rand() % 2;
                child->fire.sideB = child->fire.sideA ^ 1;
                child->fire.firstPicture = rand() % FIRE_CYCLE;
                child->fire.pulse = (rand() % 4) << 10;
                child->fire.index = i;
            }
            slot->startFrame = EFFECT_DONE;
        }
        slot->frame++;
    }
}
