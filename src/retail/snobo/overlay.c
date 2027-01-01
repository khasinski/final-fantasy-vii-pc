//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "snow.h"
#include "prims.h"
#include <host/enhancements.h>
#include <libgte.h>
#include <libgpu.h>

static inline u32 SnowScreenXy(void) {
    return HostWidescreen() ? ((SNOW_SCREEN_XY & 0xFFFF0000u) | (u32)(u16)(s16)-120) : SNOW_SCREEN_XY;
}

static inline u32 SnowScreenWh(void) {
    return HostWidescreen() ? ((SNOW_SCREEN_WH & 0xFFFF0000u) | 560u) : SNOW_SCREEN_WH;
}

static inline void SnowFillRect(SnowRect* tile, OT_TYPE* ot, u32 colorCode, u32 xy, u32 wh) {
    SNOW_SET_TAG(tile, 3);
    tile->colorCode = colorCode;
    tile->xy = xy;
    tile->wh = wh;
    AddPrim(ot, tile);
}

#ifdef SNOW_SECOND_COURSE
// Takes the level away from every color on the screen.
void SnowDrawFadeToBlack(s32 level, OT_TYPE* ot) {
    SnowRect* tile;
    DR_MODE* mode;

    level = level | ((level << 16) | (level << 8));
    tile = (SnowRect*)g_SnowPrim;
    SnowFillRect(tile, ot, level | SNOW_CODE_TILE_SEMI_TRANS, SnowScreenXy(), SnowScreenWh());
    mode = (DR_MODE*)(tile + 1);
    SetDrawMode(mode, 1, 0, getTPage(0, 2, 0, 0), NULL);
    AddPrim(ot, mode);
    g_SnowPrim = (u8*)(mode + 1);
}
#endif

// Adds the level to every color on the screen, up to white.
void SnowDrawFadeToWhite(u32 level, OT_TYPE* ot) {
    SnowRect* tile;
    DR_MODE* drMode;

    level |= (level << 16) | (level << 8);
    tile = (SnowRect*)g_SnowPrim;
    SnowFillRect(tile, ot, level | SNOW_CODE_TILE_SEMI_TRANS, SnowScreenXy(), SnowScreenWh());

    drMode = (DR_MODE*)(tile + 1);
    SetDrawMode(drMode, 1, 0, getTPage(0, 1, 0, 0), NULL);
    AddPrim(ot, drMode);
    g_SnowPrim = (u8*)(drMode + 1);
}

// Covers the screen with one color.
void SnowFillScreen(u32 rgb, OT_TYPE* ot) {
    SnowRect* tile;

    tile = (SnowRect*)g_SnowPrim;
    SnowFillRect(tile, ot, (rgb & 0xFFFFFF) | SNOW_CODE_TILE_RAW, SnowScreenXy(), SnowScreenWh());
    g_SnowPrim = (u8*)(tile + 1);
}
