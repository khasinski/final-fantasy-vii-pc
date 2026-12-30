#ifndef MAGIC_KAEN2_H
#define MAGIC_KAEN2_H

#include "effect.h"
#include "targets.h"
#include "hit_draw.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the whole effect: where the target is
    s16 pad14;
    s16 picture; // of a blast: enum MagicBlastKind; of the rubble: its picture
    s16 pad18[2];
    s16 target;
    s16 caster;
} HOST_SLOT MagicFlameEffect;

#define BALL_FRAMES 8 // to the target, with a model for each
#define RUBBLE_KINDS 20

enum MagicBlastKind {
    BLAST_HIT,   // where a ball lands
    BLAST_FLAME, // rises around the target and slows down
    BLAST_MOUTH, // where a ball leaves the caster
};

extern MagicFlameEffect g_BattleEffectSlots[];
extern MagicFlameEffect g_BattleDetachedSlots[];
extern SpriteRenderDesc g_MagicBlast;
SpriteAnim* g_MagicBlastFrames[3];
extern SVECTOR g_MagicBallRotation;
VECTOR g_MagicBallScale;
extern ModelRenderDesc g_MagicBall;
extern SpriteRenderDesc g_MagicGlow;
extern s32* g_MagicBallModels[BALL_FRAMES];

#endif
