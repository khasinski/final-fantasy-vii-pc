//! PSYQ=3.3 CC1=2.6.3
#include "gospel.h"

// Light comes down in shafts from the whirl of clouds, angels circle around the middle and a row of lens flares
// lies over the scene. Columns of light at the ground end it.
#define ANGEL_FRAMES 30
#define SHAFT_GROW_FRAMES 5
#define SHAFT_FADE_FRAMES 5
#define SHAFTS_FRAMES 20
#define FLARE_FRAMES 10
#define FLARE_FADE_FRAMES 5
#define COLUMN_GROW_FRAMES 5
#define COLUMN_FADE_FRAMES 10
#define COLUMN_WIDTH 0x3000
#define COLUMNS_FRAMES 15

#define ANGEL_VERTICES 259

extern s32 g_GospelAngelModel[];
#undef g_MagicAngelVertices
#define g_MagicAngelVertices ((SVECTOR*)(g_GospelAngelModel + 1)) // those in its model
extern ModelRenderDesc g_MagicAngel;

// It flies around the middle and flaps its wings: every frame it takes the next of the ANGEL_SHAPES.
void MagicDrawAngel(void) {
    SVECTOR unused = {0, 0, 0, 0}; // the original reserves this space
    SVECTOR* vertex = g_MagicAngelVertices;
    MagicGospelEffect* effect = CURRENT_EFFECT;
    SVECTOR* source;
    s32 i;

    source = g_MagicAngelShapes[effect->startFrame];
    for (i = 0; i < ANGEL_VERTICES; i++) {
        *vertex++ = *source++;
    }
    RotMatrixYXZ(&effect->angles, &g_MagicAngelWork->matrix);
    g_MagicAngelWork->matrix.t[0] = effect->pos.vx * rsin(effect->angles.vy) >> 12;
    g_MagicAngelWork->matrix.t[1] = effect->pos.vy;
    g_MagicAngelWork->matrix.t[2] = effect->pos.vx * rcos(effect->angles.vy) >> 12;
    g_MagicAngelWork->scale.vx = g_MagicAngelWork->scale.vy = g_MagicAngelWork->scale.vz = 0x100;
    ScaleMatrix(&g_MagicAngelWork->matrix, &g_MagicAngelWork->scale);
    CompMatrix(&g_MagicView, &g_MagicAngelWork->matrix, &g_MagicAngelWork->matrix);
    SetRotMatrix(&g_MagicAngelWork->matrix);
    SetTransMatrix(&g_MagicAngelWork->matrix);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicAngel, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame >= ANGEL_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        } else {
            effect->pos.vy += effect->pos.vz;
            effect->angles.vy += effect->spin;
            effect->startFrame = (effect->startFrame + 1) % ANGEL_SHAPES;
        }
    }
}

extern ModelRenderDesc g_MagicShaft;

