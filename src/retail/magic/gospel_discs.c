//! PSYQ=3.3 CC1=2.6.3
#include "gospel.h"
#include "effect_prims.h"

#define DISCS_FRAMES 22
#define DISC_FRAMES 2 // to its full size, and as many until it is gone

#define DISC_SIDES 16

extern s32 g_MagicDiscRest;

// A disc on the screen, bright in the middle.
void MagicDrawDisc(void) {
    MagicGospelEffect* effect = CURRENT_EFFECT;
    POLY_G3* prim;
    s32 frame;
    s32 amount;
    s32 radius;
    s32 angle;
    s32 i;

    frame = effect->frame;
    if (frame < DISC_FRAMES) {
        s32 time = frame * 0x1000;

        amount = time / DISC_FRAMES;
        radius = effect->size * amount >> 12;
    } else if ((frame -= DISC_FRAMES) < DISC_FRAMES) {
        s32 time = frame * 0x1000;

        amount = time / DISC_FRAMES;
        radius = effect->size * (FP12_ONE - amount) >> 12;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    prim = g_MagicPrimBuffer;
    for (i = 0; i < DISC_SIDES; i++) {
        setlen(prim, 6);
        PRIM_WORD(prim->r0) = G3_CODE_TRANS | 0xFFFFFF;
        PRIM_WORD(prim->r1) = 0;
        PRIM_WORD(prim->r2) = 0;
        prim->x0 = effect->pos.vx;
        prim->y0 = effect->pos.vy;
        angle = i * 0x1000 / DISC_SIDES;
        prim->x1 = effect->pos.vx + (radius * rsin(angle) >> 12);
        prim->y1 = effect->pos.vy + (radius * rcos(angle) >> 12);
        angle = (i + 1) * 0x1000 / DISC_SIDES;
        prim->x2 = effect->pos.vx + (radius * rsin(angle) >> 12);
        prim->y2 = effect->pos.vy + (radius * rcos(angle) >> 12);
        AddPrim(&g_CurrentDb->otFront[1], prim++);
    }
    g_MagicPrimBuffer = prim;
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Nothing in the effect starts it.
void MagicAddDiscs(void) {
    MagicGospelEffect* effect = CURRENT_EFFECT;
    MagicGospelEffect* disc;

    if (!g_BattlePaused) {
        while (g_MagicDiscRest >= ONE_PIECE) {
            disc = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDisc)];
            disc->pos.vx = rand() % 120 + 200;
            disc->pos.vy = rand() % 60 - 30;
            disc->size = rand() % 100 + 100;
            g_MagicDiscRest -= ONE_PIECE;
        }
        g_MagicDiscRest += rand() % 192 + 64;
        effect->frame++;
        if (effect->frame >= DISCS_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
