#ifndef CONDOR_NOTICE_H
#define CONDOR_NOTICE_H

#include "condor.h"

// Uploads the name and the points of a unit while no other one is the current one.
static inline void CondorShowNameOf(CondorUnit* unit) {
    if (g_CondorCurUnit == -1) {
        g_CondorCurUnit = unit - g_CondorUnits;
        CondorDrawUnitHpText();
        g_CondorCurUnit = -1;
    }
}

// Stops the battle and tells the player something about a unit.
static inline void CondorShowNotice(s32 kind, s16 text, s16 index) {
    g_CondorNotice = kind;
    g_CondorIntroStep = 0;
    g_CondorNextCurUnit = index;
    g_CondorUploadTextId = text;
    CondorUploadName(g_CondorUnits[index].type, index);
#ifndef RETAIL_JP // the first version leaves the finger of the menu where it was
    g_CondorMenuCursor = 0;
    g_CondorMenuLeft = -8;
    g_CondorFingerX = -8;
    g_CondorMenuTop = 1;
    g_CondorFingerY = 1;
#endif
    CondorPlaySound(CONDOR_SOUND_NOTICE, 1);
    CondorPlaySound(0, 2);
    CondorPlaySound(0, 3);
    CondorPlaySound(0, 4);
    g_CondorPauseFlag = 1;
    g_CondorIntroStep = 0;
    g_CondorBannerY = -32;
    CondorStartDarkFade();
    g_CondorSubMode = CONDOR_MODE_NOTICE;
}

#endif
