//! PSYQ=3.3 CC1=2.6.3
#include "rising_sparkle.h"

extern BattleSpriteDesc g_MagicSparkle;

// It turns upwards as it slows down.
void MagicDrawSparkle(void) {
    SVECTOR* step = &STEP_WORK->vector;
    MATRIX* matrix = &STEP_WORK->matrix;
    MagicSparkleEffect* effect = CURRENT_EFFECT;
    s32 frame;

    frame = effect->frame;
    if (frame < SPARKLE_FADE_FRAME) {
        g_MagicSparkle.r = g_MagicSparkle.g = g_MagicSparkle.b = 0x80;
    } else {
        frame -= SPARKLE_FADE_FRAME;
        if (frame < SPARKLE_FADE_FRAMES) {
            g_MagicSparkle.r = g_MagicSparkle.g = g_MagicSparkle.b = -(frame << 7) / SPARKLE_FADE_FRAMES + 0x80;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    BattleSetBillboardMatrix(&effect->pos, effect->scale, 0);
    g_MagicPrimBuffer = BattleEffectSpriteAdd(&g_MagicSparkle, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        step->vx = effect->speed;
        step->vy = 0;
        step->vz = 0;
        RotMatrixYXZ(&effect->rotation, matrix);
        ApplyMatrixSV(matrix, step, step);
        effect->pos.vx += step->vx >> 4;
        effect->pos.vy += step->vy >> 4;
        effect->pos.vz += step->vz >> 4;
        effect->speed -= effect->speed >> 3;
        effect->rotation.vz += (-0x400 - effect->rotation.vz) >> 2;
        effect->rotation.vx += effect->spin;
    }
}

#define SPARKLE_SCALE_MIN 0x800
#define SPARKLE_SCALE_RANGE 2048
#include "sparkle_update.c"

#define SPARKLE_SOUND SFX_ESUNA
#include "sparkle_spawn.c"
