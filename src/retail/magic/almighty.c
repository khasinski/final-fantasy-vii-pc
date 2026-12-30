//! PSYQ=3.3 CC1=2.6.3
#include "rising_sparkle.h"

#define SPARKLE_FRAMES 17

extern u8 g_MagicSparkleColumns[];
extern BattleSpriteDesc g_MagicSparkle;

// It turns upwards as it slows down.
void MagicDrawSparkle(void) {
    SVECTOR* step = &STEP_WORK->vector;
    MATRIX* matrix = &STEP_WORK->matrix;
    MagicSparkleEffect* effect = CURRENT_EFFECT;

    g_MagicSparkle.u = g_MagicSparkleColumns[effect->frame];
    BattleSetBillboardMatrix(&effect->pos, effect->scale, 0);
    g_MagicPrimBuffer = BattleEffectSpriteAdd(&g_MagicSparkle, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame >= SPARKLE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
            return;
        }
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

#define SPARKLE_SCALE_MIN 0x1000
#define SPARKLE_SCALE_RANGE 8192
#include "sparkle_update.c"

void MagicSpawnSparkles(s32 target, s32 caster) {
    MagicSparkleEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSparkles)];

    effect->target = target;
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->pos);
    effect->pos.vy = 0;
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), SFX_ESUNA);
}
