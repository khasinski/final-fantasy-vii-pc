//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "draw_model.h"
#include "effect_data.h"
#include "effect_prims.h"

#define PICTURE_SIZE 166 // width and lines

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
    s16 size; // in MagicUpdateDeath: the radius of the target
    s16 radius;
    s16 pad1C[2];
} HOST_SLOT MagicDeathEffect;

extern MagicDeathEffect g_BattleEffectSlots[];
extern BattleSpriteDesc g_MagicSpark;
extern s32 g_MagicStarburstModel[];
s16 g_MagicSineTable[1025]; // the first quarter
s32 g_MagicTarget;

void MagicDrawSpark(void) {
    MagicDeathEffect* effect = CURRENT_EFFECT;

    g_MagicSpark.u = effect->frame * 32;
    BattleSetBillboardMatrix(&effect->pos, effect->size, -(effect->size >> 4));
    g_MagicPrimBuffer = BattleEffectSpriteAdd(&g_MagicSpark, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 7) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicDrawStarburst(void) {
    MagicDeathEffect* effect = CURRENT_EFFECT;
    MagicDeathEffect* spark;
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    ModelRenderDesc* model;
    s32 radius;
    s32 width;
    s32 size;
    s32 frame;
    s32 i;

    rotation.vx = effect->angleX;
    rotation.vy = effect->angleY;
    rotation.vz = effect->angleZ;
    PLACE_MODEL(rotation, matrix, scale, effect->pos, effect->size);
    model = SCRATCH_MODEL;
    SET_MODEL_DESC(model, g_MagicStarburstModel, MODEL_DEPTH_CUE | MODEL_SEMI_TRANS, 0, 0, 0);
    frame = effect->frame;
    if (frame < 8) {
        SCRATCH_MODEL->color = 0x1000 - (frame << 9);
    } else if (frame >= 16) {
        SCRATCH_MODEL->color = (frame - 16) << 9;
    }
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(model, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 24) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame < 20) {
            size = (effect->radius << 12) / 350;
            radius = effect->radius;
            width = radius * 2;
            for (i = 0; i < 4; i++) {
                spark = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSpark)];
                spark->pos = effect->pos;
                spark->pos.vx += rand() % width - radius;
                spark->pos.vy += rand() % width - radius;
                spark->pos.vz += rand() % width - radius;
                // The cast is needed by the compiler: without it the code differs.
                spark->size = ((s16)(rand() % 4096 + 0x800) * size) >> 12;
            }
        }
        effect->angleX += effect->spinX;
        effect->angleY += effect->spinY;
        effect->angleZ += effect->spinZ;
        effect->frame++;
    }
}

s32 Sine(s32 angle) {
    angle &= 0xFFF;
    if (angle < 0x800) {
        if (angle < 0x400) {
            return g_MagicSineTable[angle];
        }
        return g_MagicSineTable[0x800 - angle];
    }
    if (angle >= 0xC00) {
        return -g_MagicSineTable[0x1000 - angle];
    }
    return -g_MagicSineTable[angle - 0x800];
}

// The picture, line after line, each moved along a wave.
void MagicDrawWave(s32 amplitude, s32 step, s32 angle, s32 grey) {
    SPRT* line;
    s32 offset;
    s32 color;
    s32 size;
    s32 x;
    s32 y;
    s32 uv;
    s32 i;

    line = g_MagicPrimBuffer;
    color = (grey << 16) + (grey << 8) + grey;
    x = (VIEW_WIDTH - PICTURE_SIZE) / 2;
    y = 0;
    uv = PALETTE_256(0) << 16;
    size = (2 << 16) | PICTURE_SIZE;
    for (i = 0; i < PICTURE_SIZE; i++, line++) {
        if (amplitude != 0) {
            offset = (amplitude * Sine(angle)) >> 12;
            angle += step;
        } else {
            offset = 0;
        }
        line->y0 = y++;
        PRIM_WORD(line->u0) = uv;
        uv += 0x100;
        PRIM_WORD(line->r0) = color;
        line->x0 = x + offset;
        PRIM_WORD(line->w) = size;
        setlen(line, 4);
        setcode(line, PRIM_SPRT | PRIM_TRANS);
        addPrim(&g_CurrentDb->ot[4], line);
    }
    SetDrawMode((DR_MODE*)line, 0, 1, PAGE_256(1, 768, 0), 0);
    addPrim(&g_CurrentDb->ot[4], line);
    g_MagicPrimBuffer = (DR_MODE*)line + 1;
}

void MagicUpdateDeath(void) {
    MagicDeathEffect* effect = CURRENT_EFFECT;
    MagicDeathEffect* sphere;
    s32 amplitude;
    s32 angle;
    s32 grey;
    s32 fade;

    angle = effect->frame << 7;
    if (effect->frame < 21) {
        amplitude = rcos(effect->frame * 51);
        amplitude = (amplitude << 7) >> 12;
    } else if (effect->frame >= 50) {
        amplitude = rsin((effect->frame - 50) * 51);
        amplitude = (amplitude << 8) >> 12;
    } else {
        amplitude = 0;
    }
    if (effect->frame < 16) {
        grey = effect->frame * 8;
    } else if (effect->frame < 58) {
        grey = 0x80;
    } else {
        grey = 0x80 - (effect->frame - 58) * 10;
    }
    if (effect->frame == 21) {
        sphere = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawStarburst)];
        sphere->pos = effect->pos;
        sphere->spinX = 0x84;
        sphere->spinY = 0x30;
        sphere->angleX = 0;
        sphere->angleY = 0;
        sphere->angleZ = 0;
        sphere->spinZ = -0x52;
        sphere->size = (effect->size << 12) / 800;
        sphere->radius = effect->size;
    }
    MagicDrawWave(amplitude, 0x20, angle, grey);
    if (effect->frame < 12) {
        g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
        fade = effect->frame << 8;
    } else if (effect->frame >= 62) {
        fade = 0xC00 - (effect->frame - 62) * 0x180;
    } else {
        fade = 0xC00;
    }
    if (effect->frame >= 70) {
        fade = 0;
        effect->startFrame = EFFECT_DONE;
    }
    g_BattleStageTint.level = fade;
    if (!g_BattlePaused) {
        if (effect->frame == 55) {
            BattleQueueTargetImpact(g_MagicTarget);
        }
        effect->frame++;
    }
}

void MagicBeginAnimation(void) {
    MagicDeathEffect* effect;
    s32 radius;

    effect = CURRENT_EFFECT;
    effect->startFrame = EFFECT_DONE;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateDeath)];
    BattleGetPartPosition(g_MagicTarget, FIRST_BONE(g_MagicTarget), &effect->pos);
    radius = g_BattleModels[g_MagicTarget].collisionRadius + 384;
    if (radius > MAX_UNIT_RADIUS) {
        radius = MAX_UNIT_RADIUS;
    }
    effect->size = radius;
}

// Only the first target is struck.
void MagicStart(s32 targets, s32 caster) {
    s32 count;
    s32 i;

    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    COUNT_TARGETS(i, count, (targets >> i) & 1, g_MagicTarget);
    BattleEffectRegister(MagicBeginAnimation);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), 0x169);
}
