//! PSYQ=3.5
//! JP: PSYQ=3.3 CC1=2.6.3
#include "ifleet.h"
#include "move_prim.h"
#include "summon_camera.h"
#include "effect_data.h"

#define GROUND_BURST_VERTICES 202
#define GROUND_BURST_SHAPES 9
#define FRAMES_PER_SHAPE 4

extern s32 g_IfleetGroundBurstModel[];
#undef g_MagicGroundBurstVertices
#define g_MagicGroundBurstVertices ((SVECTOR*)(g_IfleetGroundBurstModel + 1)) // of the model that is drawn
extern SVECTOR* g_MagicGroundBurstShapes[GROUND_BURST_SHAPES];    // what it turns into, one after another

// Scratchpad work areas

typedef struct {
    MATRIX matrix;
    VECTOR inner;
    VECTOR outer;
} IfleetShellWork;

#define SHELL_WORK ((IfleetShellWork*)PSX_SCRATCHPAD(0x000))

typedef struct {
    MATRIX place;
    MATRIX view;
    SVECTOR direction;
    VECTOR pos;
} IfleetChargeWork;

#define CHARGE_WORK ((IfleetChargeWork*)PSX_SCRATCHPAD(0x000))

#define INNER_SCALE 0x1A00
#define OUTER_SCALE 0x1C00

#define CHARGE_VERTICES 137

extern s32 g_IfleetChargeModel[];
#undef g_MagicChargeVertices
#define g_MagicChargeVertices ((SVECTOR*)(g_IfleetChargeModel + 1)) // of the model

#define STRIP_HEIGHT 8
#define LEFT_WIDTH 255
#define RIGHT_WIDTH (VIEW_WIDTH - LEFT_WIDTH)
#define TOP_HEIGHT (RIGHT_TOP_STRIPS * STRIP_HEIGHT)
#define BOTTOM_HEIGHT (VIEW_HEIGHT - TOP_HEIGHT)
#define LEFT_STRIPS 21         // the left columns, all rows
#define RIGHT_TOP_STRIPS 11    // the other columns, the upper rows
#define RIGHT_BOTTOM_STRIPS 10 // and the rows below
#define STRIP_COUNT (LEFT_STRIPS + RIGHT_TOP_STRIPS + RIGHT_BOTTOM_STRIPS)
#define FADE_LENGTH 5

MagicMovePrim g_MagicScreenMoves[2][3];

#define MOVE_BY(px, py, pz, x, y, z)                                                                                   \
    px += x;                                                                                                           \
    py += y;                                                                                                           \
    pz += z
#define MOVE_IFRIT(x, y, z) MOVE_BY(g_MagicIfritPos.vx, g_MagicIfritPos.vy, g_MagicIfritPos.vz, x, y, z)
#define MOVE_FIREBALL(x, y, z)                                                                                         \
    MOVE_BY(g_MagicFireballMat.t[0], g_MagicFireballMat.t[1], g_MagicFireballMat.t[2], x, y, z)

// The two parts of the dive.
#define DRAW_BACK_LENGTH 15
#define STRIKE_LENGTH 3

#define MOUTH_BONE 5
#define BREATH_COUNT 2 // puffs in a frame, one to each side

// Phases of the summon, in frames. MagicUpdateAttack walks through them.
#define DARKEN_LENGTH 4
#define GROUND_BURST_LENGTH 10
#define APPEAR_LENGTH 10
#define RISE_LENGTH 20
#define ROAR_LENGTH 50
#define PAUSE_LENGTH 21
#define BREATHE_LENGTH 29
#define DIVE_LENGTH 18
#define CHARGE_LENGTH 20
#define BURN_LENGTH 15
#define IMPACT_LENGTH 15

// Of single parts.
#define PILLAR_GROW_LENGTH 10
#define PILLAR_FADE_LENGTH 5
#define SHOCK_LENGTH 5 // twice: as it is, then fading
#define RING_LENGTH 10 // twice: fading in, then out
#define SPARK_LENGTH 15

extern SVECTOR g_MagicBreathVelocities[BREATH_COUNT];

// A spark between red and yellow that slows down.
void MagicDrawSpark(void) {
    TILE* prim = g_BattlePrim;
    IfleetEffect* effect = CURRENT_EFFECT;
    s32 p;
    s32 flag;
    s32 otz;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    otz = RotTransPers(&effect->pos, (s32*)&prim->x0, &p, &flag);
    if ((u16)prim->x0 < VIEW_WIDTH && (u16)prim->y0 < VIEW_HEIGHT) {
        if (!(flag & GTE_CLIP_FLAGS)) {
            SetTile(prim);
            prim->r0 = 255;
            prim->g0 = rand();
            prim->b0 = 0;
            prim->w = 2;
            prim->h = 2;
            AddPrim(&g_CurrentDb->ot[otz >> 2], prim);
            g_BattlePrim = prim + 1;
        }
        if (g_BattlePaused) {
            return;
        }
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vx = effect->velocity.vx * 7 >> 3;
        effect->velocity.vy = effect->velocity.vy * 7 >> 3;
        effect->velocity.vz = effect->velocity.vz * 7 >> 3;
        if (--effect->frame != 0) {
            return;
        }
    }
    effect->startFrame = EFFECT_DONE;
}

