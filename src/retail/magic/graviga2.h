#ifndef MAGIC_GRAVIGA2_H
#define MAGIC_GRAVIGA2_H

#include "effect.h"

s32 g_MagicTargets;
SVECTOR g_MagicCenter; // above that of the targets

void* MagicAddDarkModel(ModelRenderDesc* desc, OT_TYPE* ot, s32 otLen, void* prim);
void MagicUpdateAttack(void);

// Models, sprites and animation frames
extern ModelRenderDesc g_MagicTunnel;
extern BattleSpriteDesc g_MagicSpark;
extern ModelRenderDesc g_MagicSphere;
extern SpriteRenderDesc g_MagicLightning;
extern ModelRenderDesc g_MagicShockwave;

// Positions and transforms
extern SVECTOR g_MagicTunnelRotation;
extern CVECTOR g_MagicSparkColor;
extern VECTOR g_MagicLightningScale;
extern VECTOR g_MagicLightningTurned; // by half a circle

// Scene state and timing
s32 g_MagicLightningFrames[1537]; // the frameCount of its animation
s32 g_MagicDepth;             // brings the sphere forward by its radius

#endif
