#ifndef RETAIL_MAGIC_CONFU_H
#define RETAIL_MAGIC_CONFU_H

#include "effect.h"
#include "attack_target.h"
#include "geometry.h"

// Confu: a doll hops to a single target and jumps on its head, or it only shows itself above the targets while stars
// circle over the one head or fall on the group.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 angle;
    s16 spin;
    s16 size;
    s16 blink; // in which of four frames it is brighter
    s16 gravity;
    s16 pad1E;
} HOST_SLOT MagicStarEffect;

// Stars that turn around a head, the tasks that throw out stars or dust, and the doll that does not attack.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 angle;
    s16 spin;
    s16 radius;   // of a star: its size
    s16 scale;    // of what is thrown out
    s16 distance; // of a star from the middle
    s16 descent;
    s16 pad18[4];
} HOST_SLOT MagicOrbitEffect;

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // pad holds the gravity
    s16 angle;
    s16 pad16;
    s16 radius;
    s16 descent;
    s16 state;
    s16 timer; // since the hit
} HOST_SLOT MagicHopEffect;

enum { HOP_APPEAR, HOP_DESCEND, HOP_APPROACH, HOP_ATTACK, HOP_BOUNCE, HOP_LEAVE, HOP_GONE };

#define STAR_SCALE 0xAAA
#define STAR_FALL_FRAME 17 // the doll has come down by then
#define DESCENT_FRAMES 16
#define DESCENT_SPEED 42 // the doll floats down by this in a frame, and up again if it does not attack

extern MagicStarEffect g_BattleEffectSlots[]; // the tasks with another layout cast their entry
SpriteRenderDesc g_MagicDust;
extern SpriteRenderDesc g_MagicStar;
extern SpriteRenderDesc g_MagicOrbitStar;
extern SpriteRenderDesc g_MagicFallingStar;
extern VECTOR g_MagicDollFront; // MagicBeginDoll turns it to where the caster and the doll face
s32 g_MagicTargets;
s32 g_MagicTarget;
SVECTOR g_MagicTargetHead;
SVECTOR g_MagicSwing; // how the hit makes the doll tumble, for each frame
s32 g_MagicHopSpeed;
VECTOR g_MagicHopDirection;

void MagicUpdateGroup(void);
void MagicUpdateDoll(void);
void MagicSpawnOrbit(void);
void MagicSpawnFallingStars(void);
void MagicBeginStars(void);

#endif
