#ifndef RETAIL_MAGIC_KNIGHTS_TUNNEL_H
#define RETAIL_MAGIC_KNIGHTS_TUNNEL_H

#include "knights.h"
#include "sprite_tile.h"

#define TUNNEL_FACES 288

#define TUNNEL_LENGTH 2462 // of one segment

// A tunnel of textured rings that a knight attacks in.
typedef struct {
    CVECTOR color;
    SVECTOR rot;
    SVECTOR spin; // added to rot every frame
    VECTOR scale;
    s16 fadeIn;
    s16 hold;
    s16 fadeOut;
    s16 speed;
    s16 startZ;
    s16 segments;
    s16 style; // 0 to 2: g_MagicTunnelA, B, C
    s16 startScroll;
} KnightTunnel;

// A model that turns in the middle of the tunnel.
typedef struct {
    SVECTOR rot;
    SVECTOR spin;
    s16 fadeIn;
    s16 hold;
    s16 fadeOut;
    s16 model;
} KnightTunnelCore;

typedef struct {
    s16 startFrame;
    s16 frame;
    union {
        KnightTunnel* tunnel;
        SVECTOR pos;
        struct {
            s16 fadeIn;
            s16 hold;
            s16 fadeOut;
        } time;
    } u;
    s16 distance;
    s16 drift; // written only
    s16 angle;
    s16 pad12;
    KnightTunnelCore* core;
    s16 pad18[4];
} HOST_SLOT KnightTunnelEffect;

extern KnightTunnelEffect g_BattleEffectSlots[];
SVECTOR g_MagicTunnelOffsets[TUNNEL_FACES];
extern s32 g_MagicPulseSpikes[];

void MagicSpawnTunnel(KnightTunnel* tunnel);
void MagicEmitInwardRays(void);
void MagicEmitOutwardRays(void);

// Positions and transforms
extern MATRIX g_MagicTunnelPlace;

// Models, sprites and animation frames
extern ModelRenderDesc g_MagicInwardRay;
extern ModelRenderDesc g_MagicOutwardRay;
extern ModelRenderDesc g_MagicTunnelGlow;
extern ModelRenderDesc g_MagicTunnelCoreA;
extern ModelRenderDesc g_MagicTunnelCoreB;
ModelRenderDesc* g_MagicTunnelCore;
extern ModelRenderDesc g_MagicPulse;

// Drawing buffers and scratchpad pointers
extern ModelWork* g_MagicInwardRayWork;
extern ModelWork* g_MagicOutwardRayWork;
extern ScaleWork* g_MagicTunnelGlowWork;
extern ScaleWork* g_MagicTunnelCoreWork;
extern ModelWork* g_MagicPulseWork;

// Scene state and timing
extern s32 g_MagicInwardRayRest;
extern s32 g_MagicOutwardRayRest;
extern s32 g_MagicMistScroll;
extern KnightTunnel g_MagicTunnelsA[2];
extern KnightTunnel g_MagicTunnelsB[2];
extern KnightTunnel g_MagicTunnelRays;
extern KnightTunnel g_MagicTunnelMist;
extern KnightTunnel g_MagicTunnelPulse;
extern KnightTunnelCore g_MagicCorePulse;
extern KnightTunnelCore g_MagicCoreLast;

#endif
