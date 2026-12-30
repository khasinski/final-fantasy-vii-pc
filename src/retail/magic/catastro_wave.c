//! PSYQ=3.3 CC1=2.6.3
#include "catastro.h"
#include "effect_data.h"
#include "effect_prims.h"
#include <inline_o.h>

#define WAVE_FRAMES (PHASE_WAIT + PHASE_BEAM + 4) // until MagicFadeStage has made the screen white
#define WAVE_COLUMNS 32
#define WAVE_ROWS 16
#define WAVE_STEP 768
#define TILE_TEXELS 8
#define PICTURE_X 896 // in the video memory
#define PUSH_RANGE 2000
#define PUSH_DEPTH 500

typedef struct {
    MATRIX view;
    s32 pad20[3];
    s32 flag;
} MagicWaveWork;

extern MATRIX g_MagicWavePlace;
extern MagicWaveWork* g_MagicWaveWork; // in the scratchpad
extern s32 g_MagicWaveBuffer;
extern SVECTOR g_MagicWavePos;
SVECTOR g_MagicWavePoints[WAVE_COLUMNS + 1][WAVE_ROWS + 1];
MagicTileGT4 g_MagicWaveTiles[WAVE_COLUMNS][WAVE_ROWS];

// Takes the picture of the stage and lays it on a flat grid.
void MagicInitWave(SVECTOR* pos, RECT* picture) {
    MagicTileGT4* tile;
    POLY_GT4* poly;
    s32 i;
    s32 j;
    s32 k;

    pos->vy = ReadGeomScreen() * 24;
    MagicRenderStage(pos, picture);
    for (i = 0; i < WAVE_COLUMNS; i++) {
        for (j = 0; j < WAVE_ROWS; j++) {
            tile = &g_MagicWaveTiles[i][j];
            tile->corners[0] = &g_MagicWavePoints[i][j];
            tile->corners[1] = &g_MagicWavePoints[i][j + 1];
            tile->corners[2] = &g_MagicWavePoints[i + 1][j];
            tile->corners[3] = &g_MagicWavePoints[i + 1][j + 1];
            for (k = 0; k < 2; k++) {
                poly = &tile->prims[k];
                setlen(poly, 12);
                PRIM_WORD(poly->r3) = PRIM_WORD(poly->r2) = PRIM_WORD(poly->r1) = PRIM_WORD(poly->r0) = GT4_GREY;
                poly->u0 = poly->u2 = j * TILE_TEXELS;
                poly->u1 = poly->u3 = (j + 1) * TILE_TEXELS - (j >= WAVE_ROWS - 1);
                poly->v0 = poly->v1 = i * TILE_TEXELS;
                poly->v2 = poly->v3 = (i + 1) * TILE_TEXELS - (i >= WAVE_COLUMNS - 1);
                poly->tpage = TPAGE(2, 2, PICTURE_X, 0);
            }
        }
    }
    for (i = 0; i < WAVE_COLUMNS + 1; i++) {
        for (j = 0; j < WAVE_ROWS + 1; j++) {
            g_MagicWavePoints[i][j].vz = (j - WAVE_ROWS / 2) * WAVE_STEP;
            g_MagicWavePoints[i][j].vx = (i - WAVE_COLUMNS / 2) * WAVE_STEP;
            g_MagicWavePoints[i][j].vy = 0;
        }
    }
}

void MagicDrawWave(SVECTOR* pos) {
    s32 i;
    s32 j;

    g_MagicWavePlace.t[0] = pos->vx;
    g_MagicWavePlace.t[1] = pos->vy;
    g_MagicWavePlace.t[2] = pos->vz;
    CompMatrix(&g_BattleWorldView.m, &g_MagicWavePlace, &g_MagicWaveWork->view);
    SetRotMatrix(&g_MagicWaveWork->view);
    SetTransMatrix(&g_MagicWaveWork->view);
    for (i = 0; i < WAVE_COLUMNS; i++) {
        for (j = 0; j < WAVE_ROWS; j++) {
            gte_ldv3(g_MagicWaveTiles[i][j].corners[0], g_MagicWaveTiles[i][j].corners[1],
                     g_MagicWaveTiles[i][j].corners[2]);
            gte_rtpt();
            gte_stflg(&g_MagicWaveWork->flag);
            if (!(g_MagicWaveWork->flag & GTE_CLIP_FLAGS)) {
                gte_stsxy3(&g_MagicWaveTiles[i][j].prims[g_MagicWaveBuffer].x0,
                           &g_MagicWaveTiles[i][j].prims[g_MagicWaveBuffer].x1,
                           &g_MagicWaveTiles[i][j].prims[g_MagicWaveBuffer].x2);
                gte_ldv0(g_MagicWaveTiles[i][j].corners[3]);
                gte_rtps();
                gte_stsxy(&g_MagicWaveTiles[i][j].prims[g_MagicWaveBuffer].x3);
                addPrim(g_CurrentDb->otShadow, &g_MagicWaveTiles[i][j].prims[g_MagicWaveBuffer]);
            }
        }
    }
    g_MagicWaveBuffer ^= 1;
}

