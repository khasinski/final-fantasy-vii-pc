//! PSYQ=3.3 CC1=2.7.2
//! JP: PSYQ=3.3 CC1=2.6.3
#include "garyu.h"
#include "draw_model.h"
#include "effect_data.h"
#include "whirlwind.h"

extern s32 g_MagicTornadoPage;
extern WhirlwindWork* g_MagicTornadoWork; // both in the scratchpad
extern WhirlwindSwayWork* g_MagicSwayWork;
extern SVECTOR g_MagicSway;
extern SVECTOR g_MagicSwaySpeed;
extern MATRIX g_MagicTornadoMatrix;
WhirlwindLayer g_MagicTornadoLayers[WHIRLWIND_LAYERS];
POLY_FT4 g_MagicTornadoPrims[WHIRLWIND_LAYERS - 1][WHIRLWIND_SIDES][2];

void MagicDrawRock(void) {
    MagicRockEffect* effect = (MagicRockEffect*)CURRENT_DETACHED;
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;

    rotation.vx = effect->angleX;
    rotation.vy = 0;
    rotation.vz = effect->angleZ;
    PLACE_MODEL(rotation, matrix, scale, effect->pos, effect->size);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicRockModels[effect->kind], 0, 0x80, BLEND_ADD, 0);
    if (effect->frame >= 14) {
        SCRATCH_MODEL->flags = MODEL_SEMI_TRANS;
        SCRATCH_MODEL->color = 0x80 - (effect->frame - 14) * 21;
    }
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 20) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pos.vy += effect->velocity.vy;
        effect->velocity.vy += effect->velocity.vy >> 3;
        effect->angleX += effect->spinX;
        effect->angleZ += effect->spinZ;
        effect->frame++;
    }
}

// The texture is four segments wide. It goes round the tornado four times, every other time mirrored.
void MagicInitTornado(void) {
    s32 layer;
    s32 segment;
    s32 page;
    u8 left;
    u8 right;
    u8 top;
    u8 bottom;
    s32 column;
    s32 height;
    u16 clut = PALETTE_256(0);
    POLY_FT4* prim;

    for (layer = 0; layer < WHIRLWIND_LAYERS - 1; layer++) {
        height = (layer << 12) / WHIRLWIND_LAYERS;
        bottom = -2 - ((height * 254) >> 12);
        height = ((layer + 1) << 12) / WHIRLWIND_LAYERS;
        top = -2 - ((height * 254) >> 12);
        for (segment = 0; segment < WHIRLWIND_SIDES; segment++) {
            column = segment % 8;
            if (column < 4) {
                left = column * 16;
                right = column * 16 + 15;
            } else {
                column = 8 - column;
                left = column * 16 - 1;
                right = column * 16 - 16;
            }
            for (page = 0; page < 2; page++) {
                prim = &g_MagicTornadoPrims[layer][segment][page];
                setlen(prim, 9);
                PRIM_WORD(prim->r0) = FT4_GREY_TRANS;
                prim->u0 = prim->u2 = left;
                prim->u1 = prim->u3 = right;
                prim->v0 = prim->v1 = top;
                prim->v2 = prim->v3 = bottom;
                prim->clut = clut;
                prim->tpage = PAGE_256(1, 768, 0);
            }
        }
    }
    for (layer = 0; layer < WHIRLWIND_LAYERS; layer++) {
        g_MagicTornadoLayers[layer].center.vx = 0;
        g_MagicTornadoLayers[layer].center.vy = layer * 10 / (WHIRLWIND_LAYERS - 1);
        g_MagicTornadoLayers[layer].center.vz = 0;
        g_MagicTornadoLayers[layer].radius = 600;
    }
}

