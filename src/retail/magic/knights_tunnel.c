//! PSYQ=3.3 CC1=2.6.3
#include "knights_tunnel.h"

typedef struct {
    CVECTOR color;
    u8 pad04[8];
    MATRIX mat;
    s32 offsetX;
    s32 offsetY;
} KnightTunnelWork;

extern MovedModelRenderDesc g_MagicTunnelA;
extern MovedModelRenderDesc g_MagicTunnelB;
extern MovedModelRenderDesc g_MagicTunnelC;
extern KnightTunnelWork* g_MagicTunnelWork;

// Draws the segments one behind the other; every second one is mirrored.
void MagicDrawTunnelSegments(MATRIX* view, s32 scroll, s32 startZ, s32 segments, s32 style) {
    MATRIX m;
    MovedModelRenderDesc* desc;
    s32 i;
    s32 j;
    s32 z;
    s32 frontZ;
    s32 screen;

    switch (style) {
    case 0:
        desc = &g_MagicTunnelA;
        break;
    case 1:
        desc = &g_MagicTunnelB;
        break;
    default:
        desc = &g_MagicTunnelC;
        break;
    }
    frontZ = scroll % (TUNNEL_LENGTH * 2);
    if (frontZ < TUNNEL_LENGTH) {
        desc->base.flags &= ~MODEL_FLIP_V;
        desc->base.uvOffset &= 0xFF;
    } else {
        frontZ -= TUNNEL_LENGTH;
        desc->base.flags |= MODEL_FLIP_V;
        desc->base.uvOffset = (desc->base.uvOffset & 0xFF) | FLIP_V_OFFSET;
    }
    g_MagicTunnelPlace.t[0] = g_MagicTunnelPlace.t[1] = 0;
    g_MagicTunnelPlace.t[2] = frontZ + startZ;
    z = 0;
    screen = ReadGeomScreen();
    SetGeomScreen(0x100);
    CompMatrix(view, &g_MagicTunnelPlace, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    for (j = 0; j < TUNNEL_FACES; j++) {
        g_MagicTunnelOffsets[j].vx = g_MagicTunnelOffsets[j].vy = g_MagicTunnelOffsets[j].vz = 0;
    }
    for (i = 0; i < segments; i++) {
        if (style < 2) {
            if (g_MagicTunnelDrawn >= 2) {
                g_BattlePrim = BattleModelAddPrimsMoved(desc, &g_CurrentDb->ot[0xFFE], 0, g_BattlePrim);
            } else {
                g_MagicTunnelPrim = BattleModelAddPrimsMoved(desc, &g_CurrentDb->ot[0xFFE], 0, g_MagicTunnelPrim);
            }
        } else {
            if (g_MagicTunnelDrawn >= 2) {
                g_BattlePrim = MagicAddShiftedModel(desc, &g_CurrentDb->ot[0xFFE], 0, g_BattlePrim);
            } else {
                g_MagicTunnelPrim = MagicAddShiftedModel(desc, &g_CurrentDb->ot[0xFFE], 0, g_MagicTunnelPrim);
            }
        }
        z += TUNNEL_LENGTH;
        desc->base.flags ^= MODEL_FLIP_V;
        desc->base.uvOffset ^= FLIP_V_OFFSET;
        for (j = TUNNEL_FACES - 1; j >= 0; j--) {
            g_MagicTunnelOffsets[j].vz = z;
        }
        g_MagicTunnelDrawn++;
    }
    SetGeomScreen(screen);
}

void MagicDrawKnightTunnel(void) {
    KnightTunnelEffect* effect = CURRENT_EFFECT;
    KnightTunnel* tunnel = effect->u.tunnel;
    s32 frame;
    s32 t;

    RotMatrixYXZ(&tunnel->rot, &g_MagicTunnelWork->mat);
    ScaleMatrix(&g_MagicTunnelWork->mat, &tunnel->scale);
    frame = effect->frame;
    if (frame < tunnel->fadeIn) {
        t = (frame << 12) / tunnel->fadeIn;
        SetFarColor(0, 0, 0);
        DpqColor(&tunnel->color, 0x1000 - t, &g_MagicTunnelWork->color);
    } else if ((frame -= tunnel->fadeIn) < tunnel->hold) {
        g_MagicTunnelWork->color = tunnel->color;
    } else if ((frame -= tunnel->hold) < tunnel->fadeOut) {
        t = (frame << 12) / tunnel->fadeOut;
        SetFarColor(0, 0, 0);
        DpqColor(&tunnel->color, t, &g_MagicTunnelWork->color);
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    g_MagicTunnelWork->mat.t[0] = 0;
    g_MagicTunnelWork->mat.t[1] = 0;
    g_MagicTunnelWork->mat.t[2] = 0x100;
    SetFarColor(g_MagicTunnelWork->color.r, g_MagicTunnelWork->color.g, g_MagicTunnelWork->color.b);
    ReadGeomOffset(&g_MagicTunnelWork->offsetX, &g_MagicTunnelWork->offsetY);
    SetGeomOffset(160, 83);
    MagicDrawTunnelSegments(&g_MagicTunnelWork->mat, effect->frame * tunnel->speed + tunnel->startScroll,
                            tunnel->startZ, tunnel->segments, tunnel->style);
    SetGeomOffset(g_MagicTunnelWork->offsetX, g_MagicTunnelWork->offsetY);
    if (!g_BattlePaused) {
        tunnel->rot.vx += tunnel->spin.vx;
        tunnel->rot.vy += tunnel->spin.vy;
        tunnel->rot.vz += tunnel->spin.vz;
        effect->frame++;
    }
}

void MagicSpawnTunnel(KnightTunnel* tunnel) {
    g_BattleEffectSlots[BattleEffectRegister(MagicDrawKnightTunnel)].u.tunnel = tunnel;
}

// A ray that flies from the edge into the middle of the screen and gets shorter.
void MagicDrawInwardRay(void) {
    KnightTunnelEffect* effect = CURRENT_EFFECT;
    s32 t;
    s32 distance;

    g_MagicInwardRayWork->rotation.vx = 0;
    g_MagicInwardRayWork->rotation.vy = 0;
    g_MagicInwardRayWork->rotation.vz = effect->angle;
    RotMatrixYXZ(&g_MagicInwardRayWork->rotation, &g_MagicInwardRayWork->matrix);
    t = 0x1000 - MagicEaseCamera((effect->frame << 12) / 10, 0x4E0);
    distance = (effect->distance * t) >> 12;
    g_MagicInwardRayWork->matrix.t[0] = -((distance * rsin(effect->angle)) >> 12);
    g_MagicInwardRayWork->matrix.t[1] = ((distance * rcos(effect->angle)) >> 12) + TUNNEL_CENTER_Y;
    g_MagicInwardRayWork->matrix.t[2] = TUNNEL_CENTER_Z;
    g_MagicInwardRayWork->scale.vx = 0x20;
    g_MagicInwardRayWork->scale.vy = (t << 8) >> 12;
    g_MagicInwardRayWork->scale.vz = 0;
    ScaleMatrix(&g_MagicInwardRayWork->matrix, &g_MagicInwardRayWork->scale);
    SetRotMatrix(&g_MagicInwardRayWork->matrix);
    SetTransMatrix(&g_MagicInwardRayWork->matrix);
    g_BattlePrim = BattleModelAddPrims(&g_MagicInwardRay, &g_CurrentDb->ot[0xFFD], 0, g_BattlePrim);
    if (!g_BattlePaused) {
        if (++effect->frame >= 10) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicEmitInwardRays(void) {
    KnightTunnelEffect* effect = CURRENT_EFFECT;
    KnightTunnelEffect* ray;
    s32 frame;
    s32 rate;

    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame < 30) {
            rate = (((frame << 12) / 30) * 0x400) >> 12;
        } else if ((frame -= 30) < 56) {
            rate = 0x400;
        } else if ((frame -= 56) < 37) {
            rate = LERP(0x400, 0, (frame << 12) / 37);
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
        g_MagicInwardRayRest += rate;
        while (g_MagicInwardRayRest >= ONE_PIECE) {
            ray = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawInwardRay)];
            ray->distance = rand() % 200 + 300;
            ray->drift = -ray->distance / 10;
            ray->angle = rand() & 0xFFF;
            g_MagicInwardRayRest -= ONE_PIECE;
        }
        effect->frame++;
    }
}

// A ray that flies from the middle to the edge and gets longer.
void MagicDrawOutwardRay(void) {
    KnightTunnelEffect* effect = CURRENT_EFFECT;
    s32 t;
    s32 distance;

    g_MagicOutwardRayWork->rotation.vx = 0;
    g_MagicOutwardRayWork->rotation.vy = 0;
    g_MagicOutwardRayWork->rotation.vz = effect->angle;
    RotMatrixYXZ(&g_MagicOutwardRayWork->rotation, &g_MagicOutwardRayWork->matrix);
    t = (effect->frame << 12) / 10;
    t = MagicEaseCamera(t, -0x4E0);
    distance = (effect->distance * t) >> 12;
    g_MagicOutwardRayWork->matrix.t[0] = -((distance * rsin(effect->angle)) >> 12);
    g_MagicOutwardRayWork->matrix.t[1] = ((distance * rcos(effect->angle)) >> 12) + TUNNEL_CENTER_Y;
    g_MagicOutwardRayWork->matrix.t[2] = TUNNEL_CENTER_Z;
    g_MagicOutwardRayWork->scale.vx = 0x20;
    g_MagicOutwardRayWork->scale.vy = (t << 8) >> 12;
    g_MagicOutwardRayWork->scale.vz = 0;
    ScaleMatrix(&g_MagicOutwardRayWork->matrix, &g_MagicOutwardRayWork->scale);
    SetRotMatrix(&g_MagicOutwardRayWork->matrix);
    SetTransMatrix(&g_MagicOutwardRayWork->matrix);
    g_BattlePrim = BattleModelAddPrims(&g_MagicOutwardRay, &g_CurrentDb->ot[0xFFD], 0, g_BattlePrim);
    if (!g_BattlePaused) {
        if (++effect->frame >= 10) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicEmitOutwardRays(void) {
    KnightTunnelEffect* effect = CURRENT_EFFECT;
    KnightTunnelEffect* ray;
    s32 frame;
    s32 rate;
    s32 t;

    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame < 57) {
            t = (frame << 12) / 57;
            rate = (t * 0x300) >> 12;
        } else if ((frame -= 57) < 132) {
            rate = 0x300;
        } else if ((frame -= 132) < 15) {
            t = (frame << 12) / 15;
            rate = LERP(0x300, 0, t);
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
        g_MagicOutwardRayRest += rate;
        while (g_MagicOutwardRayRest >= ONE_PIECE) {
            ray = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawOutwardRay)];
            ray->distance = rand() % 200 + 300;
            ray->angle = rand() & 0xFFF;
            g_MagicOutwardRayRest -= ONE_PIECE;
        }
        effect->frame++;
    }
}
