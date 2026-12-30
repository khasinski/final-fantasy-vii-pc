#ifndef MAGIC_HAKOU_H
#define MAGIC_HAKOU_H

#include "effect.h"

// A wave of force: it flies to the target with flames on both sides and
// breaks there into streaks or puffs.
typedef struct {
    s16 startFrame; // of a spark: the frame index of its sprite
    s16 frame;
    u8 target;
    u8 caster; // of a bounce: the unit it starts from, but nothing reads that
    s16 size;
    SVECTOR pos;
    SVECTOR velocity; // or the rotation
    MATRIX* matrix;
    s32 pad1C;
} HOST_SLOT MagicWaveEffect;

typedef struct {
    s16 picture; // of a puff. A streak sets it to EFFECT_DONE at its end, but nothing reads that
    s16 size;    // of a puff. Of a streak: its frame
    SVECTOR pos;
    SVECTOR velocity;
} MagicPiece;

#define STREAK_COUNT 100
#define STREAK_FRAMES 10
#define PUFF_COUNT 50
#define PUFF_FRAMES 15
#define FLIGHT_FRAMES 8 // to the target
#define HIT_END 20      // the last frame of a flight and its hit

extern MagicWaveEffect g_BattleEffectSlots[];
extern MagicWaveEffect g_BattleDetachedSlots[];
MATRIX* g_MagicNextMatrix;
SVECTOR g_MagicBounceStart;
MagicPiece g_MagicPieces[STREAK_COUNT];
s32 g_MagicFirst; // 1: the wave leaves sparks behind and ends at the target; the later ones fade out there

void MagicDrawWave(void);
void MagicUpdateBursts(void);
void MagicDrawStreaks(void);
void MagicDrawPuffs(void);
void MagicUpdateHit(void);

// Models, sprites and animation frames
extern SpriteRenderDesc g_MagicWake;
extern SpriteRenderDesc g_MagicSpark;
extern ModelRenderDesc g_MagicWave;
SpriteRenderDesc g_MagicBurst;
extern SpriteRenderDesc g_MagicPuff;
extern SpriteRenderDesc g_MagicFlame;

// Positions and transforms
extern SVECTOR g_MagicSparkRotation;
extern VECTOR g_MagicFlameScale;
extern MATRIX* g_MagicFlameMatrix;

// Scene state and timing
u8 g_MagicFlameFrames[4384]; // the frameCount of its animation

#endif
