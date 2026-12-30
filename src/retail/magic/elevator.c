//! PSYQ=3.3 CC1=2.6.3
#include "elevator.h"
#include "effect_prims.h"
#include <inline_o.h>
#include <gtemac.h>

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 padC[4];
    s16 scale;
    s16 pad16[5];
} HOST_SLOT MagicVolleyEffect;

typedef struct {
    MATRIX matrix;
    s32 otz;
    s32 flag;
} MagicSplinterWork;

#define SPLINTER_WORK ((MagicSplinterWork*)PSX_SCRATCHPAD(0x000))
#define SPLINTER_FRAMES 15
#define FLASH_FRAMES 4 // the second half of the animation
#define FLASH_SPEED 0  // the flash stays where it is
#define BURST_POINTS 8
#define SPLINTERS_PER_HOLE 20

// The angle of the first shot, and how far the volley turns from there
#define VOLLEY_START -0x300
#define VOLLEY_ANGLE 0x500

// The part of the wall beside the lift where a shot that misses leaves a flash.
#define WALL_X -3300
#define WALL_Z_MIN -3499
#define WALL_Z_MAX 700

extern MagicVolleyEffect g_BattleEffectSlots[];

void MagicDrawSplinter(MagicSplinter* splinter) {
    s32* otz = &SPLINTER_WORK->otz;
    s32* flag = &SPLINTER_WORK->flag;
    MATRIX* matrix;
    POLY_F3* poly;
    s32 color;

    RotMatrixYXZ(&splinter->angles, &SPLINTER_WORK->matrix);
    SPLINTER_WORK->matrix.t[0] = splinter->pos.vx;
    SPLINTER_WORK->matrix.t[1] = splinter->pos.vy;
    SPLINTER_WORK->matrix.t[2] = splinter->pos.vz;
    matrix = &SPLINTER_WORK->matrix;
    gte_CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    gte_SetRotMatrix(matrix);
    gte_SetTransMatrix(matrix);
    poly = g_MagicPrimBuffer;
    gte_ldv3(&g_MagicSplinterShape[0], &g_MagicSplinterShape[1], &g_MagicSplinterShape[2]);
    gte_rtpt();
    gte_stflg(flag);
    if (!(*flag & GTE_CLIP_FLAGS)) {
        color = (splinter->life << 7) / SPLINTER_FRAMES;
        color = F3_CODE_TRANS | (color << 16) | (color << 8) | color;
        gte_avsz3();
        gte_stotz(otz);
        gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
        PRIM_WORD(poly->r0) = color;
        setlen(poly, 4);
        AddPrim(&g_CurrentDb->ot[*otz >> 2], poly);
        g_MagicPrimBuffer = poly + 1;
    }
    splinter->pos.vx += splinter->velocity.vx;
    splinter->pos.vy += splinter->velocity.vy;
    splinter->pos.vz += splinter->velocity.vz;
    splinter->velocity.vx = (splinter->velocity.vx * 3) >> 2;
    splinter->velocity.vy += 200;
    splinter->velocity.vz = (splinter->velocity.vz * 3) >> 2;
    splinter->life--;
    splinter->angles.vx += splinter->spin.vx;
    splinter->angles.vy += splinter->spin.vy;
    splinter->angles.vz += splinter->spin.vz;
}

void MagicUpdateSplinters(void) {
    MagicVolleyEffect* effect = CURRENT_EFFECT;
    s32 count = 0;
    s32 i;

    for (i = 0; i < SPLINTER_COUNT; i++) {
        if (g_MagicSplinters[i].life != 0) {
            MagicDrawSplinter(&g_MagicSplinters[i]);
            count++;
        }
    }
    if (count == 0 && g_BattleEffectCount < 3) { // only this task and MagicFlipPage are left
        effect->startFrame = EFFECT_DONE;
    }
}

// Starts the first free splinter. There is always one: two holes a frame for SPLINTER_FRAMES need just SPLINTER_COUNT.
// Without one the result would not be set.
MagicSplinter* MagicAddSplinter(void) {
    s32 i;

    for (i = 0; i < SPLINTER_COUNT; i++) {
        if (g_MagicSplinters[i].life == 0) {
            g_MagicSplinters[i].life = SPLINTER_FRAMES;
            return &g_MagicSplinters[i];
        }
    }
    return NULL;
}

