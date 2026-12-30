//! PSYQ=3.3 CC1=2.6.3
#include "lv4jibak.h"
#include <inline_c.h>

extern SpriteRenderDesc g_MagicPuff;

// The life of a fuse, in frames
#define FUSE_FADE_LAST_FRAME 7
#define FUSE_HOLD_LAST_FRAME 11 // after it one piece burns away each frame
#define FUSE_BLAST_FRAMES 4
#define FUSE_WAIT_FRAMES 5
#define FUSE_END_FRAMES 8 // with the one of the hit

#define SPARK_COUNT 40
#define PUFF_LAST_FRAME 11

void MagicDrawFuse(FuseWork* work, MagicFuse* fuse, s32 color);
void MagicDrawFuseSparks(FuseWork* work, MagicFuse* fuse);
void MagicDrawFusePiece(FuseWork* work, FuseNode* node, s32 color);
void MagicProjectFuseNode(FuseWork* work, FuseNode* node, s16 halfWidth);

void MagicDrawPuff(void) {
    MagicFuseEffect* effect = CURRENT_EFFECT;

    g_MagicPuff.frameIndex = effect->frame;
    BattleSetBillboardMatrix(&effect->pos, effect->radius, -(effect->radius >> 3));
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicPuff, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= PUFF_LAST_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicUpdateFuse(void) {
    MagicFuseEffect* effect = CURRENT_EFFECT;
    MagicFuseEffect* child;
    MagicFuse* fuse = &g_MagicFuses[effect->fuse];
    FuseWork* work = FUSE_WORK;
    s32 radius;
    s32 scale;
    s32 color;
    s32 i;

    switch (effect->state) {
    case FUSE_FADE_IN:
        fuse->first = 0;
        color = effect->frame * 0x60606;
        if (effect->frame >= FUSE_FADE_LAST_FRAME) {
            effect->state = FUSE_HOLD;
        }
        break;
    case FUSE_HOLD:
        color = 0x303030;
        fuse->first = 0;
        if (effect->frame >= FUSE_HOLD_LAST_FRAME) {
            effect->state = FUSE_BURN;
        }
        break;
    case FUSE_BURN:
        color = 0x303030;
        fuse->first = effect->frame - FUSE_HOLD_LAST_FRAME;
        if (fuse->count == fuse->first) {
            effect->state = FUSE_BLAST;
            effect->timer = effect->frame + FUSE_BLAST_FRAMES;
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), SFX_BLAST);
        }
        break;
    case FUSE_BLAST:
        if (!g_BattlePaused) {
            radius = effect->radius;
            for (i = 0; i < 2; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuff)];
                child->pos = effect->pos;
                child->pos.vx += rand() % (radius * 2) - radius;
                child->pos.vy += rand() % (radius * 2) - radius;
                child->pos.vz += rand() % (radius * 2) - radius;
                scale = rand() % 0x1000 + 0x800;
                child->radius = (effect->size * scale) >> 12;
            }
        }
        if (effect->frame >= effect->timer) {
            effect->state = FUSE_WAIT;
            effect->timer += FUSE_WAIT_FRAMES;
        }
        break;
    case FUSE_WAIT:
        if (effect->frame >= effect->timer) {
            effect->state = FUSE_HIT;
        }
        break;
    case FUSE_HIT:
        if (!g_BattlePaused) {
            BattleQueueTargetImpact(effect->target);
            effect->state = FUSE_END;
            effect->timer += FUSE_END_FRAMES;
        }
        break;
    case FUSE_END:
        if (effect->frame >= effect->timer) {
            effect->startFrame = EFFECT_DONE;
        }
        break;
    }
    if (fuse->count != fuse->first) {
        MagicDrawFuse(work, fuse, color);
        if (effect->state == FUSE_BURN) {
            MagicDrawFuseSparks(work, fuse);
        }
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Sparks at the burning end: thin dim red triangles that shoot upwards and to all sides.
void MagicDrawFuseSparks(FuseWork* work, MagicFuse* fuse) {
    POLY_G3* prim;
    s32 length;
    s32 first;
    s32 i;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    prim = g_MagicPrimBuffer;
    first = fuse->first;
    for (i = 0; i < SPARK_COUNT; i++) {
        work->vectors[0].vx = rand() % 0x1000 - 0x800;
        work->vectors[0].vy = -(rand() % 0x800);
        work->vectors[0].vz = rand() % 0x1000 - 0x800;
        work->vectors[1].vx = -work->vectors[0].vy - work->vectors[0].vz;
        work->vectors[1].vy = work->vectors[0].vx - work->vectors[0].vz;
        work->vectors[1].vz = work->vectors[0].vx + work->vectors[0].vy;
        VectorNormal(&work->vectors[0], &work->vectors[0]);
        VectorNormal(&work->vectors[1], &work->vectors[1]);
        length = rand() % 180 + 400;
        work->points[0] = fuse->nodes[first].pos;
        work->points[0].vx += (length * work->vectors[0].vx) >> 12;
        work->points[0].vy += (length * work->vectors[0].vy) >> 12;
        work->points[0].vz += (length * work->vectors[0].vz) >> 12;
        length >>= 3;
        work->points[1] = fuse->nodes[first].pos;
        work->points[1].vx += (length * work->vectors[1].vx) >> 12;
        work->points[1].vy += (length * work->vectors[1].vy) >> 12;
        work->points[1].vz += (length * work->vectors[1].vz) >> 12;
        work->otz = RotTransPers3(&work->points[0], &work->points[1], &fuse->nodes[first].pos, (s32*)&prim->x0,
                                  (s32*)&prim->x1, (s32*)&prim->x2, &work->p, &work->flag);
        PRIM_WORD(prim->r0) = 0x02030A;
        PRIM_WORD(prim->r1) = work->vectors[0].vx & 0x1F1F3F;
        PRIM_WORD(prim->r2) = 0x0E0E24;
        setPolyG3(prim);
        setSemiTrans(prim, 1);
        addPrim(&g_CurrentDb->ot[work->otz >> 2], prim);
        prim++;
    }
    g_MagicPrimBuffer = prim;
}

void MagicDrawFuse(FuseWork* work, MagicFuse* fuse, s32 color) {
    FuseNode* node;
    s32 i;
    s32 j;

    MagicProjectFuseNode(work, &fuse->nodes[fuse->first], FUSE_HALF_WIDTH);
    for (i = fuse->first; i < fuse->count; i++) {
        for (j = 0; j < 4; j++) {
            work->lastCorners[j] = work->corners[j];
        }
        node = &fuse->nodes[i + 1];
        work->lastOtz = work->otz;
        MagicProjectFuseNode(work, node, FUSE_HALF_WIDTH);
        MagicDrawFusePiece(work, node, color);
    }
}

// One piece of the fuse, subtracted from the picture. The original passes `node`, but the function does not use it.
void MagicDrawFusePiece(FuseWork* work, FuseNode* node, s32 color) {
    DR_MODE* mode;
    POLY_F4* prim;
    s32 otz;
    s32 next;
    s32 i;

    otz = (work->lastOtz + work->otz) >> 3;
    if (otz < 0) {
        return;
    }
    mode = g_MagicPrimBuffer;
    SetDrawMode(mode, 0, 1, BLEND_ADD, NULL);
    addPrim(&g_CurrentDb->ot[otz], mode);
    mode++;
    prim = (POLY_F4*)mode;
    for (i = 0; i < 4; i = next, prim++) {
        next = i + 1;
        *(s32*)&prim->x0 = work->corners[i];
        *(s32*)&prim->x1 = work->corners[next & 3];
        *(s32*)&prim->x2 = work->lastCorners[i];
        *(s32*)&prim->x3 = work->lastCorners[next & 3];
        PRIM_WORD(prim->r0) = color;
        setPolyF4(prim);
        setSemiTrans(prim, 1);
        addPrim(&g_CurrentDb->ot[otz], prim);
    }
    mode = (DR_MODE*)prim;
    SetDrawMode(mode, 0, 1, BLEND_SUBTRACT, NULL);
    addPrim(&g_CurrentDb->ot[otz], mode);
    mode++;
    g_MagicPrimBuffer = mode;
}

// Projects the four corners of the fuse's cross-section at a node.
void MagicProjectFuseNode(FuseWork* work, FuseNode* node, s16 halfWidth) {
    MagicRotateAboutAxis(node->angle, &work->local, &node->axis);
    work->local.t[0] = node->pos.vx;
    work->local.t[1] = node->pos.vy;
    work->local.t[2] = node->pos.vz;
    setVector(&work->points[0], 0, -halfWidth, 0);
    setVector(&work->points[1], halfWidth, 0, 0);
    setVector(&work->points[2], 0, halfWidth, 0);
    setVector(&work->points[3], -halfWidth, 0, 0);
    CompMatrix(&g_BattleWorldView.m, &work->local, &work->screen);
    gte_SetRotMatrix(&work->screen);
    gte_SetTransMatrix(&work->screen);
    gte_ldv3(&work->points[0], &work->points[1], &work->points[2]);
    gte_rtpt();
    gte_stsxy3(&work->corners[0], &work->corners[1], &work->corners[2]);
    gte_ldv0(&work->points[3]);
    gte_rtps();
    gte_stsxy(&work->corners[3]);
    gte_avsz4();
    gte_stotz(&work->otz);
}
