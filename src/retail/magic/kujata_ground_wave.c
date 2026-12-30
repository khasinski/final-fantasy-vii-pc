//! PSYQ=3.3 CC1=2.6.3
#include "ground_wave.h"

// Draws the ground around the middle of the scene, which may be turned by half a circle, into g_MagicWaveRect. There
// the effect takes it as a texture.
void MagicCopyGround(void) {
    MATRIX mat;

    g_MagicWaveMat.m[0][0] = g_MagicWaveMat.m[2][2] = g_MagicPlace.m[0][0];
    if (g_MagicPlaceAngle.vy) {
        g_MagicWaveMat.t[2] = g_MagicPlace.t[2];
    } else {
        g_MagicWaveMat.t[2] = -g_MagicPlace.t[2];
    }
    CompMatrix(&g_MagicWaveBaseMat, &g_MagicWaveMat, &mat);
    MagicRenderStageToRect(&mat, &g_MagicWaveRect);
}