// The ground breaks open where Ifrit comes out: a flat plate that grows, then shoots up in the middle. The shadow under
// it is subtracted.
void MagicDrawGroundBurst(void) {
    IfleetEffect* effect = CURRENT_EFFECT;
    MATRIX* scratch = SCRATCH_MATRIX;
    s32 frame = effect->frame;
    SVECTOR* shape;
    SVECTOR* vertex;
    s32 i;

    if (frame < GROUND_BURST_LENGTH) {
        g_MagicGroundBurstMat.m[0][0] = g_MagicGroundBurstMat.m[1][1] = g_MagicGroundBurstMat.m[2][2] =
            (frame << 12) / GROUND_BURST_LENGTH;
    } else {
        frame -= GROUND_BURST_LENGTH;
        if (frame < APPEAR_LENGTH + RISE_LENGTH) {
            g_MagicGroundBurstMat.m[0][0] = g_MagicGroundBurstMat.m[1][1] = g_MagicGroundBurstMat.m[2][2] = 0x1000;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    CompMatrix(&g_MagicPlace, &g_MagicGroundBurstMat, scratch);
    CompMatrix(&g_BattleWorldView.m, scratch, scratch);
    SetRotMatrix(scratch);
    SetTransMatrix(scratch);
    g_BattlePrim = BattleModelAddPrims(&g_MagicGroundBurst, g_CurrentDb->ot, 12, g_BattlePrim);
    g_BattlePrim = BattleModelAddPrims(&g_MagicGroundBurstShadow, OT_BACK, 0, g_BattlePrim);
    BattleAddDrawModePrim(OT_BACK, BLEND_SUBTRACT);
    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame < GROUND_BURST_SHAPES * FRAMES_PER_SHAPE) {
            if (frame % FRAMES_PER_SHAPE == 0) {
                shape = g_MagicGroundBurstShapes[frame / FRAMES_PER_SHAPE];
                vertex = g_MagicGroundBurstVertices;
                for (i = 0; i < GROUND_BURST_VERTICES; i++) {
                    g_MagicGroundBurstSteps[i].vx = (shape->vx - vertex->vx) / FRAMES_PER_SHAPE;
                    g_MagicGroundBurstSteps[i].vy = (shape->vy - vertex->vy) / FRAMES_PER_SHAPE;
                    g_MagicGroundBurstSteps[i].vz = (shape->vz - vertex->vz) / FRAMES_PER_SHAPE;
                    shape++;
                    vertex++;
                }
            }
            vertex = g_MagicGroundBurstVertices;
            for (i = 0; i < GROUND_BURST_VERTICES; i++) {
                vertex->vx += g_MagicGroundBurstSteps[i].vx;
                vertex->vy += g_MagicGroundBurstSteps[i].vy;
                vertex->vz += g_MagicGroundBurstSteps[i].vz;
                vertex++;
            }
        }
        effect->frame++;
    }
}

