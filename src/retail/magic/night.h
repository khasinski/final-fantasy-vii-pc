#ifndef RETAIL_MAGIC_NIGHT_H
#define RETAIL_MAGIC_NIGHT_H

#include "effect.h"
#include "attack_target.h"
#include "geometry.h"
// As in glow_quads_night.c
#define GLOW_PAD20_SIZE 68
#define GLOW_PAD_VERTICES_SIZE 80
#define GLOW_PAD_SHADED_SIZE 4
#include "glow_quads.h"
#include "trail.h"
#include "wrap_cylinder.h"

#define SOUL_COUNT 4
#define SOUL_TRAIL_LENGTH 8

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos; // pad delays a soul
    s16 angle;
    s16 spin;
    s16 width; // or the tilt of a ring, or the distance of a soul from the axis
    s16 widthGrowth;
    s16 height; // or the roll of a ring
    s16 heightGrowth;
    s16 size;     // of the attack: the radius of the target
    s16 growth;   // or the climb of a soul, or the palette of a swirl
    s16 duration; // or the number of the soul
    s16 wait;
} HOST_SLOT MagicNightEffect;

#define NIGHT_GLOW ((GlowWork*)PSX_SCRATCHPAD(0x000))

extern MagicNightEffect g_BattleEffectSlots[];
extern s32 g_MagicSoulModel[];
extern s32 g_MagicPillarModel[];
extern s32 g_MagicRingModel[];
extern SpriteRenderDesc g_MagicSoul;
extern SpriteRenderDesc g_MagicSwirl;
MagicTrail g_MagicTrails[SOUL_COUNT];
SVECTOR g_MagicTrailPoints[SOUL_COUNT][TRAIL_CAPACITY];

void MagicDrawSoul(void);
void MagicUpdateAttack(void);

#endif
