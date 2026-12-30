//! PSYQ=3.3 CC1=2.6.3 COMM=true
// Lights at a unit: the barrier and Reflect shields, the pillar of light of a spell and its sparks.
#include "battle/battle_private.h"
#include <libetc.h>

s32 g_BattleBarrierModel[63] = {
    48, -32768000, 0, 0, 65036, 65036, 283, -1180113, 248, -30736398, 65529, -1179662, 65078, 2097152, 0, 2, 1572896,
    40, 809451327, 4144959, 13948116, 2621472, 24, 809451327, 13948116, 4144959, 6, 2621448, 1572880, 956301311,
    6974058, 12632256, 6974058, 2097152, 2621448, 952156352, 6974058, 16777215, 6974058, 1572880, 2097152, 952156352,
    6974058, 12632256, 6974058, 1048584, 1572904, 956301311, 12632256, 6974058, 6974058, 524288, 2621472, 952156352,
    16777215, 6974058, 6974058, 16, 2097176, 952156352, 12632256, 6974058, 6974058,
};
s32 g_BattleMBarrierModel[71]; // from the disc
s32 g_BattleReflectModel[115]; // from the disc
ModelRenderDesc g_BattleBarrierDesc = {0, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, 32, 0};
s32 g_BattleBurstModel[51] = {
    64, -18022400, 65286, -131072, 65412, -17957114, 0, -65660, 0, -17957080, 65411, -65644, 65474, -17956989, 65320,
    -65598, 65428, 3866624, 6, 524344, 48, 2068315758, -2139161008, 8421440, 3670056, 3145760, 2068315758,
    -2139161008, 8421440, 2621464, 2097168, 2068315760, -2139161008, 8421440, 3145784, 8, 2068315728, -26312640,
    8421502, 2097192, 3145784, 2068315728, -26312640, 8421502, 1048600, 2097192, 2068315728, -26181568, 8421502, 0,
    0,
};
// The last 8 words are not part of the model: they are the SpriteAnim of g_BattleSparkSprite.
s32 g_BattlePillarModel[59] = {
    64, -32899072, 65286, -131072, 65286, -32833786, 0, -65786, 0, -32833752, 65411, -65752, 65411, -32833661, 65320,
    -65661, 65320, 3866624, 6, 524344, 48, 2064121662, -2143355136, 8421376, 3670056, 3145760, 2064121662,
    -2143355136, 8421376, 2621464, 2097168, 2064121662, -2143355136, 8421376, 3145784, 8, 2064121600, -12681216,
    8421438, 2097192, 3145784, 2064121600, -12681216, 8421438, 1048600, 2097192, 2064121600, -12681216, 8421438, 0,
    0, 8227, 1, 65536, 512, -2031648, 12583040, 2013724730, 1061175360,
};
ModelRenderDesc g_BattlePillarDesc = {0, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, 32, 0};
MATRIX g_BattlePillarGrowMatrix = {
    {
        {0},
    },
    {0},
};
MATRIX* g_BattlePillarGrowViewMatrix = SCRATCH_MATRIX;
MATRIX g_BattleBurstMatrix = {
    {
        {16384},
        {0, 16384},
        {0, 0, 16384},
    },
    {0},
};
MATRIX* g_BattleBurstViewMatrix = SCRATCH_MATRIX;
MATRIX g_BattlePillarShrinkMatrix = {
    {
        {0},
    },
    {0},
};
MATRIX* g_BattlePillarShrinkViewMatrix = SCRATCH_MATRIX;
SpriteRenderDesc g_BattleSparkSprite = {(SpriteAnim*)&g_BattlePillarModel[51], {128, 128, 128, 46}, 32768, 0};
s16 g_BattleSparkPalettes[] = {
    2 * CLUT_ROW, 7 * CLUT_ROW, 9 * CLUT_ROW, 13 * CLUT_ROW, 14 * CLUT_ROW,
#ifndef FF7_RETAIL
    -1, // left behind the table by the assembler, other bytes in every release
#endif
};

