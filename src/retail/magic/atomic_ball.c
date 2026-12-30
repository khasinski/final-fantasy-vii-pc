//! PSYQ=3.3 CC1=2.6.3
#include "atomic.h"

#define BLAST_FRAMES 28
#define LIGHTNING_FRAMES 28
#define PILLAR_FRAMES 20
#define BALL_FRAMES 80
#define FLOOR_FRAMES 100
#define FADE_STEPS 8

extern s16 g_MagicLightningOrder[LIGHTNING_FRAMES];

// A blast on the ground where lightning strikes: a dome, a ring around it and a flat disc below.
void MagicDrawBlast(void) {
    MATRIX matrix;
    MATRIX view;
    SVECTOR rotation;
    MagicAtomicEffect* effect = CURRENT_EFFECT;

    g_MagicBlastLevel = effect->frame >= BLAST_FRAMES - FADE_STEPS ? BLAST_FRAMES - effect->frame : FADE_STEPS;
    rotation.vx = rotation.vz = 0;
    rotation.vy = effect->frame << 6;
    RotMatrixYXZ(&rotation, &matrix);
    g_MagicBlastScale.vx = g_MagicBlastScale.vy = g_MagicBlastScale.vz = effect->frame * 400;
    ScaleMatrix(&matrix, &g_MagicBlastScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicBlast.flags = MODEL_SEMI_TRANS;
    g_MagicBlast.color = g_MagicBlastLevel * 16;
    g_MagicBlast.model = g_MagicBlastModel;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBlast, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicBlast.model = g_MagicBlastRingModel;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBlast, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicBlast.flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
    g_MagicBlast.color = 0x1000 - g_MagicBlastLevel * 512;
    g_MagicBlast.model = g_MagicBlastDiscModel;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBlast, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    BattleSetBillboardMatrix(&effect->pos, (s16)(effect->frame % 2 * 1024 + 0x1000), 0);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBlastLight, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == BLAST_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Strikes upright into the ground.
void MagicDrawLightning(void) {
    MagicAtomicEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x1800, 0);
    g_MagicLightning.frameIndex = g_MagicLightningOrder[effect->frame];
    g_MagicLightning.frames = g_MagicLightningFrames[effect->kind];
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicLightning, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == LIGHTNING_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Light that gets wider and lower where the ball comes from.
void MagicDrawPillar(void) {
    MATRIX view;
    MATRIX matrix;
    SVECTOR rotation;
    MagicAtomicEffect* effect = CURRENT_EFFECT;

    rotation.vx = rotation.vz = 0;
    rotation.vy = effect->frame << 6;
    RotMatrixYXZ(&rotation, &matrix);
    g_MagicPillarScale.vx = g_MagicPillarScale.vz = effect->frame * 250 + 0x800;
    g_MagicPillarScale.vy = 0x4000 - effect->frame * 800;
    ScaleMatrix(&matrix, &g_MagicPillarScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicPillar.color = 128 - effect->frame * 4;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicPillar, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == PILLAR_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Rises more and more slowly, and its shell starts to pulse when it stops. BallCoreModel is a little larger than
// BallModel and lies around it.
void MagicDrawBall(void) {
    SVECTOR rotation;
    MATRIX view;
    MATRIX matrix;
    MagicAtomicEffect* effect = CURRENT_EFFECT;

    rotation.vx = rotation.vy = rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    ScaleMatrix(&matrix, &g_MagicBallScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicBallShell.color = (FADE_STEPS - g_MagicBallLevel) << 4;
    g_MagicBallShell.model = g_MagicBallShellModels[g_MagicBallShellOrder[g_MagicBallStep]];
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBallShell, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    SetFarColor(0, 0, 0);
    g_MagicBall.color = g_MagicBallLevel * 512;
    g_MagicBall.model = g_MagicBallModel;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBall, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicBall.model = g_MagicBallCoreModel;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBall, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    rotation.vx = 0;
    rotation.vy = rotation.vz = effect->frame * 64;
    RotMatrixYXZ(&rotation, &matrix);
    ScaleMatrix(&matrix, &g_MagicBallStarScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicBall.model = g_MagicBallStarModel;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBall, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->velocity.vy < 0) {
            effect->pos.vy += effect->velocity.vy;
            effect->velocity.vy += 10;
        }
        if (effect->velocity.vy == 0) {
            g_MagicBallStep = g_MagicBallStep != 32 ? g_MagicBallStep + 1 : 1;
        }
        if (effect->frame >= BALL_FRAMES - FADE_STEPS + 1) {
            g_MagicBallLevel++;
        }
        effect->kind = g_MagicBallLevel; // never read
        if (++effect->frame == BALL_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A flat disc on the ground that spreads out from the middle of the scene.
void MagicDrawFloor(void) {
    MATRIX view;
    MATRIX matrix = g_MagicIdentity;
    MagicAtomicEffect* effect = CURRENT_EFFECT;

    g_MagicFloorScale.vx = g_MagicFloorScale.vy = g_MagicFloorScale.vz =
        effect->frame < 8 ? effect->frame * 0x600 : 0x3000;
    ScaleMatrix(&matrix, &g_MagicFloorScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicFloor.color = g_MagicFloorLevel * 512;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicFloor, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame >= FLOOR_FRAMES - FADE_STEPS + 1) {
            g_MagicFloorLevel++;
        }
        if (++effect->frame == FLOOR_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
