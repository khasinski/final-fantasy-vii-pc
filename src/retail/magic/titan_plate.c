//! PSYQ=3.3 CC1=2.6.3
#include "titan.h"
#include "titan_shards.h"

// What each of the functions keeps in the scratchpad
typedef struct {
    MATRIX matrix;
    MATRIX rotation;
    VECTOR scale;
} DustWork;

typedef struct {
    MATRIX matrix;
    VECTOR world;
    SVECTOR pos;
} RaiseWork;

typedef struct {
    MATRIX inverse;
    MATRIX matrix;
    SVECTOR pos;
} LiftWork;

typedef struct {
    MATRIX local;
    MATRIX matrix;
    VECTOR world;
    s32 flag;
} PlateTurnWork;

#define DUST_WORK ((DustWork*)PSX_SCRATCHPAD(0x000))
#define RAISE_WORK ((RaiseWork*)PSX_SCRATCHPAD(0x000))
#define ROCK_WORK ((PieceWork*)PSX_SCRATCHPAD(0x000))
#define LIFT_WORK ((LiftWork*)PSX_SCRATCHPAD(0x300)) // behind the work of MagicTurnGround, which calls it
#define BURST_WORK ((PlaceWork*)PSX_SCRATCHPAD(0x000))
#define TURN_WORK ((PlateTurnWork*)PSX_SCRATCHPAD(0x000))

