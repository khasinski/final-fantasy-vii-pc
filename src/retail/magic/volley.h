#ifndef RETAIL_MAGIC_VOLLEY_H
#define RETAIL_MAGIC_VOLLEY_H

#include "effect.h"

// Positions and transforms
extern SVECTOR g_MagicVolleyRotation;
extern VECTOR g_MagicVolleyScale;

// Models, sprites and animation frames
extern ModelRenderDesc g_MagicVolleyModel;
extern SpriteRenderDesc g_MagicVolleyGlow;

// Scene state and timing
extern s32 g_MagicVolleyShell[];
extern s32 g_MagicVolleyFlame[];
extern s32 g_MagicVolleyCore[];
extern s16 g_MagicVolleyFade;  // what is left of the brightness
s16 g_MagicVolleyAngle; // about the vertical axis: the way the newest piece of debris flies

#endif
