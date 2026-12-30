//! PSYQ=3.3 CC1=2.6.3
#include "sldfang_ribbon.h"

// The trail follows the head of the caster, and the ribbon winds around the trail.
#define RIBBON_FUNCTION MagicDrawRibbon
#define RIBBON_LOOK 0
#define RIBBON_SHAPE g_MagicRibbonShape
#define RIBBON_SLOW_FRAMES 10
#define RIBBON_FADE_START 16
#define RIBBON_LAST_FRAME 24
#include "sldfang_ribbon_draw.h"
#undef RIBBON_FUNCTION
#undef RIBBON_LOOK
#undef RIBBON_SHAPE
#undef RIBBON_SLOW_FRAMES
#undef RIBBON_FADE_START
#undef RIBBON_LAST_FRAME

// The second set is shorter and lasts less.
#define RIBBON_FUNCTION MagicDrawShortRibbon
#define RIBBON_LOOK 1
#define RIBBON_SHAPE g_MagicShortRibbonShape
#define RIBBON_LONGEST SHORT_TRAIL_LENGTH
#define RIBBON_SLOW_FRAMES 2
#define RIBBON_FADE_START 7
#define RIBBON_LAST_FRAME 16
#include "sldfang_ribbon_draw.h"
