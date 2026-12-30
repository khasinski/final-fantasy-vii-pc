//! PSYQ=3.3 CC1=2.6.3
#include "hakou.h"
#include <inline_o.h>

#define WAKE_FRAMES 10 // halves of a frame
#define SPARK_FRAMES 5
#define WAVE_FADE_FRAMES 4
#define BURST_FRAMES 8
#define BURST_SPAWN_FRAMES 6
#define FLAME_SPAWN_FRAMES 25
#define STREAK_LENGTH 3 // frames of its flight

// Scratchpad work area
typedef struct {
    MATRIX world;
    MATRIX matrix;
    u8 pad40[0x30];
    VECTOR scale;
    SVECTOR side;
} MagicWakeWork;

#define WAKE_WORK ((MagicWakeWork*)PSX_SCRATCHPAD(0x000))

// Flames on both sides of the wave.
void MagicDrawWake(void) {
    SVECTOR left = {0, 0, 0x200};
    SVECTOR right = {0, 0, -0x200};
    MagicWaveEffect* effect = CURRENT_EFFECT;
    MATRIX* world = &WAKE_WORK->world;
    MATRIX* matrix = &WAKE_WORK->matrix;
    VECTOR* scale = &WAKE_WORK->scale;
    SVECTOR* side = &WAKE_WORK->side;

    scale->vx = scale->vy = scale->vz = effect->size;
    BattleMatrixFromDirection(&effect->velocity, world);
    side->vx = world->m[2][0] >> 6;
    side->vy = 0;
    side->vz = world->m[2][2] >> 6;
    RotMatrixYXZ(&left, matrix);
    MulMatrix2(world, matrix);
    matrix->t[0] = effect->pos.vx + side->vz;
    matrix->t[1] = effect->pos.vy;
    matrix->t[2] = effect->pos.vz + side->vx;
    CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    BattleMatrixBillboardY(matrix);
    ScaleMatrix(matrix, scale);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    g_MagicWake.frameIndex = effect->frame / 2;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicWake, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    RotMatrixYXZ(&right, matrix);
    MulMatrix2(world, matrix);
    matrix->t[0] = effect->pos.vx - side->vz;
    matrix->t[1] = effect->pos.vy;
    matrix->t[2] = effect->pos.vz - side->vx;
    CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    BattleMatrixBillboardY(matrix);
    ScaleMatrix(matrix, scale);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicWake, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if ((effect->frame += 2) >= WAKE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawSpark(void) {
    MagicWaveEffect* effect = CURRENT_DETACHED;
    MATRIX* matrix = SCRATCH_MATRIX;

    RotMatrixYXZ(&g_MagicSparkRotation, matrix);
    MulMatrix2(effect->matrix, matrix);
    matrix->t[0] = effect->pos.vx;
    matrix->t[1] = effect->pos.vy;
    matrix->t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    g_MagicSpark.frameIndex = effect->startFrame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSpark, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame >= SPARK_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawWave(void) {
    VECTOR unused; // the original reserves this space
    MagicWaveEffect* effect = CURRENT_DETACHED;
    MagicWaveEffect* child;
    MATRIX* matrix = SCRATCH_MATRIX;
    s32 frame;
    s32 fade;
    s32 back;
    s32 offset;
    s32 i;

    frame = effect->frame;
    if (frame < FLIGHT_FRAMES) {
        fade = 0;
    } else if ((frame -= FLIGHT_FRAMES) < WAVE_FADE_FRAMES && g_MagicFirst <= 0) {
        fade = frame;
        fade <<= 10;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    effect->matrix->t[0] = effect->pos.vx;
    effect->matrix->t[1] = effect->pos.vy;
    effect->matrix->t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, effect->matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    g_MagicWave.color = (fade >> 1) + 0x800;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicWave, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        for (i = 0; i < 2; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawWake)];
            child->frame = i;
            child->pos.vx = effect->pos.vx - effect->velocity.vx * i / 2;
            child->pos.vy = 0;
            child->pos.vz = effect->pos.vz - effect->velocity.vz * i / 2;
            child->velocity.vx = -effect->velocity.vx;
            child->velocity.vy = 0;
            child->velocity.vz = -effect->velocity.vz;
            child->size = rand() % 0x800 + 0x1000;
        }
        if (effect->frame > 0 && g_MagicFirst > 0) {
            for (i = 0; i < 6; i++) {
                child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawSpark)];
                child->startFrame = rand() % 3;
                back = rand() & 0xFFF;
                child->pos.vx = effect->pos.vx - ((effect->velocity.vx * back) >> 12);
                child->pos.vz = effect->pos.vz - ((effect->velocity.vz * back) >> 12);
                offset = rand() % 600 - 300;
                child->pos.vy = effect->pos.vy + offset;
                child->frame = abs(offset) / 60;
                child->matrix = effect->matrix;
            }
        }
        effect->frame++;
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
    }
}

