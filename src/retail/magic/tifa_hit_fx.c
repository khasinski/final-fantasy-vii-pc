//! PSYQ=3.3 CC1=2.6.3
#include "tifa.h"

extern SpriteRenderDesc g_MagicHitBurstA;
extern SpriteRenderDesc g_MagicHitBurstB;
extern SpriteRenderDesc g_MagicBlast;
extern s32 g_MagicFlashScales[];
extern s32 g_MagicGlintScales[];

// Two sparkles of the battle at the kicking or the standing foot
void MagicSpawnFootSparkles(s32 kickingFoot) {
    SVECTOR pos;

    if (kickingFoot != 0) {
        BattleGetPartPosition(g_MagicCaster, TIFA_KICKING_FOOT, &pos);
    } else {
        BattleGetPartPosition(g_MagicCaster, TIFA_STANDING_FOOT, &pos);
    }
    BattleSpawnSparkleEffect(&pos, 0x1000, 0x1000);
    pos.vx += (rand() % 100) - 50;
    pos.vy += rand() % 30;
    pos.vz += (rand() % 100) - 50;
    BattleSpawnSparkleEffect(&pos, 0x1000, 0x1000);
}

// Two animations of a burst; they differ only in the pictures.
void MagicDrawHitBurstA(void) {
    TifaHitEffect* effect = &CURRENT_EFFECT->hit;

    g_MagicHitBurstA.frameIndex = effect->frame | SPRITE_CLUT_BIAS;
    g_MagicHitBurstA.clutBias = effect->palette << 6;
    BattleSetBillboardMatrix(&effect->pos, effect->scale, -(effect->scale >> 3));
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicHitBurstA, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 7) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicDrawHitBurstB(void) {
    TifaHitEffect* effect = &CURRENT_EFFECT->hit;

    g_MagicHitBurstB.frameIndex = effect->frame | SPRITE_CLUT_BIAS;
    g_MagicHitBurstB.clutBias = effect->palette << 6;
    BattleSetBillboardMatrix(&effect->pos, effect->scale, -(effect->scale >> 3));
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicHitBurstB, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 7) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// The pictures of the second burst once more, with a duration of its own. No attack starts it.
void MagicDrawBlast(void) {
    TifaHitEffect* effect = &CURRENT_EFFECT->hit;

    g_MagicBlast.frameIndex = effect->frame | SPRITE_CLUT_BIAS;
    g_MagicBlast.clutBias = effect->palette << 6;
    BattleSetBillboardMatrix(&effect->pos, effect->scale, -(effect->scale >> 3));
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBlast, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= effect->duration) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// A short flash that faces the camera.
void MagicDrawFlash(void) {
    TifaHitEffect* effect = &CURRENT_EFFECT->hit;
    s32 size = (effect->scale * g_MagicFlashScales[effect->frame]) >> 12;

    BattleSetBillboardMatrix(&effect->pos, (s16)size, -(size >> 4));
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicFlashModel, MODEL_DEPTH_CUE | MODEL_SEMI_TRANS, 0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 4) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// The same model as the flash, only three frames long.
void MagicDrawGlint(void) {
    TifaHitEffect* effect = &CURRENT_EFFECT->hit;
    s32 size = (effect->scale * g_MagicGlintScales[effect->frame]) >> 12;

    BattleSetBillboardMatrix(&effect->pos, (s16)size, -(size >> 4));
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicFlashModel, MODEL_DEPTH_CUE | MODEL_SEMI_TRANS, 0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 2) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}
