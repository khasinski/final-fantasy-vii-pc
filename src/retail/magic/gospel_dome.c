//! PSYQ=3.3 CC1=2.6.3
#include "gospel.h"
#include "effect_prims.h"

// The scene gets dark but for a disc on the ground, with puddles on it. Then clouds whirl in the sky.
#define DARKEN_FRAMES 25
#define DARK_FRAMES 10
#define OPEN_FRAMES 30
#define DISC_SCALE 0xA00
#define DISC_GROWTH 0x3E00 // of the scale
#define PUDDLES_FRAMES 40
#define SKY_FRAMES 30

#define DOME_SIDES 32

typedef struct {
    SVECTOR inner[DOME_SIDES];
    SVECTOR outer[DOME_SIDES];
    VECTOR scale;
    MATRIX matrix;
    s32 depth;
    s32 p;
    s32 flag;
} MagicDomeWork;

extern MATRIX g_MagicDomePlace;
extern MagicDomeWork* g_MagicDomeWork;

#define SET_SIDE(side)                                                                                                 \
    setlen((side), 5);                                                                                      \
    PRIM_WORD((side)->r0) = color | F4_CODE_TRANS

// Darkens the scene but for a disc on the ground with a soft edge: the color is subtracted from everything outside of
// the ring, up to the borders of the screen. The first half of the ring reaches up to the top of the screen, the second
// one down to the bottom.
void MagicDrawDome(s32 color, s32 scale) {
    OT_TYPE* ot;
    OT_TYPE* depthOt;
    POLY_G4* wall;
    POLY_F4* side;
    s32 angle;
    s32 depth;
    s32 i;

    CompMatrix(&g_MagicView, &g_MagicDomePlace, &g_MagicDomeWork->matrix);
    BattleMatrixBillboardY(&g_MagicDomeWork->matrix);
    g_MagicDomeWork->scale.vx = g_MagicDomeWork->scale.vy = g_MagicDomeWork->scale.vz = scale;
    ScaleMatrix(&g_MagicDomeWork->matrix, &g_MagicDomeWork->scale);
    SetRotMatrix(&g_MagicDomeWork->matrix);
    SetTransMatrix(&g_MagicDomeWork->matrix);
    for (i = 0; i < DOME_SIDES; i++) {
        angle = i * 0x1000 / DOME_SIDES;
        g_MagicDomeWork->inner[i].vx = rcos(angle) * 800 >> 12;
        g_MagicDomeWork->inner[i].vy = 0;
        g_MagicDomeWork->inner[i].vz = rsin(angle) * 800 >> 12;
        g_MagicDomeWork->outer[i].vx = rcos(angle) * 1000 >> 12;
        g_MagicDomeWork->outer[i].vy = 0;
        g_MagicDomeWork->outer[i].vz = rsin(angle) * 1000 >> 12;
    }
    ot = &g_CurrentDb->ot[1];
    BattleAddDrawModePrim(ot, BLEND_ADD);
    wall = g_MagicPrimBuffer;
    for (i = 0; i < DOME_SIDES / 2; i++) {
        depth = g_MagicDomeWork->depth =
            RotAverage4(&g_MagicDomeWork->outer[i], &g_MagicDomeWork->outer[i + 1], &g_MagicDomeWork->inner[i],
                        &g_MagicDomeWork->inner[i + 1], (s32*)&wall->x0, (s32*)&wall->x1, (s32*)&wall->x2,
                        (s32*)&wall->x3, &g_MagicDomeWork->p, &g_MagicDomeWork->flag);
        if (!(g_MagicDomeWork->flag & GTE_CLIP_FLAGS)) {
            depthOt = &g_CurrentDb->ot[depth >> 2];
            BattleAddDrawModePrim(depthOt, BLEND_ADD);
            setlen(wall, 8);
            PRIM_WORD(wall->r0) = PRIM_WORD(wall->r1) = color | G4_CODE_TRANS;
            PRIM_WORD(wall->r2) = PRIM_WORD(wall->r3) = 0;
            AddPrim(depthOt, wall);
            side = (POLY_F4*)(wall + 1);
            SET_SIDE(side);
            side->x0 = side->x2 = wall->x0;
            side->x1 = side->x3 = wall->x1;
            side->y0 = side->y1 = 0;
            side->y2 = wall->y0;
            side->y3 = wall->y1;
            AddPrim(depthOt, side);
            BattleAddDrawModePrim(depthOt, BLEND_SUBTRACT);
            if (i == 0) {
                side++;
                SET_SIDE(side);
                side->x0 = side->x2 = wall->x0;
                side->x1 = side->x3 = VIEW_WIDTH;
                side->y0 = side->y1 = 0;
                side->y2 = side->y3 = wall->y0;
                AddPrim(ot, side);
                side++;
                SET_SIDE(side);
                side->x0 = wall->x0;
                side->x1 = side->x3 = VIEW_WIDTH;
                side->x2 = wall->x2;
                side->y0 = side->y1 = wall->y0;
                side->y2 = side->y3 = wall->y2;
                AddPrim(ot, side);
            } else if (i == DOME_SIDES / 2 - 1) {
                side++;
                SET_SIDE(side);
                side->x0 = side->x2 = 0;
                side->x1 = side->x3 = wall->x1;
                side->y0 = side->y1 = 0;
                side->y2 = side->y3 = wall->y1;
                AddPrim(ot, side);
                side++;
                SET_SIDE(side);
                side->x0 = side->x2 = 0;
                side->x1 = wall->x1;
                side->x3 = wall->x3;
                side->y0 = side->y1 = wall->y1;
                side->y2 = side->y3 = wall->y3;
                AddPrim(ot, side);
            }
            wall = (POLY_G4*)(side + 1);
        }
    }
    for (i = DOME_SIDES / 2; i < DOME_SIDES; i++) {
        g_MagicDomeWork->depth = RotAverage4(&g_MagicDomeWork->inner[i], &g_MagicDomeWork->inner[(i + 1) % DOME_SIDES],
                                             &g_MagicDomeWork->outer[i], &g_MagicDomeWork->outer[(i + 1) % DOME_SIDES],
                                             (s32*)&wall->x0, (s32*)&wall->x1, (s32*)&wall->x2, (s32*)&wall->x3,
                                             &g_MagicDomeWork->p, &g_MagicDomeWork->flag);
        if (!(g_MagicDomeWork->flag & GTE_CLIP_FLAGS)) {
            setlen(wall, 8);
            PRIM_WORD(wall->r0) = PRIM_WORD(wall->r1) = G4_CODE_TRANS;
            PRIM_WORD(wall->r2) = PRIM_WORD(wall->r3) = color;
            AddPrim(ot, wall);
            side = (POLY_F4*)(wall + 1);
            SET_SIDE(side);
            side->x0 = side->x2 = wall->x2;
            side->x1 = side->x3 = wall->x3;
            side->y0 = wall->y2;
            side->y1 = wall->y3;
            side->y2 = side->y3 = VIEW_HEIGHT;
            AddPrim(ot, side);
            if (i == DOME_SIDES / 2) {
                side++;
                SET_SIDE(side);
                side->x0 = side->x2 = 0;
                side->x1 = wall->x0;
                side->x3 = wall->x2;
                side->y0 = side->y1 = wall->y0;
                side->y2 = side->y3 = wall->y2;
                AddPrim(ot, side);
                side++;
                SET_SIDE(side);
                side->x0 = side->x2 = 0;
                side->x1 = side->x3 = wall->x2;
                side->y0 = side->y1 = wall->y2;
                side->y2 = side->y3 = VIEW_HEIGHT;
                AddPrim(ot, side);
            } else if (i == DOME_SIDES - 1) {
                side++;
                SET_SIDE(side);
                side->x0 = wall->x1;
                side->x1 = side->x3 = VIEW_WIDTH;
                side->x2 = wall->x3;
                side->y0 = side->y1 = wall->y1;
                side->y2 = side->y3 = wall->y3;
                AddPrim(ot, side);
                side++;
                SET_SIDE(side);
                side->x0 = side->x2 = wall->x3;
                side->x1 = side->x3 = VIEW_WIDTH;
                side->y0 = side->y1 = wall->y3;
                side->y2 = side->y3 = VIEW_HEIGHT;
                AddPrim(ot, side);
            }
            wall = (POLY_G4*)(side + 1);
        }
    }
    BattleAddDrawModePrim(ot, BLEND_SUBTRACT);
    g_MagicPrimBuffer = wall;
}

