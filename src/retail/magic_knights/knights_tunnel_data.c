//! PSYQ=3.3 CC1=2.6.3
// The tunnels between the attacks and the dome that breaks at the end.
#include "../magic/effect_data.h"
#include "../magic/effect_prims.h"
#include "../magic/knights.h"
#include "../magic/knights_tunnel.h"

typedef struct KnightTunnelWork KnightTunnelWork; // of knights_tunnel.c

extern s32 g_KnightsTunnelAModel[];
extern s32 g_KnightsRayModel[];
extern s32 g_KnightsTunnelGlowModel[];
extern s32 g_KnightsTunnelCoreBModel[];

MATRIX g_MagicTunnelPlace = {IDENTITY_ROTATION, {0, 0, 0}};
MovedModelRenderDesc g_MagicTunnelA = {
    {g_KnightsTunnelAModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 4096, TPAGE(0, 1, 0, 0), 0},
    g_MagicTunnelOffsets,
};
MovedModelRenderDesc g_MagicTunnelB = {
    {g_KnightsTunnelAModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 128, 4096, TPAGE(0, 1, 0, 0), 0},
    g_MagicTunnelOffsets,
};
MovedModelRenderDesc g_MagicTunnelC = {
    {g_KnightsTunnelAModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 4096, TPAGE(0, 1, 0, 0), 0},
    g_MagicTunnelOffsets,
};
KnightTunnelWork* g_MagicTunnelWork = (KnightTunnelWork*)getScratchAddr(0);
ModelRenderDesc g_MagicInwardRay = {
    g_KnightsRayModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ModelWork* g_MagicInwardRayWork = (ModelWork*)getScratchAddr(0);
s32 g_MagicInwardRayRest = 0;
ModelRenderDesc g_MagicOutwardRay = {
    g_KnightsRayModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ModelWork* g_MagicOutwardRayWork = (ModelWork*)getScratchAddr(0);
s32 g_MagicOutwardRayRest = 0;
MagicTileDesc g_MagicMistTile = {
    0, 0, 0, 0, 0, 0, TILE_SIZE(256, 256), {128, 128, 128, PRIM_SPRT}, PAGE(1, 768, 0), PALETTE(0),
};
s32 g_MagicMistScroll = 0;
ModelRenderDesc g_MagicTunnelGlow = {
    g_KnightsTunnelGlowModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ScaleWork* g_MagicTunnelGlowWork = (ScaleWork*)getScratchAddr(0);
ModelRenderDesc g_MagicTunnelCoreA = {
    g_KnightsTunnelGlowModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ModelRenderDesc g_MagicTunnelCoreB = {
    g_KnightsTunnelCoreBModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ScaleWork* g_MagicTunnelCoreWork = (ScaleWork*)getScratchAddr(0);
ModelRenderDesc g_MagicPulse = {g_MagicPulseSpikes, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelWork* g_MagicPulseWork = (ModelWork*)getScratchAddr(0);
KnightTunnel g_MagicTunnelsA[2] = {
    {{0x80, 0x40, 0x40, 0x00}, {1024, 0, 0}, {0, 0, 4}, {2048, 2048, 1024}, 84, 32, 27, 60, -TUNNEL_LENGTH, 2, 2, 0},
    {{0xFF, 0x00, 0x00, 0x00}, {1024, 0, 0}, {0, 0, 16}, {2048, 2048, 1024}, 84, 32, 27, 20, -TUNNEL_LENGTH, 2, 0,
        TUNNEL_LENGTH / 2},
};
KnightTunnel g_MagicTunnelsB[2] = {
    {{0x00, 0x00, 0xFF, 0x00}, {0, 1024, 0}, {0, 0, 4}, {2048, 2048, 1024}, 27, 78, 30, 20, -TUNNEL_LENGTH, 2, 0, 0},
    {{0x80, 0x00, 0x80, 0x00}, {0, 1024, 0}, {0, 0, 8}, {2048, 2048, 1024}, 27, 78, 30, 60, -TUNNEL_LENGTH, 2, 0,
        TUNNEL_LENGTH / 2},
};
KnightTunnel g_MagicTunnelRays = {{0x00, 0x40, 0x80, 0x00}, {0, 0, 0}, {0, 0, 4}, {2048, 2048, 2048}, 30, 56, 37, 25,
    -TUNNEL_LENGTH / 2, 2, 1, 0};
KnightTunnel g_MagicTunnelMist = {{0x00, 0x80, 0x00, 0x00}, {0, 2048, 0}, {0, 0, 4}, {2048, 2048, 2048}, 37, 34, 36, 60,
    -TUNNEL_LENGTH * 3 / 2, 2, 0, 0};
// not used
KnightTunnel g_MagicUnusedTunnel = {{0xF0, 0xF0, 0x00, 0x00}, {1024, 0, 0}, {0, 0, 8}, {2048, 2048, 2048}, 37, 71, 36,
    20, -TUNNEL_LENGTH, 2, 1, TUNNEL_LENGTH / 2};
KnightTunnel g_MagicTunnelPulse = {{0xF0, 0x80, 0x00, 0x00}, {0, 2048, 0}, {0, 0, -24}, {2048, 2048, 2048}, 36, 192, 51,
    0, -TUNNEL_LENGTH * 3 / 2, 3, 0, 0};
KnightTunnelCore g_MagicCorePulse = {{0, 0, 0}, {32, 16, 5}, 36, 254, 75, 0};
KnightTunnelCore g_MagicCoreLast = {{0, 0, 0}, {136, 68, 17}, 108, 198, 15, 1};
ScaleWork* g_MagicShardWaveWork = (ScaleWork*)getScratchAddr(192);
ScaleWork* g_MagicShardFlyWork = (ScaleWork*)getScratchAddr(192);
ModelRenderDesc g_MagicShardRender = {g_MagicShatterDomeModel, 0, 0, 0, TPAGE(0, 1, 0, 0), 0};
s32 g_MagicShardPage = 0;
TILE g_MagicShardTiles[2] = {
    {PRIM_LENGTH(3), 255, 255, 255, PRIM_TILE | PRIM_TRANS, 0, 0, VIEW_WIDTH, VIEW_HEIGHT},
    {PRIM_LENGTH(3), 255, 255, 255, PRIM_TILE | PRIM_TRANS, 0, 0, VIEW_WIDTH, VIEW_HEIGHT},
};
ModelWork* g_MagicShatterWork = (ModelWork*)getScratchAddr(0);
s32 g_MagicKnightSlot = 0;
s32 g_MagicTunnelPage = 0;
