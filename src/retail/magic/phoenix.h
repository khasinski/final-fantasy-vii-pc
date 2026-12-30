#ifndef MAGIC_PHOENIX_H
#define MAGIC_PHOENIX_H

#include "effect.h"
// This effect continues the packets of the battle itself.
#undef g_MagicPrimBuffer
#define g_MagicPrimBuffer g_BattlePrim
#include "view.h"

// Phoenix: a golden ball falls and waves run over the ground, pillars of fire bring the bird up, sparks burst from it,
// a rainbow ring opens, and a tunnel of fire with lights in it streams through the sky over the targets.

// The slot of all tasks: models, sprites and the sequence.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of a beam and a ray: the rotation; of the tunnel: the place of the outer cylinder
    s16 scale;        // of a beam and a ray: half the width
    s16 spin;         // of these two: how far they turn in a frame
    s16 pad18[4];
} HOST_SLOT MagicPhoenixEffect;

extern MagicPhoenixEffect g_BattleEffectSlots[];
extern u32 g_MagicTextures[];
extern MATRIX g_MagicLocal; // of the scene: at the bird, turned towards the targets
extern SVECTOR g_MagicPlaceAngle;
SVECTOR g_MagicModelPos; // of the bird's model, in the scene
s32 g_MagicTargets;
extern s32 g_MagicPillarOutside[];
SpriteAnim g_MagicSparkleFrames;

void MagicDrawSparkle(void);
void MagicDrawBeam(void);
void MagicRenderGround(SVECTOR* pos, RECT* rect);
void MagicBuildGround(void);
void MagicDrawGround(void);
void MagicDrawBall(void);
void MagicDrawPillar(void);
void MagicAddEmbers(void);
void MagicAddBeams(void);
void MagicRaiseModel(void);
void MagicDrawHalo(void);
void MagicDrawBurst(void);
void MagicDrawRainbowRing(void);
void MagicAddRays(void);
void MagicDrawTunnel(void);
void MagicAddLights(void);
void MagicUpdateSequence(void);

#endif
