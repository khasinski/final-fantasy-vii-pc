#ifndef MAGIC_JAKI_H
#define MAGIC_JAKI_H

#include "effect.h"

#define ATTACK_FRAMES 35

extern EffectPosSlot g_BattleEffectSlots[]; // MagicUpdateTarget keeps its target in startFrame
s32 g_MagicTargets;
s32 g_MagicSparkCount;
s32 g_MagicStreakCount;

void MagicClearParticles(void);
void MagicUpdateParticles(void);
void MagicUpdateFlashes(void);

#endif
