//! PSYQ=3.3 CC1=2.6.3
// The fade of the screen, and two layers of snow which are drawn before it.
#include "world_light.h"
#include "world_render.h"
#include <host/enhancements.h>
#include <libetc.h>

void WorldFadeOutSnow(s32 layer);

void WorldFadeInit(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        g_WorldFadePrims[i][FADE_SCREEN].tile.x0 = g_WorldFadePrims[i][FADE_SCREEN].tile.y0 = 0;
        setWH(&g_WorldFadePrims[i][FADE_SCREEN].tile, 320, 240);
        setTile(&g_WorldFadePrims[i][FADE_SCREEN].tile);
        setSemiTrans(&g_WorldFadePrims[i][FADE_SCREEN].tile, 1);
        SetDrawMode(&g_WorldFadeModes[i][FADE_SCREEN], 0, 1, getTPage(0, 2, 0, 0), NULL);

        setSprt(&g_WorldFadePrims[i][FADE_SNOW1].sprt);
        setSemiTrans(&g_WorldFadePrims[i][FADE_SNOW1].sprt, 1);
        g_WorldFadePrims[i][FADE_SNOW1].sprt.x0 = g_WorldFadePrims[i][FADE_SNOW1].sprt.y0 = 0;
        g_WorldFadePrims[i][FADE_SNOW1].sprt.u0 = g_WorldFadePrims[i][FADE_SNOW1].sprt.v0 = 0;
        g_WorldFadePrims[i][FADE_SNOW1].sprt.clut = getClut(224, 480);
        g_WorldFadePrims[i][FADE_SNOW1].sprt.w = 320;
        g_WorldFadePrims[i][FADE_SNOW1].sprt.h = 240;

        setSprt(&g_WorldFadePrims[i][FADE_SNOW2].sprt);
        setSemiTrans(&g_WorldFadePrims[i][FADE_SNOW2].sprt, 1);
        g_WorldFadePrims[i][FADE_SNOW2].sprt.x0 = g_WorldFadePrims[i][FADE_SNOW2].sprt.y0 = 0;
        g_WorldFadePrims[i][FADE_SNOW2].sprt.u0 = g_WorldFadePrims[i][FADE_SNOW2].sprt.v0 = 0;
        g_WorldFadePrims[i][FADE_SNOW2].sprt.clut = getClut(240, 480);
        g_WorldFadePrims[i][FADE_SNOW2].sprt.w = 320;
        g_WorldFadePrims[i][FADE_SNOW2].sprt.h = 240;

        SetDrawMode(&g_WorldFadeModes[i][FADE_SNOW1], 0, 1, getTPage(0, 1, 384, 256), NULL);
        SetDrawMode(&g_WorldFadeModes[i][FADE_SNOW2], 0, 1, getTPage(0, 1, 448, 256), NULL);
    }
    g_WorldFadeSteps[FADE_SCREEN] = g_WorldFadeSteps[FADE_SNOW1] = g_WorldFadeSteps[FADE_SNOW2] = 0;
    g_WorldFadeTimers[FADE_SCREEN] = g_WorldFadeTimers[FADE_SNOW1] = g_WorldFadeTimers[FADE_SNOW2] = 0;
    g_WorldFadeMaxima[FADE_SCREEN] = g_WorldFadeLevels[FADE_SCREEN] = 255;
    g_WorldFadeLevels[FADE_SNOW1] = g_WorldFadeLevels[FADE_SNOW2] = 0;
    g_WorldFadeMaxima[FADE_SNOW1] = g_WorldFadeMaxima[FADE_SNOW2] = 128;
}

