#ifndef RETAIL_MAGIC_FLARE_SPELL_H
#define RETAIL_MAGIC_FLARE_SPELL_H

#include "effect.h"

// Flare (flea) and Super Flare (sflea).
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 frameIndex; // or the number of sparks sent out so far
    s16 angle;
    s16 phase; // of the rays: added to the angle
    s16 spin;  // or how far the burst is pulled towards the camera
    s16 size;  // or the radius of the target, for the start of the explosion twice that
    s16 growth;
    s16 pad18[4];
} HOST_SLOT MagicFlareEffect;

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 depthBias; // negative: towards the camera
    s16 size;
    s16 outward;
    s16 pad1A[3];
} HOST_SLOT MagicFlareSpark;

#define FLARE_SPARK_COUNT 18 // fly into the target
#define FLARE_BURST_COUNT 44 // fly out of it
#define FLARE_SPARK_DISTANCE 0x1450

// Frame in which the light of the explosion starts to go out
#ifndef FLARE_FADE_FRAME
#define FLARE_FADE_FRAME 16
#endif
#define FLARE_FADE_FRAMES 8 // the parts of the explosion need to go out

// Frames both attacks have in common
#define SOUND_FRAME 24
#define GLINTS_START 25
#define GLINTS_END 37
#define EXPLOSION_FRAME 44
#define BANG_FRAME 45
#define THROW_FRAME 46

#define GATHER_FRAMES 8 // a spark needs to the target
#define THROW_FRAMES 21 // and would need back out to its place, but it is gone after 15

// Sets offset to the place of a spark on the sphere around the target.
#define AIM_SPARK(pitch, yaw)                                                                                          \
    rotation.vx = pitch;                                                                                               \
    rotation.vy = yaw;                                                                                                 \
    rotation.vz = 0;                                                                                                   \
    RotMatrix(&rotation, &matrix);                                                                                     \
    offset.vx = FLARE_SPARK_DISTANCE;                                                                                  \
    offset.vy = 0;                                                                                                     \
    offset.vz = 0;                                                                                                     \
    ApplyMatrixSV(&matrix, &offset, &offset);                                                                          \
    offset.vx += effect->pos.vx;                                                                                       \
    offset.vy += effect->pos.vy;                                                                                       \
    offset.vz += effect->pos.vz

#define THROW_SPARK()                                                                                                  \
    spark->pos = effect->pos;                                                                                          \
    spark->velocity.vx = (offset.vx - effect->pos.vx) / THROW_FRAMES;                                                  \
    spark->velocity.vy = (offset.vy - effect->pos.vy) / THROW_FRAMES;                                                  \
    spark->velocity.vz = (offset.vz - effect->pos.vz) / THROW_FRAMES;                                                  \
    spark->depthBias = 0;                                                                                              \
    spark->size = rand() % 0x1C00 + 0x400;                                                                             \
    spark->outward = 1

extern MagicFlareEffect g_BattleEffectSlots[]; // a spark casts its entry
s32 g_MagicTarget;
extern s16 g_MagicSparkPitch[];
extern s16 g_MagicSparkYaw[];

void MagicDrawFlareSphere(void);
void MagicDrawFlareRing(void);
void MagicDrawFlareOuterRing(void);
void MagicDrawFlareBurst(void);
void MagicDrawFlareGlow(void);
void MagicDrawFlareGlint(void);
void MagicDrawFlareSpark(void);

#endif
