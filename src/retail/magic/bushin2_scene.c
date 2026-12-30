//! PSYQ=3.3 CC1=2.6.3
#include "bushin2.h"

#define STREAK_FRAMES 12
#define TUNNEL_FRAMES 85
#define TUNNEL_DEPTH 14000 // where the streaks start
#define ORB_FRAMES 40

extern ModelRenderDesc g_MagicStreakModel;
extern VECTOR g_MagicStreakScale;
extern s16 g_MagicTunnelLevel; // brightness, up to 16
extern SpriteRenderDesc g_MagicTunnel;
extern ModelRenderDesc g_MagicOrb;
extern s32 g_MagicOrbStep; // only counted

// The first release lets the streaks come down from above instead of moving the centre of the projection
#ifdef RETAIL_JP
#define STREAK_Y -1000
#else
#define STREAK_Y 0
#endif

// Draws the streak of light g_MagicDropIndex, which flies along the tunnel towards the camera.
void MagicDrawDrop(void) {
    MATRIX matrix;
    MATRIX facing;
    SVECTOR rotation;
#ifndef RETAIL_JP
    s32 offsetX;
    s32 offsetY;
#endif
    MagicDrop* drop = &g_MagicDrops[g_MagicDropIndex];

#ifndef RETAIL_JP
    ReadGeomOffset(&offsetX, &offsetY);
    SetGeomOffset(160, 90);
#endif
    BattleMatrixFromDirection(&drop->velocity, &facing);
    rotation.vx = -0x400;
    rotation.vy = drop->angle + 0x400;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    MulMatrix0(&facing, &matrix, &matrix);
    g_MagicStreakScale.vy = drop->length;
    ScaleMatrix(&matrix, &g_MagicStreakScale);
    matrix.t[0] = drop->pos.vx;
    matrix.t[1] = drop->pos.vy;
    matrix.t[2] = drop->pos.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicStreakModel, g_CurrentDb->otStage, 1, g_MagicPrimBuffer);
#ifndef RETAIL_JP
    SetGeomOffset(offsetX, offsetY);
#endif
    if (!g_BattlePaused) {
#ifdef RETAIL_JP
        drop->pos.vy += drop->velocity.vy;
#endif
        drop->pos.vz += drop->velocity.vz;
        if (++drop->frame == STREAK_FRAMES) {
            drop->startFrame = EFFECT_DONE;
        }
    }
}

// The same picture twice, turning against each other behind everything, with more and more streaks in front.
void MagicDrawTunnel(void) {
    MATRIX unused; // the original reserves this space
    SVECTOR rotation = {0, 0, 0, 0};
    Bushin2Effect* effect = CURRENT_EFFECT;
    MagicDrop* drop;
    s16 count;
    s32 i;
    s32 angle;
    s32 radius;

    rotation.vz = -effect->frame * 0x20;
    MagicSetSceneMatrix(&effect->pos, &rotation, 0x4000);
    g_MagicTunnel.color.r = g_MagicTunnel.color.g = g_MagicTunnel.color.b = g_MagicTunnelLevel * 8;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicTunnel, g_CurrentDb->otStage, 1, g_MagicPrimBuffer);
    rotation.vz = effect->frame * 0x20;
    MagicSetSceneMatrix(&effect->pos, &rotation, 0x3000);
    g_MagicTunnel.color.r = g_MagicTunnel.color.g = g_MagicTunnel.color.b = g_MagicTunnelLevel * 8;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicTunnel, g_CurrentDb->otStage, 1, g_MagicPrimBuffer);
    if (g_BattlePaused) {
        return;
    }
    count = 8 - ((rsin(effect->frame * 14 + 0x400) * 8) >> 12);
    for (i = 0; i < count; i++) {
        drop = &g_MagicDrops[MagicAddDrop()];
        drop->pos.vx = 0;
        drop->pos.vy = STREAK_Y;
        drop->pos.vz = TUNNEL_DEPTH;
        drop->velocity.vz = -1200;
#ifdef RETAIL_JP
        drop->velocity.vy = 80;
#endif
        drop->length = effect->frame * 120 + 0x800;
        angle = rand() % 4096;
        drop->angle = angle;
        radius = rand() % 500 + 500;
        drop->pos.vx += (rcos(angle) * radius) >> 12;
        drop->pos.vy += (rsin(angle) * radius) >> 12;
    }
    if (effect->frame < 16) {
        g_MagicTunnelLevel++;
    }
    if (++effect->frame == TUNNEL_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

// Shrinks onto the raised sword and sends out rays, then shrinks away.
void MagicDrawOrb(void) {
    MATRIX local; // unused, like `view`: left over, MagicDrawBushinBeam in bushin2_rings.c has them for its model
    MATRIX view;
    SVECTOR pos;
    Bushin2Effect* effect = CURRENT_EFFECT;
    Bushin2Effect* ray;

    BattleGetPartPosition(g_MagicCaster, g_BattleModels[g_MagicCaster].boneIndices[PART_HAND], &pos);
    pos.vy -= 700;
    BattleSetBillboardMatrix(&pos, effect->scale, 200);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicOrb, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (g_BattlePaused) {
        return;
    }
    if (effect->frame < 10) {
        effect->scale = effect->scale * 192 / 256;
        g_MagicOrbStep++;
    } else if (effect->frame < 28) {
        ray = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBushinRayA)];
        ray->pos.vx = pos.vx;
        ray->pos.vy = pos.vy;
        ray->pos.vz = pos.vz;
        ray->duration = rand() % 4096;
    }
    if (effect->frame >= 32) {
        effect->scale = effect->scale * 224 / 256;
    }
    if (++effect->frame == ORB_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}
