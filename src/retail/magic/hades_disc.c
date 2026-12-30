//! PSYQ=3.3 CC1=2.6.3
#include "hades.h"

#define SET_DISC_RADIUS(radius) g_MagicDiscRadius = (s16)((radius) / 3) * 2 - 100

// The disc of the scene: it spreads over the ground, the view begins to shake, and the disc turns and rises. The view
// shakes on for a while after that. The model grows from the ground up, and g_MagicDiscMat goes up with its top.
void MagicUpdateDisc(void) {
    SVECTOR rot;
    MATRIX mat;
    VECTOR scale;
    HadesDiscEffect* slot = &CURRENT_EFFECT->disc;
    HadesDrawCtx* ctx = SCRATCHPAD;
    s32 frame;
    s16 radius;

    rot.vx = 0;
    rot.vy = slot->angle + 100;
    rot.vz = 0;
    RotMatrix(&rot, &g_MagicDiscMat);
    mat = g_MagicDiscMat;
    mat.t[0] = mat.t[1] = mat.t[2] = 0;
    scale.vx = scale.vz = 0x2000;
    scale.vy = slot->height;
    ScaleMatrix(&mat, &scale);
    CompMatrix(&g_MagicWorldMat, &g_MagicDiscMat, &g_MagicDiscWorldMat);
    CompMatrix(&g_MagicWorldMat, &mat, &mat);
    SetRotMatrix(&mat);
    SetTransMatrix(&mat);

    ctx->model = g_MagicDiscModel;
    ctx->otShift = 12;
    ctx->ot = g_CurrentDb->ot;
    ctx->prim = g_BattlePrim;
    g_BattlePrim = MagicDrawDiscModel(ctx, slot->reach);

    if (!g_BattlePaused) {
        frame = slot->frame;
        if (frame < 2) {
            radius = slot->radius + slot->radiusStep;
            slot->radius = radius;
            SET_DISC_RADIUS(radius);
        } else if ((frame -= 2) < 12) {
            radius = slot->radius + slot->radiusStep;
            slot->reach += slot->reachStep;
            slot->radius = radius;
            SET_DISC_RADIUS(radius);
        } else if ((frame -= 12) < 8) {
            slot->reach = 1550;
            g_BattleWorldView.u.trans.vy = (slot->frame & 1) * 35;
            SET_DISC_RADIUS(slot->radius);
        } else if ((frame -= 8) < 32) {
            slot->angle += slot->spin;
            slot->spin -= slot->spin >> 3;
            g_MagicDiscMat.t[1] = -(frame * 12);
            slot->height += slot->heightStep;
            g_BattleWorldView.u.trans.vy = (slot->frame & 1) * 70;
        } else if ((frame -= 32) < 34) {
            g_BattleWorldView.u.trans.vy = (slot->frame & 1) * 70;
        } else if ((frame -= 34) < 99) {
            g_BattleWorldView.u.trans.vy = 0;
        } else if (g_MagicFinished < 0) {
            slot->startFrame = EFFECT_DONE;
        }
        slot->frame++;
    }
}

// The disc of the scene and the dust around it.
void MagicSpawnDisc(void) {
    EffectSlot* slot;
    HadesEffect* child;
    s32 i;

    if (!g_BattlePaused) {
        slot = &CURRENT_EFFECT->base;
        if (slot->frame == 6) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateDisc)];
            child->disc.radiusStep = 250;
            child->disc.spin = 76;
            child->disc.reachStep = 120;
            child->disc.radius = 0;
            child->disc.angle = 0;
            child->disc.height = 0;
            child->disc.reach = 0;
            child->disc.heightStep = 157;

            child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdatePuffs)];
            child->puffs.pos.vy = -110;
            child->puffs.speed = 190;
            child->puffs.speedStep = -8;
            child->puffs.pos.vz = 0;
            child->puffs.pos.vx = 0;
            child->puffs.spawnCount = 4;
            child->puffs.pool = 0;

            for (i = HADES_PUFF_COUNT - 1; i >= 0; i--) {
                g_MagicParticles->u.puffs[0][i].active = 0;
            }
            slot->startFrame = EFFECT_DONE;
        }
        slot->frame++;
    }
}
