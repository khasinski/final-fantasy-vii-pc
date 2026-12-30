//! PSYQ=3.3 CC1=2.6.3
#include "phoenix.h"
#include "effect_data.h"
#include "effect_prims.h"

#define GROUND_RINGS 32
#define GROUND_SIDES 16
#define GROUND_CENTER 96 // in the picture of 192 x 192 texels
#define RING_TEXELS 3
#define TEXEL_SIZE 24 // MagicUpdateSequence takes the picture from as many screen distances above

extern s32 g_MagicGroundBuffer;
SVECTOR g_MagicGroundGrid[GROUND_RINGS + 1][GROUND_SIDES];
MagicTileFT4 g_MagicGroundTiles[GROUND_RINGS][GROUND_SIDES];

// The picture of the ground on a disc of rings, so that waves can run over it.
void MagicBuildGround(void) {
    MagicTileFT4* tile;
    s32 i;
    s32 j;
    s32 k;
    s32 radius;
    s32 outer;
    s32 next;
    s32 angle;
    s32 nextAngle;

    for (i = 0; i < GROUND_RINGS; i++) {
        radius = i * RING_TEXELS;
        outer = radius + RING_TEXELS;
        if (outer >= GROUND_CENTER) {
            outer = GROUND_CENTER - 1;
        }
        for (j = 0; j < GROUND_SIDES; j++) {
            next = j + 1;
            tile = &g_MagicGroundTiles[i][j];
            tile->corners[0] = &g_MagicGroundGrid[i][j];
            tile->corners[1] = &g_MagicGroundGrid[i][next % GROUND_SIDES];
            tile->corners[2] = &g_MagicGroundGrid[i + 1][j];
            tile->corners[3] = &g_MagicGroundGrid[i + 1][next % GROUND_SIDES];
            nextAngle = next << 8;
            angle = j << 8;
            for (k = 0; k < 2; k++) {
                setlen(&tile->prims[k], 9);
                PRIM_WORD(tile->prims[k].r0) = FT4_GREY;
                tile->prims[k].u0 = (radius * rsin(angle) >> 12) + GROUND_CENTER;
                tile->prims[k].v0 = (radius * rcos(angle) >> 12) + GROUND_CENTER;
                tile->prims[k].u1 = (radius * rsin(nextAngle) >> 12) + GROUND_CENTER;
                tile->prims[k].v1 = (radius * rcos(nextAngle) >> 12) + GROUND_CENTER;
                tile->prims[k].u2 = (outer * rsin(angle) >> 12) + GROUND_CENTER;
                tile->prims[k].v2 = (outer * rcos(angle) >> 12) + GROUND_CENTER;
                tile->prims[k].u3 = (outer * rsin(nextAngle) >> 12) + GROUND_CENTER;
                tile->prims[k].v3 = (outer * rcos(nextAngle) >> 12) + GROUND_CENTER;
                tile->prims[k].tpage = TPAGE(2, 2, 768, 0);
                if (i != 0 || j != 0) {
                    CatPrim(&tile[-1].prims[k], &tile->prims[k]);
                }
            }
        }
    }
    for (i = 0; i < GROUND_RINGS + 1; i++) {
        radius = i < GROUND_RINGS ? i * (RING_TEXELS * TEXEL_SIZE) : (GROUND_CENTER - 1) * TEXEL_SIZE;
        for (j = 0; j < GROUND_SIDES; j++) {
            angle = j << 8;
            g_MagicGroundGrid[i][j].vx = radius * rsin(angle) >> 12;
            g_MagicGroundGrid[i][j].vy = 0;
            g_MagicGroundGrid[i][j].vz = -radius * rcos(angle) >> 12;
        }
    }
}

// Raises every eighth ring from `head` inwards, as far as `len` rings, and lays the others flat.
void MagicPhoenixSetWaveHeight(s32 head, s32 len, s32 amp) {
    s32 i;
    s32 j;
    s32 y;

    for (i = 0; i < GROUND_RINGS + 1; i++) {
        y = 0;
        if (i <= head && head - i < len) {
            y = (((head - i) & 7) == 0) ? amp : 0;
        }
        for (j = GROUND_SIDES - 1; j >= 0; j--) {
            g_MagicGroundGrid[i][j].vy = y;
        }
    }
}

// Flat while the ball falls, then waves run outwards and get lower. The picture lies over a part of the textures, so
// they are loaded again at the end, after a frame without the ground.
void MagicDrawGround(void) {
    MagicPhoenixEffect* effect = CURRENT_EFFECT;
    MagicTileFT4* tile;
    POLY_FT4* poly;
    s32 frame;
    s32 i;
    s32 j;
    s32 depth;
    s32 flag;

    frame = effect->frame;
    if (frame >= 20) {
        frame -= 20;
        if (frame < 24) {
            MagicPhoenixSetWaveHeight(frame * 2, 20, -(-(frame * 150) / 24 + 150));
        } else if (frame == 24) {
            effect->frame++;
            return;
        } else {
            BattleSetLoadTimToVram(g_MagicTextures, 0, 0, 0);
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    SetRotMatrix(&g_MagicView);
    SetTransMatrix(&g_MagicView);
    for (i = 0; i < GROUND_RINGS; i++) {
        for (j = 0; j < GROUND_SIDES; j++) {
            tile = &g_MagicGroundTiles[i][j];
            poly = &tile->prims[g_MagicGroundBuffer];
            RotAverage4(tile->corners[0], tile->corners[1], tile->corners[2], tile->corners[3], (s32*)&poly->x0,
                        (s32*)&poly->x1, (s32*)&poly->x2, (s32*)&poly->x3, &depth, &flag);
        }
    }
    AddPrims(g_CurrentDb->otShadow, &g_MagicGroundTiles[0][0].prims[g_MagicGroundBuffer],
             &g_MagicGroundTiles[GROUND_RINGS - 1][GROUND_SIDES - 1].prims[g_MagicGroundBuffer]);
    g_MagicGroundBuffer ^= 1;
    if (!g_BattlePaused) {
        effect->frame++;
    }
}
