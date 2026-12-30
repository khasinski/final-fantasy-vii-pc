//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "system.h"
#include <game.h>
#include <libetc.h>
#include "tmd.h"

#define SNOW_TEXTURE_BUFFER PSX_RAM(0x80120000)
u32 g_SnowPrevButtons;
u32 g_SnowRepeatButtons; // never read
s32 g_SnowRepeatTimer;

void SnowReadPad(void) {
    u32 buttons;
    u32 prev;

    g_SnowPrevButtons = g_SnowButtons;
    // The original passes the number of a pad, but the function takes no parameter and returns the keys of both.
    buttons = ((u32 (*)(s32))InputReadPadsRaw)(0);
    prev = g_SnowPrevButtons;
    g_SnowButtons = buttons;
    g_SnowPressedButtons = (prev ^ buttons) & buttons;
    if (prev != buttons) {
        g_SnowRepeatTimer = 0;
    }
    g_SnowRepeatButtons = (g_SnowRepeatTimer == 0 || g_SnowRepeatTimer >= 16) ? buttons : 0;
    g_SnowRepeatTimer++;
}

void SnowLoadSounds(void) {
    SysCdromStartLoadLzs(g_SnowSoundFile.sector, g_SnowSoundFile.size, SNOW_SOUND_BUFFER, NULL);
    while (SystemCdromReadChain()) {
    }
}

void SnowLoadTextures(void) {
    TIM_IMAGE tim;
    s32 i;

    SysCdromStartLoadLzs(g_SnowTextureFile.sector, g_SnowTextureFile.size, SNOW_TEXTURE_BUFFER, NULL);
    while (SystemCdromReadChain()) {
    }
    for (i = 0; i < SNOW_TEXTURE_COUNT; i++) {
        OpenTIM((u32*)(g_SnowTextureOffsets[i] + SNOW_TEXTURE_BUFFER));
        ReadTIM(&tim);
        LoadImage(tim.prect, tim.paddr);
#ifndef SNOW_SECOND_COURSE
        if (tim.crect)
#endif
        {
            LoadImage(tim.crect, tim.caddr);
        }
    }
#ifndef SNOW_SECOND_COURSE
    DrawSync(0);
#endif
    DrawSync(0);
}

void SnowLoadModels(void) {
    SysCdromStartLoadLzs(g_SnowModelFile.sector, g_SnowModelFile.size, SNOW_MODEL_BUFFER, NULL);
    while (SystemCdromReadChain()) {
    }
    SnowRelocateTmd((SnowTmdHeader*)SNOW_MODEL_BUFFER);
}
