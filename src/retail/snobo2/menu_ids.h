#ifndef RETAIL_SNOW_MENU_IDS_H
#define RETAIL_SNOW_MENU_IDS_H

#include <common.h>

enum {
    SNOW_MENU_FINISH,
    SNOW_MENU_RUN,
    SNOW_MENU_TRIAL,
    SNOW_MENU_TWO_GHOSTS,
    SNOW_MENU_THREE_GHOSTS,
    SNOW_MENU_SURFACE,
    SNOW_MENU_OPTIONS,
    SNOW_MENU_COUNT
};

void SnowDrawMenu(s32 id, s32 choice);

#endif
