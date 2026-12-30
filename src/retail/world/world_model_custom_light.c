//! PSYQ=3.3 CC1=2.6.3
// The model engine of the field.
#define KAWAI_PART KAWAI_PART_LIGHT
#include "world_model.h"
#include "world_model_part.h"
#include "../../common/field/field_kawai_char_model.c"

s32 WorldGetModelTotalRenderPacketSize(FieldModel* model) {
    FieldModelPart* part;
    s32 size;
    u32 i;

    size = model->boneCount * sizeof(MATRIX);
    part = (FieldModelPart*)(model->partsOffset + MODEL_DATA(model));
    for (i = 0; i < model->partCount; i++) {
        size += PART_PACKET_SIZE(part) * 2;
        part++;
    }
    return size;
}
