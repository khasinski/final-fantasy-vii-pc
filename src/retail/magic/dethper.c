//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "draw_model.h"
#include "dethper.h"

// A long crystal that turns, with a light and four flat pieces around it, always on the camera's side of the target.
// At the end it breaks into its faces.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 angle;
    s16 spin;
    s16 distance; // from the target towards the camera
    s16 radius;   // of a corner: how far it is from the middle
    s16 size;
    s16 radiusStep;
    s16 frames; // of a corner: how long it is there
    s16 index;  // of the target; of MagicAddCorners: the next corner
    s16 emblem; // whose g_MagicShards
    s16 pad1E;
} HOST_SLOT MagicEmblemEffect;

#define EMBLEM_FRAMES 53
#define BREAK_FRAME 33 // from here on the emblem is drawn as single faces; a white flash covers the change
#define HIT_FRAME 44
#define LIGHT_FRAMES 51
#define CORNERS_FRAMES 50      // until they all go
#define CORNER_LEAVE_FRAMES 17 // the last ones, in which they turn and move outwards
#define FADE_FRAMES 8

extern MagicEmblemEffect g_BattleEffectSlots[];
extern s32 g_MagicCrystalModel[];
extern s32 g_MagicLightModel[];
extern s32 g_MagicCornerModel[];
extern VECTOR g_MagicEmblemFront;
extern VECTOR g_MagicLightFront;
extern VECTOR g_MagicCornerFront;
s32 g_MagicEmblemCount;

void MagicDrawCrystal(void) {
    MagicEmblemEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    SVECTOR offset;
    MATRIX matrix;
    MATRIX facing;
    VECTOR scale;
    VECTOR direction;
    VECTOR normal;
    VECTOR axis;
    s32 level;

    rotation.vx = 0;
    rotation.vy = effect->angle;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = -effect->distance;
    direction.vx = g_BattleCameraPos.vx - effect->pos.vx;
    direction.vy = 0;
    direction.vz = g_BattleCameraPos.vz - effect->pos.vz;
    VectorNormal(&direction, &normal);
    MagicRotateAboutAxis(MagicGetRotationAxis(&g_MagicEmblemFront, &normal, &axis), &facing, &axis);
    MulMatrix0(&facing, &matrix, &matrix);
    ApplyMatrix(&facing, &offset, (VECTOR*)matrix.t);
    matrix.t[0] += effect->pos.vx;
    matrix.t[1] += effect->pos.vy;
    matrix.t[2] += effect->pos.vz;
    scale.vx = scale.vy = scale.vz = effect->size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    if (effect->frame <= BREAK_FRAME - 1) {
        SET_MODEL_DESC(SCRATCH_MODEL, g_MagicCrystalModel, MODEL_SEMI_TRANS, 0x80, BLEND_ADD, 0);
        level = 0x80;
        if (effect->frame < FADE_FRAMES) {
            SCRATCH_MODEL->color = level - (FADE_FRAMES - effect->frame) * 16;
        }
        g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    } else {
        SHATTER_WORK->model = g_MagicCrystalModel;
        SHATTER_WORK->otLen = 12;
        SHATTER_WORK->ot = g_CurrentDb->ot;
        SHATTER_WORK->prim = g_MagicPrimBuffer;
        SHATTER_WORK->emblem = effect->emblem;
        g_MagicPrimBuffer = MagicAddShards(SHATTER_WORK, effect->frame - BREAK_FRAME);
    }
    if (effect->frame >= EMBLEM_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame == HIT_FRAME) {
            BattleQueueTargetImpact(effect->index);
        }
        if (effect->frame == BREAK_FRAME - 2) {
            BattleScreenFlashIn(1);
        }
        if (effect->frame == BREAK_FRAME - 1) {
            BattleScreenFlashOut(4);
        }
        effect->angle += effect->spin;
        effect->frame++;
    }
}

