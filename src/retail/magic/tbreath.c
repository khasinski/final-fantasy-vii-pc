//! PSYQ=3.3 CC1=2.6.3
#include "tbreath.h"

// A dome and the ring around its foot grow on the ground, with a flickering glow in the middle, and fade.
void MagicDrawBurst(void) {
    MATRIX world;
    MATRIX view;
    SVECTOR angles;
    MagicBreathEffect* effect = CURRENT_EFFECT;

    g_MagicBurstLevel = effect->frame >= 20 ? BURST_FRAMES - effect->frame : 8;
    angles.vx = angles.vz = 0;
    angles.vy = effect->frame << 6;
    RotMatrixYXZ(&angles, &world);
    g_MagicBurstScale.vx = g_MagicBurstScale.vy = g_MagicBurstScale.vz = effect->frame * 600;
    ScaleMatrix(&world, &g_MagicBurstScale);
    world.t[0] = effect->pos.vx;
    world.t[1] = effect->pos.vy;
    world.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicBurst.color = g_MagicBurstLevel * 0x80 / 8;
    g_MagicBurst.model = g_MagicBurstDomeModel;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBurst, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicBurst.model = g_MagicBurstRingModel;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBurst, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    BattleSetBillboardMatrix(&effect->pos, (s16)(effect->frame % 2 * 0x400 + 0x1000), 0);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBurstGlow, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame == BURST_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Lightning that stands upright on the ground where a burst grows.
void MagicDrawSpark(void) {
    MagicBreathEffect* effect = CURRENT_DETACHED;

    BattleSetBillboardMatrix(&effect->pos, 0x2000, 0);
    g_MagicSpark.frameIndex = g_MagicSparkPictures[effect->frame];
    g_MagicSpark.frames = g_MagicSparkAnims[effect->kind];
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicSpark, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame == BURST_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The ball grows, throws bolts around itself and shakes the camera.
void MagicDrawBall(void) {
    MATRIX world;
    MATRIX view;
    SVECTOR angles;
    MagicBreathEffect* bolt;
    MagicBreathEffect* effect = CURRENT_EFFECT;

    angles.vy = angles.vx = angles.vz = 0;
    RotMatrix(&angles, &world);
    g_MagicBallScale.vx = g_MagicBallScale.vy = g_MagicBallScale.vz = effect->frame << 10;
    ScaleMatrix(&world, &g_MagicBallScale);
    world.t[0] = effect->pos.vx;
    world.t[1] = effect->pos.vy;
    world.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicBall.model = g_MagicBallShade;
    g_MagicBall.flags = MODEL_DEPTH_CUE | MODEL_NO_CULL | MODEL_SEMI_TRANS;
    g_MagicBall.color = 0x1000 - g_MagicBallLevel * 0x1000 / 32;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBall, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicBall.model = g_MagicBallModels[effect->frame % 8];
    g_MagicBall.flags = MODEL_NO_CULL | MODEL_SEMI_TRANS;
    g_MagicBall.color = g_MagicBallLevel * 0x100 / 32;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBall, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    BattleSetBillboardMatrix(&effect->pos, 0x2000, 0);
    g_MagicBallGlow.color.r = g_MagicBallGlow.color.g = g_MagicBallGlow.color.b = g_MagicBallLevel * 0x100 / 32;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBallGlow, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame < 12) {
            bolt = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawBolt)];
            bolt->pos.vx = effect->pos.vx;
            bolt->pos.vy = effect->pos.vy;
            bolt->pos.vz = effect->pos.vz;
            bolt->angles.vx = bolt->angles.vy = 0;
            bolt->angles.vz = g_MagicBoltDirections[effect->frame] * 340 + rand() % 200 - 100;
            bolt->kind = rand() % 2;
        }
        g_BattleCameraTarget.vy += 32 - effect->frame % 2 * 64;
        if (effect->frame >= 15) {
            g_MagicBallLevel--;
        }
        effect->frame++;
        if (effect->frame == BALL_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
