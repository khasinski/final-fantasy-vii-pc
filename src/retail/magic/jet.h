#ifndef RETAIL_MAGIC_JET_H
#define RETAIL_MAGIC_JET_H

#include "effect.h"

#define JET_BASE_LENGTH 2800 // distance to the target at which a jet has its own size

// A jet of water or oil that hits the target.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the attack: target pos; of a jet: direction; of a drop: velocity
    s16 yaw;          // of a jet: towards the target; nothing reads it
    s16 pad16;
    s16 length;  // of a jet: its scale, 0x1000 for a target JET_BASE_LENGTH away
    s16 picture; // of a splash
    s16 target;
    s16 pad1E;
} HOST_SLOT MagicJetEffect;

extern MagicJetEffect g_BattleEffectSlots[];
extern SpriteRenderDesc g_MagicSplash;
extern SpriteAnim* g_MagicSplashFrames[];

void MagicDrawSplash(void);
void MagicDrawDrop(void);
void MagicDrawJet(void);

#endif
