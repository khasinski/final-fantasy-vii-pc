//! PSYQ=3.3
#include "condor.h"

// Left and right turn the unit as it sees them, a quarter of the circle at the most: it looks down the map, so left
// turns it to the right side of the screen.
static inline void CondorTurnAim(CondorUnit* unit) {
    s16 angle;

    if (g_CondorPadHeld & PADLleft) {
        g_CondorAimAngle -= 32;
        if (g_CondorAimAngle < 0) {
            g_CondorAimAngle = 0;
        }
    }
    if (g_CondorPadHeld & PADLright) {
        g_CondorAimAngle += 32;
        if (g_CondorAimAngle > 0x400) {
            g_CondorAimAngle = 0x400;
        }
    }
    angle = g_CondorAimAngle - 0x200;
    unit->dir = angle;
    unit->aimDir = angle;
    g_CondorPreviewAngle = angle;
}

static inline void CondorEndAim(void) {
    CondorChangeLight(CONDOR_LIGHT_FULL);
    g_CondorSubMode = CONDOR_MODE_BATTLE;
    g_CondorPauseFlag = 0;
}

// Turns a machine that was just placed. The cross button takes it back, with its cost.
void CondorUpdatePlaceAim(void) {
    CondorUnit* unit;
    u16 type;
    s16 serial;

    unit = &g_CondorUnits[g_CondorCurUnit];
    CondorTurnAim(unit);
    if (g_CondorPadPressed & PADRright) {
        CondorPlayMenuSound(CONDOR_SOUND_OK);
        CondorEndAim();
    }
    if (g_CondorPadPressed & PADRdown) {
        CondorPlayMenuSound(CONDOR_SOUND_BACK);
        CondorEndAim();
        g_CondorFunds += g_CondorUnitCost;
        g_CondorUnits[g_CondorCurUnit].flags = 0;
        g_CondorAllyCount--;
        type = unit->type;
        serial = g_CondorUnitSerials[type];
        serial--;
        if (serial == 0) {
            serial = 99;
        }
        g_CondorUnitSerials[type] = serial;
        CondorUpdateUnitCounts();
    }
}

// Turns a machine that stands there already. The cross button turns it back.
void CondorUpdateRotateAim(void) {
    CondorUnit* unit;
    u16 angle;

    unit = &g_CondorUnits[g_CondorCurUnit];
    CondorTurnAim(unit);
    if (g_CondorPadPressed & PADRright) {
        CondorPlayMenuSound(CONDOR_SOUND_OK);
        CondorEndAim();
        unit->range = g_CondorRangeRadius;
        CondorLeaveUnit();
    }
    if (g_CondorPadPressed & PADRdown) {
        CondorPlayMenuSound(CONDOR_SOUND_BACK);
        angle = g_CondorOldAim;
        CondorEndAim();
        CondorLeaveUnit();
        unit->dir = angle;
        unit->aimDir = angle;
    }
}

// Sends the current unit away.
void CondorRemoveSelectedUnit(void) {
    g_CondorUnits[g_CondorCurUnit].deadTimer = CONDOR_DEAD;
    g_CondorAllyCount--;
    CondorUpdateUnitCounts();
}
