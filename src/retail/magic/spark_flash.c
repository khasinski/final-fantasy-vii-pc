//! PSYQ=3.3 CC1=2.6.3
#include "spark.h"
#include "draw_model.h"

extern s32 g_MagicFlashModel[];
extern s32 g_MagicGlowModel[];
extern s32 g_MagicFlashScales[];

void MagicDrawFlash(void) {
    MagicSparkEffect* effect = CURRENT_EFFECT;
    s32 size = (effect->size * g_MagicFlashScales[effect->step]) >> 12;

    BattleSetBillboardMatrix(&effect->pos, (s16)size, -(size >> 4));
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicFlashModel, MODEL_DEPTH_CUE | MODEL_SEMI_TRANS, 0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 4) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->step++;
        effect->frame++;
    }
}

void MagicDrawGlow(void) {
    MagicSparkEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, effect->size, -(effect->size >> 2));
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicGlowModel, MODEL_DEPTH_CUE | MODEL_SEMI_TRANS, 0, 0, 0);
    if (effect->frame >= 4) {
        SCRATCH_MODEL->color = (effect->frame - 4) * 0x400;
    }
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 8) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->size += effect->growth;
        effect->growth -= effect->growth / 3;
        effect->frame++;
    }
}