void MagicDrawShaft(void) {
    MagicGospelEffect* effect = CURRENT_EFFECT;
    s32 frame;

    g_MagicShaftWork->scale.vy = g_MagicShaftWork->scale.vz = 0x1000;
    frame = effect->frame;
    if (frame < SHAFT_GROW_FRAMES) {
        g_MagicShaftWork->scale.vx = (frame * 0x1000 / SHAFT_GROW_FRAMES) * 0x1000 >> 12;
        g_MagicShaft.color = 0;
    } else if ((frame -= SHAFT_GROW_FRAMES) < SHAFT_FADE_FRAMES) {
        g_MagicShaftWork->scale.vx = 0x1000;
        g_MagicShaft.color = frame * 0x1000 / SHAFT_FADE_FRAMES;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    RotMatrixYXZ(&effect->angles, &g_MagicShaftWork->matrix);
    g_MagicShaftWork->matrix.t[0] = effect->pos.vx;
    g_MagicShaftWork->matrix.t[1] = effect->pos.vy;
    g_MagicShaftWork->matrix.t[2] = effect->pos.vz;
    ScaleMatrix(&g_MagicShaftWork->matrix, &g_MagicShaftWork->scale);
    CompMatrix(&g_MagicView, &g_MagicShaftWork->matrix, &g_MagicShaftWork->matrix);
    SetRotMatrix(&g_MagicShaftWork->matrix);
    SetTransMatrix(&g_MagicShaftWork->matrix);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicShaft, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicAddShafts(void) {
    MagicGospelEffect* effect = CURRENT_EFFECT;
    MagicGospelEffect* shaft;
    s32 angle;
    s32 i;

    if (!g_BattlePaused) {
        for (i = 0; i < 1; i++) {
            shaft = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawShaft)];
            angle = rand() & 0xFFF;
            shaft->pos.vx = rsin(angle) * 500 >> 12;
            shaft->pos.vy = -10000;
            shaft->pos.vz = rcos(angle) * 500 >> 12;
            shaft->angles.vx = 0x200;
            shaft->angles.vy = angle;
            shaft->angles.vz = 0;
        }
        effect->frame++;
        if (effect->frame >= SHAFTS_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

extern ModelRenderDesc g_MagicFlare;
extern MATRIX g_MagicFlareMatrix;

// A disc in front of the camera: its place is not turned by the view. It moves by its angles and fades there.
void MagicDrawFlare(void) {
    MagicGospelEffect* effect = CURRENT_EFFECT;
    s32 frame;
    s32 amount;

    frame = effect->frame;
    if (frame < FLARE_FRAMES) {
        amount = frame * 0x1000 / FLARE_FRAMES;
        g_MagicFlareMatrix.t[0] = effect->pos.vx + (effect->angles.vx * amount >> 12);
        g_MagicFlareMatrix.t[1] = effect->pos.vy + (effect->angles.vy * amount >> 12);
        g_MagicFlareMatrix.t[2] = effect->pos.vz + (effect->angles.vz * amount >> 12);
        g_MagicFlare.color = 0;
    } else if ((frame -= FLARE_FRAMES) < FLARE_FADE_FRAMES) {
        amount = frame * 0x1000 / FLARE_FADE_FRAMES;
        g_MagicFlareMatrix.t[0] = effect->pos.vx + effect->angles.vx;
        g_MagicFlareMatrix.t[1] = effect->pos.vy + effect->angles.vy;
        g_MagicFlareMatrix.t[2] = effect->pos.vz + effect->angles.vz;
        g_MagicFlare.color = amount;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    g_MagicFlareMatrix.m[0][0] = g_MagicFlareMatrix.m[1][1] = g_MagicFlareMatrix.m[2][2] = effect->size;
    SetRotMatrix(&g_MagicFlareMatrix);
    SetTransMatrix(&g_MagicFlareMatrix);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicFlare, &g_CurrentDb->otFront[1], 0, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

extern ModelRenderDesc g_MagicColumn;
s32 g_MagicColumnAngle;

void MagicDrawColumn(void) {
    MagicGospelEffect* effect = CURRENT_EFFECT;
    s32 frame;

    g_MagicColumnWork->scale.vy = g_MagicColumnWork->scale.vz = 0x2000;
    frame = effect->frame;
    if (frame < COLUMN_GROW_FRAMES) {
        frame = frame * 0x1000 / COLUMN_GROW_FRAMES;
        g_MagicColumnWork->scale.vx = frame * COLUMN_WIDTH >> 12;
        g_MagicColumn.color = 0;
    } else if ((frame -= COLUMN_GROW_FRAMES) < COLUMN_FADE_FRAMES) {
        g_MagicColumnWork->scale.vx = COLUMN_WIDTH;
        frame = frame * 0x1000 / COLUMN_FADE_FRAMES;
        g_MagicColumn.color = frame;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    RotMatrixYXZ(&effect->angles, &g_MagicColumnWork->matrix);
    g_MagicColumnWork->matrix.t[0] = effect->pos.vx;
    g_MagicColumnWork->matrix.t[1] = effect->pos.vy;
    g_MagicColumnWork->matrix.t[2] = effect->pos.vz;
    ScaleMatrix(&g_MagicColumnWork->matrix, &g_MagicColumnWork->scale);
    CompMatrix(&g_MagicView, &g_MagicColumnWork->matrix, &g_MagicColumnWork->matrix);
    SetRotMatrix(&g_MagicColumnWork->matrix);
    SetTransMatrix(&g_MagicColumnWork->matrix);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicColumn, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// One a frame, each at least a quarter of the circle further.
void MagicAddColumns(void) {
    MagicGospelEffect* effect = CURRENT_EFFECT;
    MagicGospelEffect* column;
    s32 rate;

    if (!g_BattlePaused) {
        for (rate = WITH_FRACTION(ONE_PIECE, effect->frame); rate >= ONE_PIECE;) {
            rate -= ONE_PIECE;
            column = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawColumn)];
            g_MagicColumnAngle += (rand() & 0x7FF) + 1024;
            column->pos.vx = rsin(g_MagicColumnAngle) * 500 >> 12;
            column->pos.vy = -7500;
            column->pos.vz = rcos(g_MagicColumnAngle) * 500 >> 12;
            column->angles.vx = 192;
            column->angles.vy = g_MagicColumnAngle;
            column->angles.vz = 0;
        }
        effect->frame++;
        if (effect->frame >= COLUMNS_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
