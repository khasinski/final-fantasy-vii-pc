#ifndef RETAIL_MAGIC_LASBOSS_H
#define RETAIL_MAGIC_LASBOSS_H

#include "play_sound.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of a bolt: its rotation; of the attack: target center (set, unused)
    s16 angle;
    s16 pad16;
    s16 scale; // of the smoke: how far it is from the axis
    s16 smokeSize;
    s16 pad1C[2];
} HOST_SLOT MagicLasbossEffect;

#define SPARK_FRAMES 10 // from where it starts to the charge

extern MagicLasbossEffect g_BattleEffectSlots[];
extern s16 g_MagicTunnelScale;
s16 g_MagicTargets;
extern s16 g_MagicCameraScript[];

void MagicDrawFlash(void);
void MagicDrawSpark(void);

// Models, sprites and animation frames
extern SpriteRenderDesc g_MagicBolt;
extern ModelRenderDesc g_MagicCharge;
SpriteRenderDesc g_MagicSmoke;
SpriteRenderDesc g_MagicDust;
extern ModelRenderDesc g_MagicStarburst;
extern ModelRenderDesc g_MagicBeam;
extern ModelRenderDesc g_MagicTunnel;

// Scene state and timing
s32 g_MagicBoltFrameCount;  // of its animation
s32 g_MagicSmokeFrameCount; // of its animation
s32 g_MagicDustFrameCount;
s16 g_MagicShake;

// Positions and transforms
extern SVECTOR g_MagicSparkVelocity;
extern VECTOR g_MagicStarburstScale;
extern VECTOR g_MagicBeamScale;
extern SVECTOR g_MagicBeamRotation;
extern SVECTOR g_MagicTunnelRotation;
SVECTOR g_MagicCenter; // of the targets: set, but nothing reads it
SVECTOR g_MagicCameraRotation;
MATRIX g_MagicCameraMatrix;

#endif
