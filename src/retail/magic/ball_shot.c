//! PSYQ=3.3 CC1=2.6.3

#include "ball.h"

extern SpriteRenderDesc g_MagicBall;

#ifndef BALL_SCALE
#define BALL_SCALE 0xD00
#endif

// One afterimage of the ball.
void MagicDrawBall(void) {
    MagicBallEffect* effect = CURRENT_EFFECT;
    s32 depth = BattleSetBillboardMatrix(&effect->pos, BALL_SCALE, 0)->t[2];

    if (depth > 0) {
#ifdef BALL_DARK
        BattleAddDrawModePrim(&g_CurrentDb->ot[depth >> 4], BLEND_ADD);
#endif
        g_MagicBall.frameIndex = effect->frame;
        g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBall, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    }
    if (!g_BattlePaused) {
        if (++effect->frame >= 5) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Fly for FLIGHT_FRAMES and leave an afterimage in each of them.
void MagicUpdateBall(void) {
    MagicBallEffect* effect = CURRENT_EFFECT;
    MagicBallEffect* child;

    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBall)];
        child->pos = effect->pos;
        if (++effect->frame >= FLIGHT_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