void MagicDrawTornado(s32 angle, s32 level) {
    s32 color = level | (level << 8) | (level << 16) | FT4_CODE_TRANS;
    s32 ring = 0;
    s32 radius;
    s32 layer;
    s32 i;
    s32 j;
    POLY_FT4* prim;

    g_MagicTornadoWork->center = g_MagicTornadoLayers[0].center;
    radius = g_MagicTornadoLayers[0].radius;
    for (j = 0; j < WHIRLWIND_SIDES; j++) {
        g_MagicTornadoWork->rings[ring][j].vx =
            g_MagicTornadoWork->center.vx + ((radius * rsin(angle + j * 0x1000 / WHIRLWIND_SIDES)) >> 12);
        g_MagicTornadoWork->rings[ring][j].vy = g_MagicTornadoWork->center.vy;
        g_MagicTornadoWork->rings[ring][j].vz =
            g_MagicTornadoWork->center.vz + ((radius * rcos(angle + j * 0x1000 / WHIRLWIND_SIDES)) >> 12);
    }
    for (layer = 1; layer < WHIRLWIND_LAYERS; layer++) {
        ring ^= 1;
        angle -= 0x40;
        g_MagicTornadoWork->center = g_MagicTornadoLayers[layer].center;
        radius = g_MagicTornadoLayers[layer].radius;
        for (i = 0; i < WHIRLWIND_SIDES; i++) {
            g_MagicTornadoWork->rings[ring][i].vx =
                g_MagicTornadoWork->center.vx + ((radius * rsin(angle + i * 0x1000 / WHIRLWIND_SIDES)) >> 12);
            g_MagicTornadoWork->rings[ring][i].vy = g_MagicTornadoWork->center.vy;
            g_MagicTornadoWork->rings[ring][i].vz =
                g_MagicTornadoWork->center.vz + ((radius * rcos(angle + i * 0x1000 / WHIRLWIND_SIDES)) >> 12);
        }
        for (i = 0; i < WHIRLWIND_SIDES; i++) {
            prim = &g_MagicTornadoPrims[layer - 1][i][g_MagicTornadoPage];
            g_MagicTornadoWork->otz = RotAverage4(
                &g_MagicTornadoWork->rings[ring][i], &g_MagicTornadoWork->rings[ring][(i + 1) % WHIRLWIND_SIDES],
                &g_MagicTornadoWork->rings[ring ^ 1][i],
                &g_MagicTornadoWork->rings[ring ^ 1][(i + 1) % WHIRLWIND_SIDES], (s32*)&prim->x0, (s32*)&prim->x1,
                (s32*)&prim->x2, (s32*)&prim->x3, &g_MagicTornadoWork->p, &g_MagicTornadoWork->flag);
            if (!(g_MagicTornadoWork->flag & GTE_CLIP_FLAGS)) {
                PRIM_WORD(prim->r0) = color;
                AddPrim(&g_CurrentDb->ot[g_MagicTornadoWork->otz >> 2], prim);
            }
        }
    }
    g_MagicTornadoPage ^= 1;
}

// Every layer takes over the sway of the one below it, so that it travels upwards. "width" is the radius at both ends,
// "waist" the part of it that is left halfway up.
void MagicShapeTornado(s32 height, s32 width, s32 sway, s32 waist) {
    s32 layer;
    s32 up;
    s32 curve;
    s32 i;

    for (layer = WHIRLWIND_LAYERS - 1; layer >= 0; layer--) {
        up = (layer << 12) / (WHIRLWIND_LAYERS - 1);
        if (layer > 0) {
            g_MagicTornadoLayers[layer].sway.vx = g_MagicTornadoLayers[layer - 1].sway.vx + (-16 + rand() % 32);
            g_MagicTornadoLayers[layer].sway.vy = g_MagicTornadoLayers[layer - 1].sway.vy + (-16 + rand() % 32);
            g_MagicTornadoLayers[layer].sway.vz = g_MagicTornadoLayers[layer - 1].sway.vz + (-16 + rand() % 32);
        } else {
            g_MagicTornadoLayers[layer].sway.vx = g_MagicSway.vx;
            g_MagicTornadoLayers[layer].sway.vy = g_MagicSway.vy;
            g_MagicTornadoLayers[layer].sway.vz = g_MagicSway.vz;
            g_MagicSwaySpeed.vx += -128 + rand() % 256;
            g_MagicSwaySpeed.vy += -128 + rand() % 256;
            g_MagicSwaySpeed.vz += -128 + rand() % 256;
            g_MagicSway.vx += (rsin(g_MagicSwaySpeed.vx) * 512) >> 12;
            g_MagicSway.vy += (rsin(g_MagicSwaySpeed.vy) * 512) >> 12;
            g_MagicSway.vz += (rsin(g_MagicSwaySpeed.vz) * 512) >> 12;
        }
        g_MagicSwayWork->vector.vx = (rsin(g_MagicTornadoLayers[layer].sway.vx) * 512) >> 12;
        g_MagicSwayWork->vector.vy = (rsin(g_MagicTornadoLayers[layer].sway.vy) * 512) >> 12;
        g_MagicSwayWork->vector.vz = (rsin(g_MagicTornadoLayers[layer].sway.vz) * 512) >> 12;
        RotMatrixYXZ(&g_MagicSwayWork->vector, &g_MagicSwayWork->matrix);
        g_MagicSwayWork->vector.vx = (sway * (((up * 0xE00) >> 12) + 0x200)) >> 12;
        g_MagicSwayWork->vector.vy = 0;
        g_MagicSwayWork->vector.vz = 0;
        ApplyMatrixSV(&g_MagicSwayWork->matrix, &g_MagicSwayWork->vector, &g_MagicSwayWork->vector);
        g_MagicTornadoLayers[layer].center.vx = g_MagicSwayWork->vector.vx;
        g_MagicTornadoLayers[layer].center.vy = -((height * up) >> 12) + (g_MagicSwayWork->vector.vy >> 4);
        g_MagicTornadoLayers[layer].center.vz = g_MagicSwayWork->vector.vz;
        curve = rsin((up * 0x800) >> 12);
        for (i = 0; i < 1; i++) {
            curve = rsin(curve / 4);
        }
        g_MagicTornadoLayers[layer].radius = (width * (FP12_ONE - (((FP12_ONE - waist) * curve) >> 12))) >> 12;
    }
}

