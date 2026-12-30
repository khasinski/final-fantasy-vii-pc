#include "highway_private.h"

// The packet buffer (0 or 1) and the ordering table of the model renderer. No code reads the parameters and the
// handlers; the field engine has 14 in the second parameter and the list of its KAWAI commands in the handlers.
u8 g_KawaiBufferIndex[1] = {0};
u8 g_KawaiParam0 = 12;
u8 g_KawaiParam1 = 0;
OT_TYPE* g_KawaiOt = NULL;
void* g_KawaiHandlers = NULL;

#define KAWAI_TABLES g_HighwayKawaiTables
#include "../kawai_tables.inc"