// `fade`: 0 shows the model as it is, FP12_ONE makes it black, which adds nothing to the picture.
static void BattleDrawMirroredQuadrants(s32* model, s16 fade) {
    g_BattleBarrierDesc.model = model;
    g_BattleBarrierDesc.color = fade;
    SetFarColor(0, 0, 0);
    PushMatrix();
    g_BattlePrim = BattleModelAddPrims(&g_BattleBarrierDesc, g_CurrentDb->ot, 12, g_BattlePrim);
    PopMatrix();
    PushMatrix();
    g_BattleBarrierDesc.flags |= MODEL_MIRROR_X;
    g_BattlePrim = BattleModelAddPrims(&g_BattleBarrierDesc, g_CurrentDb->ot, 12, g_BattlePrim);
    PopMatrix();
    PushMatrix();
    g_BattleBarrierDesc.flags |= MODEL_MIRROR_Y;
    g_BattlePrim = BattleModelAddPrims(&g_BattleBarrierDesc, g_CurrentDb->ot, 12, g_BattlePrim);
    PopMatrix();
    g_BattleBarrierDesc.flags &= ~MODEL_MIRROR_X;
    g_BattlePrim = BattleModelAddPrims(&g_BattleBarrierDesc, g_CurrentDb->ot, 12, g_BattlePrim);
    g_BattleBarrierDesc.flags &= ~MODEL_MIRROR_Y;
}

void BattleActorFlashTick(void) {
    SVECTOR pos;
    MATRIX m;
    VECTOR scale;
    s32 frame;
    s16 fade;
    BattleActorFlashSlot* slot = &g_BattleDetachedSlots[g_BattleDetachedCursor].actorFlash;
    BattleModel* model = &g_BattleModels[slot->actor];

    RotMatrixYXZ(&model->rootRot, &m);
    scale.vx = scale.vy = scale.vz = model->scale;
    ScaleMatrix(&m, &scale);
    BattleGetPartPosition(slot->actor, model->boneIndices[0], &pos);
    pos.vx -= (rsin(model->rootRot.vy) * (model->collisionRadius + 100)) >> 12;
    pos.vz -= (rcos(model->rootRot.vy) * (model->collisionRadius + 100)) >> 12;
    m.t[0] = (pos.vx * model->scale) >> 12;
    m.t[1] = (pos.vy * model->scale) >> 12;
    m.t[2] = (pos.vz * model->scale) >> 12;
    CompMatrix(&g_BattleWorldView.m, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    frame = slot->frame;
    if (frame < 4) {
        fade = FP12_ONE - (frame << 12) / 4;
    } else if ((frame -= 4) < 8) {
        fade = 0;
    } else if ((frame -= 8) < 4) {
        fade = (frame << 12) / 4;
    } else {
        slot->id = -1;
        return;
    }
    if (g_BattlePaused == 0) {
        slot->frame++;
    }
    BattleDrawMirroredQuadrants(slot->model, fade);
}

static void BattleSpawnActorFlash(s32 actor, s32 modelIndex) {
    s32* models[] = {g_BattleBarrierModel, g_BattleMBarrierModel, g_BattleReflectModel};
    BattleActorFlashSlot* slot = &g_BattleDetachedSlots[BattleDetachedRegister(BattleActorFlashTick)].actorFlash;

    slot->actor = actor;
    slot->model = models[modelIndex];
}

void BattleTriggerBarrierFlash(s32 actor) {
    g_BattleBarrierDesc.flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
    BattleSpawnActorFlash(actor, 0);
}

void BattleTriggerMBarrierFlash(s32 actor) {
    g_BattleBarrierDesc.flags = MODEL_DEPTH_CUE | MODEL_NO_CULL | MODEL_SEMI_TRANS;
    BattleSpawnActorFlash(actor, 1);
}

void BattleTriggerReflectFlash(s32 actor) {
    g_BattleBarrierDesc.flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
    BattleSpawnActorFlash(actor, 2);
}

void BattleDrawPillar(MATRIX* m) {
    SetFarColor(0, 0, 0);
    SetRotMatrix(m);
    SetTransMatrix(m);
    g_BattlePillarDesc.flags &= ~(MODEL_MIRROR_X | MODEL_MIRROR_Z);
    g_BattlePrim = BattleModelAddPrims(&g_BattlePillarDesc, g_CurrentDb->ot, 12, g_BattlePrim);
    SetRotMatrix(m);
    g_BattlePillarDesc.flags |= MODEL_MIRROR_X;
    g_BattlePrim = BattleModelAddPrims(&g_BattlePillarDesc, g_CurrentDb->ot, 12, g_BattlePrim);
    SetRotMatrix(m);
    g_BattlePillarDesc.flags |= MODEL_MIRROR_Z;
    g_BattlePrim = BattleModelAddPrims(&g_BattlePillarDesc, g_CurrentDb->ot, 12, g_BattlePrim);
    SetRotMatrix(m);
    g_BattlePillarDesc.flags &= ~MODEL_MIRROR_X;
    g_BattlePrim = BattleModelAddPrims(&g_BattlePillarDesc, g_CurrentDb->ot, 12, g_BattlePrim);
    g_BattlePillarDesc.uvOffset = 0;
    g_BattlePillarDesc.clut = 0;
}

void BattlePillarGrowTick(void) {
    BattlePillarSlot* slot;

    slot = &g_BattleDetachedSlots[g_BattleDetachedCursor].pillar;
    g_BattlePillarGrowMatrix.m[1][1] = rsin(slot->frame << 7) + FP12_ONE;
    g_BattlePillarGrowMatrix.m[0][0] = g_BattlePillarGrowMatrix.m[2][2] = slot->frame * 1024;
    if (slot->frame < 8) {
        g_BattlePillarDesc.color = 0;
    } else {
        g_BattlePillarDesc.color = (slot->frame - 8) * 512;
    }
    g_BattlePillarGrowMatrix.t[0] = slot->pos.vx;
    g_BattlePillarGrowMatrix.t[1] = 0;
    g_BattlePillarGrowMatrix.t[2] = slot->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &g_BattlePillarGrowMatrix, g_BattlePillarGrowViewMatrix);
    g_BattlePillarDesc.model = g_BattlePillarModel;
    BattleDrawPillar(g_BattlePillarGrowViewMatrix);
    if (g_BattlePaused == 0) {
        if (++slot->frame == 16) {
            slot->id = -1;
        }
    }
}

