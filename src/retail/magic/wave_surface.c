//! PSYQ=3.3 CC1=2.6.3

#include "wave.h"
#include <libgpu.h>
#include <inline_c.h>

#define WAVE_ROWS 16
#define WAVE_COLUMNS 16
#define WAVE_CELL 1000

extern EffectSlot g_BattleEffectSlots[];
extern s16 g_MagicWaveLevel; // brightness, 128 draws opaque
extern s16 g_MagicWaveSpeed; // of the water, the mean since the first frame

// Mirrors a pair of texture coordinates within a 256-texel page, keeping 0 and 255
// at the edges.
void MagicMirrorTexels(u8* first, u8* second) {
    if (*first == 0) {
        *first = 255;
    } else {
        *first = -*first;
    }
    if (*second == 255) {
        *second = 0;
    } else {
        *second = -*second;
    }
}

// A half sine along the wave, lower towards the sides.
s16 MagicWaveHeight(s16 phase, s16 column) {
    s16 height;

    if (phase < 0 || phase > 2048) {
        phase = 0;
    }
    height = (-g_MagicSineTable[phase] * 2500) >> 12;
    return (g_MagicSineTable[256 + column * 96] * height) >> 12;
}

// A sheet of water that drifts across the battlefield, and the crest that runs over it, faster than the water.
void MagicDrawWave(void) {
    SVECTOR v[4];
    s32 otz;
    EffectSlot* effect = CURRENT_EFFECT;
    POLY_FT4* poly;
    u16 clut;
    u16 tpage;
    s16 start;
    s16 row;
    s16 column;
    s16 line;

    start = effect->frame * g_MagicWaveSpeed - 1000;
    tpage = GetTPage(0, 1, 768, 0);
    clut = GetClut(128, 480);
    poly = g_MagicPrimBuffer;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    for (row = -4; row < WAVE_ROWS; row++) {
        for (column = 0; column < WAVE_COLUMNS; column++) {
            line = row - start / WAVE_CELL;
            v[0].vx = (column - WAVE_COLUMNS / 2) * WAVE_CELL;
            v[1].vx = (column - WAVE_COLUMNS / 2) * WAVE_CELL + WAVE_CELL;
            v[2].vx = (column - WAVE_COLUMNS / 2) * WAVE_CELL;
            v[3].vx = (column - WAVE_COLUMNS / 2) * WAVE_CELL + WAVE_CELL;
            v[0].vz = (start + (line - 8) * WAVE_CELL) * g_MagicWaveDirection;
            v[1].vz = (start + (line - 8) * WAVE_CELL) * g_MagicWaveDirection;
            v[2].vz = (start + (line - 8) * WAVE_CELL + WAVE_CELL) * g_MagicWaveDirection;
            v[3].vz = (start + (line - 8) * WAVE_CELL + WAVE_CELL) * g_MagicWaveDirection;
            v[0].vy = MagicWaveHeight(effect->frame * 160 - line * 400, column) - 200;
            v[2].vy = MagicWaveHeight(effect->frame * 160 - (line + 1) * 400, column) - 200;
            v[1].vy = MagicWaveHeight(effect->frame * 160 - line * 400, column + 1) - 200;
            v[3].vy = MagicWaveHeight(effect->frame * 160 - (line + 1) * 400, column + 1) - 200;
            gte_ldv3(&v[0], &v[1], &v[2]);
            gte_rtpt();
            gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
            gte_ldv0(&v[3]);
            gte_rtps();
            gte_stsxy(&poly->x3);
            gte_avsz4();
            gte_stotz(&otz);
            if (otz > 0) {
                setlen(poly, 9);
                PRIM_WORD(poly->r0) =
                    g_MagicWaveLevel * 0x010101 + (g_MagicWaveLevel == 128 ? PRIM_POLY_FT4 << 24 : FT4_CODE_TRANS);
                setUV4(poly, column << 6, line << 6, (column + 1) << 6, line << 6, column << 6, (line + 1) << 6,
                       (column + 1) << 6, (line + 1) << 6);
                if (poly->u1 == 0) {
                    poly->u1 = poly->u3 = 255;
                }
                if (poly->v2 == 0) {
                    poly->v2 = poly->v3 = 255;
                }
                if ((column & 7) >= 4) {
                    MagicMirrorTexels(&poly->u0, &poly->u1);
                    MagicMirrorTexels(&poly->u2, &poly->u3);
                }
                if ((line & 7) >= 4) {
                    MagicMirrorTexels(&poly->v0, &poly->v2);
                    MagicMirrorTexels(&poly->v1, &poly->v3);
                }
                poly->tpage = tpage;
                poly->clut = clut;
                addPrim(&g_CurrentDb->ot[otz >> 2], poly);
                poly++;
            }
        }
    }
    g_MagicPrimBuffer = poly;
    if (!g_BattlePaused) {
        g_MagicWaveSpeed -= 3;
        if (effect->frame < 4) {
            g_MagicWaveLevel += 32;
        }
        if (effect->frame >= 43) {
            g_MagicWaveLevel -= 16;
        }
        if (++effect->frame == 50) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
