#ifndef RETAIL_MAGIC_HIT_DRAW_H
#define RETAIL_MAGIC_HIT_DRAW_H

#include <libgte.h>

MATRIX g_MagicBurstBasis; // turned to the line of fire

// The drawing tasks of the shared units, mostly what is seen as an attack hits. An effect which draws one of them in
// its own way declares that in its own header.
void MagicDrawBattleImpact(void);
void MagicDrawBlast(void);
void MagicDrawBurst(void);
void MagicDrawDebris(void);
void MagicDrawDrift(void);
void MagicDrawFlare(void);
void MagicDrawPlume(void);
void MagicDrawPulse(void);
void MagicDrawSequence(void);
void MagicDrawShard(void);
void MagicDrawShockwave(void);

#endif
