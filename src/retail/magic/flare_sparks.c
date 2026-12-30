//! PSYQ=3.3 CC1=2.6.3
#include "flare_spell.h"
#include "draw_model.h"

extern s16 g_MagicGlintFrames[];
extern SpriteRenderDesc g_MagicFlareGlow;
extern SpriteRenderDesc g_MagicGlint;
extern SpriteRenderDesc g_MagicSpark;

// A disc of red light on the ground. Super Flare has MagicDrawFlareDisc instead and never starts it.
void MagicDrawFlareGlow(void) {
    MagicFlareEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    VECTOR scale;
    MATRIX matrix;
    u8 level;

    rotation.vx = 0x400;
    rotation.vy = 0;
    rotation.vz = 0;
    PLACE_MODEL(rotation, matrix, scale, effect->pos, effect->size);
    level = 128;
    if (effect->frame >= FLARE_FADE_FRAME) {
        level -= (effect->frame - FLARE_FADE_FRAME) * (128 / FLARE_FADE_FRAMES);
    }
    g_MagicFlareGlow.color.r = g_MagicFlareGlow.color.g = g_MagicFlareGlow.color.b = level;
    g_MagicFlareGlow.frameIndex = 0;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicFlareGlow, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= FLARE_FADE_FRAME + FLARE_FADE_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->size += effect->growth;
        if (effect->size < 0) {
            effect->size = 0x7000;
        }
        effect->frame++;
    }
}

void MagicDrawFlareGlint(void) {
    MagicFlareEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x1800, 0);
    g_MagicGlint.frameIndex = g_MagicGlintFrames[effect->frame];
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicGlint, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 11) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicDrawFlareSpark(void) {
    MagicFlareSpark* effect = (MagicFlareSpark*)CURRENT_EFFECT;
    s32 lastFrame = 14;
    s32 level;
    s16 size;
    s32 time;
    SVECTOR unused; // the original reserves this space

    if (effect->outward) {
        size = effect->size;
        g_MagicSpark.frameIndex = 7 - (effect->frame >> 1);
        level = 128;
        if (effect->frame >= 8) {
            level = 128 - (effect->frame - 8) * 21;
        }
        g_MagicSpark.color.r = g_MagicSpark.color.g = g_MagicSpark.color.b = level;
    } else {
        lastFrame = 7;
        time = effect->frame;
        size = 0x2000 - (time << 9);
        g_MagicSpark.frameIndex = time;
    }
    BattleSetBillboardMatrix(&effect->pos, size, effect->depthBias);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSpark, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= lastFrame) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->frame++;
    }
}
