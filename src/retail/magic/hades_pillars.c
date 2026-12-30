//! PSYQ=3.3 CC1=2.6.3
#include "hades.h"

// Of the model
#define PILLAR_HEIGHT 2805
#define PILLAR_HALF_WIDTH 320 // g_MagicPillarWidths are half of the width, too

// A pillar comes out of the ground. What is still below it stays hidden.
void MagicUpdatePillar(void) {
    SVECTOR rot;
    MATRIX mat;
    VECTOR scale;
    HadesPillarEffect* slot = &CURRENT_EFFECT->pillar;
    HadesDrawCtx* ctx = SCRATCHPAD;
    s32 index = slot->index;

    rot.vx = 0;
    rot.vy = g_MagicPillarAngles[index];
    rot.vz = 0;
    RotMatrix(&rot, &mat);
    mat.t[0] = slot->pos.vx;
    mat.t[1] = slot->pos.vy;
    mat.t[2] = slot->pos.vz;
    scale.vx = scale.vz = (g_MagicPillarWidths[index] << 12) / PILLAR_HALF_WIDTH;
    scale.vy = (g_MagicPillarHeights[index] << 12) / PILLAR_HEIGHT;
    ScaleMatrix(&mat, &scale);
    CompMatrix(&g_MagicWorldMat, &mat, &mat);
    SetRotMatrix(&mat);
    SetTransMatrix(&mat);

    ctx->model = g_MagicPillarModel;
    ctx->otShift = 12;
    ctx->ot = g_CurrentDb->ot;
    ctx->prim = g_BattlePrim;
    g_BattlePrim = MagicDrawPillarModel(ctx, slot->floor);

    if (g_MagicFinished < 0) {
        slot->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (slot->frame < slot->frames) {
            slot->pos.vy += slot->rise;
            slot->rise -= slot->rise >> 3;
            if (slot->pos.vy < 0) {
                slot->pos.vy = 0;
            }
            slot->floor += slot->floorStep;
            slot->floorStep -= slot->floorStep >> 3;
            if (slot->floor > 0) {
                slot->floor = 0;
            }
        }
        slot->frame++;
    }
}

void MagicSpawnPillars(void) {
    EffectSlot* slot;
    HadesPillarEffect* pillar;
    HadesPuffsEffect* puffs;
    s32 i;
    s32 j;

    if (!g_BattlePaused) {
        slot = &CURRENT_EFFECT->base;
        for (i = 0; i < PILLAR_COUNT; i++) {
            if (slot->frame == g_MagicPillarStarts[i]) {
                pillar = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdatePillar)].pillar;
                pillar->pos.vx = g_MagicPillarX[i];
                pillar->pos.vy = g_MagicPillarDepths[i];
                pillar->pos.vz = g_MagicPillarZ[i];
                pillar->rise = -(pillar->pos.vy / 7);
                pillar->floor = -PILLAR_HEIGHT;
                pillar->floorStep = 400;
                pillar->index = i;
                pillar->frames = g_MagicPillarRiseFrames[i];
                puffs = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdatePillarPuffs)].puffs;
                puffs->pos = pillar->pos;
                puffs->pos.vy = -70;
                puffs->speed = 110;
                puffs->speedStep = -8;
                puffs->spawnCount = 2;
                puffs->pool = i + 1;
                for (j = 0; j < HADES_PUFF_COUNT; j++) {
                    g_MagicParticles->u.puffs[i + 1][j].active = 0;
                }
            }
        }
        if (slot->frame >= g_MagicPillarStarts[PILLAR_COUNT - 1]) {
            slot->startFrame = EFFECT_DONE;
        }
        slot->frame++;
    }
}
