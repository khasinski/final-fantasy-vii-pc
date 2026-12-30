//! PSYQ=3.3 CC1=2.6.3
#include "vahamut0.h"
#include "effect_data.h"

#define WAVE_RINGS 32
#define WAVE_SIDES 16

// The shock wave is a disc of rings. All vertices of a ring have the same height.
typedef struct {
    SVECTOR verts[WAVE_RINGS + 1][WAVE_SIDES];
    MagicTileGT4 cells[WAVE_RINGS][WAVE_SIDES];
    s32 heights[WAVE_RINGS + 1];
    s32 vels[WAVE_RINGS + 1];
    CVECTOR colors[WAVE_RINGS + 1];
} Vahamut0WaveGrid;

Vahamut0WaveGrid* g_MagicWaveGrid;
extern CVECTOR g_MagicWaveBaseColor;
extern s32 g_MagicWaveBuffer;
extern ScaledProjectWork* g_MagicWaveWork;

// Lays out the flat rings and both primitives of every cell, behind the particles.
void MagicBuildWave(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 mirrored;
    s32 angle;
    s32 radius; // first the row of the texture where a ring begins
    s32 vEnd;   // both rows in steps of 2 texels
    u16 u0;
    u16 u1;
    MagicTileGT4* cell;

    g_MagicWaveGrid = (Vahamut0WaveGrid*)&g_MagicParticles[PARTICLE_COUNT];
    for (i = 0; i < WAVE_RINGS; i++) {
        radius = i * 4;
        vEnd = radius + 4;
        if (vEnd >= 128) {
            vEnd = 127;
        }
        for (j = 0; j < WAVE_SIDES; j++) {
            cell = &g_MagicWaveGrid->cells[i][j];
            cell->corners[0] = &g_MagicWaveGrid->verts[i][j];
            cell->corners[1] = &g_MagicWaveGrid->verts[i][(j + 1) % WAVE_SIDES];
            cell->corners[2] = &g_MagicWaveGrid->verts[i + 1][j];
            cell->corners[3] = &g_MagicWaveGrid->verts[i + 1][(j + 1) % WAVE_SIDES];
            if (j < WAVE_SIDES / 2) {
                u0 = j;
                u1 = j + 1;
            } else {
                mirrored = WAVE_SIDES - j;
                u0 = mirrored;
                u1 = mirrored - 1;
            }
            u0 = u0 * 255 / (WAVE_SIDES / 2);
            u1 = u1 * 255 / (WAVE_SIDES / 2);
            for (k = 0; k < 2; k++) {
                setlen(&cell->prims[k], 12);
                PRIM_WORD(cell->prims[k].r0) = GT4_GREY;
                PRIM_WORD(cell->prims[k].r1) = GT4_GREY;
                PRIM_WORD(cell->prims[k].r2) = GT4_GREY;
                PRIM_WORD(cell->prims[k].r3) = GT4_GREY;
                cell->prims[k].u0 = u0;
                cell->prims[k].v0 = i * 8;
                cell->prims[k].u1 = u1;
                cell->prims[k].v1 = i * 8;
                cell->prims[k].u2 = u0;
                cell->prims[k].v2 = vEnd * 2;
                cell->prims[k].u3 = u1;
                cell->prims[k].v3 = vEnd * 2;
                cell->prims[k].tpage = PAGE_256(1, 896, 0);
                cell->prims[k].clut = getClut(768, 254);
            }
        }
    }

    for (i = 0; i < WAVE_RINGS + 1; i++) {
        if (i < WAVE_RINGS) {
            radius = i << 8;
        } else {
            radius = 0x1FC0;
        }
        for (j = 0; j < WAVE_SIDES; j++) {
            angle = j << 8;
            g_MagicWaveGrid->verts[i][j].vx = (radius * rsin(angle)) >> 12;
            g_MagicWaveGrid->verts[i][j].vy = 0;
            g_MagicWaveGrid->verts[i][j].vz = (-radius * rcos(angle)) >> 12;
        }
        g_MagicWaveGrid->heights[i] = 0;
        g_MagicWaveGrid->vels[i] = 0;
    }
}

