//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "draw_model.h"
#include "seald.h"

// The spell Shield. The pieces of a pointed crystal fly together around the target, then the whole crystal gives way
// to a glow of twenty rays that turns and fades out.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 angleX;
    s16 spinX;
    s16 angleY;
    s16 spinY;
    s16 angleZ;
    s16 spinZ;
    s16 size;
    s16 glowSize; // of the controller: the size it gives the glow
    s16 pad1C[2];
} HOST_SLOT MagicShieldEffect;

extern MagicShieldEffect g_BattleEffectSlots[];
extern s32 g_MagicGlowModel[];
extern s32 g_MagicShieldModel[];
s32 g_MagicTarget;

void MagicDrawGlow(void) {
    MagicShieldEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    ModelRenderDesc* model;

    rotation.vx = effect->angleX;
    rotation.vy = effect->angleY;
    rotation.vz = effect->angleZ;
    PLACE_MODEL(rotation, matrix, scale, effect->pos, effect->size);
    model = SCRATCH_MODEL;
    SET_MODEL_DESC(model, g_MagicGlowModel, MODEL_DEPTH_CUE | MODEL_SEMI_TRANS, 0, 0, 0);
    if (effect->frame >= 12) {
        SCRATCH_MODEL->color = (effect->frame - 12) * 0x155;
    }
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(model, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 24) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->angleX += effect->spinX;
        effect->angleY += effect->spinY;
        effect->angleZ += effect->spinZ;
        effect->frame++;
    }
}

void MagicDrawShield(void) {
    MagicShieldEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    SVECTOR front; // unused: left over, MagicDrawDisc in mytyg.c moves its model forward by it
    MATRIX matrix;
    VECTOR scale;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    PLACE_MODEL(rotation, matrix, scale, effect->pos, effect->size);
    if (effect->frame >= FLIGHT_FRAMES) {
        SET_MODEL_DESC(SCRATCH_MODEL, g_MagicShieldModel, MODEL_SEMI_TRANS, 0x80, BLEND_ADD, 0);
        g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    } else {
        SHATTER_WORK->model = g_MagicShieldModel;
        SHATTER_WORK->otLen = 12;
        SHATTER_WORK->ot = g_CurrentDb->ot;
        SHATTER_WORK->prim = g_MagicPrimBuffer;
        g_MagicPrimBuffer = MagicAddScatteredModel(SHATTER_WORK, effect->frame);
    }
    if (effect->frame >= 14) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicUpdateShield(void) {
    MagicShieldEffect* effect = CURRENT_EFFECT;
    MagicShieldEffect* child;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 1) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawShield)];
        child->pos = effect->pos;
        child->size = effect->size;
    }
    if (effect->frame == 14) {
        BattleScreenFlashIn(1);
    }
    if (effect->frame == 16) {
        BattleScreenFlashOut(3);
    }
    if (effect->frame == 15) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawGlow)];
        child->pos = effect->pos;
        child->angleX = 0;
        child->spinX = rand() % 16 + 42;
        child->angleY = 16;
        child->spinY = rand() % 8 + 8;
        child->angleZ = 4;
        child->spinZ = rand() % 24 + 32;
        child->size = effect->glowSize;
    }
    if (effect->frame == 32) {
        BattleQueueTargetImpact(g_MagicTarget);
    }
    if (effect->frame >= 44) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicBeginAnimation(void) {
    MagicShieldEffect* effect;
    s32 radius;

    effect = CURRENT_EFFECT;
    effect->startFrame = EFFECT_DONE;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateShield)];
    BattleGetPartPosition(g_MagicTarget, FIRST_BONE(g_MagicTarget), &effect->pos);
    radius = g_BattleModels[g_MagicTarget].collisionRadius + 0x120;
    if (radius > MAX_UNIT_RADIUS) {
        radius = MAX_UNIT_RADIUS;
    }
    effect->size = (radius << 12) / 1000;
    radius += 0x240;
    effect->glowSize = (radius << 12) / 425;
    SHATTER_WORK->model = g_MagicShieldModel;
    MagicScatterModel(SHATTER_WORK);
}

void MagicStart(s32 targets, s32 caster) {
    s32 count;
    s32 i;

    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    COUNT_TARGETS(i, count, (targets >> i) & 1, g_MagicTarget);
    BattleEffectRegister(MagicBeginAnimation);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), 0x16D);
}
