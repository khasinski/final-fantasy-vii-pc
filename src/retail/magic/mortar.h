#ifndef RETAIL_MAGIC_MORTAR_H
#define RETAIL_MAGIC_MORTAR_H

#include "effect.h"
#include "targets.h"

// A shell that is fired and explodes at the target. hakugek1 is Big Bomber of Air Buster with two shots, hakugek2 one
// shot: Seed Bullet of enemies, Throw of the Turks and the item S-mine.
//
// The task of the attack, a blast, a shard, an arc or a burst
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of a blast: its rotation, of the task of the attack: the place of the target
    s16 angle;        // of a shard and an arc
    s16 picture;      // of a shard: 0 to 5 a spark, 6 to 8 a splinter, in three sizes
    s16 width;        // of an arc
    s16 pad1A;
    s16 target; // this and the caster: of the task of the attack
    s16 caster;
} HOST_SLOT MagicMortarEffect;

extern MagicMortarEffect g_BattleEffectSlots[];

void MagicDrawBlast(void);
void MagicDrawShard(void);
void MagicDrawArc(void);
void MagicDrawBurst(void);
void MagicUpdateMortar(void);

// Models, sprites and animation frames
extern SpriteRenderDesc g_MagicBlast;
extern SpriteRenderDesc g_MagicShard;
extern SpriteAnim* g_MagicShardAnimations[3];
extern ModelRenderDesc g_MagicArc;
ModelRenderDesc g_MagicBurst;
extern s32 g_MagicBurstDomeModel[];
extern s32 g_MagicBurstRingModel[];
extern s32 g_MagicBurstDomeGlowModel[];
extern s32 g_MagicBurstGroundGlowModel[];

// Scene state and timing
s32 g_MagicBlastFrames; // the count at the head of the sprite's data

#endif
