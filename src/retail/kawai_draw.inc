// The model renderer for CHOCOBO, HIGHWAY and WORLD. KAWAI_TABLES is the table of the module.
#include <host/gte.h>
#include "kawai_model.h"

typedef struct {
    s16 sinCos[256][2];
    SVECTOR normals[240];
    void* faceTextures;
} KawaiDrawTables; // KawaiTables of kawai_tables.inc
extern KawaiDrawTables KAWAI_TABLES;

#define KAWAI_SIN_COS KAWAI_TABLES.sinCos
#define KAWAI_BUFFER_INDEX g_KawaiBufferIndex[0]
#define KAWAI_DRAW_OT g_KawaiOt
#include "../common/field/field_model_draw.inc"
