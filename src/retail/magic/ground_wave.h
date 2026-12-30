#ifndef MAGIC_GROUND_WAVE_H
#define MAGIC_GROUND_WAVE_H

#include "effect.h"
#include "render_target.h"

// The ground under a scene, which kujata_ground_wave.c copies as a texture: for the wave of kujata, the pits of alex
// and antlion, the portal of knights, and for tupon and vahamut2
MATRIX g_MagicPlace;       // of the scene
extern SVECTOR g_MagicPlaceAngle; // only vy, half a circle or 0
extern MATRIX g_MagicWaveBaseMat; // a view of the ground from above
extern MATRIX g_MagicWaveMat;     // the stage in it: turned and moved so that the scene is in the middle
extern RECT g_MagicWaveRect;      // the texture

#endif
