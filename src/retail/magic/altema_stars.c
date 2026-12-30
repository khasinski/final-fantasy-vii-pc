//! PSYQ=3.3 CC1=2.6.3
#include "altema.h"
#include "draw_model.h"

#define STAR_FRAMES 15
#define TUBE_FRAMES 40
#define TUBE_FADE_FRAME 28

extern s32 g_MagicTubeModel[];
extern s32 g_MagicGlowModel[];
extern BattleSpriteDesc g_MagicStarSprite;
extern MATRIX g_MagicStarMatrix;

// A star that flies out of the horizon. Its four pictures come in their order or backwards.
void MagicDrawStar(void) {
    MagicAltemaEffect* effect = CURRENT_EFFECT;

    if (effect->u.star.backwards) {
        g_MagicStarSprite.u = ((STAR_FRAMES - effect->frame) >> 2) << 5;
    } else {
        g_MagicStarSprite.u = (effect->frame >> 2) << 5;
    }
    g_MagicStarMatrix.m[0][0] = g_MagicStarMatrix.m[1][1] = effect->u.star.velocity.pad;
    g_MagicStarMatrix.t[0] = effect->u.star.pos.vx;
    g_MagicStarMatrix.t[1] = effect->u.star.pos.vy;
    g_MagicStarMatrix.t[2] = effect->u.star.pos.vz;
    SetRotMatrix(&g_MagicStarMatrix);
    SetTransMatrix(&g_MagicStarMatrix);
    g_MagicPrimBuffer = BattleEffectSpriteAdd(&g_MagicStarSprite, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame >= STAR_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
        effect->u.star.pos.vx += effect->u.star.velocity.vx;
        effect->u.star.pos.vy += effect->u.star.velocity.vy;
        effect->u.star.pos.vz += effect->u.star.velocity.vz;
    }
}

// A piece of a half tube that lies across the screen. The pieces pass from left to right, and the last one starts the
// next behind it.
void MagicDrawTube(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    MagicAltemaEffect* effect = CURRENT_EFFECT;
    MagicAltemaEffect* next;
    s32 level;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0x400;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->u.tube.x;
    matrix.t[1] = HORIZON_Y;
    matrix.t[2] = effect->u.tube.depth;
    scale.vx = scale.vy = scale.vz = effect->u.tube.size;
    ScaleMatrix(&matrix, &scale);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicTubeModel, MODEL_SEMI_TRANS, 0x80, BLEND_ADD, 0);
    level = 0x80;
    if (effect->frame >= TUBE_FADE_FRAME) {
        SCRATCH_MODEL->color = level - (effect->frame - TUBE_FADE_FRAME) * 10;
    }
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= TUBE_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (effect->u.tube.x >= effect->u.tube.spacing) {
        effect->startFrame = EFFECT_DONE;
    }
    if (effect->u.tube.last && effect->startFrame != EFFECT_DONE && effect->u.tube.x >= 0) {
        next = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawTube)];
        next->frame = effect->frame;
        next->u.tube.size = effect->u.tube.size;
        next->u.tube.depth = effect->u.tube.depth;
        next->u.tube.x = effect->u.tube.x - effect->u.tube.spacing;
        next->u.tube.speed = effect->u.tube.speed;
        next->u.tube.spacing = effect->u.tube.spacing;
        next->u.tube.last = 1;
        effect->u.tube.last = 0;
    }
    if (!g_BattlePaused) {
        effect->u.tube.x += effect->u.tube.speed;
        effect->frame++;
    }
}

// The light on the horizon while the flash builds up.
void MagicDrawGlow(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    MagicAltemaEffect* effect = CURRENT_EFFECT;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = 0;
    matrix.t[1] = HORIZON_Y;
    matrix.t[2] = 0x200;
    scale.vx = scale.vy = scale.vz = effect->u.glow.size;
    ScaleMatrix(&matrix, &scale);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicGlowModel, MODEL_DEPTH_CUE | MODEL_SEMI_TRANS, 0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= FLASH_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame < 20) {
            effect->u.glow.size += effect->u.glow.growth;
        }
        effect->frame++;
    }
}