// A jet of dust; it stays in its place and leans towards "velocity", by 45 to 90 degrees.
void MagicDrawDust(void) {
    MagicTitanEffect* effect = CURRENT_EFFECT;

    BattleMatrixFromDirection(&effect->velocity, &DUST_WORK->matrix);
    g_MagicDustRotation.vx = effect->tilt;
    RotMatrixYXZ(&g_MagicDustRotation, &DUST_WORK->rotation);
    MulMatrix(&DUST_WORK->matrix, &DUST_WORK->rotation);
    DUST_WORK->matrix.t[0] = effect->pos.vx;
    DUST_WORK->matrix.t[1] = effect->pos.vy;
    DUST_WORK->matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &DUST_WORK->matrix, &DUST_WORK->matrix);
    BattleMatrixBillboardY(&DUST_WORK->matrix);
    DUST_WORK->scale.vx = DUST_WORK->scale.vy = DUST_WORK->scale.vz = effect->scale;
    ScaleMatrix(&DUST_WORK->matrix, &DUST_WORK->scale);
    SetRotMatrix(&DUST_WORK->matrix);
    SetTransMatrix(&DUST_WORK->matrix);
    g_MagicDust.frameIndex = effect->frame;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicDust, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame >= (u8)g_MagicDustFrames.frameCount) { // the code reads a byte
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Ten jets a frame around the plate where it has come down: the shape of the hole, turned over. They lean outwards.
void MagicRaiseDust(void) {
    MagicTitanEffect* effect = CURRENT_EFFECT;
    VECTOR* world;
    SVECTOR* pos;
    MagicTitanEffect* dust;
    SVECTOR* points;
    SVECTOR* point;
    s32 dx;
    s32 dz;
    s32 flag;
    s32 count;
    s32 i;

    if (!g_BattlePaused) {
        world = &RAISE_WORK->world;
        pos = &RAISE_WORK->pos;
        points = MODEL_VERTICES(g_MagicHoleModel);
        count = MODEL_VERTEX_COUNT(g_MagicHoleModel);
        RotMatrixYXZ(&g_MagicDustTilt, &RAISE_WORK->matrix);
        RAISE_WORK->matrix.t[0] = effect->pos.vx;
        RAISE_WORK->matrix.t[1] = effect->pos.vy;
        RAISE_WORK->matrix.t[2] = effect->pos.vz;
        CompMatrix(&g_MagicView, &RAISE_WORK->matrix, &RAISE_WORK->matrix);
        ScaleMatrix(&RAISE_WORK->matrix, &g_MagicDustScale);
        SetRotMatrix(&RAISE_WORK->matrix);
        SetTransMatrix(&RAISE_WORK->matrix);
        for (i = 0; i < 10; i++) {
            dust = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDust)];
            point = &points[rand() % count];
            dx = rand() % 600 - 300;
            pos->vx = point->vx + dx;
            pos->vy = 0;
            dz = rand() % 600 - 300;
            pos->vz = point->vz + dz;
            if (g_MagicPlaceAngle.vy == 0) {
                dust->velocity.vx = pos->vx;
                dust->velocity.vy = 0;
                dust->velocity.vz = -pos->vz;
            } else {
                dust->velocity.vx = -pos->vx;
                dust->velocity.vy = 0;
                dust->velocity.vz = pos->vz;
            }
            RotTrans(pos, world, &flag);
            dust->pos.vx = world->vx;
            dust->pos.vy = world->vy;
            dust->pos.vz = world->vz;
            dust->scale = rand() % 10240 + 10240;
            dust->tilt = -(rand() % 512 + 512);
        }
        effect->frame++;
        if (effect->frame >= 6) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A small rock that falls from the plate: tumbles, bounces off the ground and fades.
void MagicDrawRock(void) {
    MagicTitanEffect* effect = CURRENT_EFFECT;
    SVECTOR* angles = &ROCK_WORK->rotation;
    MATRIX* matrix = &ROCK_WORK->matrix;
    VECTOR* scale = &ROCK_WORK->scale;
    s32 frame;

    if (!g_BattlePaused) {
        effect->angles[0] += effect->spin[0];
        effect->angles[1] += effect->spin[1];
        effect->angles[2] += effect->spin[2];
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        if (effect->pos.vy > 0) {
            effect->pos.vy = -effect->pos.vy;
            effect->velocity.vy = -effect->velocity.vy >> 2;
        }
        effect->velocity.vy += 20;
    }
    frame = effect->frame;
    if (frame < 10) {
        g_MagicRock.flags = MODEL_DEPTH_CUE;
        g_MagicRock.color = 0;
    } else if ((frame -= 10) < 5) {
        g_MagicRock.flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
        g_MagicRock.color = frame * 0x800 / 5 + 0x800;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    angles->vx = effect->angles[0] * 16;
    angles->vy = effect->angles[1] * 16;
    angles->vz = effect->angles[2] * 16;
    RotMatrixYXZ(angles, matrix);
    scale->vx = scale->vy = scale->vz = effect->scale;
    ScaleMatrix(matrix, scale);
    matrix->t[0] = effect->pos.vx;
    matrix->t[1] = effect->pos.vy;
    matrix->t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicRock, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Turns what stands on the plate of ground along with it. While the plate turns over, everything on it slides towards
// the edge on which it turns, and stops there.
void MagicLiftTargets(SVECTOR* rotation, s32 frame) {
    MATRIX* inverse = &LIFT_WORK->inverse;
    MATRIX* matrix = &LIFT_WORK->matrix;
    SVECTOR* pos = &LIFT_WORK->pos;
    s32 i;

    TransposeMatrix(&g_MagicView, &LIFT_WORK->inverse);
    RotMatrixYXZ(rotation, &LIFT_WORK->matrix);
    for (i = START_ENEMY; i < NUM_BATTLE_ACTOR; i++) {
        if ((g_MagicTargets >> i) & 1) {
            pos->vx = g_MagicTargetPos[i].vx - g_MagicView.t[0];
            pos->vy = g_MagicTargetPos[i].vy - g_MagicView.t[1];
            pos->vz = g_MagicTargetPos[i].vz - g_MagicView.t[2];
            ApplyMatrixSV(inverse, pos, pos);
            pos->vz += frame * 100 - PLATE_EDGE;
            if (pos->vz < 0) {
                ApplyMatrixSV(matrix, pos, pos);
                pos->vz += PLATE_EDGE;
                ApplyMatrixSV(&g_MagicView, pos, pos);
                g_BattleModels[i].rootTrans.vx = pos->vx + g_MagicView.t[0];
                g_BattleModels[i].rootTrans.vy = pos->vy + g_MagicView.t[1];
                g_BattleModels[i].rootTrans.vz = pos->vz + g_MagicView.t[2];
            }
            g_BattleModels[i].rootRot.vx = rotation->vx;
        }
    }
}

// Thirty puffs around the rim of the hole.
void MagicBurst(void) {
    VECTOR* world = &BURST_WORK->pos;
    s32* flag = &BURST_WORK->flag;
    MagicTitanEffect* effect = CURRENT_EFFECT;
    MagicTitanEffect* puff;
    s32* hole = g_MagicHoleModel;
    s32 count = MODEL_VERTEX_COUNT(hole);
    SVECTOR* points = MODEL_VERTICES(hole);
    s32 i;

    g_MagicBurstMatrix.t[0] = effect->pos.vx;
    g_MagicBurstMatrix.t[1] = effect->pos.vy;
    g_MagicBurstMatrix.t[2] = effect->pos.vz;
    CompMatrix(&g_MagicView, &g_MagicBurstMatrix, &BURST_WORK->matrix);
    SetRotMatrix(&BURST_WORK->matrix);
    SetTransMatrix(&BURST_WORK->matrix);
    for (i = 0; i < 30; i++) {
        puff = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuff)];
        RotTrans(&points[rand() % count], world, flag);
        puff->pos.vx = world->vx;
        puff->pos.vy = world->vy;
        puff->pos.vz = world->vz;
        puff->scale = rand() % 4096 + 8192;
    }
    effect->startFrame = EFFECT_DONE;
}

#define LIFT_FRAMES 10
#define HOLD_FRAMES 20
#define TURN_FRAMES 35
#define BREAK_START (LIFT_FRAMES + HOLD_FRAMES + TURN_FRAMES)
#define BREAK_FRAMES 15
#define LIFT_ANGLE 176
#define PLATE_VERTICES 108

// Lifts the ground under the targets, turns it over and breaks it.
void MagicTurnGround(void) {
    MATRIX* local = &TURN_WORK->local;
    MATRIX* matrix = &TURN_WORK->matrix;
    VECTOR* world = &TURN_WORK->world;
    s32* flag = &TURN_WORK->flag;
    MagicTitanEffect* effect = CURRENT_EFFECT;
    MagicTitanEffect* added;
    SVECTOR* points;
    s32 frame;
    s32 i;

    frame = effect->frame;
    if (frame < LIFT_FRAMES) {
        if (frame == 0) {
            added = &g_BattleEffectSlots[BattleEffectRegister(MagicBurst)];
            added->pos = effect->pos;
        }
        g_MagicPlateAngles.vx = -((frame + 1) * LIFT_ANGLE / LIFT_FRAMES);
        MagicLiftTargets(&g_MagicPlateAngles, 0);
        g_MagicPlateAngles.vx = -(frame * LIFT_ANGLE / LIFT_FRAMES);
    } else if ((frame -= LIFT_FRAMES) < HOLD_FRAMES) {
        g_MagicPlateAngles.vx = -LIFT_ANGLE;
        MagicLiftTargets(&g_MagicPlateAngles, 0);
    } else if ((frame -= HOLD_FRAMES) < TURN_FRAMES) {
        g_MagicPlateAngles.vx = -((frame + 1) * (frame + 1) * 3 / 2 + LIFT_ANGLE);
        MagicLiftTargets(&g_MagicPlateAngles, frame);
        g_MagicPlateAngles.vx = -(frame * frame * 3 / 2 + LIFT_ANGLE);
    } else if ((frame -= TURN_FRAMES) == 0) {
        added = &g_BattleEffectSlots[BattleEffectRegister(MagicRaiseDust)];
        added->pos = effect->pos;
    }
    RotMatrix(&g_MagicPlateAngles, local);
    g_MagicHoleMatrix.t[0] = local->t[0] = effect->pos.vx;
    g_MagicHoleMatrix.t[1] = local->t[1] = effect->pos.vy;
    g_MagicHoleMatrix.t[2] = local->t[2] = effect->pos.vz;
    CompMatrix(&g_MagicView, local, local);
    CompMatrix(&g_BattleWorldView.m, local, matrix);
    frame = effect->frame;
    if (frame < BREAK_START) {
        SetRotMatrix(matrix);
        SetTransMatrix(matrix);
        g_BattlePrim = BattleModelAddPrims(&g_MagicPlate, &g_CurrentDb->ot[16], 12, g_BattlePrim);
        g_MagicHole.color = 0;
    } else if ((frame -= BREAK_START) < BREAK_FRAMES) {
        SetFarColor(0, 0, 0);
        g_BattlePrim = MagicAddShards(&g_MagicPlate, g_CurrentDb->ot, 12, g_BattlePrim, matrix, g_MagicPieces);
        g_MagicHole.color = frame * 0x1000 / BREAK_FRAMES;
    } else {
        effect->startFrame = EFFECT_DONE;
    }
    CompMatrix(&g_MagicView, &g_MagicHoleMatrix, matrix);
    CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    g_BattlePrim = BattleModelAddPrims(&g_MagicHole, OT_BACK, 0, g_BattlePrim);
    BattleAddDrawModePrim(OT_BACK, BLEND_SUBTRACT);
    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame < BREAK_START - 1) {
            SetRotMatrix(local);
            SetTransMatrix(local);
            points = g_MagicPlateVertices;
            for (i = 0; i < 2; i++) {
                added = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRock)];
                RotTrans(&points[rand() % PLATE_VERTICES], world, flag);
                added->pos.vx = world->vx;
                added->pos.vy = world->vy;
                added->pos.vz = world->vz;
                added->velocity.vx = 0;
                added->velocity.vy = 0;
                added->velocity.vz = 0;
                added->angles[0] = rand();
                added->angles[1] = rand();
                added->angles[2] = rand();
                added->spin[0] = rand() & 0xF;
                added->spin[1] = rand() & 0xF;
                added->spin[2] = rand() & 0xF;
                added->scale = rand() % 3072 + 1024;
            }
        } else if ((frame -= BREAK_START - 1) < BREAK_FRAMES) {
            for (i = 0; i < PLATE_PIECES; i++) {
                g_MagicPieces[i].pos.vx += g_MagicPieces[i].velocity.vx;
                g_MagicPieces[i].pos.vy += g_MagicPieces[i].velocity.vy;
                g_MagicPieces[i].pos.vz += g_MagicPieces[i].velocity.vz;
                g_MagicPieces[i].velocity.vx = g_MagicPieces[i].velocity.vx * 15 >> 4;
                g_MagicPieces[i].velocity.vy = g_MagicPieces[i].velocity.vy * 15 >> 4;
                g_MagicPieces[i].velocity.vz = g_MagicPieces[i].velocity.vz * 15 >> 4;
                g_MagicPieces[i].rotation.vx += g_MagicPieces[i].spin.vx;
                g_MagicPieces[i].rotation.vy += g_MagicPieces[i].spin.vy;
                g_MagicPieces[i].rotation.vz += g_MagicPieces[i].spin.vz;
                g_MagicPieces[i].fade += SHARD_FADE_END / BREAK_FRAMES;
            }
        }
        effect->frame++;
    }
}
