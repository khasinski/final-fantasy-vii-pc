//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "draw_model.h"
#include "model_cue.h"

// A ball of fire shrinks twice above the targets among flickering sparks. Then a dome and a ring spread out.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 padC[2];
    s16 unused10; // set for the ball, never read
    s16 size;     // of the tasks that start the burst and the sparks: the radius
    s16 growth;   // of the dome and the ring. Of the ball and a spark: how fast they shrink, of the task that starts
                  // the sparks: how much larger the new ones are
    s16 step;     // of the sparks' growth. Of the ball: its full size
    s16 pad18[4];
} HOST_SLOT MagicFireEffect;

#define BALL_FRAMES 12
#define SPARK_FRAMES 5
#define SPARKS_START 3
#define SPARKS_END 35
#define SPARKS_FRAMES 46
#define BURST_FRAME 32
#define BURST_FRAMES 24 // of the dome and the ring
#define BURST_FADE_FRAME 12
#define DARK_FRAMES 8
#define DARK_LEVEL 0xE00
#define HIT_FRAME 57
#define BRIGHTEN_FRAME 58
#define FIRE_FRAMES 66
#define FIRE_RADIUS 0x600

extern MagicFireEffect g_BattleEffectSlots[];
extern s32 g_MagicDomeModel[];
extern s32 g_MagicBallModel[];
extern s32 g_MagicGlowDiscModel[];
s32 g_MagicTargets;

void MagicDrawDome(void) {
    MagicFireEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation; // unused, like the two below: left over, MagicDrawGlowDisc has them for its model
    MATRIX matrix;
    VECTOR scale;
    s32 depth;

    BattleSetBillboardMatrix(&effect->pos, effect->size, 0);
    depth = 0;
    if (effect->frame >= BURST_FADE_FRAME) {
        depth = (effect->frame - BURST_FADE_FRAME) * 0x155;
    }
    MODEL_CUE_WORK->model = g_MagicDomeModel;
    MODEL_CUE_WORK->otLen = 12;
    MODEL_CUE_WORK->ot = g_CurrentDb->ot;
    MODEL_CUE_WORK->prim = g_MagicPrimBuffer;
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = MagicAddCuedModel(MODEL_CUE_WORK, depth);
    if (effect->frame >= BURST_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->size += effect->growth;
        effect->growth -= effect->growth >> 3;
        effect->frame++;
    }
}

void MagicDrawGlowDisc(void) {
    MagicFireEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    ModelRenderDesc* model;

    rotation.vx = -0x400;
    rotation.vy = 0;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = 0;
    matrix.t[2] = effect->pos.vz;
    scale.vx = scale.vy = scale.vz = effect->size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    model = SCRATCH_MODEL;
    model->model = g_MagicGlowDiscModel;
    SCRATCH_MODEL->flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
    SCRATCH_MODEL->uvOffset = 0;
    SCRATCH_MODEL->tpage = 0;
    SCRATCH_MODEL->clut = 0;
    if (effect->frame < 6) {
        SCRATCH_MODEL->color = 0x1000 - effect->frame * 597;
    } else if (effect->frame >= BURST_FADE_FRAME) {
        SCRATCH_MODEL->color = (effect->frame - BURST_FADE_FRAME) * 298;
    } else {
        SCRATCH_MODEL->color = 0x200;
    }
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(model, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= BURST_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->size += effect->growth;
        effect->frame++;
    }
}

void MagicUpdateFire(void) {
    MagicFireEffect* effect;
    MagicFireEffect* child;
    s16 level;
    s32 size;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame == BURST_FRAME) {
        size = effect->size << 12;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDome)];
        child->pos = effect->pos;
        child->size = 0;
        child->growth = size / 2600;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawGlowDisc)];
        child->pos = effect->pos;
        child->size = 0;
        child->growth = size / 2900;
    }
    if (effect->frame < DARK_FRAMES) {
        g_BattleStageTint.color.r = 0x20;
        g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
        level = effect->frame * (DARK_LEVEL / DARK_FRAMES);
    } else if (effect->frame >= BRIGHTEN_FRAME) {
        level = DARK_LEVEL - (effect->frame - BRIGHTEN_FRAME) * 597;
        if (level < 0) {
            level = 0;
        }
    } else {
        level = DARK_LEVEL;
    }
    if (effect->frame == HIT_FRAME) {
        HIT_TARGETS();
    }
    if (effect->frame >= FIRE_FRAMES) {
        level = 0;
        g_BattleStageTint.color.r = 0;
        effect->startFrame = EFFECT_DONE;
    }
    g_BattleStageTint.level = level;
    effect->frame++;
}

