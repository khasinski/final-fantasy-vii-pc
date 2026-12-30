#ifndef MAGIC_FULLCARE_H
#define MAGIC_FULLCARE_H

#include "effect.h"

#define COLORS 16

// Full Cure: rings of light open under the target, sparks rise from the ground, others circle
// down from above, and a pillar of light whose colours crawl narrows around it.

extern EffectPosSlot g_BattleEffectSlots[];
u16 g_MagicPalettes[COLORS][COLORS]; // the colours, moved on by one more in each

void MagicClearParticles(void);
void MagicUpdateParticles(void);

// Models, sprites and animation frames
extern ModelRenderDesc g_MagicRing;
extern BattleSpriteDesc g_MagicRisingSpark;
extern BattleSpriteDesc g_MagicCirclingSpark;
extern ModelRenderDesc g_MagicPillar;

// Positions and transforms
extern MATRIX g_MagicRingMatrix;
extern MATRIX* g_MagicRingWork;
extern MATRIX g_MagicPillarMatrix;
extern MATRIX* g_MagicPillarWork;

// Drawing buffers and scratchpad pointers
extern VectorWork* g_MagicSparkWork;
RECT g_MagicPalette;

// Scene state and timing
extern s32 g_MagicPausedFrames;

#endif
