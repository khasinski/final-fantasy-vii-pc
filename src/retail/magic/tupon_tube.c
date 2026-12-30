//! PSYQ=3.3 CC1=2.6.3
#include "tupon.h"
#include "effect_prims.h"
#include "effect_data.h"
#include "whirlwind.h"

extern EffectSlot g_BattleEffectSlots[];
extern s32 g_MagicTubeFlip;
extern WhirlwindWork* g_MagicTubeDrawWork;
extern SVECTOR g_MagicTubeSway;
extern SVECTOR g_MagicTubeSwayDrift;
extern WhirlwindSwayWork* g_MagicTubeSwayWork;
WhirlwindLayer g_MagicTubeNodes[WHIRLWIND_LAYERS];
POLY_FT4 g_MagicTubePrims[WHIRLWIND_LAYERS - 1][WHIRLWIND_SIDES][2];

// Prepares the quads of the whirlwind and a straight line of nodes.
void MagicInitTuponTube(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 t;

    for (i = 0; i < WHIRLWIND_LAYERS - 1; i++) {
        s32 uBase;
        s32 clut;
        u8 vTop;
        u8 vBottom;

        n = i;
        if (n < 8) {
            uBase = 0;
            clut = getClut(768, 254);
        } else {
            n -= 8;
            uBase = 0x40;
            clut = getClut(768, 253);
        }
        t = (n << 12) / 8;
        vBottom = -4 - ((t * 125) >> 12);
        t = ((n + 1) << 12) / 8;
        vTop = -4 - ((t * 125) >> 12);
        for (j = 0; j < WHIRLWIND_SIDES; j++) {
            u8 u0;
            u8 u1;

            n = j % 8;
            // Four sides take the four columns of the texture, the next four take them back in reverse, mirrored.
            if (n < 4) {
                u0 = uBase + n * 16;
                u1 = u0 | 15;
            } else {
                n = 8 - n;
                u0 = uBase + (n * 16 - 1);
                u1 = u0 - 15;
            }
            for (k = 0; k < 2; k++) {
                POLY_FT4* prim = &g_MagicTubePrims[i][j][k];

                setlen(prim, 9);
                PRIM_WORD(prim->r0) = FT4_GREY_TRANS;
                prim->u0 = prim->u2 = u0;
                prim->u1 = prim->u3 = u1;
                prim->v0 = prim->v1 = vTop;
                prim->v2 = prim->v3 = vBottom;
                prim->clut = clut;
                prim->tpage = PAGE_256(1, 960, 0);
            }
        }
    }
    for (i = 0; i < WHIRLWIND_LAYERS; i++) {
        g_MagicTubeNodes[i].center.vx = 0;
        g_MagicTubeNodes[i].center.vy = i * 1000 / (WHIRLWIND_LAYERS - 1);
        g_MagicTubeNodes[i].center.vz = SUMMON_DISTANCE;
        g_MagicTubeNodes[i].radius = 1000;
    }
}

// Calculates the corners of the ring around one node.
#define TUBE_RING(node, which, side, a, angle)                                                                         \
    side = 0;                                                                                                          \
    a = angle;                                                                                                         \
    g_MagicTubeDrawWork->center = g_MagicTubeNodes[node].center;                                                       \
    radius = g_MagicTubeNodes[node].radius;                                                                            \
    for (; side < WHIRLWIND_SIDES; side++) {                                                                           \
        g_MagicTubeDrawWork->rings[which][side].vx = g_MagicTubeDrawWork->center.vx + ((radius * rsin(a)) >> 12);      \
        g_MagicTubeDrawWork->rings[which][side].vy = g_MagicTubeDrawWork->center.vy;                                   \
        g_MagicTubeDrawWork->rings[which][side].vz = g_MagicTubeDrawWork->center.vz + ((radius * rcos(a)) >> 12);      \
        a += 0x1000 / WHIRLWIND_SIDES;                                                                                 \
    }

