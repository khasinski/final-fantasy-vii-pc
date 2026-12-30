//! PSYQ=3.3
#include "line.h"

static inline s16 CondorTryDuel(s32 index, s32 other) {
    if (CondorCanFight(&g_CondorUnits[index])) {
        return CondorDuel(index, other);
    }
    return CONDOR_DUEL_SURVIVED;
}

void CondorUpdateSubMode(void) {
    s16 done;
    s32 i;

    switch (g_CondorSubMode) {
    case CONDOR_MODE_TO_UNIT:
        CondorMoveCursorToUnit();
        break;
    case CONDOR_MODE_FROM_GOAL:
        CondorMoveCursorFromGoal();
        break;
    case CONDOR_MODE_INTRO:
        CondorUpdateStageIntro();
        break;
    case CONDOR_MODE_DUEL: {
        s32 focus;
        s32 other;
        s32 result;

        g_CondorNotice = 0;
        focus = g_CondorFocusUnit;
        other = g_CondorUnits[focus].opponent;
        result = CondorTryDuel(focus, other);
        if (result == CONDOR_DUEL_WON) {
            CondorEndMeleeDuel(focus, other);
        }
        if (result == CONDOR_DUEL_SURVIVED) {
            g_CondorSubMode = CONDOR_MODE_DUEL_BACK;
            g_CondorUnits[g_CondorUnits[g_CondorFocusUnit].opponent].duelStep = CONDOR_DUEL_START;
        }
        break;
    }
    case CONDOR_MODE_DUEL_BACK: {
        s32 focus;
        s32 other;
        s32 result;

        focus = g_CondorFocusUnit;
        other = g_CondorUnits[focus].opponent;
        if (CondorCanFight(&g_CondorUnits[focus])) {
            result = CondorDuel(other, focus);
            if (result == CONDOR_DUEL_WON) {
                CondorEndMeleeDuel(other, focus);
            }
            if (result == CONDOR_DUEL_SURVIVED) {
                CondorEndMeleeDuel(other, focus);
            }
        } else {
            CondorEndMeleeDuel(other, focus);
        }
        break;
    }
    case CONDOR_MODE_RING:
        CondorUpdateRing();
        break;
    case CONDOR_MODE_PLACE:
        CondorUpdatePlaceAim();
        break;
    case CONDOR_MODE_PAUSE:
        CondorUpdatePause();
        break;
    case CONDOR_MODE_CONFIRM:
        CondorUpdateConfirmMenu();
        break;
    case CONDOR_MODE_DEFEAT:
        done = 0;
        if (++g_CondorIntroStep > 600) {
            done = 1;
        }
        g_CondorBannerY++;
        if (g_CondorBannerY >= 64) {
            g_CondorBannerY = 64;
            if (g_CondorPadPressed & (PADRright | PADRdown)) {
                done++;
            }
        }
        if (done) {
            g_CondorResult = CONDOR_END_LOST;
        }
        break;
    case CONDOR_MODE_VICTORY:
        if (g_CondorIntroStep < 360) {
            g_CondorIntroStep++;
            g_CondorBannerY++;
            if (g_CondorBannerY >= 64) {
                g_CondorBannerY = 64;
            }
        } else {
            g_CondorResult = CONDOR_END_WON;
        }
        break;
    case CONDOR_MODE_CURSOR:
        CondorSpeedUpCursor();
        for (i = 0; i < g_CondorCursorSpeed; i++) {
            CondorStepAutoCursor();
        }
        break;
    case CONDOR_MODE_PICTURE:
        CondorUpdatePicture();
        break;
    case CONDOR_MODE_TURN:
        CondorUpdateRotateAim();
        break;
    case CONDOR_MODE_NOTICE:
        g_CondorBannerY += 4;
        if (g_CondorBannerY >= g_CondorBannerEnd) {
            g_CondorBannerY = g_CondorBannerEnd;
            g_CondorSubMode = CONDOR_MODE_BATTLE;
        }
        break;
    case 1: // nothing sets it
        g_CondorSubMode = CONDOR_MODE_BATTLE;
        break;
    }
}