void MagicDrawLight(void) {
    MagicEmblemEffect* effect = CURRENT_EFFECT;
    ModelRenderDesc* desc;
    SVECTOR unused; // the original reserves this space
    SVECTOR pos;
    MATRIX facing;
    VECTOR unusedToo; // the original reserves this space
    VECTOR direction;
    VECTOR normal;
    VECTOR axis;

    pos.vx = 0;
    pos.vy = 0;
    pos.vz = -effect->distance;
    direction.vx = g_BattleCameraPos.vx - effect->pos.vx;
    direction.vy = 0;
    direction.vz = g_BattleCameraPos.vz - effect->pos.vz;
    VectorNormal(&direction, &normal);
    MagicRotateAboutAxis(MagicGetRotationAxis(&g_MagicLightFront, &normal, &axis), &facing, &axis);
    ApplyMatrixSV(&facing, &pos, &pos);
    pos.vx += effect->pos.vx;
    pos.vy += effect->pos.vy;
    pos.vz += effect->pos.vz;
    BattleSetBillboardMatrix(&pos, effect->size, 0);
    desc = SCRATCH_MODEL;
    SET_MODEL_DESC(desc, g_MagicLightModel, MODEL_DEPTH_CUE | MODEL_SEMI_TRANS, 0, 0, 0);
    if (effect->frame < FADE_FRAMES) {
        desc->color = (FADE_FRAMES - effect->frame) * 512;
    } else if (effect->frame >= LIGHT_FRAMES - FADE_FRAMES) {
        desc->color = (effect->frame - (LIGHT_FRAMES - FADE_FRAMES)) * 512;
    }
    if (desc->color > 0x1000) {
        desc->color = 0x1000;
    }
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(desc, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= LIGHT_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicDrawCorner(void) {
    MagicEmblemEffect* effect = CURRENT_EFFECT;
    ModelRenderDesc* desc;
    SVECTOR rotation;
    SVECTOR offset;
    MATRIX matrix;
    MATRIX facing;
    VECTOR scale;
    VECTOR direction;
    VECTOR normal;
    VECTOR axis;
    s32 level;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = effect->angle;
    RotMatrix(&rotation, &matrix);
    offset.vx = 0;
    offset.vy = -effect->radius;
    offset.vz = -effect->distance;
    ApplyMatrixSV(&matrix, &offset, &offset);
    direction.vx = g_BattleCameraPos.vx - effect->pos.vx;
    direction.vy = 0;
    direction.vz = g_BattleCameraPos.vz - effect->pos.vz;
    VectorNormal(&direction, &normal);
    MagicRotateAboutAxis(MagicGetRotationAxis(&g_MagicCornerFront, &normal, &axis), &facing, &axis);
    MulMatrix0(&facing, &matrix, &matrix);
    ApplyMatrix(&facing, &offset, (VECTOR*)matrix.t);
    matrix.t[0] += effect->pos.vx;
    matrix.t[1] += effect->pos.vy;
    matrix.t[2] += effect->pos.vz;
    scale.vx = scale.vy = scale.vz = effect->size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = SCRATCH_MODEL;
    SET_MODEL_DESC(desc, g_MagicCornerModel, MODEL_SEMI_TRANS, 0x80, BLEND_ADD, 0);
    level = 0x80;
    if (effect->frame < FADE_FRAMES) {
        desc->color = level - (FADE_FRAMES - effect->frame) * 16;
    } else if (effect->frame >= effect->frames - FADE_FRAMES) {
        desc->color = level - (effect->frame - (effect->frames - FADE_FRAMES)) * 16;
    }
    g_MagicPrimBuffer = BattleModelAddPrims(desc, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= effect->frames) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame >= effect->frames - CORNER_LEAVE_FRAMES) {
            effect->angle += effect->spin;
            effect->radius += effect->radiusStep;
        }
        effect->frame++;
    }
}

// One corner after the other appears, and all go at the same time.
void MagicAddCorners(void) {
    MagicEmblemEffect* effect;
    MagicEmblemEffect* corner;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame == g_MagicCornerFrames[effect->index]) {
        if (effect->index < CORNER_COUNT) {
            corner = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCorner)];
            corner->pos = effect->pos;
            corner->angle = effect->index << 10;
            corner->spin = 0x80;
            corner->distance = effect->distance;
            corner->radius = (effect->radius >> 1) + (effect->radius >> 2);
            corner->size = effect->size;
            corner->radiusStep = effect->radius >> 3;
            corner->frames = CORNERS_FRAMES - g_MagicCornerFrames[effect->index];
            corner->index = effect->index;
            effect->index++;
        }
    }
    if (effect->index >= CORNER_COUNT) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicStartEmblem(s32 target, s32 caster) {
    MagicEmblemEffect* emblem;
    MagicEmblemEffect* child;
    s32 radius;

    emblem = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCrystal)];
    BattleGetPartPosition(target, FIRST_BONE(target), &emblem->pos);
    radius = g_BattleModels[target].collisionRadius + 224;
    if (radius > MAX_UNIT_RADIUS_SMALL) {
        radius = MAX_UNIT_RADIUS_SMALL;
    }
    emblem->distance = radius;
    emblem->spin = 0x30;
    emblem->angle = 0;
    emblem->size = 0x400;
    emblem->index = target;
    emblem->emblem = g_MagicEmblemCount;
    g_MagicEmblemCount++;
    child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawLight)];
    child->pos = emblem->pos;
    child->distance = emblem->distance;
    child->size = 0xBDA;
    child = &g_BattleEffectSlots[BattleEffectRegister(MagicAddCorners)];
    child->pos = emblem->pos;
    child->distance = emblem->distance;
    child->radius = 500;
    child->size = 0x435;
    child->index = 0;
    SHATTER_WORK->model = g_MagicCrystalModel;
    SHATTER_WORK->emblem = emblem->emblem;
    MagicBreakModel(SHATTER_WORK);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&emblem->pos), SFX_DESPELL);
}

void MagicStart(s32 targets, s32 caster) {
    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 6, MagicStartEmblem);
    g_MagicEmblemCount = 0;
}
