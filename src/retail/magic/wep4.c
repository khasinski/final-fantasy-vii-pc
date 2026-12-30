//! PSYQ=3.3 CC1=2.7.2
// Aire Tam Storm of Emerald WEAPON: dust and discharges beside it, pillars of light in front of it, then geysers and
// rocks come out of the ground around it and the targets are thrown up.
#include "wep4.h"
#include "draw_model.h"
#include "model_extent.h"
#include "effect_prims.h"
#include <inline_c.h>

SVECTOR g_MagicSavedTrans[NUM_BATTLE_ACTOR];
SVECTOR g_MagicSavedRot[NUM_BATTLE_ACTOR];
u8 g_MagicSavedFlags[NUM_BATTLE_ACTOR];
extern s32 g_MagicGeyserModel[];

// Throws a target up, turning about its centre, until it lands upside down. At the end it stands as before.
void MagicThrowTarget(void) {
    MagicEruptionEffect* effect;
    SVECTOR offset;
    SVECTOR rotated;
    SVECTOR pos;
    MATRIX matrix;
    s32 id;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    id = effect->index;
    if (effect->frame == 0) {
        g_MagicSavedTrans[id] = g_BattleModels[id].rootTrans;
        g_MagicSavedRot[id] = g_BattleModels[id].rootRot;
        g_MagicSavedFlags[id] = g_BattleModels[id].specialFlags;
        g_BattleModels[id].specialFlags |= BATTLE_MODEL_NO_SHADOW | BATTLE_MODEL_NO_CURSOR;
        MagicGetModelExtent(id, &effect->velocity.vx, &offset.vx); // neither is read
        BattleGetPartPosition(id, FIRST_BONE(id), &effect->pos);
        effect->size = rand() % 180 + 168;
        effect->speed = rand() % 208 + 150;
        effect->kind = -(rand() % 200 + 550);
        effect->change = rand() % 14 + 34;
        effect->velocity.pad = g_MagicSavedTrans[id].vy;
        effect->frame++;
        return;
    }
    effect->velocity.pad += effect->kind;
    effect->kind += effect->change;
    effect->change += effect->change >> 4;
    g_BattleModels[id].rootRot.vx += effect->size;
    g_BattleModels[id].rootRot.vz += effect->speed;
    // The root has the layout of a BattleModelSub. Reached as rootRot of the BattleModel, it gives other code.
    RotMatrixYXZ(&MODEL_ROOT(g_BattleModels[id])->rot, &matrix);
    offset.vx = effect->pos.vx - g_MagicSavedTrans[id].vx;
    offset.vy = effect->pos.vy - g_MagicSavedTrans[id].vy;
    offset.vz = effect->pos.vz - g_MagicSavedTrans[id].vz;
    ApplyMatrixSV(&matrix, &offset, &rotated);
    pos.vx = g_MagicSavedTrans[id].vx + offset.vx - rotated.vx;
    pos.vy = effect->velocity.pad + (g_MagicSavedTrans[id].vy + offset.vy - rotated.vy) - effect->pos.vy;
    pos.vz = g_MagicSavedTrans[id].vz + offset.vz - rotated.vz;
    if (effect->velocity.pad < g_MagicSavedTrans[id].vy) {
        if (effect->size != 0) {
            g_BattleModels[id].rootTrans = pos;
        }
    } else if (effect->size != 0 && effect->speed != 0) {
        g_BattleModels[id].rootTrans = g_MagicSavedTrans[id];
        g_BattleModels[id].rootTrans.vy = effect->pos.vy;
        g_BattleModels[id].rootRot.vx = 0x800;
        g_BattleModels[id].rootRot.vy = (effect->size + effect->speed) << 2;
        g_BattleModels[id].rootRot.vz = 0;
        effect->size = effect->speed = 0;
        BattleQueueTargetImpact(id);
    }
    if (effect->frame >= 30) {
        g_BattleModels[id].rootTrans = g_MagicSavedTrans[id];
        g_BattleModels[id].rootRot = g_MagicSavedRot[id];
        if (!(g_MagicSavedFlags[id] & BATTLE_MODEL_NO_SHADOW)) {
            g_BattleModels[id].specialFlags &= ~BATTLE_MODEL_NO_SHADOW;
        }
        if (!(g_MagicSavedFlags[id] & BATTLE_MODEL_NO_CURSOR)) {
            g_BattleModels[id].specialFlags &= ~BATTLE_MODEL_NO_CURSOR;
        }
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

// A rock that is thrown up, tumbles and fades. It rises ever slower, but never falls.
void MagicDrawRock(void) {
    MagicEruptionEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    MATRIX view; // unused: the view replaces the matrix in place
    VECTOR scale;

    rotation.vx = effect->velocity.vx;
    rotation.vy = 0;
    rotation.vz = effect->velocity.vz;
    PLACE_MODEL(rotation, matrix, scale, effect->pos, effect->size);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicRockModels[effect->kind], 0, 0x80, BLEND_ADD, 0);
    if (effect->frame >= effect->fadeFrame) {
        SCRATCH_MODEL->flags = MODEL_SEMI_TRANS;
        SCRATCH_MODEL->color = 0x80 - (effect->frame - effect->fadeFrame) * 21;
    }
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= effect->index) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pos.vy += effect->velocity.vy;
        effect->velocity.vy += effect->velocity.pad;
        if (effect->velocity.vy >= -49) {
            effect->velocity.vy = -50;
        } else {
            effect->velocity.pad += effect->velocity.pad >> 4;
        }
        effect->velocity.vx += effect->speed;
        effect->velocity.vz += effect->change;
        effect->frame++;
    }
}

