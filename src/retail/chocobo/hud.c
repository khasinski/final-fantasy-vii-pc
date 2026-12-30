//! PSYQ=4.0 CC1=2.7.2 UNROLL=true FORCE_ADDR=true
//! JP: PSYQ=3.3 CC1=2.7.2 UNROLL=true FORCE_ADDR=true

#include <game.h>
#include <libgte.h>
#include "chocobo_retail.h"

typedef struct {
    s32 id;
    s32 place;
} ChocoboOrder;

// A blinking crown over the face of the first or second racer. Without a racing player the faces stand lower, and
// further right by the given distance.
#define ADD_TOP_TWO_SPRITE(index, right)                                                                               \
    {                                                                                                                  \
        PRIM.sprt = g_ChocoboTopTwoSprites[index];                                                                     \
        if (blink) {                                                                                                   \
            PRIM.sprt.clut = getClut(624, 243);                                                                        \
        } else {                                                                                                       \
            PRIM.sprt.clut = getClut(624, 244);                                                                        \
        }                                                                                                              \
        if (!g_ChocoboPlayerRacing) {                                                                                  \
            PRIM.sprt.y0 += 140;                                                                                       \
            PRIM.sprt.x0 += (right);                                                                                   \
        }                                                                                                              \
        ADD_PRIM(3);                                                                                                   \
    }

