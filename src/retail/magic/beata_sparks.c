//! PSYQ=3.3 CC1=2.6.3
#include "beata.h"
#include "effect_prims.h"
#include <inline_c.h>

#define SPARK_COUNT 120
#define CLEAR_RADIUS 800 // no spark starts closer to the origin of the stage on either axis, wherever the targets are
#define SPARK_FRAMES 54
#define SPAWN_FRAMES 12
#define SPARKS_PER_FRAME (SPARK_COUNT / SPAWN_FRAMES)
#define SPARK_WORK ((MagicSparkWork*)PSX_SCRATCHPAD(0x000))

typedef struct {
    s32 life;
    SVECTOR pos;
    s32 unusedC[4]; // only cleared
    s32 drag;
} MagicSpark;

typedef struct {
    POLY_F4 head;
    POLY_G3 tail;
} MagicSparkPrims;

typedef struct {
    OT_TYPE* ot;
    s32 otShift;
    MagicSparkPrims* prims;
    s32 padC[2];
    s32 otz;
    s32 flag;
    MATRIX view;
    SVECTOR pos;
    s32 pad44[6];
    s32 head;
    s32 tail;
    s32 distance;
    s32 nextDistance;
    s32 flow; // the nearest one
    s32 nextFlow;
} MagicSparkWork;

MagicSpark g_MagicSparks[SPARK_COUNT];

// A spark is a small dot with a tail that fades out where the spark came from.
void MagicAddSpark(MagicSparkWork* work, SVECTOR* pos, SVECTOR* from) {
    MagicSparkPrims* prims;
    MagicSparkPrims* next;
    POLY_G3* tail;
    s32 head;
    s32 end;

    gte_ldv0(pos);
    gte_rtps();
    gte_stflg(&work->flag);
    if (work->flag & GTE_CLIP_FLAGS) {
        return;
    }
    gte_stsxy(&work->head);
    gte_stszotz(&work->otz);
    prims = work->prims;
    tail = &prims->tail;
    next = prims + 1;
    gte_ldv0(from);
    gte_rtps();
    setPolyF4(&prims->head);
    setPolyG3(tail);
    setRGB0(&prims->head, 0x42, 0x32, 0x22);
    setRGB0(tail, 0x30, 0x14, 0x10);
    setRGB1(tail, 0x32, 0x16, 0x12);
    setRGB2(tail, 4, 4, 4);
    setSemiTrans(&prims->head, 1);
    setSemiTrans(tail, 1);
    gte_stsxy(&work->tail);
    head = work->head;
    end = work->tail;
    PRIM_WORD(prims->head.x0) = head;
    PRIM_WORD(prims->head.x1) = head + 0x10001;
    PRIM_WORD(prims->head.x2) = head + 0xFFFF;
    PRIM_WORD(prims->head.x3) = head + 0x20000;
    PRIM_WORD(tail->x0) = head;
    PRIM_WORD(tail->x1) = head + 0x20000;
    PRIM_WORD(tail->x2) = end;
    addPrim(&work->ot[work->otz >> work->otShift], &prims->head);
    addPrim(&work->ot[work->otz >> work->otShift], tail);
    work->prims = next;
}