void MagicDrawFlash(void) {
    MagicVolleyEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, effect->scale, -(effect->scale << 5) >> 12);
    g_MagicFlash.frameIndex = (effect->frame + FLASH_FRAMES) | SPRITE_CLUT_BIAS;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicFlash, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    effect->pos.vy += FLASH_SPEED;
    if (++effect->frame >= FLASH_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

// A ragged star of light on the wall, bright in the middle.
void MagicDrawBurst(SVECTOR* pos) {
    SVECTOR direction;
    MATRIX matrix;
    SVECTOR points[BURST_POINTS];
    s32 depth;
    s32 flag;
    s32 otz;
    POLY_G3* poly;
    s32 radius;
    s32 i;

    direction.vx = pos->vx - g_MagicLiftCenter.vx;
    direction.vy = 0;
    direction.vz = pos->vz - g_MagicLiftCenter.vz;
    BattleMatrixFromDirection(&direction, &matrix);
    matrix.t[0] = pos->vx;
    matrix.t[1] = pos->vy;
    matrix.t[2] = pos->vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    for (i = 0; i < BURST_POINTS; i++) {
        radius = rand() % 500 + 1000;
        points[i].vx = (rsin(i * (0x1000 / BURST_POINTS)) * radius) >> 12;
        points[i].vy = (rcos(i * (0x1000 / BURST_POINTS)) * radius) >> 11;
        points[i].vz = 0;
    }
    poly = g_MagicPrimBuffer;
    for (i = 0; i < BURST_POINTS; i++) {
        setlen(poly, 6);
        gte_ldv3(&points[i], &points[(i + 1) & (BURST_POINTS - 1)], &g_MagicOrigin);
        gte_rtpt();
        gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
        gte_stdp(&depth);
        gte_stflg(&flag);
        gte_avsz3();
        gte_stotz(&otz);
        PRIM_WORD(poly->r0) = G3_CODE_TRANS;
        PRIM_WORD(poly->r1) = PRIM_POLY_G3 << 24;
        PRIM_WORD(poly->r2) = (PRIM_POLY_G3 << 24) | 0x808080;
        AddPrim(&g_CurrentDb->ot[otz >> 2], poly);
        poly++;
    }
    g_MagicPrimBuffer = poly;
}

void MagicBreakGlass(SVECTOR* pos, SVECTOR* direction) {
    SVECTOR unused; // the original reserves this space
    MATRIX matrix;
    MagicSplinter* splinter;
    MagicVolleyEffect* effect;
    s32 i;

    for (i = 0; i < SPLINTERS_PER_HOLE; i++) {
        splinter = MagicAddSplinter();
        splinter->pos.vx = pos->vx;
        splinter->pos.vy = pos->vy;
        splinter->pos.vz = pos->vz;
        g_MagicSplinterAngles.vy = rand() % 0x700 - 0x380;
        g_MagicSplinterAngles.vx = rand() % 0x700 - 0x380;
        RotMatrixYXZ(&g_MagicSplinterAngles, &matrix);
        ScaleMatrix(&matrix, &g_MagicSplinterScale);
        ApplyMatrixSV(&matrix, direction, &splinter->velocity);
        splinter->angles.vx = splinter->angles.vy = splinter->angles.vz = 0;
        splinter->spin.vx = (rand() & 0x3FF) - 0x200;
        splinter->spin.vy = (rand() & 0x3FF) - 0x200;
        splinter->spin.vz = (rand() & 0x3FF) - 0x200;
    }
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlash)];
    effect->pos = *pos;
    effect->scale = 0x1000;
}

// Where the line of fire crosses the round wall, seen from above. Returns 0, or -1 when it misses the lift.
s32 MagicFindHoles(SVECTOR* direction, SVECTOR* entry, SVECTOR* exit) {
    s32 root;
    s32 distance;

    g_MagicShotSlope = ((direction->vx * g_MagicGunX + direction->vz * g_MagicGunZ) * 2) >> 12;
    root = g_MagicShotSlope * g_MagicShotSlope - (g_MagicWallDistance << 14);
    if (root < 0) {
        return -1;
    }
    root = SquareRoot0(root);
    distance = (-g_MagicShotSlope - root) / 2;
    entry->vx = g_MagicGunPos.vx + ((direction->vx * distance) >> 12);
    entry->vy = g_MagicGunPos.vy + ((direction->vy * distance) >> 12);
    entry->vz = g_MagicGunPos.vz + ((direction->vz * distance) >> 12);
    distance = (-g_MagicShotSlope + root) / 2;
    exit->vx = g_MagicGunPos.vx + ((direction->vx * distance) >> 12);
    exit->vy = g_MagicGunPos.vy + ((direction->vy * distance) >> 12);
    exit->vz = g_MagicGunPos.vz + ((direction->vz * distance) >> 12);
    return 0;
}

void MagicUpdateVolley(void) {
    MagicVolleyEffect* effect = CURRENT_EFFECT;
    MagicVolleyEffect* flash;
    s32 angle;
    s32 distance;

    if (effect->frame < VOLLEY_FRAMES) {
        angle = effect->frame * VOLLEY_ANGLE / VOLLEY_FRAMES + VOLLEY_START;
        g_MagicShot.vx = rsin(angle);
        g_MagicShot.vy = rand() % 0x200 - 0x100;
        g_MagicShot.vz = rcos(angle);
        g_MagicMissed = MagicFindHoles(&g_MagicShot, &g_MagicEntry, &g_MagicExit);
        if (g_MagicMissed == 0) {
            MagicBreakGlass(&g_MagicEntry, &g_MagicShot);
            MagicBreakGlass(&g_MagicExit, &g_MagicShot);
            if (!(effect->frame & 1)) {
                MagicDrawBurst(&g_MagicEntry);
                MagicDrawBurst(&g_MagicExit);
            }
            if (g_MagicGlassBroken == 0) {
                BattleAkaoCommand(AKAO_PLAY_SLOT1, BattlePositionToStereoPan(&g_MagicEntry), 0x227);
                g_MagicGlassBroken = 1;
            }
        } else {
            distance = ((WALL_X - g_MagicGunPos.vx) << 12) / g_MagicShot.vx;
            g_MagicEntry.vz = g_MagicGunPos.vz + ((g_MagicShot.vz * distance) >> 12);
            if (g_MagicEntry.vz >= WALL_Z_MIN && g_MagicEntry.vz < WALL_Z_MAX) {
                g_MagicEntry.vx = WALL_X;
                g_MagicEntry.vy = g_MagicGunPos.vy + ((g_MagicShot.vy * distance) >> 12);
                flash = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlash)];
                flash->pos = g_MagicEntry;
                flash->scale = 0x4000;
            }
            if (g_MagicGlassBroken == 0) {
                BattleAkaoCommand(AKAO_PLAY_SLOT2, BattlePositionToStereoPan(&g_MagicEntry), 0x1E7);
            }
        }
    }
    if (++effect->frame >= VOLLEY_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}
