//! PSYQ=3.3 CC1=2.6.3 COMM=true
#include "battle/battle_private.h"
#include <libetc.h>

BattleSpriteDesc g_BattleSparkleSprite = {-16, -32, 0, 160, 31, 31, 128, 128, 128, 46, 58, EFFECT_CLUT(8)};
MATRIX g_BattleSparkleMatrix = {
    {
        {0},
        {0},
        {0, 0, FP12_ONE},
    },
    {0},
};
BattleSpriteDesc g_BattleDustSprite = {-16, -32, 0, 160, 31, 31, 128, 128, 128, 46, 58, EFFECT_CLUT(8)};
MATRIX g_BattleBillboardMatrix = {
    {
        {0},
    },
    {0},
};

void BattleGetPartPosition(s32 actor, s32 bone, SVECTOR* pos) {
    MATRIX inverse;

    pos->vx = g_BattleModels[actor].bones[bone].m.t[0] - g_BattleWorldView.m.t[0];
    pos->vy = g_BattleModels[actor].bones[bone].m.t[1] - g_BattleWorldView.m.t[1];
    pos->vz = g_BattleModels[actor].bones[bone].m.t[2] - g_BattleWorldView.m.t[2];
    TransposeMatrix(&g_BattleWorldView.m, &inverse);
    ApplyMatrixSV(&inverse, pos, pos);
}

// Position of a matrix that is already in view space.
void BattleGetMatrixPosition(MATRIX* m, SVECTOR* pos) {
    MATRIX inverse;

    pos->vx = m->t[0] - g_BattleWorldView.m.t[0];
    pos->vy = m->t[1] - g_BattleWorldView.m.t[1];
    pos->vz = m->t[2] - g_BattleWorldView.m.t[2];
    TransposeMatrix(&g_BattleWorldView.m, &inverse);
    ApplyMatrixSV(&inverse, pos, pos);
}

void BattleSparkleTick(void) {
    BattleSparkleSlot* slot;

    slot = &g_BattleDetachedSlots[g_BattleDetachedCursor].sparkle;
    g_BattleSparkleSprite.u = slot->frame * 32;
    g_BattleSparkleMatrix.m[0][0] = slot->scaleX;
    g_BattleSparkleMatrix.m[1][1] = slot->scaleY;
    BattleSetMatrixPosition(&slot->pos, -slot->scaleX >> 4, &g_BattleSparkleMatrix);
    SetRotMatrix(&g_BattleSparkleMatrix);
    SetTransMatrix(&g_BattleSparkleMatrix);
    g_BattlePrim = BattleEffectSpriteAdd(&g_BattleSparkleSprite, g_CurrentDb->ot, 12, g_BattlePrim);
    if (g_BattlePaused == 0) {
        if (slot->frame++ >= 7) {
            slot->id = -1;
        }
    }
}

void BattleEffectSingleDustCloud(void) {
    MATRIX m = {{{0, 0, 0}, {0, 0, 0}, {0, 0, FP12_ONE}}, {0, 0, 0}};
    s32 flag;
    BattleSparkleSlot* slot;

    slot = &g_BattleDetachedSlots[g_BattleDetachedCursor].sparkle;
    g_BattleDustSprite.u = slot->frame * 32;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&slot->pos, (VECTOR*)m.t, &flag);
    m.t[2] -= slot->scaleY >> 4;
    m.m[0][0] = slot->scaleX + ((slot->scaleX * slot->frame) >> 3);
    m.m[1][1] = slot->scaleY + ((slot->scaleY * slot->frame) >> 3);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    g_BattlePrim = BattleEffectSpriteAdd(&g_BattleDustSprite, g_CurrentDb->ot, 12, g_BattlePrim);
    if (g_BattlePaused == 0) {
        if (slot->frame++ >= 7) {
            slot->id = -1;
        }
    }
}

