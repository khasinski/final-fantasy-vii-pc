//! PSYQ=3.3 CC1=2.6.3
#include "awa.h"

#define BUBBLE_FRAMES 40
#define BUBBLE_FADE_IN 15
#define BUBBLE_FADE_OUT 7
#define BUBBLE_STEPS 32
#define BUBBLE_HEIGHT 240
#define BUBBLE_WIDTH 240

#define BUBBLE_Y(step) ((step) * BUBBLE_HEIGHT / BUBBLE_STEPS)

extern s16 g_MagicBubbleLevel;
extern s16 g_MagicBubbleScale;

// The picture of a bubble, cut into strips that sway from side to side.
void MagicDrawBubble(s16 width, s16 phase, s16 step, s16 level) {
    SVECTOR corners[4];
    s32 p;
    s32 flag;
    s32 otz;
    u16 clut;
    u16 tpage;
    s32 color;
    POLY_FT4* prim;
    s16 sway;
    s16 nextSway;
    s16 i;

    color = FT4_CODE_TRANS | (level << 16) | (level << 8) | level;
    tpage = GetTPage(0, 1, 0x340, 0);
    clut = GetClut(0x80, 0x1E4);
    prim = g_MagicPrimBuffer;
    for (i = 0; i < BUBBLE_STEPS; i++) {
        sway = (rsin(phase + i * step) * width) >> 12;
        nextSway = (rsin(phase + (i + 1) * step) * width) >> 12;
        corners[0].vx = sway - BUBBLE_WIDTH / 2;
        corners[1].vx = sway + BUBBLE_WIDTH / 2;
        corners[2].vx = nextSway - BUBBLE_WIDTH / 2;
        corners[3].vx = nextSway + BUBBLE_WIDTH / 2;
        corners[0].vy = corners[1].vy = BUBBLE_Y(i) - BUBBLE_HEIGHT / 2;
        corners[2].vy = corners[3].vy = BUBBLE_Y(i + 1) - BUBBLE_HEIGHT / 2;
        corners[0].vx <<= 3;
        corners[1].vx <<= 3;
        corners[2].vx <<= 3;
        corners[3].vx <<= 3;
        corners[0].vy <<= 3;
        corners[1].vy <<= 3;
        corners[2].vy <<= 3;
        corners[3].vy <<= 3;
        corners[0].vz = corners[1].vz = corners[2].vz = corners[3].vz = 0;
        otz = RotTransPers4(&corners[0], &corners[1], &corners[2], &corners[3], (s32*)&prim->x0, (s32*)&prim->x1,
                            (s32*)&prim->x2, (s32*)&prim->x3, &p, &flag);
        if (otz > 0) {
            setlen(prim, 9);
            PRIM_WORD(prim->r0) = color;
            prim->u0 = prim->u2 = 0;
            prim->u1 = prim->u3 = BUBBLE_WIDTH;
            prim->v0 = prim->v1 = BUBBLE_Y(i);
            prim->v2 = prim->v3 = BUBBLE_Y(i + 1);
            prim->tpage = tpage;
            prim->clut = clut;
            addPrim(&g_CurrentDb->ot[otz >> 2], prim);
            prim++;
        }
    }
    g_MagicPrimBuffer = prim;
}

// The bubble around the target: fades in, then shrinks and fades out. It also sways while the battle is paused.
void MagicUpdateBubble(void) {
    MagicBeamEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, g_MagicBubbleScale, -1000);
    MagicDrawBubble(8, effect->look, 0x100, g_MagicBubbleLevel);
    effect->look += 0x100;
    if (!g_BattlePaused) {
        if (effect->frame < BUBBLE_FADE_IN) {
            g_MagicBubbleLevel += 16;
        }
        if (effect->frame >= BUBBLE_FRAMES - BUBBLE_FADE_OUT) {
            g_MagicBubbleScale -= 300;
            g_MagicBubbleLevel -= 30;
        }
        if (++effect->frame == BUBBLE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