void WorldFadeRender(void) {
    s32 buffer;
    s32 i;

    buffer = WorldGetCurrRenderBufferId();
    if (HostWidescreen()) {
        g_WorldFadePrims[buffer][FADE_SCREEN].tile.x0 = -160;
        setWH(&g_WorldFadePrims[buffer][FADE_SCREEN].tile, 640, 240);
    } else {
        g_WorldFadePrims[buffer][FADE_SCREEN].tile.x0 = 0;
        setWH(&g_WorldFadePrims[buffer][FADE_SCREEN].tile, 320, 240);
    }
    for (i = 0; i < NUM_FADES; i++) {
        g_WorldFadePrims[buffer][i].tile.r0 = g_WorldFadePrims[buffer][i].tile.g0 =
            g_WorldFadePrims[buffer][i].tile.b0 = g_WorldFadeLevels[i];
        if (g_WorldFadeSteps[i]) {
            // The step of the screen grows with its level
            g_WorldFadeLevels[i] += i == FADE_SCREEN
                                        ? ((g_WorldFadeLevels[FADE_SCREEN] + 128) * g_WorldFadeSteps[FADE_SCREEN]) >> 8
                                        : g_WorldFadeSteps[i];
            if (g_WorldFadeLevels[i] <= 0) {
                g_WorldFadeLevels[i] = 0;
                g_WorldFadeSteps[i] = 0;
            } else if (g_WorldFadeLevels[i] >= g_WorldFadeMaxima[i]) {
                g_WorldFadeLevels[i] = g_WorldFadeMaxima[i];
                g_WorldFadeSteps[i] = 0;
            }
        }
        if (g_WorldFadeLevels[i]) {
            addPrim(g_WorldOt, &g_WorldFadePrims[buffer][i]);
            addPrim(g_WorldOt, &g_WorldFadeModes[buffer][i]);
        }
        if (g_WorldFadeTimers[i] && !--g_WorldFadeTimers[i]) {
            WorldFadeOutSnow(i);
        }
    }
    g_WorldFadePrims[buffer][FADE_SNOW1].sprt.u0 = rsin((VSync(-1) * 16) & 0xFF0) >> 3;
    g_WorldFadePrims[buffer][FADE_SNOW1].sprt.v0 = g_WorldFadeTimers[FADE_SNOW1] << 3;
    g_WorldFadePrims[buffer][FADE_SNOW2].sprt.u0 = rcos((VSync(-1) * 16) & 0xFF0) >> 4;
    g_WorldFadePrims[buffer][FADE_SNOW2].sprt.v0 = g_WorldFadeTimers[FADE_SNOW2] << 2;
}

void WorldSetFadeIn(s32 speed, s32 kind) {
    s32 i;

    if (g_WorldFadeLevels[FADE_SCREEN] > 0) {
        g_WorldFadeSteps[FADE_SCREEN] = -speed;
        for (i = 0; i < 2; i++) {
            SetDrawMode(&g_WorldFadeModes[i][FADE_SCREEN], 0, 1, getTPage(0, kind == FADE_BLACK ? 2 : 1, 384, 256),
                        NULL);
        }
    } else {
        g_WorldFadeSteps[FADE_SCREEN] = 0;
    }
}

void WorldSetFadeOut(s32 speed, s32 kind) {
    s32 i;

    if (g_WorldFadeLevels[FADE_SCREEN] < g_WorldFadeMaxima[FADE_SCREEN]) {
        g_WorldFadeSteps[FADE_SCREEN] = speed;
        for (i = 0; i < 2; i++) {
            SetDrawMode(&g_WorldFadeModes[i][FADE_SCREEN], 0, 1, getTPage(0, kind == FADE_BLACK ? 2 : 1, 384, 256),
                        NULL);
        }
    } else {
        g_WorldFadeSteps[FADE_SCREEN] = 0;
    }
}

void WorldFadeInSnow(s32 layer) {
    g_WorldFadeSteps[layer] = (g_WorldFadeLevels[layer] < g_WorldFadeMaxima[layer]) << 4;
}

void WorldFadeOutSnow(s32 layer) { g_WorldFadeSteps[layer] = g_WorldFadeLevels[layer] > 0 ? -16 : 0; }
