//! PSYQ=3.3 CC1=2.6.3
#include "tifa.h"

// The Somersault and the Waterkick have a copy each.
#define PUSH_ARC MagicPushSomersaultArc
#include "tifa_push_arc.h"
#undef PUSH_ARC

#define PUSH_ARC MagicPushWaterkickArc
#include "tifa_push_arc.h"
