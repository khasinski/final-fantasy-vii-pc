#ifndef MAGIC_HMOON_H
#define MAGIC_HMOON_H

#include "effect.h"

// The light of the full moon: its picture swims in behind the caster and swims out again, while a ring of dust spreads
// from the caster. It sways only while it swims.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 size;  // of the dust. Of the moon and the controller: how far the moon is behind the caster for the camera
    s16 scale; // of the moon
    s16 pad18[2];
    s16 moonSpawned; // of the controller: set, but nothing reads it
    s16 pad1E;
} HOST_SLOT MagicMoonEffect;

// The renderer's variables, in the scratchpad.
typedef struct {
    s32 pad0;
    s32 p;
    s32 otz;
    s32 flag;
    SVECTOR vertices[4];
    s32 swayWidth;
    s32 swayStep;
    s32 swayAngle;
    s32 grey;
    s32 semiTrans;
} MagicMoonWork;

#define MOON_WORK ((MagicMoonWork*)PSX_SCRATCHPAD(0x000))
#define MOON_LINES 255
#define DUST_COUNT 16 // clouds in a frame

extern MagicMoonEffect g_BattleEffectSlots[];

#endif
