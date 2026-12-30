#ifndef MAGIC_GRAVIGA1_H
#define MAGIC_GRAVIGA1_H

#include "effect.h"

// Demi 2: a dark ball flies to the target, where lightning flickers, sparks circle and dark streaks close in.
typedef struct {
    s16 startFrame; // of lightning or a circle: also how far ahead of the others it is
    s16 frame;
    s16 target;
    s16 caster;
    SVECTOR pos;
    SVECTOR velocity; // of a circle: its rotation; of lightning: its offset, across the view
    s16 depth;        // how far behind its place it is drawn; of a circle: its radius
    s16 size;
    u8 pad[4];
} HOST_SLOT MagicGravityEffect;

// A dark streak: it is subtracted from the scene. It grows from the start to the end, then the start catches up.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR start;
    SVECTOR end;
    SVECTOR cornerA; // the two corners behind the end, from it, in pixels: how wide the streak is
    SVECTOR cornerB;
} MagicStreak;

#define STREAK_COUNT 20

extern MagicGravityEffect g_BattleEffectSlots[];
MagicStreak g_MagicStreaks[STREAK_COUNT];

void MagicDrawStreak(MagicStreak* streak);

#endif