// Draws the whirlwind, twisted by 0x40 from node to node, with one grey level.
void MagicDrawTuponTube(s32 angle, s32 level) {
    POLY_FT4* prim;
    s32 color;
    s32 cur;
    s32 i;
    s32 j;
    s32 a;  // angle within a ring
    s32 a0; // the same for the first ring
    s32 radius;

    SetRotMatrix(&g_MagicView);
    SetTransMatrix(&g_MagicView);
    color = level | (level << 8) | (level << 16) | FT4_CODE_TRANS;
    cur = 0;
    TUBE_RING(0, cur, i, a0, angle);
    for (i = 1; i < WHIRLWIND_LAYERS; i++) {
        cur ^= 1;
        angle -= 0x40;
        TUBE_RING(i, cur, j, a, angle);
        for (j = 0; j < WHIRLWIND_SIDES; j++) {
            prim = &g_MagicTubePrims[i - 1][j][g_MagicTubeFlip];
            g_MagicTubeDrawWork->otz = RotAverage4(
                &g_MagicTubeDrawWork->rings[cur][j], &g_MagicTubeDrawWork->rings[cur][(j + 1) % WHIRLWIND_SIDES],
                &g_MagicTubeDrawWork->rings[cur ^ 1][j],
                &g_MagicTubeDrawWork->rings[cur ^ 1][(j + 1) % WHIRLWIND_SIDES], (s32*)&prim->x0, (s32*)&prim->x1,
                (s32*)&prim->x2, (s32*)&prim->x3, &g_MagicTubeDrawWork->p, &g_MagicTubeDrawWork->flag);
            if (!(g_MagicTubeDrawWork->flag & GTE_CLIP_FLAGS)) {
                PRIM_WORD(prim->r0) = color;
                AddPrim(&g_CurrentDb->ot[g_MagicTubeDrawWork->otz >> 2], prim);
            }
        }
    }
    g_MagicTubeFlip ^= 1;
}

// Changes an angle at random by up to half the range.
#define SWAY(dest, angle, range)                                                                                       \
    {                                                                                                                  \
        s32 step = rand();                                                                                             \
        u16 low = angle - range / 2;                                                                                   \
        dest = low + step % range;                                                                                     \
    }

// Passes the sway on from node to node and moves the foot of the whirlwind at random.
void MagicMoveTuponTube(s32 height, s32 radius, s32 sway, s32 phase) {
    s32 i;

    for (i = WHIRLWIND_LAYERS - 1; i >= 0; i--) {
        s32 t = (i << 12) / (WHIRLWIND_LAYERS - 1);

        if (i > 0) {
            SWAY(g_MagicTubeNodes[i].sway.vx, g_MagicTubeNodes[i - 1].sway.vx, 32)
            SWAY(g_MagicTubeNodes[i].sway.vy, g_MagicTubeNodes[i - 1].sway.vy, 32)
            SWAY(g_MagicTubeNodes[i].sway.vz, g_MagicTubeNodes[i - 1].sway.vz, 32)
        } else {
            g_MagicTubeNodes[i].sway.vx = g_MagicTubeSway.vx;
            g_MagicTubeNodes[i].sway.vy = g_MagicTubeSway.vy;
            g_MagicTubeNodes[i].sway.vz = g_MagicTubeSway.vz;
            SWAY(g_MagicTubeSwayDrift.vx, g_MagicTubeSwayDrift.vx, 256)
            SWAY(g_MagicTubeSwayDrift.vy, g_MagicTubeSwayDrift.vy, 256)
            SWAY(g_MagicTubeSwayDrift.vz, g_MagicTubeSwayDrift.vz, 256)
            g_MagicTubeSway.vx += (rsin(g_MagicTubeSwayDrift.vx) * 0x200) >> 12;
            g_MagicTubeSway.vy += (rsin(g_MagicTubeSwayDrift.vy) * 0x200) >> 12;
            g_MagicTubeSway.vz += (rsin(g_MagicTubeSwayDrift.vz) * 0x200) >> 12;
        }
        g_MagicTubeSwayWork->vector.vx = rsin(g_MagicTubeNodes[i].sway.vx) * 0x200 >> 12;
        g_MagicTubeSwayWork->vector.vy = rsin(g_MagicTubeNodes[i].sway.vy) * 0x200 >> 12;
        g_MagicTubeSwayWork->vector.vz = rsin(g_MagicTubeNodes[i].sway.vz) * 0x200 >> 12;
        RotMatrixYXZ(&g_MagicTubeSwayWork->vector, &g_MagicTubeSwayWork->matrix);
        g_MagicTubeSwayWork->vector.vx = (sway * (((t * 0xE00) >> 12) + 0x200)) >> 12;
        g_MagicTubeSwayWork->vector.vy = 0;
        g_MagicTubeSwayWork->vector.vz = 0;
        ApplyMatrixSV(&g_MagicTubeSwayWork->matrix, &g_MagicTubeSwayWork->vector, &g_MagicTubeSwayWork->vector);
        g_MagicTubeNodes[i].center.vx = g_MagicTubeSwayWork->vector.vx;
        g_MagicTubeNodes[i].center.vy = -((height * t) >> 12) + (g_MagicTubeSwayWork->vector.vy >> 4);
        g_MagicTubeNodes[i].center.vz = g_MagicTubeSwayWork->vector.vz + SUMMON_DISTANCE;
        g_MagicTubeNodes[i].radius =
            (radius * (FP12_ONE - ((TuponEaseOut(rsin(((t * 0x800) >> 12) + phase), 1) * 0x800) >> 12))) >> 12;
    }
}

