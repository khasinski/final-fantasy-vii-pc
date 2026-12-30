#ifndef RETAIL_MAGIC_RENDER_TARGET_H
#define RETAIL_MAGIC_RENDER_TARGET_H

#include <common.h>
#include <libgte.h>
#include <libgpu.h>

// Draws the ground of the stage into another part of the video memory, for use as a texture.
void MagicRenderStageToRect(MATRIX* mat, RECT* rect);
// The same with the ground around the middle of the scene (kujata_ground_wave.c)
void MagicCopyGround(void);

#endif