void BattlePillarBurstTick(void) {
    BattlePillarSlot* slot = &g_BattleDetachedSlots[g_BattleDetachedCursor].pillar;

    g_BattleBurstMatrix.m[0][0] = g_BattleBurstMatrix.m[2][2] = (slot->frame * 3) << 9;
    if (slot->frame < 8) {
        g_BattleBurstMatrix.m[1][1] = (slot->frame * 3) << 10;
        g_BattlePillarDesc.color = 0;
    } else if (slot->frame < 16) {
        g_BattleBurstMatrix.m[1][1] = 0x6000;
        g_BattlePillarDesc.color = (slot->frame - 8) << 9;
    }
    g_BattleBurstMatrix.t[0] = slot->pos.vx;
    g_BattleBurstMatrix.t[1] = 0;
    g_BattleBurstMatrix.t[2] = slot->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &g_BattleBurstMatrix, g_BattleBurstViewMatrix);
    g_BattlePillarDesc.model = g_BattleBurstModel;
    BattleDrawPillar(g_BattleBurstViewMatrix);
    if (g_BattlePaused == 0) {
        if (++slot->frame == 16) {
            slot->id = -1;
        }
    }
}

void BattlePillarShrinkTick(void) {
    BattlePillarSlot* slot;

    slot = &g_BattleDetachedSlots[g_BattleDetachedCursor].pillar;
    g_BattlePillarShrinkMatrix.m[1][1] = rsin((14 - slot->frame) << 7) + FP12_ONE;
    g_BattlePillarShrinkMatrix.m[0][0] = g_BattlePillarShrinkMatrix.m[2][2] = (14 - slot->frame) * 1024;
    if (slot->frame < 8) {
        g_BattlePillarDesc.color = -(slot->frame << 12) / 8 + FP12_ONE;
    } else {
        g_BattlePillarDesc.color = (slot->frame - 8) * 512;
    }
    g_BattlePillarShrinkMatrix.t[0] = slot->pos.vx;
    g_BattlePillarShrinkMatrix.t[1] = 0;
    g_BattlePillarShrinkMatrix.t[2] = slot->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &g_BattlePillarShrinkMatrix, g_BattlePillarShrinkViewMatrix);
    g_BattlePillarDesc.model = g_BattlePillarModel;
    g_BattlePillarDesc.uvOffset = 0x80;
    g_BattlePillarDesc.clut = 2 * CLUT_ROW;
    BattleDrawPillar(g_BattlePillarShrinkViewMatrix);
    if (g_BattlePaused == 0) {
        if (++slot->frame == 16) {
            slot->id = -1;
        }
    }
}

