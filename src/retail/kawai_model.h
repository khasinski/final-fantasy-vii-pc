#ifndef MINI_KAWAI_MODEL_H
#define MINI_KAWAI_MODEL_H

// KAWAI packet creation, bone transforms and lighting shared by CHOCOBO,
// HIGHWAY and WORLD. Based on the US model routines in Xeeynamo/ff7-decomp.
#include <game.h>
#include <kawai.h>

#ifndef KAWAI_STATE_DEFINED // CHOCOBO keeps them in its own state
u8 g_KawaiBufferIndex[1];
extern OT_TYPE* g_KawaiOt;
#endif

u8* KawaiInitModel(FieldModel* model, u8* nextFree, s32 modelId);
u8* KawaiCreatePartPackets(FieldModelPart* part, u8* nextFree, s32 relocate, s32 modelId);
void KawaiScaleModel(FieldModel* model, s16 scale, s32 force);
void KawaiScaleVertices(FieldModelPart* part, s16 scale, s32 force);
void KawaiScaleAnimationTranslations(FieldModelAnimation* animation, s16 scale, s32 force);
// params: red, green and blue as s16, then KAWAI_COLOR_ALL to light also the packets that are in no ordering table.
s32 KawaiAddColorToModel(FieldModel* model, u8* params);
void KawaiAddColorToPart(FieldModelPart* part, s16 r, s16 g, s16 b);

void KawaiDrawModel(FieldModel* model);
// The first word of the scratchpad tells what to apply: KAWAI_MOVE_BONES, KAWAI_PLACE_MODEL.
void KawaiBuildBoneMatrices(FieldModel* model, MATRIX* matrix, s32 animationId, s32 frame);

#endif
