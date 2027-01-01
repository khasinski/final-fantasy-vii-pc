//! PSYQ=3.3

#include "highway_private.h"
#include <host/enhancements.h>

// Without its parameters, because the original calls it here as if it were not declared: it does not convert the
// arguments to the s16 and the u8 of the definition.
void HighwayDrawGauge();

// Draw the fade over the picture and return the mode for the next frame.
u8 HighwayDrawFade(HighwayBuffer* db, u8 mode) {
    POLY_G4* fade;
    POLY_FT4* poly;

    switch (mode) {
    case HIGHWAY_FADE_START_IN:
        g_HighwayFadeLevel = 0xFC;
        mode = HIGHWAY_FADE_IN;
        break;
    case HIGHWAY_FADE_START_OUT:
        g_HighwayFadeLevel = 0;
        mode = HIGHWAY_FADE_OUT;
        break;
    case HIGHWAY_FADE_IN:
        g_HighwayFadeLevel -= 4;
        if (!g_HighwayFadeLevel) {
            mode = HIGHWAY_FADE_NONE;
        }
        break;
    case HIGHWAY_FADE_OUT:
        if (g_HighwayFadeLevel < 0xF0) {
            g_HighwayFadeLevel += 4;
        } else {
            g_HighwayFadeLevel = 0xFF;
        }
        break;
    }
    fade = db->prims.g4Cursor;
    poly = db->prims.ft4Cursor;
    setRGB0(fade, g_HighwayFadeLevel, g_HighwayFadeLevel, g_HighwayFadeLevel);
    setRGB1(fade, g_HighwayFadeLevel, g_HighwayFadeLevel, g_HighwayFadeLevel);
    setRGB2(fade, g_HighwayFadeLevel, g_HighwayFadeLevel, g_HighwayFadeLevel);
    if (HostWidescreen()) {
        setXY4(fade, -120, 0, 440, 0, -120, 0xF0, 440, 0xF0);
    } else {
        setXY4(fade, 0, 0, 0x140, 0, 0, 0xF0, 0x140, 0xF0);
    }
    setRGB3(fade, g_HighwayFadeLevel, g_HighwayFadeLevel, g_HighwayFadeLevel);
    SetSemiTrans(fade, 1);
    addPrim(&db->hudOt[HIGHWAY_HUD_OT_FADE], fade);
    fade++;
    setXY4(poly, 0, 0, 0, 0, 0, 0, 0, 0);
    setRGB0(poly, 0, 0, 0);
    setUV4(poly, 0, 0, 0, 0, 0, 0, 0, 0);
    poly->tpage = GetTPage(1, 2, 0x140, 0xE0);
    poly->clut = GetClut(0x10, 0x1E4);
    addPrim(&db->hudOt[HIGHWAY_HUD_OT_FADE], poly);
    poly++;
    db->prims.ft4Cursor = poly;
    db->prims.g4Cursor = fade;
    return mode;
}

// A hit that empties a gauge or finds it empty does its whole damage to another one of the truck as well.
// Below 30 points the upper right one, that of Aerith, loses nothing by its own hits, only by those that are passed on.
void HighwayGaugeDamage(u8 index, s16 damage) {
    u8 i;
    u8 next;
    u8 found;

    if (g_HighwayGauges[HIGHWAY_GAUGE_UPPER_RIGHT].hp < 30 && index == HIGHWAY_GAUGE_UPPER_RIGHT) {
        damage = 0;
    }
    g_HighwayGauges[index].flash = 0x70;
    g_HighwayGauges[index].damage += damage;
    if (damage < g_HighwayGauges[index].hp) {
        g_HighwayGauges[index].hp -= damage;
    } else {
        g_HighwayGauges[index].hp = 0;
    }
    if (!g_HighwayGauges[index].hp) {
        found = 0;
        for (i = 0; i < NUM_HIGHWAY_GAUGES - 1; i++) {
            next = (index + i) % (NUM_HIGHWAY_GAUGES - 1) + 1;
            if (g_HighwayGauges[next].hp) {
                index = next;
                found = 1;
            }
        }
        if (found == 1) {
            g_HighwayGauges[index].flash = 0x70;
            g_HighwayGauges[index].damage += damage;
            if (damage < g_HighwayGauges[index].hp) {
                g_HighwayGauges[index].hp -= damage;
            } else {
                g_HighwayGauges[index].hp = 0;
            }
        }
    }
}

void HighwayDrawGauges(HighwayBuffer* db) {
    s32 i;

    for (i = 0; i < LEN(g_HighwayGauges); i++) {
        if (rand() % 30 == 0 && g_HighwayGauges[i].iconState == 1 && g_HighwayGauges[i].hp > 10) {
            g_HighwayGauges[i].iconState = 3;
        }
        if (g_HighwayGauges[i].iconState >= 2) {
            g_HighwayGauges[i].iconState--;
        }
        HighwayDrawGauge(db, i, g_HighwayGauges[i].flash, g_HighwayGauges[i].iconState);
        if (g_HighwayGauges[i].flash) {
            g_HighwayGauges[i].flash -= 8;
        }
    }
}
