//! PSYQ=3.3 CC1=2.6.3

#include "fist.h"

#ifndef FIST_FLASH
#define FIST_FLASH(level) BattleAddScreenFlash(level, 0, 0)
#endif

extern SVECTOR g_MagicFistRotation;
extern ModelRenderDesc g_MagicFist;
extern s32* g_MagicFistModels[2];

#define FLASH_FRAMES 4
#define PICTURE_FRAMES 4

// The screen flashes and shakes.
void MagicFlashScreen(void) {
    MagicFistEffect* effect = CURRENT_EFFECT;

    g_BattlePrim = FIST_FLASH(g_MagicFlashLevel * 16);
    if (!g_BattlePaused) {
        g_BattleCameraTarget.vy += (FLASH_FRAMES - effect->frame) * ((1 - effect->frame % 2 * 2) * 5 << 2);
        g_MagicFlashLevel -= 2;
        if (++effect->frame == FLASH_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A fist left behind on the way. It is solid only in its first frame.
void MagicDrawFist(void) {
    MATRIX direction;
    MATRIX world;
    MATRIX view;
    SVECTOR forward; // unused: left over, MagicDrawSpike in quake_crack.c gets `direction` from it
    VECTOR scale = {0x1000, 0x1000, 0x1000};
    MagicFistEffect* effect = CURRENT_EFFECT;

    BattleMatrixFromDirection(&effect->velocity, &direction);
    RotMatrixYXZ(&g_MagicFistRotation, &world);
    MulMatrix0(&direction, &world, &world);
    ScaleMatrix(&world, &scale);
    world.t[0] = effect->pos.vx;
    world.t[1] = effect->pos.vy;
    world.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicFist.flags = MODEL_DEPTH_CUE;
    g_MagicFist.flags |= effect->frame != 0 ? MODEL_SEMI_TRANS : 0;
    g_MagicFist.color = effect->frame * 0x300;
    g_MagicFist.model = g_MagicFistModels[effect->hand];
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicFist, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == PICTURE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The path of a fist: every frame leaves a picture of it.
void MagicMoveFist(void) {
    MagicFistEffect* effect = CURRENT_EFFECT;
    MagicFistEffect* fist;

    if (g_BattlePaused) {
        return;
    }
    effect->pos.vx += effect->velocity.vx;
    effect->pos.vy += effect->velocity.vy;
    effect->pos.vz += effect->velocity.vz;
    fist = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFist)];
    fist->pos.vx = effect->pos.vx;
    fist->pos.vy = effect->pos.vy;
    fist->pos.vz = effect->pos.vz;
    fist->velocity.vx = effect->velocity.vx;
    fist->velocity.vy = effect->velocity.vy;
    fist->velocity.vz = effect->velocity.vz;
    fist->hand = effect->hand;
    if (++effect->frame == g_MagicFlightTime) {
        effect->startFrame = EFFECT_DONE;
    }
}
