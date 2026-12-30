#ifndef RETAIL_MAGIC_LASBOSS2_H
#define RETAIL_MAGIC_LASBOSS2_H

#include "play_sound.h"

#define STAR_COUNT 100

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;       // of the scene: set, but nothing reads it
    SVECTOR targetPos; // of the scene: set, but nothing reads it
    s16 kind;          // of a backdrop and a glow: the picture; of a swirl: how fast it turns
    s16 pad16;
    s16 scale;
    s16 level;
    s16 pad1C[2];
} HOST_SLOT MagicSceneEffect;

extern MagicSceneEffect g_BattleEffectSlots[];

typedef struct {
    s16 active;
    s16 frame;
    SVECTOR pos;
    s16 velocityX; // like the next, only used by the first Japanese release
    s16 velocityY;
    s16 pad10[2];
} MagicStar;

MagicStar g_MagicStars[STAR_COUNT];

// Models, sprites and animation frames
extern SpriteRenderDesc g_MagicBackdrop;
extern ModelRenderDesc g_MagicBlast;
extern ModelRenderDesc g_MagicCore;
extern SpriteRenderDesc g_MagicGlow;
extern ModelRenderDesc g_MagicBubble;
ModelRenderDesc g_MagicBurst;
extern ModelRenderDesc g_MagicFlash;
extern SpriteRenderDesc g_MagicSwirl;
extern SpriteRenderDesc g_MagicSky;
extern SpriteRenderDesc g_MagicGalaxy;
extern SpriteRenderDesc g_MagicPlanet;
extern SpriteAnim* g_MagicBackdropFrames[2];
extern SpriteAnim* g_MagicGlowFrames[2];

// Positions and transforms
extern SVECTOR g_MagicBackdropRotation;
extern SVECTOR g_MagicBlastRotation;
extern SVECTOR g_MagicCoreRotation;
extern SVECTOR g_MagicGlowRotation;
extern SVECTOR g_MagicBubbleRotation;
extern SVECTOR g_MagicBurstRotation;
extern SVECTOR g_MagicFlashRotation;
extern SVECTOR g_MagicSwirlRotation;
extern SVECTOR g_MagicSkyRotation;
extern SVECTOR g_MagicGalaxyRotation;
extern SVECTOR g_MagicPlanetRotation;
extern MATRIX g_MagicStarView;

// Scene state and timing
extern s16 g_MagicBurstIndex;
extern s16 g_MagicBurstX[];
s16 g_MagicSavedFlags[NUM_BATTLE_ACTOR];
s32 g_MagicTargets;

#endif