#define TUBE_GROW_FRAMES 50
#define TUBE_STAY_FRAMES 120
#define TUBE_FADE_FRAMES 15
#define TUBE_HEIGHT 20000
#define TUBE_RADIUS 4000
#define TUBE_SWAY 1000

// The whirlwind around the targets grows, stays and fades out. A bug of the original: the level of the fade is only
// worked out while the battle runs, so in a pause during the fade the whirlwind is drawn at full brightness.
void MagicUpdateTuponTube(void) {
    EffectSlot* effect = CURRENT_EFFECT;
    s32 height;
    s32 radius;
    s32 sway;
    s32 phase;
    s32 level;
    s32 frame;
    s32 t;

    if (effect->frame == 0 && !g_BattlePaused) {
        MagicInitTuponTube();
    }
    if (effect->frame < 10) {
        level = (effect->frame * 0x80) / 10;
    } else {
        level = 0x80;
    }
    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame < TUBE_GROW_FRAMES) {
            t = (frame << 12) / TUBE_GROW_FRAMES;
            height = ((t * 19000) >> 12) + 1000;
            radius = ((t * 3000) >> 12) + 1000;
            sway = ((t * 900) >> 12) + 100;
            phase = (-((TuponEaseIn(t, 1) << 12) >> 1) >> 12) + 0x800;
        } else {
            frame -= TUBE_GROW_FRAMES;
            if (frame < TUBE_STAY_FRAMES) {
                height = TUBE_HEIGHT;
                radius = TUBE_RADIUS;
                sway = TUBE_SWAY;
                phase = 0;
            } else {
                frame -= TUBE_STAY_FRAMES;
                if (frame < TUBE_FADE_FRAMES) {
                    t = (frame << 12) / TUBE_FADE_FRAMES;
                    height = TUBE_HEIGHT;
                    radius = TUBE_RADIUS;
                    sway = TUBE_SWAY;
                    phase = 0;
                    level = ((t * -0x80) >> 12) + 0x80;
                } else {
                    effect->startFrame = EFFECT_DONE;
                    return;
                }
            }
        }
        MagicMoveTuponTube(height, radius, sway, phase);
    }
    MagicDrawTuponTube(effect->frame << 7, level);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}