// It rises, moves to the targets, grows over them and sinks again.
void MagicUpdateTornado(void) {
    MagicTornadoEffect* effect = CURRENT_DETACHED;
    MagicRockEffect* rock;
    MATRIX matrix;
    s32 frame;
    s32 step;
    s32 level;
    s32 height;
    s32 width;
    s32 sway;
    s32 waist;
    s32 angle;
    s32 i;

    if (effect->frame == 0 && !g_BattlePaused) {
        MagicInitTornado();
    }
    if (effect->frame < 10) {
        level = effect->frame * 128 / 10;
    } else if (effect->frame < 54) {
        level = 128;
    } else {
        level = 128 - (effect->frame - 54) * 128 / 12;
    }
    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame < 17) {
            step = (frame << 12) / 17;
            height = ((step * 790) >> 12) + 10;
            width = ((step * 500) >> 12) + 600;
            sway = ((step * 200) >> 12) + 50;
            waist = 0xE00;
        } else {
            frame -= 17;
            if (frame < 10) {
                effect->pos.vx += effect->velocity.vx;
                effect->pos.vz += effect->velocity.vz;
                effect->velocity.vx -= effect->velocity.vx >> 3;
                effect->velocity.vz -= effect->velocity.vz >> 3;
                step = (frame << 12) / 10;
                height = ((step * 1800) >> 12) + 800;
                width = ((step * 1000) >> 12) + 1100;
                sway = ((step * 250) >> 12) + 250;
                waist = (-(step * 0x500) >> 12) + 0xE00;
            } else {
                frame -= 10;
                if (frame < 22) {
                    step = (frame << 12) / 22;
                    height = ((step * 6400) >> 12) + 2600;
                    width = ((step * 2000) >> 12) + 2100;
                    sway = ((step * 1200) >> 12) + 500;
                    waist = (-(step * 0x3E0) >> 12) + 0x900;
                } else {
                    frame -= 22;
                    if (frame < 17) {
                        step = (frame << 12) / 17;
                        height = (-(step * 4000) >> 12) + 9000;
                        width = (-(step * 2300) >> 12) + 4100;
                        sway = (-(step * 800) >> 12) + 1700;
                        waist = ((step * 0x400) >> 12) + 0x520;
                    } else {
                        effect->startFrame = EFFECT_DONE;
                        return;
                    }
                }
            }
        }
        MagicShapeTornado(height, width, sway, waist);
    }
    g_MagicTornadoMatrix.t[0] = effect->pos.vx;
    g_MagicTornadoMatrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &g_MagicTornadoMatrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    MagicDrawTornado(effect->frame << 7, level);
    g_MagicTornadoPos = effect->pos;
    g_MagicTornadoPos.pad = width; // not set while paused, a mistake of the original
    if (!g_BattlePaused) {
        if (effect->frame >= 32 && effect->frame < 55) {
            for (i = 0; i < 3; i++) {
                if (g_BattleDetachedCount > 50) {
                    break;
                }
                rock = (MagicRockEffect*)&g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawRock)];
                angle = rand() % 0x1000;
                rand();
                rock->pos.vx = effect->pos.vx + ((rcos(angle) * width) >> 12);
                rock->pos.vy = effect->pos.vy;
                rock->pos.vz = effect->pos.vz - ((rsin(angle) * width) >> 12);
                rock->velocity.vy = -(rand() % 108 + 38);
                rock->angleX = rock->angleZ = 0;
                rock->spinX = rand() % 230 + 64;
                rock->spinZ = rand() % 180 + 48;
                rock->size = rand() % 1408 + 0x260;
                rock->kind = rock->size % ROCK_KINDS;
            }
        }
        effect->frame++;
    }
}