void MagicDrawPillar(void) {
    IfleetEffect* effect = CURRENT_EFFECT;
    MATRIX* scratch = SCRATCH_MATRIX;
    s32 frame = effect->frame;

    if (frame < PILLAR_GROW_LENGTH) {
        g_MagicPillarModel.color = 0;
        g_MagicPillarMat.m[0][0] = g_MagicPillarMat.m[2][2] = (frame * 0x800) / PILLAR_GROW_LENGTH + 0x2000;
        g_MagicPillarMat.m[1][1] = (frame * 0x3000) / PILLAR_GROW_LENGTH;
    } else {
        frame -= PILLAR_GROW_LENGTH;
        if (frame < PILLAR_FADE_LENGTH) {
            g_MagicPillarMat.m[0][0] = g_MagicPillarMat.m[2][2] = 0x2800;
            g_MagicPillarMat.m[1][1] = 0x3000;
            g_MagicPillarModel.color = (frame << 12) / PILLAR_FADE_LENGTH;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }

    CompMatrix(&g_MagicPlace, &g_MagicPillarMat, scratch);
    CompMatrix(&g_BattleWorldView.m, scratch, scratch);
    SetRotMatrix(scratch);
    SetTransMatrix(scratch);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicPillarModel, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Two shells of fire around Ifrit, which rise, then grow and fade out.
void MagicDrawShells(void) {
    IfleetEffect* effect = CURRENT_EFFECT;
    MATRIX* scratch = &SHELL_WORK->matrix;
    VECTOR* inner = &SHELL_WORK->inner;
    VECTOR* outer = &SHELL_WORK->outer;
    s32 frame = effect->frame;
    s32 height;
    s32 growth;
    s32 size;
    s32 fade;

    if (frame < APPEAR_LENGTH + RISE_LENGTH) {
        inner->vx = inner->vy = inner->vz = INNER_SCALE;
        outer->vx = outer->vy = outer->vz = OUTER_SCALE;
        g_MagicShell.color = 0;
        height = -(frame * 2000) / (APPEAR_LENGTH + RISE_LENGTH) - 1200;
    } else {
        frame -= APPEAR_LENGTH + RISE_LENGTH;
        if (frame < ROAR_LENGTH) {
            growth = frame * 0x5000 / ROAR_LENGTH + 0x1000;
            inner->vy = growth * INNER_SCALE >> 12;
            outer->vx = growth * OUTER_SCALE >> 12;
            fade = (frame << 12) / ROAR_LENGTH;
            size = fade + 0x1000;
            inner->vx = inner->vz = size * INNER_SCALE >> 12;
            outer->vy = outer->vz = size * OUTER_SCALE >> 12;
            g_MagicShell.color = fade;
            height = -3200;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    SetFarColor(0, 0, 0);
    g_MagicShellAngles.vy = effect->frame * 0x40;
    RotMatrixYXZ(&g_MagicShellAngles, scratch);
    ScaleMatrixL(scratch, inner);
    scratch->t[0] = 0;
    scratch->t[1] = height;
    scratch->t[2] = 0;
    CompMatrix(&g_MagicView, scratch, scratch);
    SetRotMatrix(scratch);
    SetTransMatrix(scratch);
    g_BattlePrim = BattleModelAddPrims(&g_MagicShell, g_CurrentDb->ot, 12, g_BattlePrim);
    g_MagicShellAngles.vy = effect->frame * 0x40;
    RotMatrixYXZ(&g_MagicShellAngles, scratch);
    ScaleMatrixL(scratch, outer);
    scratch->t[0] = 0;
    scratch->t[1] = height;
    scratch->t[2] = 0;
    CompMatrix(&g_MagicView, scratch, scratch);
    SetRotMatrix(scratch);
    SetTransMatrix(scratch);
    g_BattlePrim = BattleModelAddPrims(&g_MagicShell, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicDrawShockwave(void) {
    IfleetScaledEffect* effect = (IfleetScaledEffect*)CURRENT_EFFECT;
    MATRIX* scratch = SCRATCH_MATRIX;
    s32 frame = effect->frame;

    if (frame < SHOCK_LENGTH) {
        g_MagicShockModel.color = 0;
    } else {
        frame -= SHOCK_LENGTH;
        if (frame < SHOCK_LENGTH) {
            g_MagicShockModel.color = (frame << 12) / SHOCK_LENGTH;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }

    g_MagicShockMat.m[0][0] = g_MagicShockMat.m[1][1] =
        ((effect->width - 0x300) * effect->frame) / (SHOCK_LENGTH * 2) + 0x300;
    g_MagicShockMat.m[2][2] = ((effect->height - 0x300) * effect->frame) / (SHOCK_LENGTH * 2) + 0x300;
    g_MagicShockMat.t[0] = effect->pos.vx;
    g_MagicShockMat.t[1] = effect->pos.vy;
    g_MagicShockMat.t[2] = effect->pos.vz;
    CompMatrix(&g_MagicView, &g_MagicShockMat, scratch);
    SetRotMatrix(scratch);
    SetTransMatrix(scratch);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicShockModel, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// The fire around Ifrit when he rushes over the targets: round in front of him, open behind, and longer and longer.
// Sparks and shock waves come off it.
void MagicDrawCharge(void) {
    IfleetEffect* effect = CURRENT_EFFECT;
    MATRIX* placeMatrix = &CHARGE_WORK->place;
    SVECTOR* direction = &CHARGE_WORK->direction;
    VECTOR* place = &CHARGE_WORK->pos;
    s32 frame = effect->frame;
    IfleetEffect* child;
    SVECTOR* vertex;
    s32 flag;
    s32 i;

    if (frame < CHARGE_LENGTH) {
        g_MagicChargeMat.m[2][2] = -(frame * 0x1500 / CHARGE_LENGTH + 0x300);
        g_MagicChargeMat.t[2] = frame * 1500 - 5000;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    CompMatrix(&g_MagicPlace, &g_MagicChargeMat, placeMatrix);
    CompMatrix(&g_BattleWorldView.m, placeMatrix, &CHARGE_WORK->view);
    SetRotMatrix(&CHARGE_WORK->view);
    SetTransMatrix(&CHARGE_WORK->view);
    g_BattlePrim = BattleModelAddPrims(&g_MagicCharge, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        if (effect->frame % 2 == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawShockwave)];
            child->pos.vx = g_MagicChargeMat.t[0];
            child->pos.vy = g_MagicChargeMat.t[1];
            child->pos.vz = g_MagicChargeMat.t[2] - 1000;
            ((IfleetScaledEffect*)child)->width = rand() % 256 + 0x300;
            ((IfleetScaledEffect*)child)->height = rand() % 512 + 0x400;
        }
        SetRotMatrix(placeMatrix);
        SetTransMatrix(placeMatrix);
        for (i = 0; i < 15; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSpark)];
            vertex = g_MagicChargeVertices;
            vertex += rand() % CHARGE_VERTICES;
            RotTrans(vertex, place, &flag);
            child->pos.vx = place->vx;
            child->pos.vy = place->vy;
            child->pos.vz = place->vz;
            direction->vx = vertex->vx / 2;
            direction->vy = vertex->vy / 2;
            direction->vz = rand() % 50;
            ApplyRotMatrix(direction, place);
            child->velocity.vx = place->vx;
            child->velocity.vy = place->vy;
            child->velocity.vz = place->vz;
            child->frame = SPARK_LENGTH;
        }
        effect->frame++;
    }
}

void MagicDrawFlame(void) {
    IfleetScaledEffect* effect = (IfleetScaledEffect*)CURRENT_EFFECT;

    g_MagicFlameMat.t[0] = effect->pos.vx;
    g_MagicFlameMat.t[1] = 0;
    g_MagicFlameMat.t[2] = effect->pos.vz;
    g_MagicFlameMat.m[2][0] = effect->width;
    g_MagicFlameMat.m[1][1] = effect->height;
    CompMatrix(&g_MagicView, &g_MagicFlameMat, SCRATCH_MATRIX);
    SetRotMatrix(SCRATCH_MATRIX);
    SetTransMatrix(SCRATCH_MATRIX);
    g_MagicFlameDesc.frames = g_MagicFlameAnims[effect->frame % FLAME_FRAMES];
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicFlameDesc, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame >= FLAME_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicSpawnFlames(void) {
    IfleetEffect* effect = CURRENT_EFFECT;
    IfleetScaledEffect* child;
    s32 i;

    if (!g_BattlePaused) {
        for (i = 0; i < 3; i++) {
            child = (IfleetScaledEffect*)&g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlame)];
            child->pos.vx = rand() % 6000 - 3000;
            child->pos.vz = rand() % 10000;
            child->width = rand() % 0x1000 + 0x1800;
            child->height = rand() % 0x1000 + 0x1800;
        }
        effect->frame++;
        if (effect->frame >= 6) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

#define HEAT_TEX_X 768

// The heat of the fire: for a moment a translucent red copy of an earlier picture lies over the scene, cut into strips
// that swing sideways.
void MagicDrawHeat(void) {
    IfleetEffect* effect = CURRENT_EFFECT;
    s32 frame;
    s32 i;
    s32 j;
    s32 top;
    s32 bottom;
    s16 x;
    u8 level;

    if (effect->frame == 0) {
        BattleEnqueueLoadImage(&g_MagicHeatTextureRect, g_MagicHeatTexture);
        for (i = 0; i < 2; i++) {
            g_MagicStrip = &g_MagicStripBuffer[i * STRIP_COUNT];
            for (j = 0; j < LEFT_STRIPS; j++) {
                top = j * STRIP_HEIGHT;
                bottom = j < LEFT_STRIPS - 1 ? (j + 1) * STRIP_HEIGHT : VIEW_HEIGHT;
                setlen(g_MagicStrip, 9);
                PRIM_WORD(g_MagicStrip->r0) = FT4_CODE_TRANS | 0x8080FF;
                g_MagicStrip->tpage = TPAGE(2, 0, HEAT_TEX_X, 0);
                g_MagicStrip->u0 = g_MagicStrip->u2 = 0;
                g_MagicStrip->u1 = g_MagicStrip->u3 = LEFT_WIDTH;
                g_MagicStrip->v0 = g_MagicStrip->v1 = top;
                g_MagicStrip->v2 = g_MagicStrip->v3 = bottom;
                g_MagicStrip->y0 = g_MagicStrip->y1 = top;
                g_MagicStrip->y2 = g_MagicStrip->y3 = bottom;
                g_MagicStrip++;
            }
            for (j = 0; j < RIGHT_TOP_STRIPS; j++) {
                top = j * STRIP_HEIGHT;
                bottom = (j + 1) * STRIP_HEIGHT;
                setlen(g_MagicStrip, 9);
                PRIM_WORD(g_MagicStrip->r0) = FT4_CODE_TRANS | 0x8080FF;
                g_MagicStrip->tpage = TPAGE(2, 0, HEAT_TEX_X, 0);
                g_MagicStrip->u0 = g_MagicStrip->u2 = 0;
                g_MagicStrip->u1 = g_MagicStrip->u3 = RIGHT_WIDTH;
                g_MagicStrip->v0 = g_MagicStrip->v1 = top + VIEW_HEIGHT;
                g_MagicStrip->v2 = g_MagicStrip->v3 = bottom + VIEW_HEIGHT;
                g_MagicStrip->y0 = g_MagicStrip->y1 = top;
                g_MagicStrip->y2 = g_MagicStrip->y3 = bottom;
                g_MagicStrip++;
            }
            for (j = 0; j < RIGHT_BOTTOM_STRIPS; j++) {
                top = j * STRIP_HEIGHT;
                bottom = j < RIGHT_BOTTOM_STRIPS - 1 ? (j + 1) * STRIP_HEIGHT : BOTTOM_HEIGHT;
                setlen(g_MagicStrip, 9);
                PRIM_WORD(g_MagicStrip->r0) = FT4_CODE_TRANS | 0x8080FF;
                g_MagicStrip->tpage = TPAGE(2, 0, HEAT_TEX_X, 0);
                g_MagicStrip->u0 = g_MagicStrip->u2 = RIGHT_WIDTH;
                g_MagicStrip->u1 = g_MagicStrip->u3 = RIGHT_WIDTH * 2;
                g_MagicStrip->v0 = g_MagicStrip->v1 = top + VIEW_HEIGHT;
                g_MagicStrip->v2 = g_MagicStrip->v3 = bottom + VIEW_HEIGHT;
                g_MagicStrip->y0 = g_MagicStrip->y1 = top + TOP_HEIGHT;
                g_MagicStrip->y2 = g_MagicStrip->y3 = bottom + TOP_HEIGHT;
                g_MagicStrip++;
            }
            g_MagicScreenMoves[i][0].to.x = HEAT_TEX_X;
            g_MagicScreenMoves[i][0].to.y = 0;
            g_MagicScreenMoves[i][0].to.w = 256;
            g_MagicScreenMoves[i][0].to.h = VIEW_HEIGHT;
            g_MagicScreenMoves[i][1].to.x = HEAT_TEX_X;
            g_MagicScreenMoves[i][1].to.y = VIEW_HEIGHT;
            g_MagicScreenMoves[i][1].to.w = RIGHT_WIDTH;
            g_MagicScreenMoves[i][1].to.h = TOP_HEIGHT;
            g_MagicScreenMoves[i][1].fromX = LEFT_WIDTH;
            g_MagicScreenMoves[i][2].to.x = HEAT_TEX_X + RIGHT_WIDTH;
            g_MagicScreenMoves[i][2].to.y = VIEW_HEIGHT;
            g_MagicScreenMoves[i][2].to.w = RIGHT_WIDTH;
            g_MagicScreenMoves[i][2].to.h = BOTTOM_HEIGHT;
            g_MagicScreenMoves[i][2].fromX = LEFT_WIDTH;
            setlen(&g_MagicHeatVeil[i], 9);
            PRIM_WORD(g_MagicHeatVeil[i].r0) = FT4_CODE_TRANS;
            g_MagicHeatVeil[i].tpage = TPAGE(2, 1, HEAT_TEX_X, 0);
            g_MagicHeatVeil[i].u0 = g_MagicHeatVeil[i].u1 = g_MagicHeatVeil[i].u2 = g_MagicHeatVeil[i].u3 = 255;
            g_MagicHeatVeil[i].v0 = g_MagicHeatVeil[i].v1 = g_MagicHeatVeil[i].v2 = g_MagicHeatVeil[i].v3 = 255;
            g_MagicHeatVeil[i].x0 = g_MagicHeatVeil[i].x2 = 0;
            g_MagicHeatVeil[i].x1 = g_MagicHeatVeil[i].x3 = VIEW_WIDTH;
            g_MagicHeatVeil[i].y0 = g_MagicHeatVeil[i].y1 = 0;
            g_MagicHeatVeil[i].y2 = g_MagicHeatVeil[i].y3 = VIEW_HEIGHT;
        }
    }
    frame = effect->frame;
    if (frame < FADE_LENGTH) {
        level = frame * 127 / FADE_LENGTH + 128;
    } else if ((frame -= FADE_LENGTH) < FADE_LENGTH) {
        level = frame * -127 / FADE_LENGTH + 255;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    SET_MOVE_PRIM(&g_MagicScreenMoves[g_DbIndex][0]);
    g_MagicScreenMoves[g_DbIndex][0].fromX = 0;
    g_MagicScreenMoves[g_DbIndex][0].fromY = (g_DbIndex ^ 1) * 240;
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicScreenMoves[g_DbIndex][0]);
    SET_MOVE_PRIM(&g_MagicScreenMoves[g_DbIndex][1]);
    g_MagicScreenMoves[g_DbIndex][1].fromY = (g_DbIndex ^ 1) * 240;
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicScreenMoves[g_DbIndex][1]);
    SET_MOVE_PRIM(&g_MagicScreenMoves[g_DbIndex][2]);
    g_MagicScreenMoves[g_DbIndex][2].fromY = (g_DbIndex ^ 1) * 240 + TOP_HEIGHT;
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicScreenMoves[g_DbIndex][2]);
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicHeatVeil[g_DbIndex]);
    if (effect->frame != 0) {
        g_MagicStrip = &g_MagicStripBuffer[g_DbIndex * STRIP_COUNT];
        for (i = 0; i < LEFT_STRIPS; i++) {
            top = i * STRIP_HEIGHT;
            bottom = i < LEFT_STRIPS - 1 ? (i + 1) * STRIP_HEIGHT : VIEW_HEIGHT;
            g_MagicStrip->r0 = level;
            x = (rsin((top + effect->frame * 8) << 6) + 0x200) >> 10;
            g_MagicStrip->x0 = x;
            g_MagicStrip->x1 = x + LEFT_WIDTH;
            x = (rsin((bottom + effect->frame * 8) << 6) + 0x200) >> 10;
            g_MagicStrip->x2 = x;
            g_MagicStrip->x3 = x + LEFT_WIDTH;
            AddPrim(&g_CurrentDb->otFront[1], g_MagicStrip);
            g_MagicStrip++;
        }
        for (i = 0; i < RIGHT_TOP_STRIPS; i++) {
            top = i * STRIP_HEIGHT;
            bottom = (i + 1) * STRIP_HEIGHT;
            g_MagicStrip->r0 = level;
            x = (rsin((top + effect->frame * 8) << 6) + 0x200) >> 10;
            g_MagicStrip->x0 = x + LEFT_WIDTH;
            g_MagicStrip->x1 = x + VIEW_WIDTH;
            x = (rsin((bottom + effect->frame * 8) << 6) + 0x200) >> 10;
            g_MagicStrip->x2 = x + LEFT_WIDTH;
            g_MagicStrip->x3 = x + VIEW_WIDTH;
            AddPrim(&g_CurrentDb->otFront[1], g_MagicStrip);
            g_MagicStrip++;
        }
        for (i = 0; i < RIGHT_BOTTOM_STRIPS; i++) {
            top = i * STRIP_HEIGHT + TOP_HEIGHT;
            bottom = i < RIGHT_BOTTOM_STRIPS - 1 ? (i + 1) * STRIP_HEIGHT + TOP_HEIGHT : VIEW_HEIGHT;
            g_MagicStrip->r0 = level;
            x = (rsin((top + effect->frame * 8) << 6) + 0x200) >> 10;
            g_MagicStrip->x0 = x + LEFT_WIDTH;
            g_MagicStrip->x1 = x + VIEW_WIDTH;
            x = (rsin((bottom + effect->frame * 8) << 6) + 0x200) >> 10;
            g_MagicStrip->x2 = x + LEFT_WIDTH;
            g_MagicStrip->x3 = x + VIEW_WIDTH;
            AddPrim(&g_CurrentDb->otFront[1], g_MagicStrip);
            g_MagicStrip++;
        }
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Moves Ifrit: up, hover, back, and forward over the targets.
void MagicMoveIfrit(void) {
    IfleetEffect* effect = CURRENT_EFFECT;
    s32 frame;

    if (g_BattlePaused) {
        return;
    }
    frame = effect->frame;
    if (frame < APPEAR_LENGTH + RISE_LENGTH) {
        g_MagicIfritPos.vy = -(frame * 2000) / (APPEAR_LENGTH + RISE_LENGTH);
    } else {
        frame -= APPEAR_LENGTH + RISE_LENGTH;
        if (frame >= ROAR_LENGTH + PAUSE_LENGTH + BREATHE_LENGTH) {
            frame -= ROAR_LENGTH + PAUSE_LENGTH + BREATHE_LENGTH;
            if (frame < DRAW_BACK_LENGTH) {
                MOVE_IFRIT(0, -10, -20);
            } else {
                frame -= DRAW_BACK_LENGTH;
                if (frame < STRIKE_LENGTH) {
                    MOVE_IFRIT(0, 1000, 2000);
                } else {
                    frame -= STRIKE_LENGTH;
                    if (frame < CHARGE_LENGTH) {
                        g_MagicIfritPos.vx = 0;
                        g_MagicIfritPos.vy = 500;
                        g_MagicIfritPos.vz = frame * 1500 - 5000;
                    } else {
                        effect->startFrame = EFFECT_DONE;
                        return;
                    }
                }
            }
        }
    }
    SetRotMatrix(&g_MagicPlace);
    SetTransMatrix(&g_MagicPlace);
    RotTrans(&g_MagicIfritPos, &g_MagicFlightWork->pos, &g_MagicFlightWork->flag);
    g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vx = g_MagicFlightWork->pos.vx;
    g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vy = g_MagicFlightWork->pos.vy;
    g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vz = g_MagicFlightWork->pos.vz;
    effect->frame++;
}

// The fire around him while he draws back and dives, the model of the charge. It fades in, flickers, and spins faster
// and faster.
void MagicDrawFireball(void) {
    IfleetEffect* effect = CURRENT_EFFECT;
    s32 fade = ((effect->frame & 1) == 0) << 11;
    s32 frame = effect->frame;

    if (frame < DRAW_BACK_LENGTH) {
        fade = (fade - 0x1000) * frame / DRAW_BACK_LENGTH + 0x1000;
        if (!g_BattlePaused) {
            MOVE_FIREBALL(0, -10, -20);
        }
    } else {
        frame -= DRAW_BACK_LENGTH;
        if (frame < STRIKE_LENGTH) {
            fade = 0;
            if (!g_BattlePaused) {
                MOVE_FIREBALL(0, 1000, 2000);
            }
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    RotMatrixYXZ(&g_MagicFireballAngles, &g_MagicFireballMat);
    ScaleMatrix(&g_MagicFireballMat, &g_MagicFireballScale);
    CompMatrix(&g_MagicView, &g_MagicFireballMat, g_MagicFireballView);
    SetRotMatrix(g_MagicFireballView);
    SetTransMatrix(g_MagicFireballView);
    SetFarColor(0, 0, 0);
    g_MagicFireball.color = fade;
    g_BattlePrim = BattleModelAddPrims(&g_MagicFireball, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        g_MagicFireballAngles.vz += effect->frame * 0x30 / DIVE_LENGTH + 0x10;
        g_MagicFireballScale.vz = effect->frame * 0x700 / DRAW_BACK_LENGTH + 0x100;
    }
}

void MagicDrawRing(void) {
    IfleetEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 angle;
    s32 s;

    if (frame < RING_LENGTH) {
        g_MagicRingModel.color = (-(frame << 12)) / RING_LENGTH + 0x1000;
    } else {
        frame -= RING_LENGTH;
        if (frame < RING_LENGTH) {
            g_MagicRingModel.color = (frame << 12) / RING_LENGTH;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }

    angle = (effect->frame << 12) / (RING_LENGTH * 2);
    s = (effect->scale * (((rsin(angle / 4) * 0x3000) >> 12) + 0x1000)) >> 12;
    g_MagicRingWork->scale.vx = g_MagicRingWork->scale.vz = s;
    g_MagicRingWork->scale.vy = effect->scale;
    RotMatrixYXZ(&effect->velocity, &g_MagicRingWork->matrix);
    g_MagicRingWork->matrix.t[0] = effect->pos.vx;
    g_MagicRingWork->matrix.t[1] = effect->pos.vy;
    g_MagicRingWork->matrix.t[2] = effect->pos.vz;
    ScaleMatrix(&g_MagicRingWork->matrix, &g_MagicRingWork->scale);
    CompMatrix(&g_MagicView, &g_MagicRingWork->matrix, &g_MagicRingWork->matrix);
    SetRotMatrix(&g_MagicRingWork->matrix);
    SetTransMatrix(&g_MagicRingWork->matrix);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicRingModel, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        effect->velocity.vy += 0x80;
    }
}

// A puff of his fiery breath. Its own motion dies down while it is drawn back faster and faster.
void MagicDrawBreath(void) {
    IfleetEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, effect->scale, 0);
    g_MagicBreath.frameIndex = effect->frame;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicBreath, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame >= 16) {
            effect->startFrame = EFFECT_DONE;
            return;
        }
        ApplyMatrixSV(&g_MagicPlace, &effect->velocity, g_MagicBreathWork);
        effect->pos.vx -= g_MagicBreathWork->vx;
        effect->pos.vy += g_MagicBreathWork->vy;
        effect->pos.vz -= g_MagicBreathWork->vz;
        effect->velocity.vx = effect->velocity.vx * 15 >> 4;
        effect->velocity.vy = effect->velocity.vy * 15 >> 4;
        effect->velocity.vz = (effect->velocity.vz * 15 >> 4) + 5;
    }
}

// Plays the summon: starts each part of the scene at its frame.
void MagicUpdateAttack(void) {
    IfleetEffect* effect = CURRENT_EFFECT;
    IfleetEffect* child;
    BattleEvent* event;
    s32 frame;
    s32 i;

    CompMatrix(&g_BattleWorldView.m, &g_MagicPlace, &g_MagicView);
    if (g_BattlePaused) {
        return;
    }
    frame = effect->frame;
    if (frame < DARKEN_LENGTH) {
        if (frame == 0) {
            BattleStartStageFade(0x400, DARKEN_LENGTH);
            g_BattleStageTint.color.r = 0x80;
            g_BattleStageTint.color.g = 0;
            g_BattleStageTint.color.b = 0;
        }
    } else if ((frame -= DARKEN_LENGTH) < GROUND_BURST_LENGTH) {
        if (frame == 0) {
            BattleEffectRegister(MagicDrawGroundBurst);
            BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x1AC, 0x1AD, 0x1AE);
        }
    } else if ((frame -= GROUND_BURST_LENGTH) < APPEAR_LENGTH) {
        if (frame == 0) {
            event = BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_START);
            event->pos.vx = g_MagicPlace.t[0];
            event->pos.vy = g_MagicPlace.t[1];
            event->pos.vz = g_MagicPlace.t[2];
            event->u.rotY = g_MagicPlaceAngle.vy ^ 0x800;
            BattleEffectRegister(MagicDrawPillar);
            BattleEffectRegister(MagicDrawShells);
            BattleEffectRegister(MagicMoveIfrit);
        }
    } else if ((frame -= APPEAR_LENGTH) < RISE_LENGTH) {
        // nothing new starts while he rises
    } else if ((frame -= RISE_LENGTH) < ROAR_LENGTH) {
        if (frame == 0) {
            BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x1AF, 0x1B0, 0x1B1);
        }
        if (frame < 5) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRing)];
            child->pos.vx = 0;
            child->pos.vy = rand() % 1000 - 3500;
            child->pos.vz = 0;
            child->velocity.vx = 0;
            child->velocity.vy = rand() & 0xFFF;
            child->velocity.vz = 0;
            child->scale = rand() % 128 + 0x180;
        }
    } else if ((frame -= ROAR_LENGTH) < PAUSE_LENGTH) {
        if (frame == 0) {
            BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x1B2, 0x1B3, 0x1B4);
        }
    } else if ((frame -= PAUSE_LENGTH) < BREATHE_LENGTH) {
        BattleComputeRelativeMatrix(&g_BattleWorldView.m, &g_BattleModels[EFFECT_MODEL_SLOT].bones[MOUTH_BONE].m,
                                    &g_MagicMouthWork->matrix);
        SetRotMatrix(&g_MagicMouthWork->matrix);
        SetTransMatrix(&g_MagicMouthWork->matrix);
        RotTrans(&g_MagicMouthOffset, &g_MagicMouthWork->pos, &g_MagicMouthWork->flag);
        for (i = 0; i < BREATH_COUNT; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBreath)];
            child->pos.vx = g_MagicMouthWork->pos.vx;
            child->pos.vy = g_MagicMouthWork->pos.vy;
            child->pos.vz = g_MagicMouthWork->pos.vz;
            child->velocity.vx = g_MagicBreathVelocities[i].vx + rand() % 10 - 5;
            child->velocity.vy = g_MagicBreathVelocities[i].vy + rand() % 10 - 5;
            child->velocity.vz = g_MagicBreathVelocities[i].vz + rand() % 10 - 5;
            child->scale = rand() % 512 + 0x200;
        }
    } else if ((frame -= BREATHE_LENGTH) < DIVE_LENGTH) {
        if (frame == 0) {
            BattleEffectRegister(MagicDrawFireball);
        }
    } else if ((frame -= DIVE_LENGTH) < CHARGE_LENGTH) {
        if (frame == 0) {
            BattleEffectRegister(MagicDrawCharge);
            BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x1B5, 0x1B6, 0x1B7);
        }
    } else if ((frame -= CHARGE_LENGTH) < BURN_LENGTH) {
        if (frame == 0) {
            BattleEffectRegister(MagicSpawnFlames);
            BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_END);
        }
    } else if ((frame -= BURN_LENGTH) < IMPACT_LENGTH) {
        if (frame == 0) {
            for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                if ((g_MagicTargets >> i) & 1) {
                    BattleQueueTargetImpact(i);
                }
            }
            BattleEffectRegister(MagicDrawHeat);
        }
    } else {
        BattleStartStageFade(0, DARKEN_LENGTH);
        g_BattleStageHideFlags = 0;
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicStart(s32 targets, s32 caster) {
    SVECTOR* center = (SVECTOR*)PSX_SCRATCHPAD(0x000);

    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    g_MagicPlace.t[0] = g_MagicPlace.t[1] = 0;
    g_MagicTargets = targets;
    BattleEntityGetCenter(targets, center);
    if (center->vz < g_BattleModels[caster].rootTrans.vz) {
        g_MagicPlace.t[2] = center->vz + 5000;
        g_MagicPlaceAngle.vy = 0x800;
    } else {
        g_MagicPlace.t[2] = center->vz - 5000;
    }
    RotMatrixYXZ(&g_MagicPlaceAngle, &g_MagicPlace);
    BattleEffectRegister(MagicUpdateAttack);
    if (rand() & 0x100) {
        MagicSpawnCamera(g_MagicCameraScript1, &g_MagicPlace, caster);
    } else {
        MagicSpawnCamera(g_MagicCameraScript2, &g_MagicPlace, caster);
    }
    g_BattleStageHideFlags |= STAGE_HIDE_RAIN;
}
