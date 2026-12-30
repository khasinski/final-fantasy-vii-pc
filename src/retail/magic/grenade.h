#ifndef MAGIC_GRENADE_H
#define MAGIC_GRENADE_H

#include "effect.h"

// The grenade goes off: a shock wave, a dome of fire that swells and spins, a blast wave around it, splinters and
// smoke.
typedef struct {
    s16 startFrame; // of a splinter: its picture
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the dome: its angles; of smoke: its place at the edge of a dome of scale 0x1000
    u8 angleX;        // of a splinter
    u8 angleY;
    u8 angleZ;
    u8 pad17;
    s8 spinX;
    s8 spinY;
    s8 spinZ;
    u8 pad1B;
    s16 scale;
    s16 pad1E;
} HOST_SLOT MagicGrenadeEffect;

extern MagicGrenadeEffect g_BattleEffectSlots[];
s32 g_MagicTargets;

void MagicUpdateAttack(void);

// Models, sprites and animation frames
extern ModelRenderDesc g_MagicFire;
extern ModelRenderDesc g_MagicFireShade;  // a plain dome over the textured one
extern ModelRenderDesc g_MagicGroundGlow; // a flat disc
extern ModelRenderDesc g_MagicBlastWave;
extern SpriteRenderDesc g_MagicSplinter;
SpriteRenderDesc g_MagicSmoke;
extern ModelRenderDesc g_MagicShockwave;

// Positions and transforms
extern VECTOR g_MagicGroundGlowScale;
extern MATRIX g_MagicBlastWaveMatrix;
MATRIX g_MagicShockwaveMatrix;

// Scene state and timing
u8 g_MagicSmokeFrames[3028]; // the frameCount of its animation
s32 g_MagicDomeScale;

#endif