extern ModelRenderDesc g_MagicPuddles;
extern MATRIX g_MagicPuddlesPlace;
extern MATRIX* g_MagicPuddlesMatrix;
extern ModelRenderDesc g_MagicSky;
extern MATRIX g_MagicSkyPlace;
extern MATRIX* g_MagicSkyMatrix;

void MagicUpdateDome(void) {
    MagicGospelEffect* effect = CURRENT_EFFECT;
    s32 frame;
    s32 color;
    s32 scale;

    frame = effect->frame;
    if (frame < DARKEN_FRAMES) {
        scale = DISC_SCALE;
        frame = frame * 0x1000 / DARKEN_FRAMES;
        color = frame * 255 >> 12;
        color = color | (color << 8) | (color << 16);
    } else if ((frame -= DARKEN_FRAMES) < DARK_FRAMES) {
        color = 0xFFFFFF;
        scale = DISC_SCALE;
    } else if ((frame -= DARK_FRAMES) < OPEN_FRAMES) {
        frame = frame * 0x1000 / OPEN_FRAMES;
        color = 0xFFFFFF;
        scale = (frame * DISC_GROWTH >> 12) + DISC_SCALE;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    MagicDrawDome(color, scale);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicDrawPuddles(void) {
    MagicGospelEffect* effect = CURRENT_EFFECT;
    s32 frame;

    frame = effect->frame;
    if (frame < PUDDLES_FRAMES) {
        g_MagicPuddles.uvOffset = frame * 0x1000 / PUDDLES_FRAMES * 16 >> 12;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    CompMatrix(&g_MagicView, &g_MagicPuddlesPlace, g_MagicPuddlesMatrix);
    SetRotMatrix(g_MagicPuddlesMatrix);
    SetTransMatrix(g_MagicPuddlesMatrix);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicPuddles, OT_BACK, 0, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicDrawSky(void) {
    MagicGospelEffect* effect = CURRENT_EFFECT;

    CompMatrix(&g_MagicView, &g_MagicSkyPlace, g_MagicSkyMatrix);
    SetRotMatrix(g_MagicSkyMatrix);
    SetTransMatrix(g_MagicSkyMatrix);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicSky, OT_BACK, 0, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame >= SKY_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        } else {
            RotMatrixY(-4, &g_MagicSkyPlace);
        }
    }
}
