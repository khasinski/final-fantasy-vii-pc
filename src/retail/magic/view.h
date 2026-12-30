#ifndef RETAIL_MAGIC_VIEW_H
#define RETAIL_MAGIC_VIEW_H

#include <common.h>
#include <libgte.h>

// What a model or a sprite needs in the GTE. A depth bias moves the point along the line of sight.

MATRIX g_MagicView; // the scene as the camera sees it

// Faces the camera (sprite.c)
MATRIX* MagicSetSpriteMatrix(SVECTOR* pos, s16 scale, s32 depthBias);
// Placed and turned in the space of the camera (scene_matrix.c)
MATRIX* MagicSetSceneMatrix(SVECTOR* pos, SVECTOR* rotation, s16 size);
// Only the translation of the matrix, in the view of the scene (view_position.c)
MATRIX* MagicSetMatrixPosition(SVECTOR* pos, s32 depthBias, MATRIX* m);
// The place in the battle, turned in the space of the camera (view.c)
void MagicSetViewTransform(SVECTOR* pos, SVECTOR* angles, s16 scale, s32 depthBias);

#endif
