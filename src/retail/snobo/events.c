//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "props.h"
#include "snow.h"

#ifdef SNOW_SECOND_COURSE
#define SNOW_EVENT_WORDS 160
#else
#define SNOW_EVENT_WORDS 151
#endif

// Which sections of the course have been drawn since the start of the run, cleared four at a time. The handler of a
// section takes its number and a flag for the first time.
typedef union {
    u32 words[SNOW_EVENT_WORDS];
    u8 seen[SNOW_EVENT_WORDS * 4];
} SnowEventFlags;

SnowEventFlags g_SnowEventFlags;

void SnowResetEvents(void) {
    u32* word = g_SnowEventFlags.words;
    s32 i;

    for (i = LEN(g_SnowEventFlags.words) - 1; i != -1; --i) {
        *word++ = 0;
    }
    g_SnowHitSection = 0;
}

// Called for every section that is drawn.
void SnowDispatchEvent(s16 section) {
    s32 first = 0;

    if (!g_SnowEventFlags.seen[section]) {
        first = 1;
        g_SnowEventFlags.seen[section] = 1;
    }
    if (g_SnowHandlers[section]) {
        g_SnowHandlers[section](section, first);
    }
}

#ifdef SNOW_SECOND_COURSE
s16 g_SnowPropIndex; // only cleared
#endif

void SnowClearProps(void) {
    SnowProp* prop = g_SnowProps;
    s32 i;

    for (i = LEN(g_SnowProps) - 1; i != -1; --i) {
        prop->active = 0;
        prop++;
    }
    g_SnowPropSlot = 0;
#ifdef SNOW_SECOND_COURSE
    g_SnowPropIndex = 0;
#endif
}
