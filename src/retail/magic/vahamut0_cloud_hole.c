//! PSYQ=3.3 CC1=2.6.3
#include "vahamut0.h"

extern ModelRenderDesc g_MagicHoleGlowModel;
extern MATRIX g_MagicHoleGlowMat;

// Black behind the clouds and the hole in them
void MagicDrawCloudHoleBg(void) {
    Vahamut0Effect* effect = CURRENT_EFFECT;

    AddPrim(OT_BACK, &g_MagicBgTiles[g_MagicBgFlip]);
    g_MagicBgFlip ^= 1;
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame >= 70) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Clouds in two layers, each a flat disc. They drift for 40 frames; then a hole opens in their middle: the
// deltas move the vertices outwards while the layers turn and grow.
void MagicDrawCloudHole(void) {
    Vahamut0Effect* effect = CURRENT_EFFECT;
    u32* file;
    s32 frame;
    s32 t;
    s32 x;
    s32 y;
    s32 weight;
    s32 scale;

    if (effect->frame == 0) {
        g_MagicHoleModelA.model = (s32*)FILE_PART(g_MagicHoleFile, 2);
        file = g_MagicHoleFile;
        g_MagicHoleModelB.model = (s32*)FILE_PART(file, 3);
        g_MagicHoleDeltasA = (u8*)FILE_PART(file, 5);
        g_MagicHoleDeltasB = (u8*)FILE_PART(file, 6);
    }

    frame = effect->frame;
    if (frame < 40) {
        t = (frame << 12) / 40;
        weight = 0;
        x = ((t * 40) >> 12) - 40;
        y = (-(t * 40) >> 12) - 256;
        g_MagicHoleMatA.t[0] = x;
        g_MagicHoleMatA.t[1] = y;
        g_MagicHoleMatA.t[2] = 0x1000;
        g_MagicHoleMatB.t[0] = x;
        g_MagicHoleMatB.t[1] = y;
        g_MagicHoleMatB.t[2] = 0x1000;
        scale = 0x1000;
    } else {
        frame -= 40;
        if (frame < 15) {
            if (frame == 0) {
                g_MagicHoleMatA.t[1] = g_MagicHoleMatB.t[1] = -296;
                g_MagicHoleMatA.t[0] = g_MagicHoleMatB.t[0] = 0;
                g_MagicHoleMatA.t[2] = g_MagicHoleMatB.t[2] = 0x1000;
            }
            t = (frame << 12) / 15;
            scale = ((t * 0x600) >> 12) + 0x1000;
            weight = MagicEaseCamera(t, -0x2F0);
            g_MagicHoleRotA.vx = ((weight * 0x800) >> 12) + 0x400;
            weight = MagicEaseCamera(t, -0x2F0);
            g_MagicHoleRotB.vx = ((weight * 0x600) >> 12) + 0x400;
            weight = MagicEaseCamera(t, 0x3FF);
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }

    g_MagicHoleScale->vx = g_MagicHoleScale->vy = g_MagicHoleScale->vz = scale;
    RotMatrixYXZ(&g_MagicHoleRotA, &g_MagicHoleMatA);
    ScaleMatrix(&g_MagicHoleMatA, g_MagicHoleScale);
    SetRotMatrix(&g_MagicHoleMatA);
    SetTransMatrix(&g_MagicHoleMatA);
    g_BattlePrim = MagicAddMorphedPrims(&g_MagicHoleModelA, OT_BACK, 0, g_BattlePrim, g_MagicHoleDeltasA, weight);
    g_MagicHoleScale->vx = g_MagicHoleScale->vy = g_MagicHoleScale->vz = scale;
    RotMatrixYXZ(&g_MagicHoleRotB, &g_MagicHoleMatB);
    ScaleMatrix(&g_MagicHoleMatB, g_MagicHoleScale);
    SetRotMatrix(&g_MagicHoleMatB);
    SetTransMatrix(&g_MagicHoleMatB);
    g_BattlePrim = MagicAddMorphedPrims(&g_MagicHoleModelB, OT_BACK, 0, g_BattlePrim, g_MagicHoleDeltasB, weight);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// A turning star of light in the middle of the clouds that flashes up after ten frames, before the hole opens.
void MagicDrawGleam(void) {
    Vahamut0Effect* effect = CURRENT_EFFECT;
    s32 frame;

    if (effect->frame == 0) {
        g_MagicGleamModel.model = (s32*)FILE_PART(g_MagicHoleFile, 4);
    }

    frame = effect->frame;
    if (frame < 10) {
        if (!g_BattlePaused) {
            effect->frame++;
        }
        return;
    }
    frame -= 10;
    if (frame < 5) {
        frame = (frame << 12) / 5;
        g_MagicGleamWork->scale.vx = g_MagicGleamWork->scale.vy = g_MagicGleamWork->scale.vz = (frame * 0x400) >> 12;
    } else {
        frame -= 5;
        if (frame < 5) {
            frame = (frame << 12) / 5;
            g_MagicGleamWork->scale.vx = g_MagicGleamWork->scale.vy = g_MagicGleamWork->scale.vz =
                ((FP12_ONE - frame) * 0x400) >> 12;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }

    frame = (effect->frame << 12) / 10;
    g_MagicGleamWork->rotation.vx = 0;
    g_MagicGleamWork->rotation.vy = 0;
    g_MagicGleamWork->rotation.vz = (frame * 0x600) >> 12;
    RotMatrixYXZ(&g_MagicGleamWork->rotation, &g_MagicGleamWork->matrix);
    g_MagicGleamWork->matrix.t[0] = 0;
    g_MagicGleamWork->matrix.t[1] = -296;
    g_MagicGleamWork->matrix.t[2] = 0x1000;
    ScaleMatrix(&g_MagicGleamWork->matrix, &g_MagicGleamWork->scale);
    SetRotMatrix(&g_MagicGleamWork->matrix);
    SetTransMatrix(&g_MagicGleamWork->matrix);
    g_BattlePrim = BattleModelAddPrims(&g_MagicGleamModel, &g_CurrentDb->ot[0xFFE], 0, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// A disc of light in the middle of the clouds grows until it covers the picture.
void MagicDrawHoleGlow(void) {
    Vahamut0Effect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;

    if (frame < 45) {
        s32 scale = ((MagicEaseCamera((frame << 12) / 45, -0x2F0) * 992) >> 12) + 16;
        g_MagicHoleGlowMat.m[2][2] = scale;
        g_MagicHoleGlowMat.m[1][1] = scale;
        g_MagicHoleGlowMat.m[0][0] = scale;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }

    SetRotMatrix(&g_MagicHoleGlowMat);
    SetTransMatrix(&g_MagicHoleGlowMat);
    g_BattlePrim = BattleModelAddPrims(&g_MagicHoleGlowModel, &g_CurrentDb->ot[0xFFE], 0, g_BattlePrim);

    if (!g_BattlePaused) {
        effect->frame++;
    }
}