// Draws the order of the racers, the sign of the control mode, the map of the course and the stamina gauge.
void ChocoboDrawHud(void) {
    ChocoboOrder order[NUM_CHOCOBO];
    ChocoboOrder swap;
    Chocobo* racer;
    u32 i;
    u32 j;
    s32 k; // Also the top of the gauge: the registers show one variable.
    s16 pos;

    // The order is only renewed on every 16th frame. Those who have finished come first.
    if (!(g_ChocoboFrame & 15)) {
        for (i = 0; i < NUM_CHOCOBO; i++) {
            racer = &g_ChocoboRacers[i];
            if (racer->finished) {
                order[i].place = racer->finishPlace;
            } else {
                order[i].place = racer->rank + 10;
            }
            order[i].id = i;
        }
        for (i = 0; i < NUM_CHOCOBO; i++) {
            for (j = 0; j < NUM_CHOCOBO - 1; j++) {
                if (order[j].place > order[j + 1].place) {
                    swap = order[j];
                    order[j] = order[j + 1];
                    order[j + 1] = swap;
                }
            }
        }
        for (i = 0; i < NUM_CHOCOBO; i++) {
            Chocobo* shown = &g_ChocoboRacers[order[i].id];

            if (g_ChocoboPlayerRacing) {
                s32 top;

                g_ChocoboFaceSprites[i].x0 = i * 40 + 8;
                g_ChocoboNumberSprites[i].x0 = i * 40 + 16;
                top = g_ChocoboPlaceY[i];
                g_ChocoboNumberSprites[i].y0 = top;
                g_ChocoboFaceSprites[i].y0 = top + 22;
            } else {
                s32 top;

                g_ChocoboFaceSprites[i].x0 = i * 50 + 16;
                g_ChocoboNumberSprites[i].x0 = i * 50 + 24;
                top = g_ChocoboPlaceY[i];
                g_ChocoboNumberSprites[i].y0 = top + 140;
                g_ChocoboFaceSprites[i].y0 = top + 162;
            }
            g_ChocoboNumberSprites[i].u0 = shown->mountModel * 24 + 48;
            g_ChocoboNumberSprites[i].v0 = 199;
            if (shown->finished) {
                g_ChocoboFaceSprites[i].u0 = g_ChocoboFinishFrames[shown->finishPlace - 1] * 32;
            } else {
                g_ChocoboFaceSprites[i].u0 = g_ChocoboMoodFrames[shown->animation] * 32;
            }
            g_ChocoboFaceSprites[i].v0 = 223;
            g_ChocoboNumberSprites[i].clut = getClut(624, 245);
            g_ChocoboFaceSprites[i].clut = getClut(624, shown->mountModel + 250);
            g_ChocoboNumberSprites[i].w = g_ChocoboNumberSprites[i].h = 24;
            g_ChocoboFaceSprites[i].w = g_ChocoboFaceSprites[i].h = 32;
            *(u32*)&g_ChocoboNumberSprites[i].r0 = GREY_PRIM(PRIM_SPRT);
            *(u32*)&g_ChocoboFaceSprites[i].r0 = GREY_PRIM(PRIM_SPRT);
            setlen(&g_ChocoboNumberSprites[i], 4);
            setlen(&g_ChocoboFaceSprites[i], 4);
        }
    }
    if (g_ChocoboPlayerRacing) {
        if (g_ChocoboRacers[0].autoControl) {
            PRIM.ft4 = g_ChocoboAutoModeSign;
        } else {
            PRIM.ft4 = g_ChocoboManualModeSign;
        }
        ADD_PRIM(2);
    }
    for (k = 0; k < NUM_CHOCOBO; k++) {
        // The original draws both crowns once for every racer.
        if (g_ChocoboCanSkip) {
            s32 blink = g_ChocoboFrame & 8;

            ADD_TOP_TWO_SPRITE(0, 8);
            ADD_TOP_TWO_SPRITE(1, 18);
        }
        if (g_ChocoboRaceStarted) {
            PRIM.sprt = g_ChocoboNumberSprites[k];
            ADD_PRIM(3);
            PRIM.sprt = g_ChocoboFaceSprites[k];
            ADD_PRIM(3);
        }
        racer = &g_ChocoboRacers[k];
        if (!racer->finished) {
            pos = racer->pos.vx / 650;
            g_ChocoboCurBuf->racerMarkers[k].x0 = g_ChocoboCurBuf->racerMarkers[k].x2 = pos + 282;
            g_ChocoboCurBuf->racerMarkers[k].x1 = g_ChocoboCurBuf->racerMarkers[k].x3 = pos + 285;
            pos = racer->pos.vz / 610;
            g_ChocoboCurBuf->racerMarkers[k].y0 = g_ChocoboCurBuf->racerMarkers[k].y1 = pos + 40;
            g_ChocoboCurBuf->racerMarkers[k].y2 = g_ChocoboCurBuf->racerMarkers[k].y3 = pos + 43;
            // The marker of the focus racer blinks.
            if (k == g_ChocoboFocusRacer && g_ChocoboFrame & 8) {
                setRGB0(&g_ChocoboCurBuf->racerMarkers[k], g_ChocoboMarkerColors[k].r, g_ChocoboMarkerColors[k].g,
                        g_ChocoboMarkerColors[k].b);
            } else {
                setRGB0(&g_ChocoboCurBuf->racerMarkers[k], g_ChocoboMarkerColors[k].r / 2,
                        g_ChocoboMarkerColors[k].g / 2, g_ChocoboMarkerColors[k].b / 2);
            }
            if (k == g_ChocoboFocusRacer) {
                addPrim(&g_ChocoboCurBuf->ot[1], &g_ChocoboCurBuf->racerMarkers[k]);
            } else {
                addPrim(&g_ChocoboCurBuf->ot[2], &g_ChocoboCurBuf->racerMarkers[k]);
            }
        }
    }
    racer = g_ChocoboRacers;
    addPrim(&g_ChocoboCurBuf->ot[3], &g_ChocoboCurBuf->courseMap);
    if (g_ChocoboPlayerRacing) {
        if (racer->dashTime && g_ChocoboFrame & 4) {
            g_ChocoboCurBuf->gaugeFrame.clut = getClut(624, 242);
        } else {
            g_ChocoboCurBuf->gaugeFrame.clut = getClut(576, 129);
        }
        addPrim(&g_ChocoboCurBuf->ot[2], &g_ChocoboCurBuf->gaugeFrame);
        k = 208 - racer->stamina * 68 / racer->maxStamina;
        if (k > 209) {
            k = 209;
        }
        g_ChocoboCurBuf->gaugeFill.y0 = g_ChocoboCurBuf->gaugeFill.y1 = k;
        g_ChocoboCurBuf->gaugeFill.r0 = 255;
        g_ChocoboCurBuf->gaugeFill.g0 = 20;
        g_ChocoboCurBuf->gaugeFill.b0 = 20;
        addPrim(&g_ChocoboCurBuf->ot[3], &g_ChocoboCurBuf->gaugeFill);
    }
}
