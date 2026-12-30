#ifndef MAGIC_GAISEI_H
#define MAGIC_GAISEI_H

#include "effect.h"

VECTOR g_MagicPagePos;

void MagicCopyGround(RECT* source, RECT* area);

// The two kinds of puff: a flame and smoke
extern SpriteAnim g_GaiseiFlameAnim;
extern SpriteAnim g_GaiseiSmokeAnim;
#ifdef RETAIL_JP
extern SpriteAnimPair g_MagicSmokeAnims;
#else
extern SpriteAnim* g_MagicSmokeAnims[2];
#endif

// Scene state and timing
s16 g_MagicTargets;
s16 g_MagicNearestVertices[NUM_BATTLE_ACTOR];
s16 g_MagicFlashLevel;
extern u16 g_MagicPicturePixels[2];

// Positions and transforms
SVECTOR g_MagicCenter;
SVECTOR g_MagicRestPositions[NUM_BATTLE_ACTOR];
SVECTOR g_MagicBlastAngles;
extern SVECTOR g_MagicGlowAngles;
VECTOR g_MagicGroundScale;
extern SVECTOR g_MagicGroundAngles;
extern s32 g_MagicGroundModel[];
#undef g_MagicGroundVertices
#define g_MagicGroundVertices ((SVECTOR*)(g_MagicGroundModel + 1)) // those in the model
extern s32 g_MagicGroundFromModel[];
#undef g_MagicGroundFrom
#define g_MagicGroundFrom ((SVECTOR*)(g_MagicGroundFromModel + 1)) // those in the model
extern s32 g_MagicGroundToModel[];
#undef g_MagicGroundTo
#define g_MagicGroundTo ((SVECTOR*)(g_MagicGroundToModel + 1)) // those in the model

// Models, sprites and animation frames
extern s32 g_MagicGroundModel[]; // its shape moves from g_MagicGroundFrom to g_MagicGroundTo
SpriteRenderDesc g_MagicSmoke;
extern ModelRenderDesc g_MagicBlast;
extern ModelRenderDesc g_MagicGlow;
extern ModelRenderDesc g_MagicGround;

// Drawing buffers and scratchpad pointers
extern RECT g_MagicPageArea;
extern RECT g_MagicPageSource;
RECT g_MagicPicture;

#endif
