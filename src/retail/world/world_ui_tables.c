//! PSYQ=3.3 CC1=2.6.3
// The primitives of the maps in the corner of the screen.
#include "world_ui.h"

POLY_FT4 g_WorldUiLargeMaps[] = {
    {PACKET_TAG(0), 0x80, 0x80, 0x80, 0x00, 0, 0, 0, 0, 0x7A8F, 0, 0, 216, 0, 0x0, 0, 0, 0, 168, 0x0, 0, 0, 216, 168, 0x0},
    {PACKET_TAG(0), 0x80, 0x80, 0x80, 0x00, 0, 0, 0, 0, 0x7A8F, 0, 0, 216, 0, 0x0, 0, 0, 0, 168, 0x0, 0, 0, 216, 168, 0x0},
};
SPRT g_WorldUiSmallMaps[] = {
    {PACKET_TAG(0), 0x80, 0x80, 0x80, 0x00, 230, 160, 0, 0, 0x7CC2, 72, 56},
    {PACKET_TAG(0), 0x80, 0x80, 0x80, 0x00, 230, 160, 0, 0, 0x7CC2, 72, 56},
};
POLY_G3 g_WorldUiArrows[] = {
    {PACKET_TAG(0), 96, 96, 0, 0, 0, 0, 16, 16, 0, 0, 0, 0, 16, 16, 0, 0, 0, 0},
    {PACKET_TAG(0), 96, 96, 0, 0, 0, 0, 16, 16, 0, 0, 0, 0, 16, 16, 0, 0, 0, 0},
};
s32 g_WorldUiMarkerColors[NUM_MARKERS] = {0x000080, 0x006000, 0x606000, 0x606060, 0x600060, 0x006060};
u8 g_WorldUiMarkerModels[NUM_MARKERS] = {
    0, // the player, whatever the model
    MODEL_BUGGY,
    MODEL_TINY_BRONCO,
    MODEL_HIGHWIND,
    MODEL_SUBMARINE,
    MODEL_CHOCOBO,
};
