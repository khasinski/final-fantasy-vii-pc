#ifndef RETAIL_MAGIC_MIZUFUKI_H
#define RETAIL_MAGIC_MIZUFUKI_H

#include "effect.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 angle;
    s16 radius;
    s16 unused; // set, but nothing reads it
    s16 type;   // or the place of a sprite in the jet, which gives its size
    s16 target; // of a sprite in the jet: its number in the frame
    s16 pad1E;
} HOST_SLOT MagicWaterEffect;

#define SPRAY_COUNT 10
#define SPRAY_FRAMES 10
#define FOAM_FRAMES 16
#define DROP_FRAMES 20
#define FOUNTAIN_FRAMES 45
#define JET_FRAMES 70
#define JET_SPRITE_FRAMES 20 // at most
#define JET_SPRITES 8        // a frame
#define JET_SPAWN_FRAMES 5

extern MagicWaterEffect g_BattleEffectSlots[];
extern MagicWaterEffect g_BattleDetachedSlots[];

void MagicDrawSplash(void);

// Models, sprites and animation frames
extern SpriteRenderDesc g_MagicStream;
extern SpriteRenderDesc g_MagicFoam;
extern SpriteAnim* g_MagicFoamAnims[2];
extern SpriteRenderDesc g_MagicDrop;
extern ModelRenderDesc g_MagicFountain;
extern SpriteRenderDesc g_MagicJet;

// Scene state and timing
s32 g_MagicStreamFrames;
extern s16 g_MagicFountainLevel;
s16 g_MagicTarget;

// Positions and transforms
extern VECTOR g_MagicFountainScale;

#endif