// Pushes the ground down around the beam and makes it darker there.
void MagicPushWave(SVECTOR* pos) {
    s32 x;
    s32 z;
    s32 left;
    s32 right;
    s32 near;
    s32 far;
    s32 dx;
    s32 dz;
    s32 amount;
    s32 depth;
    s32 shade;
    s32 i;
    s32 j;

    x = pos->vx;
    z = pos->vz - g_MagicScene.t[2];
    left = (x - PUSH_RANGE) / WAVE_STEP + WAVE_COLUMNS / 2;
    if (left <= 0) {
        left = 1;
    }
    right = (x + PUSH_RANGE) / WAVE_STEP + WAVE_COLUMNS / 2;
    if (right > WAVE_COLUMNS) {
        right = WAVE_COLUMNS;
    }
    near = (z - PUSH_RANGE) / WAVE_STEP + WAVE_ROWS / 2;
    if (near <= 0) {
        near = 1;
    }
    far = (z + PUSH_RANGE) / WAVE_STEP + WAVE_ROWS / 2;
    if (far > WAVE_ROWS) {
        right = WAVE_ROWS; // a mistake of the original: far keeps its value
    }
    for (i = left; i < right; i++) {
        dx = (i - WAVE_COLUMNS / 2) * WAVE_STEP - x;
        for (j = near; j < far; j++) {
            dz = (j - WAVE_ROWS / 2) * WAVE_STEP - z;
            amount = SquareRoot0(dx * dx + dz * dz) * 0x1000 / PUSH_RANGE;
            amount = 0x1000 - amount * amount / 0x1000;
            depth = amount * PUSH_DEPTH >> 12;
            if (g_MagicWavePoints[i][j].vy < depth) {
                shade = (-(amount * 96) >> 12) + 128;
                shade = (PRIM_POLY_GT4 << 24) | (shade << 16) | (shade << 8) | shade;
                g_MagicWavePoints[i][j].vy = depth;
                PRIM_WORD(g_MagicWaveTiles[i][j].prims[0].r0) = PRIM_WORD(g_MagicWaveTiles[i][j].prims[1].r0) =
                    PRIM_WORD(g_MagicWaveTiles[i][j - 1].prims[0].r1) =
                        PRIM_WORD(g_MagicWaveTiles[i][j - 1].prims[1].r1) =
                            PRIM_WORD(g_MagicWaveTiles[i - 1][j].prims[0].r2) =
                                PRIM_WORD(g_MagicWaveTiles[i - 1][j].prims[1].r2) =
                                    PRIM_WORD(g_MagicWaveTiles[i - 1][j - 1].prims[0].r3) =
                                        PRIM_WORD(g_MagicWaveTiles[i - 1][j - 1].prims[1].r3) = shade;
            }
        }
    }
}

// The piece of ground that the beam can push down. It shows the stage as seen from above, which is drawn into the
// video memory in the first frame.
void MagicUpdateRipple(void) {
    RECT picture = {PICTURE_X, 0, WAVE_ROWS * TILE_TEXELS, WAVE_COLUMNS * TILE_TEXELS};
    MagicCatastroEffect* effect = CURRENT_EFFECT;
    SVECTOR unused; // the original reserves this space

    if (effect->frame == 0) {
        g_MagicWavePos.vz = g_MagicScene.t[2];
        MagicInitWave(&g_MagicWavePos, &picture);
        g_MagicWavePos.vy = 0;
    }
    MagicDrawWave(&g_MagicWavePos);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame >= WAVE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
