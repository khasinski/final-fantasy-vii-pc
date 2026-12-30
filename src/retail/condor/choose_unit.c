//! PSYQ=3.3
#include "condor.h"
#include "line.h"

// Moves a unit of the choice along one axis.
static inline void CondorMoveChoice(s16* pos, s16 goal, u16* speed, u8* frac) {
    u16 step;

    if (*pos == goal) {
        *speed = 0;
    } else {
        step = *speed + *frac;
        *frac = step;
        step >>= 8;
        if (step != 0) {
            if (step >= 0x80) {
                step |= 0xFF00;
            }
            *pos += step;
        }
    }
}

// Moves a unit of the choice by 8 steps.
static inline void CondorStepChoice(CondorChoice* choice) {
    u16 j;

    for (j = 0; j < 8; j++) {
        CondorMoveChoice(&choice->pos.x, choice->goal.x, &choice->stepX, &choice->fracX);
        CondorMoveChoice(&choice->pos.y, choice->goal.y, &choice->stepY, &choice->fracY);
    }
}

static inline void CondorShowCurUnit(void) {
    CondorUploadName(g_CondorUnits[g_CondorCurUnit].type, g_CondorCurUnit);
    CondorDrawUnitHpText();
}

// Moves the units apart, lets the player choose one and moves them back. It has a result in its
// type but never sets one.
s16 CondorUpdateChoice(void) {
    CondorChoice* choice;
    CondorUnit* unit;
    s16 moving;
    s16 i;

    switch (g_CondorPauseFlag) {
    case CONDOR_CHOICE_SPREADS:
        choice = g_CondorChoices;
        moving = g_CondorChoiceCount;
        for (i = 0; i < g_CondorChoiceCount; choice++, i++) {
            if ((choice->stepX | choice->stepY) == 0) {
                moving--;
            } else {
                CondorStepChoice(choice);
                unit = choice->unit;
                unit->view.vx = choice->pos.x;
                unit->view.vy = choice->pos.y;
            }
        }
        if (moving == 0) {
            g_CondorPauseFlag = CONDOR_CHOICE_OPEN;
        }
        break;
    case CONDOR_CHOICE_OPEN:
        if (g_CondorPadRepeat & PADLright) {
            CondorPlayMenuSound(CONDOR_SOUND_OK);
            g_CondorChoice++;
            if (g_CondorChoice >= g_CondorChoiceCount) {
                g_CondorChoice = 0;
            }
            g_CondorCurUnit = g_CondorChoices[g_CondorChoice].unit - g_CondorUnits;
            CondorShowCurUnit();
        }
        if (g_CondorPadRepeat & PADLleft) {
            CondorPlayMenuSound(CONDOR_SOUND_OK);
            g_CondorChoice--;
            if (g_CondorChoice < 0) {
                g_CondorChoice = g_CondorChoiceCount - 1;
            }
            g_CondorCurUnit = g_CondorChoices[g_CondorChoice].unit - g_CondorUnits;
            CondorShowCurUnit();
        }
        if (g_CondorPadPressed & (PADRright | PADRdown)) {
            if (g_CondorPadPressed & PADRright) {
                g_CondorOrderStatus = CONDOR_ORDER_CHOSEN;
                CondorPlayMenuSound(CONDOR_SOUND_OK);
            } else {
                g_CondorOrderStatus = CONDOR_ORDER_CANCELLED;
                CondorPlayMenuSound(CONDOR_SOUND_BACK);
            }
            choice = g_CondorChoices;
            for (i = 0; i < g_CondorChoiceCount; i++, choice++) {
                unit = choice->unit;
                CondorInitLineStep(unit->view.vx, unit->view.vy, choice->home.x, choice->home.y);
                choice->stepX = g_CondorLineStepX;
                choice->stepY = g_CondorLineStepY;
                choice->fracX = choice->fracY = 0;
                choice->goal.x = choice->home.x;
                choice->goal.y = choice->home.y;
                choice->goal.z = choice->home.z;
                unit->view.vz = choice->home.z;
            }
            g_CondorPauseFlag = CONDOR_CHOICE_CLOSES;
        } else {
            // The original counts through the units here and does nothing with them. A loop like the one above that
            // only reads choice->unit gives the same bytes.
            for (i = 0; i < g_CondorChoiceCount; i++) {
            }
        }
        break;
    case CONDOR_CHOICE_CLOSES:
        choice = g_CondorChoices;
        moving = g_CondorChoiceCount;
        for (i = 0; i < g_CondorChoiceCount; choice++, i++) {
            if ((choice->stepX | choice->stepY) == 0) {
                moving--;
            } else {
                CondorStepChoice(choice);
                unit = choice->unit;
                unit->view.vx = choice->pos.x;
                unit->view.vy = choice->pos.y;
            }
        }
        if (moving == 0) {
            choice = g_CondorChoices;
            for (i = 0; i < g_CondorChoiceCount; i++, choice++) {
                unit = choice->unit;
                unit->view.vx = choice->home.x;
                unit->view.vy = choice->home.y;
                unit->view.vz = choice->home.z;
                unit->angle.vy = choice->spin;
                unit->dir = choice->dir;
            }
            if (g_CondorOrderStatus == CONDOR_ORDER_CHOSEN) {
                g_CondorCurUnit = g_CondorChoices[g_CondorChoice].index;
            } else {
                g_CondorCurUnit = g_CondorChoiceOldUnit;
            }
            CondorShowCurUnit();
            g_CondorSubMode = CONDOR_MODE_BATTLE;
            g_CondorPauseFlag = 0;
            if (g_CondorUiState == CONDOR_UI_MAP) {
                if (g_CondorOrderStatus == CONDOR_ORDER_CHOSEN && g_CondorUnits[g_CondorCurUnit].type < CONDOR_ENEMY) {
                    CondorOpenCommands();
                } else {
                    CondorChangeLight(CONDOR_LIGHT_FULL);
                }
            }
            if (g_CondorUiState == CONDOR_UI_GOAL) {
                if (g_CondorOrderStatus == CONDOR_ORDER_CHOSEN) {
                    g_CondorSelectedTarget = g_CondorCurUnit;
                }
                g_CondorCurUnit = g_CondorChoiceOldUnit;
            }
            g_CondorChoiceDone++;
        }
        break;
    }
    return 0;
}
