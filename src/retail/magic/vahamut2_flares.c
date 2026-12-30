//! PSYQ=3.3 CC1=2.6.3
#include "vahamut2.h"

#define FLARE_OT_LEN 0x440

extern ModelRenderDesc g_MagicFlareInnerDesc;
extern ModelRenderDesc g_MagicFlareOuterDesc;
extern s32 g_MagicFlarePage;
extern TILE g_MagicFlareTiles[2];
extern ModelWork* g_MagicFlareWork;
extern ModelRenderDesc g_MagicShaftDesc;
extern ScaleWork* g_MagicShaftWork;
OT_TYPE g_MagicFlareOt[2][FLARE_OT_LEN];

#define DRAW_FLARE(desc, first)                                                                                        \
    g_BattlePrim = BattleModelAddPrims(&desc, &g_MagicFlareOt[g_MagicFlarePage][first], 10, g_BattlePrim)

// The sky that the ground climbs to: a flat square of light in front of the flares, which fades out.
void MagicDrawSkyPlane(void) {
    Vahamut2Effect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;

    if (frame < 15) {
        g_MagicSkyPlaneDesc.color = 0;
    } else {
        frame -= 15;
        if (frame < 30) {
            g_MagicSkyPlaneDesc.color = (frame << 12) / 30;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }

    CompMatrix(&g_MagicView, &g_MagicSkyPlaneMat, &g_MagicSkyPlaneWork->matrix);
    SetRotMatrix(&g_MagicSkyPlaneWork->matrix);
    SetTransMatrix(&g_MagicSkyPlaneWork->matrix);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicSkyPlaneDesc, &g_CurrentDb->ot[0xFFD], 0, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Two flares, long tubes of light, fly apart, mirrored: each a tube inside a translucent one. They have ordering
// tables of their own behind everything else, over a tile that covers the middle of the screen and later all of it.
void MagicDrawFlares(void) {
    Vahamut2Effect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 t;

    if (frame < 0) {
        g_MagicFlareInnerDesc.color = 0x1000;
    } else if (frame < 30) {
        t = (frame << 12) / 30;
        g_MagicFlareInnerDesc.color = 0x1000 - t;
    } else {
        frame -= 30;
        if (frame < 55) {
            g_MagicFlareInnerDesc.color = 0;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }

    frame = effect->frame;
    if (frame < 0) {
        g_MagicFlareOuterDesc.color = 0x1000;
    } else if (frame < 30) {
        t = (frame << 12) / 30;
        g_MagicFlareOuterDesc.color = 0x1000 - t;
    } else {
        g_MagicFlareOuterDesc.color = 0;
    }

    if (effect->frame == 15) {
        g_MagicFlareTiles[0].x0 = g_MagicFlareTiles[1].x0 = 0;
        g_MagicFlareTiles[0].w = g_MagicFlareTiles[1].w = VIEW_WIDTH;
    }
    effect->pos.vx = ((MagicEaseCamera((effect->frame << 12) / 85, 0x1C0) * 20400) >> 12) + 9600;
    ClearOTagR(g_MagicFlareOt[g_MagicFlarePage], FLARE_OT_LEN);
    SetFarColor(0, 0, 0);

    g_MagicFlareWork->rotation.vx = g_MagicFlareWork->rotation.vy = 0;
    g_MagicFlareWork->rotation.vz = effect->frame * 24;
    RotMatrixYXZ(&g_MagicFlareWork->rotation, &g_MagicFlareWork->matrix);
    PLACE_SCENE_MODEL(g_MagicFlareWork, effect->pos.vx, effect->pos.vy, effect->pos.vz, effect->scale);
    DRAW_FLARE(g_MagicFlareInnerDesc, 0x40);
    g_MagicFlareWork->rotation.vz = -g_MagicFlareWork->rotation.vz;
    RotMatrixYXZ(&g_MagicFlareWork->rotation, &g_MagicFlareWork->matrix);
    PLACE_SCENE_MODEL(g_MagicFlareWork, -effect->pos.vx, effect->pos.vy, effect->pos.vz, effect->scale);
    DRAW_FLARE(g_MagicFlareInnerDesc, 0x40);

    g_MagicFlareWork->rotation.vz = effect->frame * 64;
    RotMatrixYXZ(&g_MagicFlareWork->rotation, &g_MagicFlareWork->matrix);
    PLACE_SCENE_MODEL(g_MagicFlareWork, effect->pos.vx, effect->pos.vy, effect->pos.vz, 0x2000);
    DRAW_FLARE(g_MagicFlareOuterDesc, 0);
    g_MagicFlareWork->rotation.vz = -g_MagicFlareWork->rotation.vz;
    RotMatrixYXZ(&g_MagicFlareWork->rotation, &g_MagicFlareWork->matrix);
    PLACE_SCENE_MODEL(g_MagicFlareWork, -effect->pos.vx, effect->pos.vy, effect->pos.vz, 0x2000);
    DRAW_FLARE(g_MagicFlareOuterDesc, 0);

    AddPrims(&g_CurrentDb->ot[0xFFE], &g_MagicFlareOt[g_MagicFlarePage][FLARE_OT_LEN - 1],
             g_MagicFlareOt[g_MagicFlarePage]);
    AddPrim(OT_BACK, &g_MagicFlareTiles[g_MagicFlarePage]);
    g_MagicFlarePage ^= 1;
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Darkens the edges of the picture: the model subtracts. The bright middle slowly gets larger.
void MagicDrawFlareOverlay(void) {
    Vahamut2Effect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 t;

    if (frame < 10) {
        g_MagicOverlayMat.m[0][0] = g_MagicOverlayMat.m[2][1] = 0xF00;
        g_MagicOverlayMat.m[1][2] = -2000;
    } else {
        frame -= 10;
        if (frame < 90) {
            t = (frame << 12) / 90;
            g_MagicOverlayMat.m[0][0] = g_MagicOverlayMat.m[2][1] = ((t * 0x780) >> 12) + 0xF00;
            g_MagicOverlayMat.m[1][2] = -(((t * 1000) >> 12) + 2000);
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }

    SetRotMatrix(&g_MagicOverlayMat);
    SetTransMatrix(&g_MagicOverlayMat);
    BattleAddDrawModePrim((OT_TYPE*)&g_CurrentDb->otFront[1], BLEND_ADD);
    g_BattlePrim = BattleModelAddPrims(&g_MagicOverlayModel, &g_CurrentDb->otFront[1], 0, g_BattlePrim);
    BattleAddDrawModePrim((OT_TYPE*)&g_CurrentDb->otFront[1], BLEND_SUBTRACT);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// A shaft of light from the sky down to the battlefield, beside the climbing ground. Its velocity is its rotation.
void MagicDrawShaft(void) {
    Vahamut2Effect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 t;

    if (frame < 10) {
        t = (frame << 12) / 10;
        g_MagicShaftDesc.color = 0x1000 - t;
    } else {
        frame -= 10;
        if (frame < 5) {
            g_MagicShaftDesc.color = 0;
        } else {
            frame -= 5;
            if (frame < 10) {
                t = (frame << 12) / 10;
                g_MagicShaftDesc.color = t;
            } else {
                effect->startFrame = EFFECT_DONE;
                return;
            }
        }
    }
    RotMatrixYXZ(&effect->velocity, &g_MagicShaftWork->matrix);
    g_MagicShaftWork->matrix.t[0] = effect->pos.vx;
    g_MagicShaftWork->matrix.t[1] = effect->pos.vy;
    g_MagicShaftWork->matrix.t[2] = effect->pos.vz;
    g_MagicShaftWork->scale.vx = effect->scale;
    g_MagicShaftWork->scale.vy = g_MagicShaftWork->scale.vz = 0x2000;
    ScaleMatrix(&g_MagicShaftWork->matrix, &g_MagicShaftWork->scale);
    CompMatrix(&g_MagicView, &g_MagicShaftWork->matrix, &g_MagicShaftWork->matrix);
    SetRotMatrix(&g_MagicShaftWork->matrix);
    SetTransMatrix(&g_MagicShaftWork->matrix);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicShaftDesc, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame + effect->startFrame >= 70) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The shafts stand on both sides and lean outwards. The rate is in 1/256 shafts a frame.
void MagicSpawnShafts(void) {
    Vahamut2Effect* effect = CURRENT_EFFECT;
    Vahamut2Effect* child;
    s32 rate;

    if (!g_BattlePaused) {
        rate = WITH_FRACTION(96, effect->frame);
        while (rate >= ONE_PIECE) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawShaft)];
            child->startFrame = effect->frame;
            child->pos.vx = rand() % 1000 + 5000;
            child->pos.vy = -20000;
            child->pos.vz = rand() % 20000 - 10000;
            child->velocity.vx = rand() % 64 + 64;
            if (rand() & 0x1000) {
                child->pos.vx = -child->pos.vx;
                child->velocity.vx = -child->velocity.vx;
            }
            child->velocity.vy = 0x400;
            child->velocity.vz = 0;
            child->scale = rand() % 0x3000 + 0x5000;
            rate -= ONE_PIECE;
        }
        if (++effect->frame >= 30) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
