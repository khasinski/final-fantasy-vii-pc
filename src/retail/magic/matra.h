#ifndef RETAIL_MAGIC_MATRA_H
#define RETAIL_MAGIC_MATRA_H

#include "effect.h"
#include "tube.h"
#include <inline_c.h>
#include "attack_target.h"
#include "geometry.h"

// Matra Magic: a swarm of missiles that leave one after another, spread out and home in.
#ifndef MISSILE_COUNT
#define MISSILE_COUNT 28
#define MISSILE_TRAIL 6
#define MISSILE_UNUSED 6
#endif
#define MISSILES_PER_TARGET 8

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos; // of a missile: vx is its index, vy whether its hit is heard
    s16 size;
    s16 pad0E[3];
    s16 next; // missile to launch
    s16 pad16[5];
} HOST_SLOT MagicMatraEffect;

typedef enum {
    MISSILE_FREE = -1,
    MISSILE_LAUNCH,
    MISSILE_SPREAD, // to a random side of its way, not always up
    MISSILE_AIM,
    MISSILE_HOME,
    MISSILE_HIT,
    MISSILE_FADE,
    MISSILE_END,
    MISSILE_PAUSED = 99
} MagicMissileState;

// Of the attack
enum {
    MATRA_LAUNCH,    // one missile a frame
    MATRA_NEW_ORDER, // draws lots for the order of the targets in the next round
    MATRA_END
};

typedef struct {
    s32 state;
    s32 speed; // from the hit on: the frame of the hit, not read
    s32 swing;
    s32 acceleration;
    s32 swingGrowth;
    s32 distance; // to the goal, squared
    s32 missed;   // of Reazer: frames since the bolt flew past the target
    s32 pad1C[2];
    SVECTOR pos;
    SVECTOR goal;     // pad holds the radius of the target
    SVECTOR hit;      // where it hit; before that the middle of the target
    VECTOR direction; // pad holds the phase of the swing
    VECTOR side;      // pad holds the speed of the phase
    VECTOR aim;       // pad holds how fast that slows down
    s32 reach;        // how near the goal it counts as a hit, squared
    s32 write;
    s32 read;
    SVECTOR trail[MISSILE_TRAIL]; // pad marks the points in use
    SVECTOR unused[MISSILE_UNUSED];
} MagicMissile;

extern MagicMatraEffect g_BattleEffectSlots[];
extern s32 g_MagicMissileModel[];
extern VECTOR g_MagicCasterForward; // turned like the caster, but not read
extern SpriteRenderDesc g_MagicBlast;
s32 g_MagicTargetCount;
s32 g_MagicEndFrame;
SVECTOR g_MagicOrigin;
s16 g_MagicOriginSize;
s16 g_MagicMissileSize;
s16 g_MagicHitCount; // these two are only cleared here, Reazer counts with them
s16 g_MagicMissCount;
MagicMissile g_MagicMissiles[MISSILE_COUNT];
MagicShotTarget g_MagicMatraTargets[NUM_ENEMY];
s32 g_MagicOrder[NUM_ENEMY];
s32 g_MagicOrderIndex;
s32 g_MagicPhase;

void MagicDrawBlast(void);
void MagicUpdateMissile(void);

#endif
