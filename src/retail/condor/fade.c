//! PSYQ=3.3
#include "colors.h"

// The picture of the map, its light and the colors of the units.

#define CONDOR_MAP_DEPTH (CONDOR_OT_SIZE - 1) // behind everything

// The map is 0x200 by 0x400 and has a texture page for each 0x100 of it, two beside each other. The tiles in line 0x1F0
// start a line too early, so that they leave out the last line of the video memory.
s32 CondorDrawMap(OT_TYPE* ot) {
    SPRT_16* tile;
    s32 mode;
    s32 bottom;
    s32 rest;
    s32 top;
    s32 fineX;
    s32 fineY;
    u32 camX;
    u32 camY;
    s32 row;
    s32 u;
    s32 v;
    s32 right;
    s32 x;
    s32 y;

    tile = g_CondorDrawBuf->tiles;
    camY = g_CondorDrawnCamY;
    camX = g_CondorDrawnCamX;
    mode = (camY >> 8) * 2;
    bottom = 0x100 - (camY & 0xF0);
    fineX = camX & 0xF;
    top = camY & ~0xF;
    // This value of rest is not used. The original has ~0xF in a register and reads the camera again below, which fits
    // a test with ~0xF and two ways out whose result is lost; that it was about the second page is a guess.
    if (((bottom + 0xF) & ~0xF) < 0xE0) {
        rest = 0xE0 - bottom;
    } else {
        rest = 0;
    }
    fineY = g_CondorDrawnCamY & 0xF;
    if (bottom >= 0xE0) {
        bottom = 0xE0;
    }
    bottom += top;
    for (row = top, y = -fineY; row < bottom; row += 16, y += 16) {
        v = row;
        if (row == 0x1F0) {
            v = 0x1EF;
        }
        x = -fineX;
        for (u = g_CondorDrawnCamX & 0xFF0; u < 0x100; u += 16) {
            tile->x0 = x;
            tile->u0 = u;
            tile->v0 = v;
            tile->y0 = y;
            x += 16;
            addPrim(&ot[CONDOR_MAP_DEPTH], tile);
            tile++;
        }
    }
    AddPrim(&ot[CONDOR_MAP_DEPTH], &g_CondorDrawBuf->drModes[mode++]);
    for (row = top, y = -fineY; row < bottom; row += 16, y += 16) {
        v = row;
        if (row == 0x1F0) {
            v = 0x1EF;
        }
        right = g_CondorDrawnCamX + 0x40;
        x = 0x100 - g_CondorDrawnCamX;
        for (u = 0; u < right; u += 16) {
            tile->x0 = x;
            tile->u0 = u;
            tile->v0 = v;
            tile->y0 = y;
            x += 16;
            addPrim(&ot[CONDOR_MAP_DEPTH], tile);
            tile++;
        }
    }
    AddPrim(&ot[CONDOR_MAP_DEPTH], &g_CondorDrawBuf->drModes[mode++]);
    rest = (top & 0xF0) - 0x20;
    if (rest > 0) {
        if (rest >= 0xE0) {
            rest = 0xE0;
        }
        // No row gets to 0x1F0 here. Without the test the code differs.
        for (row = 0, y = 0x100 - (g_CondorDrawnCamY & 0xFF); row < rest; row += 16, y += 16) {
            v = row;
            if (row == 0x1F0) {
                v = 0x1EF;
            }
            x = -fineX;
            for (u = g_CondorDrawnCamX & 0xFF0; u < 0x100; u += 16) {
                tile->x0 = x;
                tile->u0 = u;
                tile->v0 = v;
                tile->y0 = y;
                x += 16;
                addPrim(&ot[CONDOR_MAP_DEPTH], tile);
                tile++;
            }
        }
        AddPrim(&ot[CONDOR_MAP_DEPTH], &g_CondorDrawBuf->drModes[mode++]);
        for (row = 0, y = 0x100 - (g_CondorDrawnCamY & 0xFF); row < rest; row += 16, y += 16) {
            v = row;
            if (row == 0x1F0) {
                v = 0x1EF;
            }
            right = g_CondorDrawnCamX + 0x40;
            x = 0x100 - g_CondorDrawnCamX;
            for (u = 0; u < right; u += 16) {
                tile->x0 = x;
                tile->u0 = u;
                tile->v0 = v;
                tile->y0 = y;
                x += 16;
                addPrim(&ot[CONDOR_MAP_DEPTH], tile);
                tile++;
            }
        }
        AddPrim(&ot[CONDOR_MAP_DEPTH], &g_CondorDrawBuf->drModes[mode]);
    }
    return 1;
}