void BattleSparkTick(void) {
    VECTOR view;
    s32 flag;
    MATRIX* m;
    BattleSparkSlot* spark;
    s32 remaining; // part of the way to the unit that is left, FP12_ONE = all of it
    s32 arc;

    spark = &g_BattleDetachedSlots[g_BattleDetachedCursor].spark;
    remaining = FP12_ONE - (spark->frame << 12) / 8;
    arc = rsin(remaining / 2);
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&spark->pos, &view, &flag);
    m = BattleSetBillboardMatrix(&spark->pos, (s16)((-(remaining * 0x500) >> 12) + 0xA00),
                                 ((0x200 - view.vz) * remaining) >> 12);
    m->t[0] += ((spark->dirX * remaining) >> 12) + ((spark->perpX * arc) >> 11);
    m->t[1] += ((spark->dirY * remaining) >> 12) + ((spark->perpY * arc) >> 11);
    SetTransMatrix(m);
    g_BattleSparkSprite.clutBias = g_BattleSparkPalettes[spark->palette];
    g_BattlePrim = BattleSpriteAnimAdd(&g_BattleSparkSprite, g_CurrentDb->ot, 12, g_BattlePrim);
    if (g_BattlePaused == 0) {
        if (++spark->frame >= 8) {
            spark->palette = -1;
        }
    }
}

void BattleSparkShowerTick(void) {
    u8 unused[0x50]; // the original reserves this much stack and never touches it
    BattlePillarSlot* slot;
    BattleSparkSlot* spark;
    s32 palette;
    s32 angle;

    slot = &g_BattleDetachedSlots[g_BattleDetachedCursor].pillar;
    if (g_BattlePaused == 0) {
        spark = &g_BattleDetachedSlots[BattleDetachedRegister(BattleSparkTick)].spark;
        // BUG: `palette` is never set, so the sum can be negative and BattleSparkTick reads in front of its table.
        spark->palette = (slot->frame + palette) % 5;
        spark->pos = slot->pos;
        angle = rand() & 0xFFF;
        spark->dirX = (u32)(rsin(angle) * 25) >> 9;
        spark->dirY = (rcos(angle) * 200) >> 12;
        spark->perpX = spark->dirY;
        spark->perpY = -spark->dirX;
        if (++slot->frame >= 23) {
            slot->id = -1;
        }
    }
}

// Starts a pillar every four frames.
void BattlePillarRepeatTick(void) {
    BattlePillarSlot* slot = &g_BattleDetachedSlots[g_BattleDetachedCursor].pillar;
    BattlePillarSlot* pillar;

    if (g_BattlePaused == 0) {
        if (!(slot->frame & 3)) {
            pillar = &g_BattleDetachedSlots[BattleDetachedRegister(slot->spawnCallback)].pillar;
            pillar->pos = slot->pos;
        }
        if (++slot->frame == 13) {
            slot->id = -1;
        }
    }
}

void BattleSpawnPillar(s32 actor, s32 pillarType) {
    BattlePillarSlot* slot = &g_BattleDetachedSlots[BattleDetachedRegister(BattlePillarRepeatTick)].pillar;
    BattlePillarSlot* sparks;

    BattleGetPartPosition(actor, g_BattleModels[actor].boneIndices[0], &slot->pos);
    switch (pillarType) {
    case PILLAR_GROW:
        slot->spawnCallback = BattlePillarGrowTick;
        return;
    case PILLAR_BURST:
        slot->spawnCallback = BattlePillarBurstTick;
        return;
    case PILLAR_SHRINK:
        slot->spawnCallback = BattlePillarShrinkTick;
        return;
    case PILLAR_SPARKS:
        slot->spawnCallback = BattlePillarGrowTick;
        sparks = &g_BattleDetachedSlots[BattleDetachedRegister(BattleSparkShowerTick)].pillar;
        sparks->pos = slot->pos;
        return;
    }
}

// BUG: it is registered as an effect, but takes the slot of a detached callback.
static void BattleQuickScreenFlashTick(void) {
    BattleSlotHeader* slot = &g_BattleDetachedSlots[g_BattleDetachedCursor].base;

    if (g_BattlePaused == 0) {
        if (slot->state == 0) {
            BattleScreenFlashIn(1);
        }
        if (slot->state == 2) {
            BattleScreenFlashOut(1);
            slot->id = -1;
        }
        slot->state++;
    }
}

// unused
static void BattleSpawnQuickScreenFlash(void) { BattleEffectRegister(BattleQuickScreenFlashTick); }