// Dust at the actor's feet, one and the other in turn. BUG: goes on while the battle is paused.
static void BattleEffectDustClouds(void) {
    BattleSparkleSlot* cloud;
    BattleSparkleSlot* slot;
    s32 actor;
    u16 bone;

    slot = &g_BattleDetachedSlots[g_BattleDetachedCursor].sparkle;
    actor = slot->id;
    bone = (&g_BattleModels[actor].boneIndices[11])[slot->frame & 1];
    // No effect
    actor++;
    actor--;
    if (bone != 0xFF) {
        cloud = &g_BattleDetachedSlots[BattleDetachedRegister(BattleEffectSingleDustCloud)].sparkle;
        BattleGetPartPosition(actor, bone, &cloud->pos);
        cloud->pos.vy = 0;
        cloud->scaleX = slot->scaleX;
        cloud->scaleY = slot->scaleY;
    }
    slot->frame++;
    if (slot->frame == 4) {
        slot->id = -1;
    }
}

void BattleSpawnFootDust(s32 actor) {
    BattleSparkleSlot* slot;

    slot = &g_BattleDetachedSlots[BattleDetachedRegister(BattleEffectDustClouds)].sparkle;
    slot->id = actor;
    slot->scaleX = slot->scaleY = g_BattleModels[actor].scale;
}

void BattleSpawnSparkleEffect(SVECTOR* pos, s16 scaleX, s16 scaleY) {
    BattleSparkleSlot* slot;

    slot = &g_BattleDetachedSlots[BattleDetachedRegister(BattleSparkleTick)].sparkle;
    slot->pos = *pos;
    slot->scaleX = scaleX;
    slot->scaleY = scaleY;
}

static void BattleDelayedRotatedSpawnTick(void) {
    BattleSparkleSlot* sparkle;
    BattleSparkleSlot* slot;

    slot = &g_BattleDetachedSlots[g_BattleDetachedCursor].sparkle;
    if (g_BattlePaused == 0) {
        slot->delay--;
        if (slot->delay == -1) {
            sparkle = &g_BattleDetachedSlots[BattleDetachedRegister(BattleSparkleTick)].sparkle;
            RotMatrixYXZ(&g_BattleModels[slot->actor].rootRot, (MATRIX*)getScratchAddr(2));
            ApplyMatrixSV((MATRIX*)getScratchAddr(2), &slot->pos, (SVECTOR*)getScratchAddr(0));
            sparkle->pos.vx = g_BattleModels[slot->actor].rootTrans.vx + ((SVECTOR*)getScratchAddr(0))->vx;
            sparkle->pos.vy = g_BattleModels[slot->actor].rootTrans.vy + ((SVECTOR*)getScratchAddr(0))->vy;
            sparkle->pos.vz = g_BattleModels[slot->actor].rootTrans.vz + ((SVECTOR*)getScratchAddr(0))->vz;
            sparkle->scaleX = slot->scaleX;
            sparkle->scaleY = slot->scaleY;
            slot->id = -1;
        }
    }
}

// `pos` is relative to the actor.
void BattleSpawnDelayedSparkle(s32 actor, SVECTOR* pos, s32 delay, s32 scaleX, s16 scaleY) {
    BattleSparkleSlot* slot = &g_BattleDetachedSlots[BattleDetachedRegister(BattleDelayedRotatedSpawnTick)].sparkle;

    slot->actor = actor;
    slot->pos = *pos;
    slot->delay = delay;
    slot->scaleX = scaleX;
    slot->scaleY = scaleY;
}

void BattleComputeRelativeMatrix(MATRIX* view, MATRIX* m, MATRIX* out) {
    out->t[0] = m->t[0] - view->t[0];
    out->t[1] = m->t[1] - view->t[1];
    out->t[2] = m->t[2] - view->t[2];
    TransposeMatrix(view, out);
    ApplyMatrixLV(out, (VECTOR*)out->t, (VECTOR*)out->t);
    MulMatrix(out, m);
}

