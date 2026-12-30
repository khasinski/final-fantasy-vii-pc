#ifndef RETAIL_MAGIC_STING_H
#define RETAIL_MAGIC_STING_H

#include "vertex_morph.h"

#define RIDGE_VERTICES 341
#define RIDGE_SHAPES 8 // with the one of the model, where it begins

typedef struct {
    s16 startFrame; // the actor, for those who move one
    s16 frame;
    SVECTOR pos;
    s16 scale;
    s16 padE[9];
} HOST_SLOT MagicStingEffect;

extern MagicStingEffect g_BattleEffectSlots[];
MATRIX g_MagicView;
extern SVECTOR* g_MagicRidgeShapes[RIDGE_SHAPES - 1];
extern s32 g_MagicRidgeModel[]; // changes its shape: the vertices move from one table to the next

void* MagicAddGroundedPrims(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* buffer, MATRIX* world, MATRIX* view);
void MagicDrawDust(void);
void MagicDrawPicture(void);
void MagicDrawRidges(void);
void* MagicAddMirroredPrims(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* prim);

// Models, sprites and animation frames
SpriteRenderDesc g_MagicDust;
extern ModelRenderDesc g_MagicRidge;

// Positions and transforms
extern MATRIX g_MagicPictureView;
extern MATRIX g_MagicPicturePlace;
extern SVECTOR g_MagicRidgeDustAngles;
extern VECTOR g_MagicRidgeDustScale;
extern SVECTOR g_MagicRidgeAngles;
extern VECTOR g_MagicRidgeScale;
SVECTOR g_MagicRidgeDeltas[RIDGE_VERTICES];

// Drawing buffers and scratchpad pointers
extern RECT g_MagicPictureRect;

// Scene state and timing
extern s32 g_MagicRidgeDustRest; // of the clouds that are due, for the next frame
extern s32 g_MagicRidgeSide;

#endif
