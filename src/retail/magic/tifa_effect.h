#ifndef RETAIL_MAGIC_TIFA_EFFECT_H
#define RETAIL_MAGIC_TIFA_EFFECT_H

#include "effect.h"

// What MagicStartVariant sets for each attack. Only the target is read again.
typedef struct {
    s16 startFrame;
    s16 frame;
    s16 pad04[8];
    s16 target;
    s16 variant;
    s16 trail;
    s16 pad1A[3];
} TifaStartEffect;

// The updates of Beat Rush, Somersault, Waterkick and Dolphin Blow, and the short pictures of a hit
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 scale; // for the update of Dolphin Blow the size of Tifa
    s16 pad0E[3];
    s16 target;
    s16 pad16;
    s16 palette;
    s16 duration;
    s16 pad1C[2];
} TifaHitEffect;

// A model or a picture that grows and fades. Also the updates of the other three attacks
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos; // pad: the vertical scale of a ring of Final Heaven
    s16 scale;   // a length for the fall shell and the updates of Meteor Strike and Final Heaven
    s16 scaleVel;
    s16 rotY;
    s16 rotYVel; // of a damped shockwave: how slowly it stops
    s16 target;
    s16 clut;
    s16 duration;
    s16 fadeStart;
    s16 pad1C[2];
} TifaBlastEffect;

// A rock that is thrown up and falls.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos; // pad: the angle of the shadow
    s16 rotX;
    s16 velY;
    s16 rotZ;
    s16 accelY;
    s16 scale;
    s16 rotXVel;
    s16 model;
    s16 rotZVel;
    s16 duration;
    s16 fadeStart; // never read: only the shadow shrinks at the end
} TifaDebrisEffect;

// Draws a trail of three lines of points: the middle and two edges. The effect ends when no points are left,
// that of the Waterkick in frame 12 at the latest.
typedef struct {
    s16 startFrame;
    s16 frame;
    s16 pad04[10];
    s16 trail; // the first of three
    s16 duration;
    s16 pad1C[2];
} TifaTrailEffect;

// How many sparks to throw out, and how fast.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 size;
    s16 speed;
    s16 spawnFrames;
    s16 spawnCount; // in one frame
    s16 pad14[2];
    s16 duration;
    s16 sparkDuration;
    s16 pad1C[2];
} TifaSparkEffect;

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR direction; // pad: how far the ray turns when it follows its side
    SVECTOR side;
    s16 width;
    s16 widthStep;
    s16 length;
    s16 lengthStep;
    s16 duration;
    s16 follow;
} TifaRayEffect;

// The ball of light around the charging fist.
typedef struct {
    s16 startFrame;
    s16 frame;
    s16 pad04[4];
    s16 scale;
    s16 step;
    s16 angle; // of the pulse
    s16 pad12[7];
} TifaChargeOrbEffect;

// A streak that flies into the charging fist.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 len;
    s16 lenStep;
    s16 speed;
    s16 green;
    s16 pad14[2];
    s16 prevDist;
    s16 lastDist;
    s16 pad1C[2];
} TifaChargeLineEffect;

// The target while Meteodrive or Meteor Strike moves it
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 rotStep;
    s16 pad0E;
    s16 riseSpeed;
    s16 fallSpeed;
    s16 target;
    s16 pad16[5];
} TifaTargetEffect;

// The target while Final Heaven throws it up
typedef struct {
    s16 startFrame;
    s16 frame;
    s16 pad04[4];
    s16 rotXVel;
    s16 rotZVel; // after the landing it counts the frames of the shaking
    s16 velY;
    s16 accelY;
    s16 target;
    s16 pad16[5];
} TifaThrownEffect;

// The dolphin of Dolphin Blow
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 velX;
    s16 velY;
    s16 velZ;
    s16 accelY;
    s16 scale;
    s16 pad16;
    s16 rotX;
    s16 rotXVel;
    s16 duration;
    s16 fadeStart;
} TifaBlowDolphin;

// One of the two parts of its splash
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 scale;
    s16 scaleVel;
    s16 scaleY;
    s16 scaleYVel;
    s16 pad14[2];
    s16 duration;
    s16 fadeStart;
    s16 pad1C[2];
} TifaBlowSplash;

// A drop of water that rises around it
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 pad0C;
    s16 velY;
    s16 pad10;
    s16 accelY;
    s16 scale;
    s16 pad16[3];
    s16 duration;
    s16 delay; // counts as a part of the duration
} TifaBlowDrop;

// The slot of g_BattleEffectSlots, by task
typedef union {
    TifaStartEffect start;
    TifaHitEffect hit;
    TifaBlastEffect blast;
    TifaDebrisEffect rock;
    TifaTrailEffect trail;
    TifaSparkEffect sparks;
    TifaRayEffect ray;
    TifaChargeOrbEffect orb;
    TifaChargeLineEffect line;
    TifaTargetEffect target;
    TifaThrownEffect thrown;
    TifaBlowDolphin dolphin;
    TifaBlowSplash splash;
    TifaBlowDrop drop;
} HOST_SLOT TifaEffect;

extern TifaEffect g_BattleEffectSlots[];

#endif
