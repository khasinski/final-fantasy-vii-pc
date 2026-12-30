//! PSYQ=3.3 CC1=2.6.3
#include "flare_spell.h"
#include "draw_model.h"

#ifndef FLARE_TPAGE
#define FLARE_TPAGE BLEND_ADD
#endif

extern s32 g_MagicSphereModel[];
extern s32 g_MagicRingModel[];
SpriteRenderDesc g_MagicBurst;

// Swells and turns, then fades.
#define DRAW_FLARE_LIGHT(function, flareModel, yaw, fadeFrame)                                                         \
    void function(void) {                                                                                              \
        MagicFlareEffect* effect = CURRENT_EFFECT;                                                                     \
        SVECTOR rotation;                                                                                              \
        MATRIX matrix;                                                                                                 \
        VECTOR scale;                                                                                                  \
                                                                                                                       \
        rotation.vx = 0;                                                                                               \
        rotation.vy = yaw;                                                                                             \
        rotation.vz = 0;                                                                                               \
        PLACE_MODEL(rotation, matrix, scale, effect->pos, effect->size);                                               \
        SET_MODEL_DESC(SCRATCH_MODEL, flareModel, MODEL_SEMI_TRANS, 128, FLARE_TPAGE, 0);                              \
        if (effect->frame >= (fadeFrame)) {                                                                            \
            SCRATCH_MODEL->color -= (effect->frame - (fadeFrame)) * (128 / FLARE_FADE_FRAMES);                         \
        }                                                                                                              \
        g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);                      \
        if (effect->frame >= (fadeFrame) + FLARE_FADE_FRAMES) {                                                        \
            effect->startFrame = EFFECT_DONE;                                                                          \
        }                                                                                                              \
        if (!g_BattlePaused) {                                                                                         \
            effect->size += effect->growth;                                                                            \
            if (effect->size < 0) {                                                                                    \
                effect->size = 0x7000;                                                                                 \
            }                                                                                                          \
            effect->angle += effect->spin;                                                                             \
            effect->frame++;                                                                                           \
        }                                                                                                              \
    }

DRAW_FLARE_LIGHT(MagicDrawFlareSphere, g_MagicSphereModel, effect->angle + effect->phase, FLARE_FADE_FRAME)
DRAW_FLARE_LIGHT(MagicDrawFlareRing, g_MagicRingModel, effect->angle, FLARE_FADE_FRAME)
DRAW_FLARE_LIGHT(MagicDrawFlareOuterRing, g_MagicRingModel, effect->angle, FLARE_FADE_FRAME + 2)

// A cloud of the explosion that dissolves.
void MagicDrawFlareBurst(void) {
    MagicFlareEffect* effect = CURRENT_EFFECT;
    // Not used: BattleSetBillboardMatrix does the work for which other effects keep these three.
    SVECTOR unusedRotation;
    MATRIX unusedMatrix;
    VECTOR unusedScale; // see above
    u8 level;

    BattleSetBillboardMatrix(&effect->pos, effect->size, -effect->spin);
    level = 128;
    if (effect->frame >= FLARE_FADE_FRAME) {
        level -= (effect->frame - FLARE_FADE_FRAME) * (128 / FLARE_FADE_FRAMES);
    }
    g_MagicBurst.color.r = g_MagicBurst.color.g = g_MagicBurst.color.b = level;
    g_MagicBurst.frameIndex = effect->frameIndex;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBurst, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= FLARE_FADE_FRAME + FLARE_FADE_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->size += effect->growth;
        if (effect->size < 0) {
            effect->size = 0x7000;
        }
        if (effect->frame >= 5) {
            effect->frameIndex++;
        }
        if (effect->frameIndex >= 16) {
            effect->frameIndex = 15;
        }
        effect->frame++;
    }
}