// The current buffer is done. When both are, the next light becomes the current one.
static inline void CondorEndFade(void) {
    if (g_CondorBufIdx == 0) {
        g_CondorBufDirty0 = 0;
    } else {
        g_CondorBufDirty1 = 0;
    }
    if ((g_CondorBufDirty0 | g_CondorBufDirty1) == 0) {
        g_CondorLight = g_CondorNextLight;
        g_CondorNextLight = 0;
    }
}

void CondorStartDarkFade(void) { CondorDarkenMap(); }

// Goes to the darkness behind a menu, from the full light or from the deeper darkness.
void CondorStepDarkFade(void) {
    SPRT_16* tile;
    s32 i;

    tile = g_CondorBuffers[g_CondorBufIdx].tiles;
    if (g_CondorLight == CONDOR_LIGHT_FULL) {
        if (tile->r0 > CONDOR_MENU_LIGHT) {
            for (i = 0; i < CONDOR_TILES; i++) {
                tile->r0 -= CONDOR_LIGHT_STEP;
                tile->g0 -= CONDOR_LIGHT_STEP;
                tile->b0 -= CONDOR_LIGHT_STEP;
                tile++;
            }
        } else {
            CondorEndFade();
        }
    }
    if (g_CondorLight == CONDOR_LIGHT_PAUSE) {
        if (tile->r0 < CONDOR_MENU_LIGHT) {
            for (i = 0; i < CONDOR_TILES; i++, tile++) {
                tile->r0 += CONDOR_LIGHT_STEP;
                tile->g0 += CONDOR_LIGHT_STEP;
                tile->b0 += CONDOR_LIGHT_STEP;
            }
        } else {
            CondorEndFade();
        }
    }
    if (g_CondorLight == CONDOR_LIGHT_MENU) {
        CondorEndFade();
    }
}

// Sets the colors of the units that changed, and changes the light of the map.
void CondorUpdateColorQueue(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 count;
    s32 isBlue;
    CondorUnitTri* tri;
    CondorShapeTri* shape;
    POLY_G3* poly;
    s32 old;
    SPRT_16* tile;

    if (g_CondorColorQueueCount != 0) {
        for (i = 0; i < g_CondorColorQueueCount; i++) {
            tri = g_CondorColorQueue[i].tris;
            count = g_CondorColorQueue[i].count;
            shape = g_CondorColorQueue[i].shape;
            isBlue = count & CONDOR_IS_BLUE;
            count &= 0xFFFF & ~CONDOR_IS_BLUE;
            if (!isBlue) {
                for (j = 0; j < count; j++, tri++, shape++) {
                    poly = &tri->polys[g_CondorBufIdx];
                    CondorCopyColors(poly, shape);
                }
            } else {
                for (j = 0; j < count; j++) {
                    poly = &tri->polys[g_CondorBufIdx];
                    CondorCopyBlueColors(poly, shape);
                    tri++;
                    shape++;
                }
            }
        }
        g_CondorColorQueueCount = 0;
    }

    switch (g_CondorNextLight) {
    case CONDOR_LIGHT_FULL:
        tile = g_CondorBuffers[g_CondorBufIdx].tiles;
        old = tile->r0;
        if (old < CONDOR_FULL_LIGHT) {
            for (k = 0; k < CONDOR_TILES; k++, tile++) {
                tile->r0 += CONDOR_LIGHT_STEP;
                tile->g0 += CONDOR_LIGHT_STEP;
                tile->b0 += CONDOR_LIGHT_STEP;
            }
        } else {
            CondorEndFade();
        }
        break;
    case CONDOR_LIGHT_MENU:
        CondorStepDarkFade();
        break;
    case CONDOR_LIGHT_PAUSE:
        tile = g_CondorBuffers[g_CondorBufIdx].tiles;
        if (tile->r0 > CONDOR_PAUSE_LIGHT) {
            for (k = 0; k < CONDOR_TILES; k++, tile++) {
                tile->r0 -= CONDOR_LIGHT_STEP;
                tile->g0 -= CONDOR_LIGHT_STEP;
                tile->b0 -= CONDOR_LIGHT_STEP;
            }
        } else {
            CondorEndFade();
        }
        break;
    }
}

// Plays a sound of the battle in the middle, on a channel from 1 to 4; 0 stops the channel.
void CondorPlaySound(s16 sound, s16 channel) {
    g_AkaoCmd.opcode = channel + CONDOR_SOUND_CHANNEL1 - 1;
    g_AkaoCmd.params[0] = CONDOR_PAN_MIDDLE;
    g_AkaoCmd.params[1] = sound;
    AkaoExec();
}