// A line from where the piece is to where it was a few frames ago.
void MagicDrawStreak(MagicPiece* piece, CVECTOR* color) {
    SVECTOR* tail = (SVECTOR*)PSX_SCRATCHPAD(0x000);
    LINE_G2* prim;
    s32 p;
    s32 flag;
    s32 otz;
    s32 length;
    s32 i;

    tail->vx = piece->pos.vx;
    tail->vy = piece->pos.vy;
    tail->vz = piece->pos.vz;
    length = piece->size;
    prim = g_MagicPrimBuffer;
    if (length > STREAK_LENGTH) {
        length = STREAK_LENGTH;
    }
    for (i = 0; i < length; i++) {
        tail->vx -= piece->velocity.vx;
        tail->vy -= piece->velocity.vy;
        tail->vz -= piece->velocity.vz;
    }
    gte_ldv3(&piece->pos, tail, tail);
    gte_rtpt();
    gte_stsxy3(&prim->x0, &prim->x1, &prim->x1);
    gte_stdp(&p);
    gte_stflg(&flag);
    gte_avsz3();
    gte_stotz(&otz);
    if (!(flag & GTE_CLIP_FLAGS)) {
        SetLineG2(prim);
        prim->code |= PRIM_TRANS;
        prim->r0 = color->r;
        prim->g0 = color->g;
        prim->b0 = color->b;
        prim->b1 = prim->g1 = prim->r1 = 0;
        AddPrim(&g_CurrentDb->ot[otz >> 2], prim);
        g_MagicPrimBuffer = prim + 1;
    }
    if (!g_BattlePaused) {
        if (++piece->size >= STREAK_FRAMES) {
            piece->picture = EFFECT_DONE;
            return;
        }
        piece->pos.vx += piece->velocity.vx;
        piece->pos.vy += piece->velocity.vy;
        piece->pos.vz += piece->velocity.vz;
    }
}

void MagicDrawStreaks(void) {
    MagicWaveEffect* effect = CURRENT_DETACHED;
    CVECTOR color;
    s32 i;

    color.r = color.g = color.b = effect->frame * -0xFF / STREAK_FRAMES - 1;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    for (i = 0; i < STREAK_COUNT; i++) {
        MagicDrawStreak(&g_MagicPieces[i], &color);
    }
    if (!g_BattlePaused) {
        if (++effect->frame >= STREAK_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A ring of light that grows and fades.
void MagicDrawBurst(void) {
    MagicWaveEffect* effect = CURRENT_DETACHED;
    s32 frame;
    s32 size;

    frame = effect->frame;
    size = frame << 11;
    if (frame < 0) {
        g_MagicBurst.color.r = g_MagicBurst.color.g = g_MagicBurst.color.b = 0x80;
    } else if (frame < BURST_FRAMES) {
        g_MagicBurst.color.r = g_MagicBurst.color.g = g_MagicBurst.color.b = -(frame << 7) / BURST_FRAMES + 0x80;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    BattleSetBillboardMatrix(&effect->pos, (s16)size, 0);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBurst, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicUpdateBursts(void) {
    MagicWaveEffect* effect = CURRENT_DETACHED;
    MagicWaveEffect* burst;

    if (g_BattlePaused) {
        return;
    }
    if (!(effect->frame & 1)) {
        burst = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawBurst)];
        burst->pos = effect->pos;
    }
    if (++effect->frame >= BURST_SPAWN_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

// A small ball of light that slows down.
void MagicDrawPuff(MagicPiece* piece, CVECTOR* color) {
    g_MagicPuff.frameIndex = piece->picture;
    g_MagicPuff.color.r = color->r;
    g_MagicPuff.color.g = color->g;
    g_MagicPuff.color.b = color->b;
    BattleSetBillboardMatrix(&piece->pos, piece->size, 0);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicPuff, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        piece->pos.vx += piece->velocity.vx;
        piece->pos.vy += piece->velocity.vy;
        piece->pos.vz += piece->velocity.vz;
        piece->velocity.vx -= piece->velocity.vx >> 2;
        piece->velocity.vy -= piece->velocity.vy >> 2;
        piece->velocity.vz -= piece->velocity.vz >> 2;
    }
}

void MagicDrawPuffs(void) {
    MagicWaveEffect* effect = CURRENT_DETACHED;
    CVECTOR color;
    s32 i;

    color.r = color.g = color.b = -(effect->frame << 7) / PUFF_FRAMES + 0x80;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    for (i = 0; i < PUFF_COUNT; i++) {
        MagicDrawPuff(&g_MagicPieces[i], &color);
    }
    if (!g_BattlePaused) {
        if (++effect->frame >= PUFF_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawFlame(void) {
    MagicWaveEffect* effect = CURRENT_DETACHED;

    RotMatrixYXZ(&effect->velocity, g_MagicFlameMatrix);
    g_MagicFlameMatrix->t[0] = effect->pos.vx;
    g_MagicFlameMatrix->t[1] = effect->pos.vy;
    g_MagicFlameMatrix->t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, g_MagicFlameMatrix, g_MagicFlameMatrix);
    BattleMatrixBillboardY(g_MagicFlameMatrix);
    ScaleMatrix(g_MagicFlameMatrix, &g_MagicFlameScale);
    SetRotMatrix(g_MagicFlameMatrix);
    SetTransMatrix(g_MagicFlameMatrix);
    g_MagicFlame.frameIndex = effect->frame;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicFlame, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        if (++effect->frame >= g_MagicFlameFrames[0]) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Not used: nothing starts it, and only it starts MagicDrawFlame.
void MagicSpawnFlames(void) {
    MagicWaveEffect* effect = CURRENT_DETACHED;
    MagicWaveEffect* flame;
    s32 angle;
    s32 i;

    if (!g_BattlePaused) {
        for (i = 0; i < 4; i++) {
            flame = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawFlame)];
            angle = effect->velocity.vy + (i << 10);
            flame->pos.vx = effect->pos.vx + ((rcos(angle) * 200) >> 12);
            flame->pos.vy = 0;
            flame->pos.vz = effect->pos.vz - ((rsin(angle) * 200) >> 12);
            flame->velocity.vx = 0;
            flame->velocity.vy = angle;
            flame->velocity.vz = 0x200;
        }
        if (++effect->frame >= FLAME_SPAWN_FRAMES) {
            effect->startFrame = EFFECT_DONE;
            return;
        }
        effect->velocity.vy += 0x147;
    }
}
