//! PSYQ=3.3 CC1=2.6.3
// The small and the large map in the corner of the screen.
#include "world_actor.h"
#include "world_render.h"
#include "world_terrain.h"
#include "world_ui.h"
#include <libetc.h>
#include <inline_o.h>

#define SMALL_SCALE 8 // pixels for a block
#define LARGE_SCALE 24

void WorldUiMapCreate(void) {
    s32 i;
    s32 j;
    SPRT_8* marker;

    for (i = 0; i < 2; i++) {
        setPolyFT4(&g_WorldUiLargeMaps[i]);
        setSemiTrans(&g_WorldUiLargeMaps[i], 1);
        g_WorldUiLargeMaps[i].tpage = getTPage(0, 0, 704, 256);

        setSprt(&g_WorldUiSmallMaps[i]);
        setSemiTrans(&g_WorldUiSmallMaps[i], 1);
        SetDrawMode(&g_WorldUiMapModes[i], 0, 1, getTPage(0, 0, 576, 256), NULL);

        for (j = 0; j < NUM_MARKERS; j++) {
            marker = &g_WorldUiMarkers[i][j];
            *(s32*)&marker->r0 = g_WorldUiMarkerColors[j];
            setSprt8(marker);
            setSemiTrans(marker, 1);
            marker->u0 = 132;
            marker->clut = getClut(128, 499);
        }
        SetDrawMode(&g_WorldUiMarkerModes[i], 0, 1, getTPage(0, 0, 576, 256), NULL);

        setPolyG3(&g_WorldUiArrows[i]);
        setSemiTrans(&g_WorldUiArrows[i], 1);
        SetDrawMode(&g_WorldUiArrowModes[i], 0, 1, getTPage(0, 1, 576, 256), NULL);
    }
    g_WorldUiMode = g_WorldUiModeSaved = UI_MAP_SMALL;
    g_WorldUiScale = SMALL_SCALE;
}

void WorldUiMapUpdate(s16 heading) {
    SVECTOR corner;
    VECTOR move;
    VECTOR position;
    MATRIX m;
    s32 x;
    s32 y;
    s16 right;
    s16 bottom;
    s32 buffer;
    s32 player;
    s32 i;
    s32 time;
    s32 blink;
    SPRT_8* marker;
    POLY_G3* arrow;
    SPRT* smallMap;
    POLY_FT4* largeMap;

    if (g_WorldUiMode < UI_MAP_OFF) {
        g_WorldUiScale =
            g_WorldUiMode == UI_MAP_LARGE && WorldGetMapId() == WORLD_MAP_OVERWORLD ? LARGE_SCALE : SMALL_SCALE;
        x = 316 - g_WorldUiScale * 11;
        y = 220 - g_WorldUiScale * 8;
        buffer = WorldGetCurrRenderBufferId();
        player = WorldGetModelIdFromPcEntity();
        for (i = 0; i < NUM_MARKERS; i++) {
            if (i != 0) {
                if (g_WorldUiMarkerModels[i] == player) {
                    continue;
                }
                if (!WorldSetActiveEntityWithModelId(g_WorldUiMarkerModels[i])) {
                    continue;
                }
            } else {
                WorldSetPcEntityAsActiveEntity();
            }
            WorldGetPosFromActiveEntity(&position);
            marker = &g_WorldUiMarkers[buffer][i];
            marker->x0 = x + ((g_WorldUiScale * position.vx) >> BLOCK_SHIFT) - 4;
            marker->y0 = y + ((g_WorldUiScale * position.vz) >> BLOCK_SHIFT) - 4;
            time = VSync(-1) + i * 4;
            blink = (i ? time >> 1 : time) & 16;
            time = g_WorldUiScale > SMALL_SCALE ? blink * 2 + 4 : blink + 4; // from here on v of the picture
            marker->v0 = time;
            addPrim(g_WorldOt, marker);
        }
        addPrim(g_WorldOt, &g_WorldUiMarkerModes[buffer]);
        if (WorldGetCameraView() == VIEW_BEHIND || WorldGetCameraView() == VIEW_AIRSHIP) {
            arrow = &g_WorldUiArrows[buffer];
            WorldGetPosFromPcEntity(&position);
            arrow->x0 = x + ((g_WorldUiScale * position.vx) >> BLOCK_SHIFT);
            arrow->y0 = y + ((g_WorldUiScale * position.vz) >> BLOCK_SHIFT);
            corner.vx = corner.vy = 0;
            corner.vz = heading;
            RotMatrix(&corner, &m);
            move.vx = move.vy = move.vz = 0;
            TransMatrix(&m, &move);
            SetRotMatrix(&m);
            SetTransMatrix(&m);
            i = -16; // the length of the arrow
            if (g_WorldUiScale == SMALL_SCALE) {
                i = -8;
            }
            corner.vx = i >> 1;
            corner.vy = i;
            gte_ldv0(&corner);
            gte_rt();
            gte_stlvnl(&move);
            arrow->x1 = arrow->x0 + move.vx;
            arrow->y1 = arrow->y0 + move.vy;
            corner.vx = -corner.vx;
            gte_ldv0(&corner);
            gte_rt();
            gte_stlvnl(&move);
            arrow->x2 = arrow->x0 + move.vx;
            arrow->y2 = arrow->y0 + move.vy;
            addPrim(g_WorldOt, arrow);
            addPrim(g_WorldOt, &g_WorldUiArrowModes[buffer]);
        }
        if (g_WorldUiScale == SMALL_SCALE) {
            smallMap = &g_WorldUiSmallMaps[buffer];
            setXY0(smallMap, x, y);
            addPrim(g_WorldOt, smallMap);
            addPrim(g_WorldOt, &g_WorldUiMapModes[buffer]);
        } else {
            right = x + g_WorldUiScale * BLOCK_COLUMNS;
            bottom = y + g_WorldUiScale * BLOCK_ROWS;
            largeMap = &g_WorldUiLargeMaps[buffer];
            largeMap->x3 = largeMap->x1 = right;
            largeMap->x2 = largeMap->x0 = x;
            largeMap->y3 = largeMap->y2 = bottom;
            largeMap->y1 = largeMap->y0 = y;
            addPrim(g_WorldOt, largeMap);
        }
    }
}

void WorldUiMapSetMode(s16 mode) {
    g_WorldUiMode = mode;
    if (WorldGetModelIdFromPcEntity() != MODEL_HIGHWIND) {
        g_WorldUiModeSaved = g_WorldUiMode;
    }
}

s16 WorldUiMapGetMode(void) { return g_WorldUiMode; }

void WorldUiMapRestoreMode(void) {
    if (g_WorldUiMode == UI_MAP_LARGE) {
        g_WorldUiMode = g_WorldUiModeSaved;
    }
}
