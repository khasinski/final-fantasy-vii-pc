#include <game.h>
#include <kawai.h>
#include <host/gte.h>
#include "field/field_private.h"

#define KAWAI_SIN_COS g_FieldSinCosTable
#define KAWAI_BUFFER_INDEX g_KawaiBufferIndex[0]
#define KAWAI_DRAW_OT g_FieldCurrentRenderData->ot
#include "field_model_draw.inc"
