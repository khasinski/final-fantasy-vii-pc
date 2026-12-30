//! PSYQ=3.3 CC1=2.6.3
#include "odin2.h"

#define GHOST_COUNT SWING_LENGTH // one in each frame, and each fades in as many

extern VectorWork* g_MagicCutWork;
SVECTOR g_MagicCutTarget;
SVECTOR g_MagicCutEye;
extern SpriteRenderDesc g_MagicGlint;
extern s16 g_MagicGlintBones[6];
extern ModelRenderDesc g_MagicGhost;
extern MATRIX* g_MagicGhostView; // in the scratchpad
MATRIX g_MagicGhostMatrices[GHOST_COUNT];

// One target after another: looks at it from somewhere above, and cuts it in two if it was hit.
void MagicCutTargets(void) {
    MagicOdinEffect* effect = CURRENT_EFFECT;
    MagicOdinEffect* child;
    s32 step;

    if (g_BattlePaused) {
        return;
    }
    step = effect->frame % CUT_FRAMES;
    if (step == 0) {
        while (!((g_MagicTargets >> effect->startFrame) & 1)) {
            effect->startFrame++;
        }
        if ((g_BattleHitTargetMask >> effect->startFrame) & 1) {
            g_MagicTargetFlags[effect->startFrame] = g_BattleModels[effect->startFrame].specialFlags;
            g_BattleModels[effect->startFrame].specialFlags |= BATTLE_MODEL_NO_SHADOW;
            BattleAkaoCommand(AKAO_PLAY_SOUND, AKAO_PAN_CENTER, 0x1A3);
        } else {
            BattleQueueTargetImpact(effect->startFrame);
        }
        BattleGetPartPosition(effect->startFrame, FIRST_BONE(effect->startFrame), &g_MagicCutTarget);
        g_MagicCutWork->vector.vx = rand() % 1024 - 512;
        g_MagicCutWork->vector.vy = 0x400;
        g_MagicCutWork->vector.vz = -(rand() & 0x7FF);
        RotMatrixYXZ(&g_MagicCutWork->vector, &g_MagicCutWork->matrix);
        g_MagicCutWork->vector.vx = g_BattleModels[effect->startFrame].collisionRadius * 20;
        g_MagicCutWork->vector.vy = 0;
        g_MagicCutWork->vector.vz = 0;
        ApplyMatrixSV(&g_MagicCutWork->matrix, &g_MagicCutWork->vector, &g_MagicCutWork->vector);
        g_MagicCutEye.vx = g_MagicCutWork->vector.vx + g_MagicCutTarget.vx;
        g_MagicCutEye.vy = g_MagicCutWork->vector.vy + g_MagicCutTarget.vy;
        g_MagicCutEye.vz = g_MagicCutWork->vector.vz + g_MagicCutTarget.vz;
    } else if (step == 3) {
        if ((g_BattleHitTargetMask >> effect->startFrame) & 1) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateHalves)];
            child->startFrame = effect->startFrame++;
        } else {
            effect->startFrame++;
        }
    }
    g_BattleCameraPos = g_MagicCutEye;
    g_BattleCameraTarget = g_MagicCutTarget;
    if (++effect->frame >= g_MagicCutLength) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicDrawGlint(void) {
    MagicOdinEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, effect->scale, 0);
    g_MagicGlint.frameIndex = effect->frame | SPRITE_CLUT_BIAS;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicGlint, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        // The cast is needed by the compiler.
        if (++effect->frame >= (u8)g_MagicGlintFrames.frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Around the horse and its rider.
void MagicSpawnGlints(s32 count) {
    MagicOdinEffect* child;
    s32 i;

    for (i = 0; i < count; i++) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawGlint)];
        BattleGetPartPosition(EFFECT_MODEL_SLOT, g_MagicGlintBones[rand() % 6], &child->pos);
        child->pos.vx += rand() % 400 - 200;
        child->pos.vy += rand() % 400 - 200;
        child->pos.vz += rand() % 400 - 200;
        child->scale = rand() % 4096 + 0x1000;
    }
}

// The sword as it was some frames ago. None outlasts the stroke.
void MagicDrawGhost(void) {
    MagicOdinEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;

    if (frame + effect->startFrame < STROKE_LENGTH) {
        if (frame < GHOST_COUNT) {
            g_MagicGhost.color = (frame << 12) / GHOST_COUNT;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    CompMatrix(&g_MagicView, effect->matrix, g_MagicGhostView);
    SetRotMatrix(g_MagicGhostView);
    SetTransMatrix(g_MagicGhostView);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicGhost, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicSpawnGhosts(void) {
    MagicOdinEffect* effect = CURRENT_EFFECT;
    MagicOdinEffect* child;

    if (!g_BattlePaused) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawGhost)];
        child->startFrame = effect->frame;
        BattleComputeRelativeMatrix(&g_MagicView, &g_BattleModels[EFFECT_MODEL_SLOT].bones[ODIN_SWORD_BONE].m,
                                    &g_MagicGhostMatrices[effect->frame]);
        child->matrix = &g_MagicGhostMatrices[effect->frame];
        if (++effect->frame >= GHOST_COUNT) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
