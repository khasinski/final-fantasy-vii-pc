#ifndef RETAIL_MAGIC_QUASAR_H
#define RETAIL_MAGIC_QUASAR_H

#include "effect.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of a bolt: its rotation
    s16 step;         // of a bolt: position in its order of pictures
    s16 kind;         // of a bolt: 1 is the thin one; of a rock: its model
    s16 scale;
    s16 pad1A[3];
} HOST_SLOT MagicQuasarEffect;

extern MagicQuasarEffect g_BattleEffectSlots[];
MATRIX g_MagicDirection; // from the orb to the middle of the targets
s16 g_MagicDistance;

void MagicDrawBolt(void);
void MagicDrawStorm(void);
void MagicDrawBall(void);
void MagicDrawRock(void);

// Models, sprites and animation frames
extern SpriteAnim g_MagicBoltFrames;
extern SpriteAnim g_MagicThinBoltFrames;
extern SpriteRenderDesc g_MagicBolt;
extern SpriteRenderDesc g_MagicBall;
extern ModelRenderDesc g_MagicRing;
extern ModelRenderDesc g_MagicRock;
extern s32* g_MagicRockModels[6];

// Positions and transforms
extern VECTOR g_MagicBoltScale;
VECTOR g_MagicRingScale;
VECTOR g_MagicRockScale;

// Scene state and timing
extern u16* g_MagicBoltOrder[2];

#endif
