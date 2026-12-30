#ifndef CONDOR_COMBAT_H
#define CONDOR_COMBAT_H

#include "condor.h"

// How much of its strength a kind of weapon has against each class of unit, in percent.
#define CONDOR_CLASSES 20
#define CONDOR_STRENGTH ((u8*)CONDOR_PART(CONDOR_DATA_STRENGTHS))

static inline s16 CondorFreePopup(void) {
    s32 i;

    for (i = 0; i < CONDOR_POPUPS; i++) {
        if (g_CondorPopups[i].timer == 0) {
            return i;
        }
    }
    return CONDOR_NO_POPUP;
}

// Whether a unit can meet others in a duel.
static inline s16 CondorIsFighter(CondorUnit* unit) {
    s16 is;

    is = 0;
    switch (unit->aiType) {
    case CONDOR_AI_FIGHT:
    case CONDOR_AI_SHOOT:
    case CONDOR_AI_REPAIR:
    case CONDOR_AI_WORK:
    case CONDOR_AI_ENEMY:
        is = 1;
        break;
    }
    return is;
}

static inline u8 CondorCalcDamage(CondorUnit* weapon, CondorUnit* target) {
    u8* table;
    u8 percent;

    table = CONDOR_STRENGTH;
    percent = table[weapon->unitClass * CONDOR_CLASSES + target->unitClass];
    if (percent != 0) {
        return weapon->attack * percent / 100;
    }
    return 0;
}

// Sets the first command through the struct and the second one through the variable at the same address: the
// order of the constants shows that the original mixed the two.
static inline void CondorPlayUnitSound(s32 sound, u16 x) {
    g_AkaoCmd.opcode = CONDOR_SOUND_CHANNEL3;
    g_CondorSoundParam1 = CONDOR_PAN_MIDDLE;
    g_CondorSoundId = 0;
    AkaoExec();
    g_CondorSoundCmd = CONDOR_SOUND_CHANNEL3;
    g_CondorSoundId = sound;
    g_CondorSoundParam1 = CONDOR_PAN(x);
    AkaoExec();
}

static inline void CondorKillUnit(CondorUnit* unit) {
    if (unit->deadTimer == 0) {
        unit->deadTimer = CONDOR_DEAD;
        if (unit->type < CONDOR_ENEMY) {
            g_CondorAllyCount--;
        } else {
            g_CondorEnemyCount--;
        }
        CondorUpdateUnitCounts();
    }
}

#endif
