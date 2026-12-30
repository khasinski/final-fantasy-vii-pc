#ifndef RETAIL_MAGIC_BREATH_H
#define RETAIL_MAGIC_BREATH_H

#include "effect.h"

// A cloud, a puff of the breath, its source or the controller.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // the controller keeps the position of the target here
    s16 heading;
    s16 pad16;
    s16 speed;
    s16 shape; // picture of a puff; of a cloud 0 or 1, although two units look for 4
    s16 target;
    s16 pad1E;
} HOST_SLOT MagicBreathEffect;

extern MagicBreathEffect g_BattleEffectSlots[];
SpriteRenderDesc g_MagicCloud;
extern SpriteAnim* g_MagicCloudAnimations[];
extern SpriteRenderDesc g_MagicPuff;
extern SpriteAnim g_MagicPuffAnimation;

void MagicDrawCloud(void);
void MagicDrawPuff(void);
void MagicUpdateBreath(void);
void MagicUpdatePath(void);

#endif
