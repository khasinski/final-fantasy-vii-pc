//! PSYQ=3.3 CC1=2.6.3
#include "deadsef.h"
#include "summon_camera.h"

// The light that breaks out of the actor before he falls apart: rays shine out in all directions and small flashes
// light up around him. The screen flashes until long after that, and at the end it turns white.
#define LIGHT_FRAMES 140 // of the rays and the flashes
#define RAY_FADE_FRAMES 20
#define RAY_STAY_FRAMES 5
#define FLASH_SPREAD 1600
#define FLASH_FRAMES 2 // to grow, and again to shrink
#define WHITE_FRAMES 60
#define FLICKER_RISE_FRAMES 2

// The timers count in 1/256 (ONE_PIECE): so many rays and flashes come in a frame.
#define RAYS_PER_FRAME 160
#define FLASHES_PER_FRAME 128

extern MagicEffectSlot g_BattleDetachedSlots[];

// The screen flashes white at the listed frames, which startFrame counts. One that comes while the last flash still
// fades (105 and 292) only makes that fade longer.
void MagicUpdateFlicker(void) {
    MagicEffectSlot* effect = CURRENT_EFFECT;

    if (!g_BattlePaused) {
        if (effect->frame == 0) {
            effect->startFrame = 0;
        }
        if (effect->frame == g_MagicFlickerFrames[effect->startFrame]) {
            BattleScreenFlashIn(FLICKER_RISE_FRAMES);
        }
        if (effect->frame == g_MagicFlickerFrames[effect->startFrame] + FLICKER_RISE_FRAMES) {
            BattleScreenFlashOut(6);
            effect->startFrame++;
            if (g_MagicFlickerFrames[effect->startFrame] == -1) {
                effect->startFrame = EFFECT_DONE;
            }
        }
        effect->frame++;
    }
}

void MagicAddRayPrims(s32 fade) {
    SetFarColor(0, 0, 0);
    g_MagicRayDesc.color = fade;
    g_BattlePrim = BattleModelAddPrims(&g_MagicRayDesc, &g_CurrentDb->ot[2], 0, g_BattlePrim);
}

void MagicDrawRay(void) {
    MagicEffectSlot* effect = CURRENT_EFFECT;
    s32 frame;
    s32 fade;

    frame = effect->frame;
    if (frame < RAY_FADE_FRAMES) {
        fade = 0x1000 - frame * 0x1000 / RAY_FADE_FRAMES;
    } else if ((frame -= RAY_FADE_FRAMES) < RAY_STAY_FRAMES) {
        fade = 0;
    } else if ((frame -= RAY_STAY_FRAMES) < RAY_FADE_FRAMES) {
        fade = frame * 0x1000 / RAY_FADE_FRAMES;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    BattleSetMatrixPosition(&g_MagicLight, 0, &g_MagicRayView);
    RotMatrixYXZ(&effect->angles, &g_MagicRayWork->matrix);
    g_MagicRayWork->matrix.t[0] = g_MagicRayWork->matrix.t[1] = g_MagicRayWork->matrix.t[2] = 0;
    CompMatrix(&g_MagicRayView, &g_MagicRayWork->matrix, &g_MagicRayWork->matrix);
    g_MagicRayScale.m[0][0] = effect->size;
    g_MagicRayScale.t[1] = effect->offset;
    CompMatrix(&g_MagicRayWork->matrix, &g_MagicRayScale, &g_MagicRayWork->matrix);
    SetRotMatrix(&g_MagicRayWork->matrix);
    SetTransMatrix(&g_MagicRayWork->matrix);
    MagicAddRayPrims(fade);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicAddRays(void) {
    MagicEffectSlot* effect = CURRENT_EFFECT;
    MagicEffectSlot* ray;

    if (!g_BattlePaused) {
        for (g_MagicRayTimer += RAYS_PER_FRAME; g_MagicRayTimer >= ONE_PIECE; g_MagicRayTimer -= ONE_PIECE) {
            ray = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRay)];
            ray->angles.vx = 0;
            ray->angles.vy = 0;
            ray->angles.vz = g_MagicRayAngle += 1024 + (rand() & 0x7FF);
            ray->size = rand() % 1024 + 1024;
            ray->offset = -(rand() % 200 + 100);
        }
        effect->frame++;
        if (effect->frame >= LIGHT_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawFlash(void) {
    MagicEffectSlot* effect = CURRENT_EFFECT;
    s32 frame;
    s32 size;

    frame = effect->frame;
    if (frame < FLASH_FRAMES) {
        s32 time = frame * 0x1000;

        size = effect->size * MagicEaseCamera(time / FLASH_FRAMES, 0x1FF) >> 12;
    } else if ((frame -= FLASH_FRAMES) < FLASH_FRAMES) {
        s32 time = frame * 0x1000;

        size = effect->size + (-effect->size * MagicEaseCamera(time / FLASH_FRAMES, -0x1FF) >> 12);
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    BattleSetBillboardMatrix(&effect->pos, (s16)size, 0); // the compiler needs the cast
    g_BattlePrim = BattleModelAddPrims(&g_MagicFlashDesc, &g_CurrentDb->ot[1], 0, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicAddFlashes(void) {
    MagicEffectSlot* effect = CURRENT_EFFECT;
    MagicEffectSlot* flash;

    if (!g_BattlePaused) {
        for (g_MagicFlashTimer += FLASHES_PER_FRAME; g_MagicFlashTimer >= ONE_PIECE; g_MagicFlashTimer -= ONE_PIECE) {
            flash = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlash)];
            flash->pos.vx = rand() % FLASH_SPREAD - FLASH_SPREAD / 2 + g_MagicActorPos.vx;
            flash->pos.vy = rand() % FLASH_SPREAD - FLASH_SPREAD / 2 + g_MagicActorPos.vy;
            flash->pos.vz = rand() % FLASH_SPREAD - FLASH_SPREAD / 2 + g_MagicActorPos.vz;
            flash->size = rand() % 2048;
        }
        effect->frame++;
        if (effect->frame >= LIGHT_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Fades the screen to white and keeps it so: it never ends by itself.
void MagicDrawWhite(void) {
    MagicEffectSlot* effect = CURRENT_DETACHED;
    s32 frame;
    s32 grey;

    frame = effect->frame;
    if (frame < WHITE_FRAMES) {
        grey = (frame * 0x1000 / WHITE_FRAMES) * 255 >> 12;
    } else {
        grey = 255;
    }
    g_BattlePrim = BattleAddScreenFlash(grey, grey, grey);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}
