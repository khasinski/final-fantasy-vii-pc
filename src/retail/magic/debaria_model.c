//! PSYQ=3.3 CC1=2.6.3
#include "debaria.h"
#include "effect_prims.h"
#include "spad_stack.h"
#include <inline_c.h>

#define SHARD g_MagicShards[barrier][faces]

s16 g_MagicShardFade[SHARD_FRAMES + 1];

// The barrier is half a sphere with its rim at z 0 that bulges away from the target. Its shards fly towards the target,
// those of the middle first and fastest. None is drawn before it breaks off.
static ModelFaceG3* BreakFaces(ShardWork* work, u8* pool, s32* list) {
    ModelFaceG3* face = (ModelFaceG3*)(list + 1);
    s32 i = 0;
    s32 faces = work->faces;
    s32 barrier = work->barrier;
    s32 count = *list;
    s32 falloff = 25000;
    s32 random;
    SVECTOR* vertex;
    s32 x;
    s32 y;
    s32 z;

    for (; i < count; faces++, face++, i++) {
        FACE_SUM_3(face);
        SHARD.pos.vx = x / 3;
        SHARD.pos.vy = y / 3;
        z /= 3;
        SHARD.pos.vz = z;
        z = z * z / falloff;
        SHARD.pos.pad = 10 - z;
        SHARD.rotation.vx = SHARD.rotation.vy = SHARD.rotation.vz = SHARD.rotation.pad = 0;
        random = rand();
        SET_SPIN(SHARD, random, 12);
        SHARD.speed = (z + 8) * ((random & 3) + 8);
    }
    work->faces = faces;
    return face;
}

void MagicBreakBarrier(ShardWork* work) {
    u8* pool = MODEL_POOL(work->model);
    s32* list = (s32*)(pool + *work->model);

    work->faces = 0;
    SetSpadStack(SPAD_STACK);
    BreakFaces(work, pool, list + 2);
    ResetSpadStack();
}

static ModelFaceG3* AddShards(ShardWork* work, u8* pool, s32* list, s32 frame) {
    ModelFaceG3* face = (ModelFaceG3*)(list + 1);
    s32 i = 0;
    s32 faces = work->faces;
    s32 barrier = work->barrier;
    POLY_G3* prim = work->prim;
    s32 count = *list;
    s32 shift = 14 - work->otLen;
    s32 fade;

    for (; i < count; i++, faces++, face++) {
        if (SHARD.rotation.pad < SHARD_FRAMES && SHARD.pos.pad < frame) {
            work->middle = SHARD.pos;
            SET_VERTEX(0, face->v0);
            SET_VERTEX(1, face->v1);
            SET_VERTEX(2, face->v2);
            work->local.t[0] = work->middle.vx;
            work->local.t[1] = work->middle.vy;
            work->local.t[2] = work->middle.vz;
            if (SHARD.pos.pad < frame) {
                work->local.t[2] = SHARD.height + work->local.t[2];
                if (!g_BattlePaused) {
                    SHARD.rotation.vx += SHARD.spinX;
                    SHARD.rotation.vz += SHARD.spinZ;
                    SHARD.height += SHARD.speed;
                    SHARD.rotation.pad++;
                }
            }
            MagicRotMatrix(&SHARD.rotation, &work->local, &work->scale);
            gte_CompMatrix(&work->view, &work->local, &work->local);
            gte_SetRotMatrix(&work->local);
            gte_SetTransMatrix(&work->local);
            gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
            gte_rtpt();
            setPolyG3(prim);
            fade = g_MagicShardFade[SHARD.rotation.pad];
            gte_nclip();
            gte_stopz(&work->opz);
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_avsz3();
            gte_stotz(&work->otz);
            gte_ldrgb3(&face->rgb0, &face->rgb1, &face->rgb2);
            gte_lddp(fade);
            gte_dpct();
            gte_strgb3(&prim->r0, &prim->r1, &prim->r2);
            setcode(prim, PRIM_POLY_G3 | PRIM_TRANS);
            addPrim(&work->ot[work->otz >> shift], prim);
            prim++;
        }
    }
    work->faces = faces;
    work->prim = prim;
    return face;
}

#include "sine_table.h" // here, because its functions stand at this place in the overlay

// The same as the RotMatrix of the SDK. The scale is not used.
void MagicRotMatrix(SVECTOR* angle, MATRIX* matrix, VECTOR* scale) {
    s32 cosX = Cosine(angle->vx);
    s32 cosY = Cosine(angle->vy);
    s32 cosZ = Cosine(angle->vz);
    s32 sinX = Sine(angle->vx);
    s32 sinY = Sine(angle->vy);
    s32 sinZ = Sine(angle->vz);
    s32 a = (cosZ * -sinY) >> 12;
    s32 b = (sinZ * -sinY) >> 12;

    matrix->m[0][0] = (cosZ * cosY) >> 12;
    matrix->m[1][0] = ((sinZ * cosX) >> 12) - ((a * sinX) >> 12);
    matrix->m[2][0] = ((sinZ * sinX) >> 12) + ((a * cosX) >> 12);
    matrix->m[0][1] = (-sinZ * cosY) >> 12;
    matrix->m[1][1] = ((cosZ * cosX) >> 12) + ((b * sinX) >> 12);
    matrix->m[2][1] = ((cosZ * sinX) >> 12) - ((b * cosX) >> 12);
    matrix->m[0][2] = sinY;
    matrix->m[1][2] = (-cosY * sinX) >> 12;
    matrix->m[2][2] = (cosY * cosX) >> 12;
}

void* MagicAddBarrier(ShardWork* work, s32 frame) {
    u8* pool = MODEL_POOL(work->model);
    s32* list = (s32*)(pool + *work->model);

    work->tpage = *list & 0xFFFF0000;
    work->faces = 0;
    SetSpadStack(SPAD_STACK);
    AddShards(work, pool, list + 2, frame);
    ResetSpadStack();
    return work->prim;
}