// Moves every ring by its velocity, never below the ground, pulls it down and tints it by its height.
void MagicStepWave(void) {
    s32 i;
    s32 j;

    for (i = 0; i < WAVE_RINGS + 1; i++) {
        s32 p;

        g_MagicWaveGrid->heights[i] += g_MagicWaveGrid->vels[i];
        if (g_MagicWaveGrid->heights[i] > 0) {
            g_MagicWaveGrid->heights[i] = 0;
        }

        for (j = 0; j < WAVE_SIDES; j++) {
            g_MagicWaveGrid->verts[i][j].vy = g_MagicWaveGrid->heights[i] >> 10;
        }

        g_MagicWaveGrid->vels[i] += 1500;
        g_MagicWaveGrid->vels[i] += (MagicEaseCamera(rsin(i * 32 + 1024), -0x3C0) * 5000) >> 12;

        if (-g_MagicWaveGrid->verts[i][0].vy < 500) {
            p = 0x1000 + ((g_MagicWaveGrid->verts[i][0].vy << 12) / 500);
        } else {
            p = 0;
        }
        DpqColor(&g_MagicWaveBaseColor, p, &g_MagicWaveGrid->colors[i]);
    }
}

// Throws the rings up, the inner ones most.
void MagicPushWave(s32 impulse) {
    s32 i;

    for (i = 0; i < WAVE_RINGS + 1; i++) {
        g_MagicWaveGrid->vels[i] -= (rsin(i * 32 + 1024) * impulse) >> 12;
    }
}

// A wave of the ground around the hit that rises once and falls back.
void MagicDrawWave(void) {
    Vahamut0Effect* effect = CURRENT_EFFECT;
    MagicTileGT4* cell;
    POLY_GT4* prim;
    s32 i;
    s32 j;

    if (!g_BattlePaused) {
        if (effect->frame == 0) {
            MagicBuildWave();
        }
        if (effect->frame == 0) {
            MagicPushWave(160000);
        }
        MagicStepWave();
    }

    g_MagicWaveWork->matrix = g_MagicView;
    g_MagicWaveWork->scale.vx = g_MagicWaveWork->scale.vy = g_MagicWaveWork->scale.vz =
        ((((effect->frame << 12) / 89) * 0x2000) >> 12) + 0x1000;
    ScaleMatrix(&g_MagicWaveWork->matrix, &g_MagicWaveWork->scale);
    SetRotMatrix(&g_MagicWaveWork->matrix);
    SetTransMatrix(&g_MagicView);
    for (i = 0; i < WAVE_RINGS; i++) {
        for (j = 0; j < WAVE_SIDES; j++) {
            cell = &g_MagicWaveGrid->cells[i][j];
            prim = &cell->prims[g_MagicWaveBuffer];
            g_MagicWaveWork->otz = RotAverage4(cell->corners[0], cell->corners[1], cell->corners[2], cell->corners[3],
                                               (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                                               &g_MagicWaveWork->p, &g_MagicWaveWork->flag);
            if (!(g_MagicWaveWork->flag & GTE_CLIP_FLAGS)) {
                PRIM_WORD(cell->prims[g_MagicWaveBuffer].r0) = PRIM_WORD(cell->prims[g_MagicWaveBuffer].r1) =
                    PRIM_WORD(g_MagicWaveGrid->colors[i]);
                PRIM_WORD(cell->prims[g_MagicWaveBuffer].r2) = PRIM_WORD(cell->prims[g_MagicWaveBuffer].r3) =
                    PRIM_WORD(g_MagicWaveGrid->colors[i + 1]);
                AddPrim(&g_CurrentDb->ot[g_MagicWaveWork->otz >> 2], &cell->prims[g_MagicWaveBuffer]);
            }
        }
    }
    g_MagicWaveBuffer ^= 1;
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame >= 89) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
