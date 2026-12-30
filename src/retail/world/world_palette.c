//! PSYQ=3.3 CC1=2.6.3
// The darker and bluer palettes for the fog under water, made from the one of the ground. Also the rest of the fade.
#include "world_light.h"
#include "world_math.h"

#define PALETTE_X 0
#define PALETTE_Y 480

#define SNOW_FRAMES 100 // until the snow fades out again

void WorldFadeStartSnow(s32 layer) {
    WorldFadeInSnow(layer);
    g_WorldFadeTimers[layer] = SNOW_FRAMES;
}

s32 WorldFadeIsStopped(void) { return !g_WorldFadeSteps[FADE_SCREEN]; }

void WorldPaletteInit(void) {
    RECT rect;
    SVECTOR* color;
    SVECTOR* end;
    s32* noise;
    u16* pixel;
    s32 i;

    rect.x = PALETTE_X;
    rect.y = PALETTE_Y;
    rect.w = PALETTE_SIZE;
    rect.h = 1;
    StoreImage(&rect, (u32*)g_WorldPalette);
    DrawSync(0);
    pixel = g_WorldPalette;
    end = &g_WorldPaletteColors[PALETTE_SIZE];
    for (color = g_WorldPaletteColors; color < end; color++) {
        color->vx = (*pixel << 10) & 0x7C00;
        color->vy = (*pixel << 5) & 0x7C00;
        color->vz = *pixel++ & 0x7C00;
    }
    for (i = 0, noise = g_WorldPaletteNoise; i < PALETTE_SIZE; i++) {
        *noise++ = WorldRandom() * 4;
    }
}

void WorldPaletteUpdate(s32 row) {
    VECTOR color;
    MATRIX m;
    RECT rect;
    s32 flag;
    SVECTOR* source;
    SVECTOR* end;
    s32* noise;
    u16* pixel;
    s32 offset;

    rect.x = PALETTE_X;
    rect.y = PALETTE_Y + row;
    rect.w = PALETTE_SIZE;
    rect.h = 1;
    m.m[0][0] = m.m[1][1] = m.m[2][2] = g_WorldPaletteScales[row] << 5;
    m.m[0][1] = m.m[0][2] = m.m[1][0] = m.m[1][2] = m.m[2][0] = m.m[2][1] = 0;
    m.t[0] = 0;
    m.t[1] = 0;
    m.t[2] = g_WorldPaletteOffsets[row] << 5;
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    pixel = g_WorldPalette;
    noise = g_WorldPaletteNoise;
    end = &g_WorldPaletteColors[PALETTE_SIZE];
    for (source = g_WorldPaletteColors; source < end; source++) {
        RotTrans(source, &color, &flag);
        offset = *noise++;
        color.vx = offset + color.vx;
        color.vy = offset + color.vy;
        color.vz = offset + color.vz;
        *pixel++ = ((color.vx >> 10) & 0x1F) | ((color.vy >> 5) & 0x3E0) | (color.vz & 0x7C00);
    }
    LoadImage(&rect, (u32*)g_WorldPalette);
}
