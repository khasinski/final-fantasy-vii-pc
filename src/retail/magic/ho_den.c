//! PSYQ=3.3 CC1=2.6.3
#include "ho_den.h"

#define FLASH_FRAMES 36
#define BALL_FRAMES 20
#define BOLT_FRAMES 16
#define BOLT_FLIGHT 10 // until the bolt reaches the target
#define BOLT_MODELS 7

extern SpriteRenderDesc g_MagicFlash;
extern ModelRenderDesc g_MagicBall;
VECTOR g_MagicBallScale;
extern ModelRenderDesc g_MagicBolt;
extern VECTOR g_MagicBoltScale;
extern SVECTOR g_MagicBoltRotation;
extern u16 g_MagicBoltLevel;

void MagicDrawFlash(void) {
    MagicEnergyEffect* effect = CURRENT_EFFECT;
    s16 level;

    if (effect->frame < FLASH_FRAMES - 8) {
        level = 8;
    } else {
        level = FLASH_FRAMES - effect->frame;
    }
    BattleSetBillboardMatrix(&effect->pos, (s16)(effect->frame * 200 + 0x2000), 0);
    g_MagicFlash.frameIndex = effect->frame % 2;
    g_MagicFlash.color.r = g_MagicFlash.color.g = g_MagicFlash.color.b = level << 4;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicFlash, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == FLASH_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Two shells that shrink and turn against each other.
void MagicDrawBall(void) {
    MATRIX matrix;
    MATRIX view;
    SVECTOR rotation;
    MagicEnergyEffect* effect = CURRENT_EFFECT;

    rotation.vx = effect->frame << 6;
    rotation.vy = effect->frame << 7;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    g_MagicBallScale.vx = g_MagicBallScale.vy = g_MagicBallScale.vz = 0x2000 - effect->frame * 409;
    ScaleMatrix(&matrix, &g_MagicBallScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicBall.color = effect->frame * 6;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBall, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    rotation.vx = effect->frame << 6;
    rotation.vy = -effect->frame << 7;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    g_MagicBallScale.vx = g_MagicBallScale.vy = g_MagicBallScale.vz = 0x1800 - effect->frame * 307;
    ScaleMatrix(&matrix, &g_MagicBallScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBall, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == BALL_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Grows all the time, and fades once it has reached the target.
void MagicDrawBolt(void) {
    MATRIX matrix;
    MATRIX view;
    MagicEnergyEffect* effect = CURRENT_EFFECT;

    RotMatrixYXZ(&g_MagicBoltRotation, &matrix);
    MulMatrix0(&g_MagicBeamBasis, &matrix, &matrix);
    g_MagicBoltScale.vy = effect->length * effect->frame / BOLT_FLIGHT;
    ScaleMatrix(&matrix, &g_MagicBoltScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicBolt.color = g_MagicBoltLevel * 16;
    g_MagicBolt.model = g_MagicBoltModels[effect->frame % BOLT_MODELS];
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBolt, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame >= BOLT_FLIGHT - 1) {
            g_MagicBoltLevel--;
        }
        if (++effect->frame == BOLT_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
