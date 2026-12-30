#ifndef WORLD_MODEL_PART_H
#define WORLD_MODEL_PART_H

#include "world_field.h"

// The model engine of the field draws into the render data of the field, which starts with the ordering table. Here
// it gets only an ordering table.
extern OT_TYPE* g_KawaiOt;
#define g_FieldCurrentRenderData ((FieldRenderData*)g_KawaiOt)

#endif
