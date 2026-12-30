#ifndef RETAIL_MAGIC_BOLT_H
#define RETAIL_MAGIC_BOLT_H

#include "effect.h"
#include "launch.h"

// The effect itself, and each bolt, spark, sphere and light on the ground.
typedef struct {
    s16 startFrame;
    s16 frame; // the sparks count in 1/256
    s16 target;
    s16 caster; // not read
    SVECTOR pos;
    SVECTOR rotation; // of the sphere
    s16 depthBias;
    s16 pad1A[3];
} HOST_SLOT MagicBoltEffect;

// A piece of rock that jumps up and bounces.
typedef struct {
    s16 bounces; // EFFECT_DONE at the end
    s16 frame;   // since it first hit the ground
    SVECTOR pos;
    SVECTOR velocity;
    u8 angle[4]; // 256 to a turn
    u8 spin[4];  // added to the angle, modulo 256
    s16 scale;
    s16 pad1E;
} HOST_SLOT MagicRockEffect;

extern MagicBoltEffect g_BattleEffectSlots[]; // holds rocks too
extern SpriteAnim g_MagicBoltAnim;
u8 g_MagicPages[2][HOST_PACKETS(0xE000)];
s32 g_MagicTargets;
SVECTOR g_MagicTargetCenter;
extern SpriteAnim g_MagicScreenBoltFrames;

void MagicDrawBolt(void);
void MagicDrawRock(void);
void MagicDrawBoltSpark(void);
void MagicDrawBoltSphere(void);
void MagicDrawBoltGround(void);
void MagicUpdateBolt(void);

#endif
