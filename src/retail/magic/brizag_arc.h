// The arcs of brizag and brizag2: flat bands of light around the targets, much longer than they are high
#ifndef MAGIC_BRIZAG_ARC_H
#define MAGIC_BRIZAG_ARC_H

#include "effect.h"

#define ARC_COUNT 18
#define ARC_SPAWN_FRAMES 4 // the start frames in g_MagicArcs are below this
#define ARC_PALETTES 8

// Part of an upright ring around the middle of the targets. It grows along its arc, then turns, and fades.
typedef struct {
    s16 startFrame; // in the table: when to add it
    s16 frame;
    s16 height; // of the middle of the band, above the ground negative
    s16 angle;
    s16 turn;
    s16 segments; // that are drawn
    s16 growth;
    s16 maxSegments;
    s16 segmentAngle;
    s16 duration;
    s16 fadeStart;
    s16 fadeFrames;
    s16 radius;
    s16 halfHeight;
    s16 taper; // the radius of the lower edge is smaller by this, that of the upper edge by twice as much
    s16 palette; // index of its first color
} HOST_SLOT MagicArcEffect;

// Copies one of the seven words after startFrame and frame: the original copies an arc word by word.
#define COPY_EFFECT_WORD(to, from, i) ((s32*)&(to)->height)[i] = ((s32*)&(from)->height)[i]

extern MagicArcEffect g_MagicArcs[ARC_COUNT];
extern s32 g_MagicArcColors[4 * ARC_PALETTES];

#endif
