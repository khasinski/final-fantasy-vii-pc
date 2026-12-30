#ifndef RETAIL_MAGIC_SHOT_H
#define RETAIL_MAGIC_SHOT_H

#include "effect.h"
#include "hit_draw.h"

// A star with a lens flare that flies to the target, and the disc of light where it hits (koudan1, koudan2).

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the update: the target's place
    s16 pad14[2];
    s16 size;
    s16 picture; // of an orb: its colour; of a spark: its animation
    s16 target;
    s16 pad1E;
} HOST_SLOT MagicShotEffect;

// Frames that the shot takes to the target.
#define SHOT_FLIGHT 20
#define SHOT_FLIGHT_TRIPLE 15

extern MagicShotEffect g_BattleEffectSlots[];

void MagicDrawShot(void);
void MagicDrawOrb(void);
void MagicDrawSpark(void);

// Models, sprites and animation frames
SpriteRenderDesc g_MagicShot;
extern SpriteAnim g_MagicShotHead;
extern SpriteAnim g_MagicShotStar;
extern SpriteAnim g_MagicShotRing;
extern SpriteAnim g_MagicShotGlow;
extern SpriteAnim g_MagicShotFlare0;
extern SpriteAnim g_MagicShotFlare1;
extern SpriteAnim g_MagicShotFlare2;
extern SpriteAnim g_MagicShotFlare3;
extern SpriteAnim g_MagicShotFlare4;
extern SpriteAnim g_MagicShotFlare5;
extern SpriteAnim g_MagicShotFlare6;
extern SpriteAnim g_MagicShotFlare7;
extern SpriteAnim g_MagicShotFlare8;
extern SpriteAnim g_MagicShotFlare9;

#endif
