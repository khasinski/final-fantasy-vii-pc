//! PSYQ=3.3 CC1=2.6.3
// The state of the model renderer and its tables, which are the same as those of the field.
#include "world_model.h"
#include "world_render.h"

u8 g_KawaiBufferIndex[1] = {0};
u8 g_WorldKawaiParam0 = 12;
u8 g_WorldKawaiParam1 = 0;
OT_TYPE* g_KawaiOt = NULL;
void* g_WorldKawaiHandlers = NULL;

#define KAWAI_TABLES g_WorldKawaiTables
#include "../kawai_tables.inc"
KawaiClippedVertex* g_KawaiClippedVertices = KAWAI_CLIPPED_VERTICES;