void MagicDrawBall(void) {
    MagicFireEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation; // unused, like the two below: left over, MagicDrawGlowDisc has them for its model
    MATRIX matrix;
    VECTOR scale;

    BattleSetBillboardMatrix(&effect->pos, effect->size, -(effect->size >> 3));
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicBallModel, MODEL_DEPTH_CUE | MODEL_SEMI_TRANS, 0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= BALL_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        switch (effect->frame) {
        case 2:
        case 6:
            BattleScreenFlashIn(1);
            effect->size -= effect->growth;
            break;
        case 3:
            BattleScreenFlashOut(2);
            effect->size -= effect->growth;
            break;
        case 4:
            effect->size = effect->step;
            break;
        case 7:
            BattleScreenFlashOut(4);
            effect->size -= effect->growth;
            break;
        case 0:
        case 1:
        case 5:
        case 8:
        case 9:
        case 10:
        case 11:
            effect->size -= effect->growth;
            break;
        }
        effect->frame++;
    }
}

void MagicDrawSpark(void) {
    MagicFireEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation; // unused, like the two below: left over, MagicDrawGlowDisc has them for its model
    MATRIX matrix;
    VECTOR scale;

    BattleSetBillboardMatrix(&effect->pos, effect->size, -(effect->size >> 3));
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicBallModel, MODEL_DEPTH_CUE | MODEL_SEMI_TRANS, 0, 0, 0);
    SCRATCH_MODEL->color = effect->frame * 682;
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= SPARK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->size -= effect->growth;
        effect->frame++;
    }
}

void MagicUpdateSparks(void) {
    MagicFireEffect* effect = CURRENT_EFFECT;
    MagicFireEffect* child;
    s32 size;
    s32 radius;
    s32 scale;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame >= SPARKS_START && effect->frame < SPARKS_END) {
        radius = effect->size;
        scale = (radius << 12) / 2000;
        radius += radius >> 1;
        for (i = 0; i < 3; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSpark)];
            child->pos = effect->pos;
            child->pos.vx += rand() % (radius * 2) - radius;
            child->pos.vy += rand() % (radius * 2) - radius;
            child->pos.vz += rand() % (radius * 2) - radius;
            size = effect->growth + 0x800 + rand() % 0x1000;
            child->size = (size * scale) >> 12;
            child->growth = child->size / 6;
        }
        effect->growth += effect->step;
    }
    if (effect->frame >= SPARKS_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicBeginAnimation(void) {
    MagicFireEffect* effect;
    MagicFireEffect* child;
    MagicFireEffect* slots;
    s32 target; // left over from the start of faiga, which has a special case for a single target
    s32 count;
    s32 i;

    for (i = 0, count = 0; i < NUM_BATTLE_ACTOR; i++) {
        if ((1 << i) & g_MagicTargets) {
            if (count++ == 0) {
                target = i;
            }
        }
    }
    g_BattleEffectSlots[g_BattleEffectCursor].startFrame = EFFECT_DONE;
    slots = g_BattleEffectSlots;
    effect = &slots[BattleEffectRegister(MagicDrawBall)];
    BattleEntityGetCenter(g_MagicTargets, &effect->pos);
    effect->pos.vy = -0x700;
    effect->size = 0x2ABD;
    effect->growth = 0x557;
    effect->unused10 = 0x300;
    effect->step = effect->size;
    child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateFire)];
    child->pos = effect->pos;
    child->size = FIRE_RADIUS;
    child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSparks)];
    child->pos = effect->pos;
    child->size = FIRE_RADIUS;
    child->growth = 0;
    child->step = 0x80;
}

void MagicStart(s32 targets, s32 caster) {
    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicBeginAnimation);
    g_MagicTargets = targets;
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), SFX_FIRAGA_2);
}
