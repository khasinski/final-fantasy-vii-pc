//! PSYQ=3.3 CC1=2.6.3
#include "tupon.h"

extern TuponEffect g_BattleEffectSlots[];

// A piece of the ground. uvOffset selects the part of the ground texture it shows.
void MagicDrawDebrisModel(MATRIX* mat, s32 index, u16 uvOffset) {
    g_MagicDebrisModel.model = g_MagicDebrisModels[index];
    g_MagicDebrisModel.uvOffset = uvOffset;
    SetRotMatrix(mat);
    SetTransMatrix(mat);
    g_BattlePrim = BattleModelAddPrims(&g_MagicDebrisModel, g_CurrentDb->ot, 12, g_BattlePrim);
}

// A piece of the ground that is torn up and turns as it rises, for 15 frames.
void MagicUpdateDebrisRock(void) {
    TuponEffect* effect = CURRENT_EFFECT;
    s32 scale;

    g_MagicDebrisWork->rotation.vx = effect->rotX << 4;
    g_MagicDebrisWork->rotation.vy = effect->rotY << 4;
    g_MagicDebrisWork->rotation.vz = effect->rotZ << 4;
    RotMatrixYXZ(&g_MagicDebrisWork->rotation, &g_MagicDebrisWork->matrix);
    g_MagicDebrisWork->matrix.t[0] = effect->pos.vx;
    g_MagicDebrisWork->matrix.t[1] = effect->pos.vy;
    g_MagicDebrisWork->matrix.t[2] = effect->pos.vz;
    scale = effect->scale;
    g_MagicDebrisWork->scale.vx = g_MagicDebrisWork->scale.vy = g_MagicDebrisWork->scale.vz = scale;
    ScaleMatrix(&g_MagicDebrisWork->matrix, &g_MagicDebrisWork->scale);
    CompMatrix(&g_MagicView, &g_MagicDebrisWork->matrix, &g_MagicDebrisWork->matrix);
    MagicDrawDebrisModel(&g_MagicDebrisWork->matrix, effect->startFrame, effect->uvOffset);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame >= 15) {
            effect->startFrame = EFFECT_DONE;
        } else {
            effect->pos.vy += effect->velocity.vy;
            effect->rotX += 1;
            effect->rotY += 16;
            effect->rotZ += 32;
        }
    }
}

// The whirlwind tears two pieces per frame out of the ground around it.
void MagicSpawnDebrisRocks(void) {
    TuponEffect* effect = CURRENT_EFFECT;
    TuponEffect* rock;
    s32 angle;
    s32 radius;
    s32 x;
    s32 z;
    s32 i;

    if (!g_BattlePaused) {
        for (i = 0; i < 2; i++) {
            rock = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateDebrisRock)];
            rock->startFrame = rand() % 3;
            angle = rand() & 0xFFF;
            radius = rand() % 4000 + 1000;
            x = (radius * rsin(angle)) >> 12;
            z = (radius * rcos(angle)) >> 12;
            rock->pos.vx = x;
            rock->pos.vy = 0;
            rock->pos.vz = z + SUMMON_DISTANCE;
            rock->velocity.vy = -(rand() % 200 + 400);
            *(s32*)&rock->rotX = rand() & 0xFFFFFF; // rand has 15 bits: rotZ starts at 0
            rock->scale = rand() % 384 + 128;
            rock->uvOffset = (u8)((x + 5000) / 250 + 20) | ((u8)((z + 5000) / 250 + 20) << 8);
        }
        effect->frame++;
        if (effect->frame >= 50) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The flat turning disc of the sky behind the scene while the world is upside down
void MagicDrawSkyDisc(void) {
    TuponEffect* effect = CURRENT_EFFECT;

    CompMatrix(&g_MagicView, &g_MagicSkyDiscMat, g_MagicSkyDiscWork);
    SetRotMatrix(g_MagicSkyDiscWork);
    SetTransMatrix(g_MagicSkyDiscWork);
    g_BattlePrim = BattleModelAddPrims(&g_MagicSkyDiscModel, OT_BACK, 0, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame >= 120) {
            effect->startFrame = EFFECT_DONE;
        } else {
            RotMatrixY(0x10, &g_MagicSkyDiscMat);
        }
    }
}