MATRIX* BattleSetMatrixPosition(SVECTOR* pos, s32 depthBias, MATRIX* m) {
    VECTOR normal;
    s32 flag;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(pos, (VECTOR*)m->t, &flag);
    if (depthBias != 0) {
        VectorNormal((VECTOR*)m->t, &normal);
        m->t[0] = ((depthBias * normal.vx) >> 12) + m->t[0];
        m->t[1] = ((depthBias * normal.vy) >> 12) + m->t[1];
        m->t[2] = ((depthBias * normal.vz) >> 12) + m->t[2];
    }
    return m;
}

MATRIX* BattleSetBillboardMatrix(SVECTOR* pos, s32 scale, s32 depthBias) {
    VECTOR normal;
    s32 flag;

    g_BattleBillboardMatrix.m[0][0] = g_BattleBillboardMatrix.m[1][1] = g_BattleBillboardMatrix.m[2][2] = scale;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(pos, (VECTOR*)g_BattleBillboardMatrix.t, &flag);
    if (depthBias != 0) {
        VectorNormal((VECTOR*)g_BattleBillboardMatrix.t, &normal);
        g_BattleBillboardMatrix.t[0] = ((depthBias * normal.vx) >> 12) + g_BattleBillboardMatrix.t[0];
        g_BattleBillboardMatrix.t[1] = ((depthBias * normal.vy) >> 12) + g_BattleBillboardMatrix.t[1];
        g_BattleBillboardMatrix.t[2] = ((depthBias * normal.vz) >> 12) + g_BattleBillboardMatrix.t[2];
    }
    SetRotMatrix(&g_BattleBillboardMatrix);
    SetTransMatrix(&g_BattleBillboardMatrix);
    return &g_BattleBillboardMatrix;
}

void BattleAddDrawModePrim(OT_TYPE* ot, u16 tpage) {
    DR_MODE* dr_mode;

    dr_mode = g_BattlePrim;
    SetDrawMode(dr_mode, 0, 1, tpage, NULL);
    AddPrim(ot, (void*)dr_mode);
    g_BattlePrim = dr_mode + 1;
}

// Makes a matrix with the z axis along `dir`, the x axis level and the y axis pointing down.
void BattleMatrixFromDirection(SVECTOR* dir, MATRIX* m) {
    VECTOR x;
    VECTOR y = {0, -FP12_ONE, 0}; // overwritten before it is read
    VECTOR z;

    z.vx = dir->vx;
    z.vy = dir->vy;
    z.vz = dir->vz;
    VectorNormal(&z, &z);
    x.vx = z.vz;
    x.vy = 0;
    x.vz = -z.vx;
    VectorNormal(&x, &x);
    OuterProduct12(&z, &x, &y);
    VectorNormal(&y, &y);
    m->m[0][0] = x.vx;
    m->m[1][0] = x.vy;
    m->m[2][0] = x.vz;
    m->m[0][1] = y.vx;
    m->m[1][1] = y.vy;
    m->m[2][1] = y.vz;
    m->m[0][2] = z.vx;
    m->m[1][2] = z.vy;
    m->m[2][2] = z.vz;
}

// Turns a matrix in view space about its y axis until it faces the screen. Its scale is lost.
void BattleMatrixBillboardY(MATRIX* m) {
    VECTOR x;
    VECTOR y;
    VECTOR z;

    y.vx = m->m[0][1];
    y.vy = m->m[1][1];
    y.vz = m->m[2][1];
    VectorNormal(&y, &y);
    m->m[0][1] = y.vx;
    m->m[1][1] = y.vy;
    m->m[2][1] = y.vz;
    x.vx = y.vy;
    x.vy = -y.vx;
    x.vz = 0;
    VectorNormal(&x, &x);
    m->m[0][0] = x.vx;
    m->m[1][0] = x.vy;
    m->m[2][0] = x.vz;
    OuterProduct12(&x, &y, &z);
    VectorNormal(&z, &z);
    m->m[0][2] = z.vx;
    m->m[1][2] = z.vy;
    m->m[2][2] = z.vz;
}