// A high funnel that shoots up out of the ground, turns and fades.
void MagicDrawGeyser(void) {
    MagicEruptionEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;

    if (effect->index > 0) {
        if (!g_BattlePaused) {
            effect->index--;
        }
        return;
    }
    rotation.vx = 0;
    rotation.vy = effect->velocity.vx;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    scale.vx = scale.vz = effect->size;
    scale.vy = effect->kind;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicGeyserModel, MODEL_SEMI_TRANS, 0x80, BLEND_ADD, 0);
    if (effect->frame >= 12) {
        SCRATCH_MODEL->color = 0x80 - (effect->frame - 12) * 16;
    }
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 20) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->velocity.vx += effect->velocity.vy;
        effect->kind += effect->change;
        effect->change -= effect->change / 2;
        if (effect->kind < 0) {
            effect->kind = 0;
        }
        effect->frame++;
    }
}

// A pillar of light: a shaded quad from the ground up, and one that fades to black above it.
#define ADD_PILLAR(height, bright, dark)                                                                               \
    pos[0].vx = pos[2].vx = pos[4].vx = effect->pos.vx - (effect->size >> 1);                                          \
    pos[1].vx = pos[3].vx = pos[5].vx = effect->pos.vx + (effect->size >> 1);                                          \
    pos[0].vy = pos[1].vy = effect->pos.vy;                                                                            \
    pos[2].vy = pos[3].vy = 0;                                                                                         \
    pos[4].vy = pos[5].vy = effect->pos.vy - height;                                                                   \
    pos[0].vz = pos[1].vz = pos[2].vz = pos[3].vz = pos[4].vz = pos[5].vz = effect->pos.vz;                            \
    SetRotMatrix(&g_BattleWorldView.m);                                                                                \
    SetTransMatrix(&g_BattleWorldView.m);                                                                              \
    lower = g_MagicPrimBuffer;                                                                                         \
    upper = lower + 1;                                                                                                 \
    gte_ldv3(&pos[0], &pos[1], &pos[2]);                                                                               \
    gte_rtpt();                                                                                                        \
    gte_stsxy3(&lower->x0, &lower->x1, &lower->x2);                                                                    \
    gte_stszotz(&depth);                                                                                               \
    otz = depth >> 2;                                                                                                  \
    if (otz > 0) {                                                                                                     \
        gte_ldv3(&pos[3], &pos[4], &pos[5]);                                                                           \
        gte_rtpt();                                                                                                    \
        gte_stsxy3(&lower->x3, &upper->x0, &upper->x1);                                                                \
        PRIM_WORD(upper->r3) = PRIM_WORD(upper->r2) = PRIM_WORD(lower->r1) = PRIM_WORD(lower->r0) = bright;            \
        PRIM_WORD(lower->r3) = PRIM_WORD(lower->r2) = dark;                                                            \
        PRIM_WORD(upper->r1) = PRIM_WORD(upper->r0) = 0;                                                               \
        PRIM_WORD(upper->x2) = PRIM_WORD(lower->x0);                                                                   \
        PRIM_WORD(upper->x3) = PRIM_WORD(lower->x1);                                                                   \
        setlen(lower, 8);                                                                                              \
        setcode(lower, PRIM_POLY_G4 | PRIM_TRANS);                                                                     \
        addPrim(&g_CurrentDb->ot[otz], lower);                                                                               \
        setlen(upper, 8);                                                                                              \
        setcode(upper, PRIM_POLY_G4 | PRIM_TRANS);                                                                     \
        addPrim(&g_CurrentDb->ot[otz], upper);                                                                               \
        upper++;                                                                                                       \
    }                                                                                                                  \
    g_MagicPrimBuffer = upper

// The pillars get thinner at the end; the green ones also move inwards.
void MagicDrawGreenPillar(void) {
    MagicEruptionEffect* effect = CURRENT_EFFECT;
    SVECTOR pos[6];
    s32 depth;
    s32 otz;
    POLY_G4* lower;
    POLY_G4* upper;

    ADD_PILLAR(500, 0x70A060, 0x305020);
    if (effect->frame >= PILLAR_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame >= effect->kind) {
            effect->size -= effect->change;
            effect->change += effect->change >> 5;
            if (effect->size < 2) {
                effect->size = 2;
            }
            effect->pos.vx += effect->speed;
            effect->speed += effect->speed >> 5;
        }
        effect->frame++;
    }
}

static inline void ShrinkPillar(MagicEruptionEffect* effect, s32 shift) {
    if (!g_BattlePaused) {
        if (effect->frame >= effect->kind) {
            effect->size -= effect->change;
            effect->change += effect->change >> shift;
            if (effect->size < 2) {
                effect->size = 2;
            }
        }
        effect->frame++;
    }
}

void MagicDrawBluePillar(void) {
    MagicEruptionEffect* effect = CURRENT_EFFECT;
    SVECTOR pos[6];
    s32 depth;
    s32 otz;
    POLY_G4* lower;
    POLY_G4* upper;

    ADD_PILLAR(500, 0xB07070, 0x603030);
    if (effect->frame >= PILLAR_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    ShrinkPillar(effect, 5);
}

void MagicDrawWhitePillar(void) {
    MagicEruptionEffect* effect = CURRENT_EFFECT;
    SVECTOR pos[6];
    s32 depth;
    s32 otz;
    POLY_G4* lower;
    POLY_G4* upper;

    ADD_PILLAR(400, 0xB0B0B0, 0x707070);
    if (effect->frame >= WHITE_PILLAR_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    ShrinkPillar(effect, 4);
}