// Every spark is carried by the flow nearest to it, and half as much by the one that was the nearest before that one
// was found in the list. A bug of the original: if the first flow is the nearest, nextFlow is still that of an earlier
// spark.
MagicSparkPrims* MagicMoveSparks(MagicSparkWork* work) {
    s32 i;
    s32 x;
    s32 y;
    s32 z;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 n; // flow, then the spark's drag

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    for (i = 0; i < SPARK_COUNT; i++) {
        if (g_MagicSparks[i].life == 0) {
            continue;
        }
        x = g_MagicSparks[i].pos.vx;
        y = g_MagicSparks[i].pos.vy;
        z = g_MagicSparks[i].pos.vz;
        work->distance = work->nextDistance = 0x7FFFFFFF;
        for (n = 0; n < FLOW_COUNT; n++) {
            dx = x - g_MagicFlows[n].pos.vx;
            dx = abs(dx);
            dy = y - g_MagicFlows[n].pos.vy;
            dy = abs(dy);
            dz = z - g_MagicFlows[n].pos.vz;
            dz = abs(dz);
            dx = dx + dy + dz;
            if (dx < work->distance) {
                if (work->distance < work->nextDistance) {
                    work->nextDistance = work->distance;
                    work->nextFlow = work->flow;
                }
                work->distance = dx;
                work->flow = n;
            }
        }
        n = g_MagicSparks[i].drag;
        if (g_BattlePaused) {
            dx = dy = dz = 0;
        } else {
            dx = g_MagicFlows[work->flow].speed.vx / n + (g_MagicFlows[work->nextFlow].speed.vx >> 1) / n;
            dy = g_MagicFlows[work->flow].speed.vy / n + (g_MagicFlows[work->nextFlow].speed.vy >> 1) / n;
            dz = g_MagicFlows[work->flow].speed.vz / n + (g_MagicFlows[work->nextFlow].speed.vz >> 1) / n;
            g_MagicSparks[i].life--;
        }
        work->pos.vx = x + dx;
        work->pos.vy = y + dy;
        work->pos.vz = z + dz;
        MagicAddSpark(work, &work->pos, &g_MagicSparks[i].pos);
        g_MagicSparks[i].pos.vx = work->pos.vx;
        g_MagicSparks[i].pos.vy = work->pos.vy;
        g_MagicSparks[i].pos.vz = work->pos.vz;
    }
    return work->prims;
}

// Spreads the sparks around the targets, still dark, and moves the flows there.
void MagicInitSparks(void) {
    s32 i;
    s32 j;
    s32 x;
    s32 y;
    s32 z;
    s32 width = 8000;
    s32 height = 3000;
    s32 depth = 8000;
    s32 drag;

    for (i = 0; i < SPARK_COUNT; i++) {
        g_MagicSparks[i].life = 0;
        x = g_MagicCenter.vx + rand() % width - (width >> 1);
        z = g_MagicCenter.vz + rand() % depth - (depth >> 1);
        y = -(rand() % height);
        if (x > 0) {
            if (x < CLEAR_RADIUS) {
                x += CLEAR_RADIUS;
            }
        } else if (x > -CLEAR_RADIUS) {
            x -= CLEAR_RADIUS;
        }
        if (z > 0) {
            if (z < CLEAR_RADIUS) {
                z += CLEAR_RADIUS;
            }
        } else if (z > -CLEAR_RADIUS) {
            z -= CLEAR_RADIUS;
        }
        g_MagicSparks[i].pos.vx = x;
        g_MagicSparks[i].pos.vy = y;
        g_MagicSparks[i].pos.vz = z;
        for (j = 0; j < 4; j++) {
            g_MagicSparks[i].unusedC[j] = 0;
        }
        drag = (x & 0xF) + 86 + (z & 0xF);
        g_MagicSparks[i].drag = drag + (y & 3) * 16;
    }
    for (i = 0; i < FLOW_COUNT; i++) {
        g_MagicFlows[i].pos.vx += g_MagicCenter.vx;
        g_MagicFlows[i].pos.vy += g_MagicCenter.vy;
        g_MagicFlows[i].pos.vz += g_MagicCenter.vz;
    }
}

// Lights ten sparks a frame until all are on their way.
void MagicUpdateSparks(void) {
    MagicBetaEffect* effect;
    s32 end;
    s32 i;

    SPARK_WORK->otShift = 2;
    SPARK_WORK->ot = g_CurrentDb->ot;
    SPARK_WORK->prims = g_MagicPrimBuffer;
    SPARK_WORK->view = g_BattleWorldView.m; // never read
    effect = CURRENT_EFFECT;
    g_MagicPrimBuffer = MagicMoveSparks(SPARK_WORK);
    if (effect->frame >= SPARK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame < SPAWN_FRAMES) {
            i = effect->sparkCount;
            end = i + SPARKS_PER_FRAME;
            for (; i < end; i++) {
                g_MagicSparks[i].life = rand() % 8 + 34;
            }
            effect->sparkCount = end;
        }
        effect->frame++;
    }
}
