//! PSYQ=3.3 CC1=2.6.3
// Settings of the effect sldfang: two directions and the shape of the long ribbons.
#include "../magic/effect_data.h"
#include "../magic/sldfang_ribbon.h"

// not used
VECTOR g_MagicUnusedUp = {0, -0x1000, 0};
VECTOR g_MagicBackward = {0, 0, 0x1000};
VECTOR g_MagicForward = {0, 0, -0x1000};

// Half the width as an angle and the radius of the ribbon, from the newest point of its trail to the oldest.
MagicRibbonEdge g_MagicRibbonShape[TRAIL_LENGTH] = {
    {0, 0}, {128, 100}, {148, 180}, {168, 240}, {180, 290}, {198, 330}, {208, 370}, {216, 400}, {224, 410}, {224, 420},
    {224, 425}, {224, 420}, {220, 415}, {210, 410}, {200, 405}, {190, 400}, {175, 395}, {155, 390}, {135, 385},
    {110, 380}, {80, 375}, {65, 370}, {50, 365}, {45, 365},
};
