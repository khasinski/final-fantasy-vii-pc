//! PSYQ=3.3
#include "spawn.h"

static inline s16 CondorIsTooDear(s32 type) {
    CondorUnitKind* kind;

    kind = CONDOR_KINDS;
    kind += type;
    if ((u32)g_CondorFunds >= kind->cost) {
        return 0;
    }
    return 1;
}

// The soldiers that cost too much are blue.
static inline void CondorShowRingUnit(CondorUnit* unit) {
    unit->vel.vx = unit->vel.vy = 0;
    unit->angle.vx = unit->angle.vz = 0;
    unit->frame = 0;
    g_CondorBlueTint = CondorIsTooDear(g_CondorSpawnBuf->type);
    CondorShowUnitFrame(unit);
    g_CondorBlueTint = 0;
}

static inline void CondorPlaceInRing(CondorUnit* unit, s16 angle) {
    CondorAngleToVectorScaled(angle & 0xFFF, 140);
    setVector(&unit->view, g_CondorLineStepX, 0, -g_CondorLineStepY);
}

// One of the three enemies beside the kind in front: CondorDrawRing shows the one that it beats and the one that beats
// it. An inline function gives other code.
#define CONDOR_RING_MARK(index, kind, x)                                                           \
    slot = index;                                                                                  \
    g_CondorSpawnBuf->type = kind;                                                                 \
    CondorInitUnit(&g_CondorUnits[slot], g_CondorSpawnBuf, slot, &point);                          \
    g_CondorUnits[slot].view.vx = x;                                                               \
    g_CondorUnits[slot].view.vy = 24;                                                              \
    g_CondorUnits[slot].view.vz = -64;                                                             \
    g_CondorUnits[slot].vel.vx = g_CondorUnits[slot].vel.vy = 0;                                   \
    g_CondorUnits[slot].angle.vx = g_CondorUnits[slot].angle.vz = 0;                               \
    g_CondorUnits[slot].frame = 0;                                                                 \
    g_CondorUnits[slot].scale.vx = g_CondorUnits[slot].scale.vy = g_CondorUnits[slot].scale.vz =   \
        g_CondorScreenDist / g_CondorScaleDivisor / 2

// Puts the soldiers that can be hired in a ring. The result is 1 if there is no room for one
// where the cursor is.
s16 CondorOpenRing(void) {
    CondorPoint point;
    u8 kinds0[CONDOR_RING_KINDS] = {
        CONDOR_FIGHTER, CONDOR_ATTACKER, CONDOR_DEFENDER, CONDOR_SHOOTER, CONDOR_REPAIRER, CONDOR_WORKER,
        CONDOR_STONER, CONDOR_CATAPULT,
    };
    u8 kinds1[CONDOR_RING_KINDS] = {
        CONDOR_FIGHTER, CONDOR_ATTACKER, CONDOR_DEFENDER, CONDOR_SHOOTER, CONDOR_REPAIRER, CONDOR_WORKER,
        CONDOR_STONER, CONDOR_CATAPULT, CONDOR_FIRE_CATAPULT,
    };
    u8 kinds2[CONDOR_RING_KINDS] = {
        CONDOR_FIGHTER, CONDOR_ATTACKER, CONDOR_DEFENDER, CONDOR_SHOOTER, CONDOR_REPAIRER, CONDOR_WORKER,
        CONDOR_STONER, CONDOR_TRISTONER, CONDOR_CATAPULT,
    };
    u8 kinds3[CONDOR_RING_KINDS] = {
        CONDOR_FIGHTER, CONDOR_ATTACKER, CONDOR_DEFENDER, CONDOR_SHOOTER, CONDOR_REPAIRER, CONDOR_WORKER,
        CONDOR_STONER, CONDOR_TRISTONER, CONDOR_CATAPULT, CONDOR_FIRE_CATAPULT,
    };
    CondorUnit* unit;
    u8* kinds;
    s16 place;
    s16 i;
    s32 count;
    s32 slot;

    switch (g_CondorKindSet & 3) {
    case 0:
        kinds = kinds0;
        g_CondorRingCount = 8;
        g_CondorRingSlice = 0x1000 / 8;
        break;
    case 1:
        kinds = kinds1;
        g_CondorRingCount = 9;
        g_CondorRingSlice = 0x1000 / 9;
        break;
    case 2:
        kinds = kinds2;
        g_CondorRingCount = 9;
        g_CondorRingSlice = 0x1000 / 9;
        break;
    default:
        kinds = kinds3;
        g_CondorRingCount = 10;
        g_CondorRingSlice = 0x1000 / 10;
        break;
    }
    for (i = 0; i < CONDOR_RING_KINDS; i++) {
        g_CondorRingKinds[i] = *kinds++;
    }

    g_CondorPauseFlag = 1;
    CondorDarkenMap();
    count = 0;
    slot = CONDOR_RING;
    g_CondorRingFront = 0;
    g_CondorAimAngle = 0;
    g_CondorRingTurn = 0;
    g_CondorMarkSpin = 0;
    g_CondorSoldierSpin = 0;
    g_CondorRingInfo = 0;
    setVector(&g_CondorRingSpin, 0, 0, 0);
    setVector(&g_CondorRingTrans, 0, 0, g_CondorScreenDist * 2);
    setVector(&g_CondorRingAngle, 0xB8, 0, 0);
    setVector(&g_CondorRingScale, g_CondorScreenDist, g_CondorScreenDist, g_CondorScreenDist);

    unit = &g_CondorUnits[slot];
    g_CondorSpawnBuf->type = g_CondorRingKinds[g_CondorListTop];
    g_CondorSpawnBuf->path = 0;
    g_CondorSpawnBuf->time = 0;
    point.x = g_CondorCursor.x;
    point.y = CONDOR_MAP_HEIGHT - g_CondorCursor.y;
    point.z = -40;
    i = CondorInitUnit(unit, g_CondorSpawnBuf, CONDOR_NEEDS_ROOM | CONDOR_RING, &point);
    if (i == 1) {
        CondorPlayMenuSound(CONDOR_SOUND_REFUSED);
        unit->flags = 0;
        return 1;
    }
    CondorPlayMenuSound(CONDOR_SOUND_OK);
    CondorShowRingUnit(unit);
    setVector(&g_CondorRingCenter, unit->view.vx, unit->view.vy, unit->view.vz - 0x118);
    CondorPlaceInRing(unit, -(count * (u16)g_CondorRingSlice));
    slot++;
    g_CondorSubMode = CONDOR_MODE_RING;
    CondorUploadName(g_CondorSpawnBuf->type, g_CondorPlacedSlot + 1);
    CondorDrawKindInfo(g_CondorSpawnBuf->type);
    count++;
    unit++;
    for (i = 1; i < g_CondorRingCount; i++) {
        place = i + g_CondorListTop;
        if (place >= g_CondorRingCount) {
            place -= g_CondorRingCount;
        }
        g_CondorSpawnBuf->type = g_CondorRingKinds[place];
        CondorInitUnit(unit, g_CondorSpawnBuf, (u16)slot, &point);
        CondorShowRingUnit(unit);
        CondorPlaceInRing(unit, -(count * (u16)g_CondorRingSlice));
        unit++;
        slot++;
        count++;
    }
    CONDOR_RING_MARK(CONDOR_RING_MARKS + 2, CONDOR_WYVERN, 12);
    CONDOR_RING_MARK(CONDOR_RING_MARKS + 1, CONDOR_BEAST, 34);
    CONDOR_RING_MARK(CONDOR_RING_MARKS, CONDOR_BARBARIAN, 56);
    g_CondorSubMode = CONDOR_MODE_RING;
    return 0;
}

// Places a soldier. The result is 1 if there is no room at the cursor.
s32 CondorSpawnAllyUnit(u8 type) {
    CondorPoint point;
    s32 i;
    u16 slot;
    CondorUnit* unit;
    CondorUnit* shown;
    s32 count;
    s16 range;

    slot = CondorFindFreeUnit(0, CONDOR_ALLIES);
    if (slot != CONDOR_NO_SLOT) {
        g_CondorSubMode = CONDOR_MODE_PLACE;
        g_CondorPlacedSlot = slot;
        g_CondorSpawnBuf->type = type;
        g_CondorSpawnBuf->path = 0;
        g_CondorSpawnBuf->time = 0;
        point.z = 40;
        point.x = g_CondorCursor.x;
        point.y = CONDOR_MAP_HEIGHT - g_CondorCursor.y;
        unit = &g_CondorUnits[slot];
        if (CondorInitUnit(unit, g_CondorSpawnBuf, slot, &point) == 1) {
            CondorPlayMenuSound(CONDOR_SOUND_REFUSED);
            unit->flags = 0;
            g_CondorSubMode = CONDOR_MODE_BATTLE;
            return 1;
        }
        CondorPlayMenuSound(CONDOR_SOUND_OK);
        unit->vel.vx = unit->vel.vy = 0;
        g_CondorFunds -= g_CondorUnitCost;
        g_CondorAllyCount++;
        CondorNumberUnit(unit);
        g_CondorCurUnit = slot;
        CondorDrawUnitHpText();
    }

    if (unit->aiType == CONDOR_AI_ROLL || unit->aiType == CONDOR_AI_LOB) {
        g_CondorSubMode = CONDOR_MODE_PLACE;
        range = unit->range;
        g_CondorAimAngle = 0x200;
        g_CondorRingFront = 0;
        g_CondorRangeRadius = range;
    } else {
        shown = &g_CondorUnits[CONDOR_RING];
        count = g_CondorRingCount;
        CondorChangeLight(CONDOR_LIGHT_FULL);
        g_CondorPauseFlag = 0;
        for (i = 0; i < count; i++, shown++) {
            shown->flags = 0;
        }
        if (g_CondorBattleState == CONDOR_BATTLE_PLACING) {
            g_CondorUploadTextId = CONDOR_TEXT_PLACING;
        }
        g_CondorSubMode = CONDOR_MODE_BATTLE;
    }
    return 0;
}

// Which of the soldiers is in front at an angle. Without the copy of the parameter the code is another one.
static inline s16 CondorRingPlace(s16 value) {
    s16 angle;
    s16 place;

    angle = value;
    if (angle == 0) {
        place = 0;
    } else {
        place = angle / g_CondorRingSlice;
    }
    if (angle == g_CondorRingCount) {
        place = 0;
    }
    return place;
}

static inline void CondorClearRing(void) {
    CondorUnit* unit;
    s32 i;

    unit = &g_CondorUnits[CONDOR_RING];
    for (i = 0; i < g_CondorRingCount; i++, unit++) {
        unit->flags = 0;
    }
}

// Turns the ring of soldiers and hires the one in front. The original has one variable for
// the angle and for the index of the first loop.
void CondorUpdateRing(void) {
    CondorUnit* unit;
    u16 spin;
    s16 angle;
    s16 from;
    s16 place;
    s16 first;

    first = CONDOR_RING;
    unit = &g_CondorUnits[CONDOR_RING];
    g_CondorMarkSpin += 16;
    spin = g_CondorSoldierSpin += 32;
    for (angle = 0; angle < g_CondorRingCount; angle++, unit++) {
        unit->angle.vy = spin;
    }
    g_CondorUnits[CONDOR_RING_MARKS].angle.vy = g_CondorUnits[CONDOR_RING_MARKS + 1].angle.vy =
        g_CondorUnits[CONDOR_RING_MARKS + 2].angle.vy = -g_CondorMarkSpin;

    if (g_CondorPadHeld & PADLleft) {
        g_CondorRingTurn = -48;
    }
    if (g_CondorPadHeld & PADLright) {
        g_CondorRingTurn = 48;
    }
    if (g_CondorRingTurn != 0) {
        if ((g_CondorPadHeld & (PADLright | PADLleft)) == 0) {
            if (g_CondorRingTurn > 0) {
                angle = g_CondorAimAngle & 0xFFF;
                from = CondorRingPlace(angle);
                if (from != CondorRingPlace((angle + g_CondorRingTurn) & 0xFFF)) {
                    g_CondorRingTurn = (from + 1) * g_CondorRingSlice - angle;
                    g_CondorAimAngle += g_CondorRingTurn;
                    g_CondorRingAngle.vy += g_CondorRingTurn;
                    g_CondorRingTurn = 0;
                } else {
                    g_CondorAimAngle += g_CondorRingTurn;
                    g_CondorRingAngle.vy += g_CondorRingTurn;
                }
            } else {
                angle = g_CondorAimAngle & 0xFFF;
                from = CondorRingPlace(angle);
                if (from == CondorRingPlace((angle + g_CondorRingTurn) & 0xFFF)) {
                    g_CondorAimAngle += g_CondorRingTurn;
                    g_CondorRingAngle.vy += g_CondorRingTurn;
                } else {
                    if (from != 0) {
                        g_CondorRingTurn = -(angle % g_CondorRingSlice);
                        g_CondorAimAngle += g_CondorRingTurn;
                        g_CondorRingAngle.vy += g_CondorRingTurn;
                    } else {
                        g_CondorAimAngle = 0;
                        g_CondorRingAngle.vy = 0;
                    }
                    g_CondorRingTurn = 0;
                }
            }
        } else {
            g_CondorAimAngle += g_CondorRingTurn;
            g_CondorRingAngle.vy += g_CondorRingTurn;
        }
    }

    place = (g_CondorAimAngle & 0xFFF) / g_CondorRingSlice;
    if (place == g_CondorRingCount) {
        place = 0;
    }
    if (place != g_CondorRingFront) {
        g_CondorRingFront = place;
        g_AkaoCmd.opcode = CONDOR_SOUND_CHANNEL1;
        g_CondorSoundParam1 = CONDOR_PAN_MIDDLE;
        g_CondorSoundId = CONDOR_SOUND_OK;
        AkaoExec();
        place += g_CondorListTop;
        if (place >= g_CondorRingCount) {
            place -= g_CondorRingCount;
        }
        CondorUploadName(g_CondorRingKinds[place], g_CondorPlacedSlot + 1);
        CondorDrawKindInfo(g_CondorRingKinds[place]);
    }
    if ((g_CondorPadHeld & (PADLright | PADLleft)) == 0) {
        g_CondorUnits[first + place].angle.vy = 0;
        switch (g_CondorRingKinds[place]) {
        case CONDOR_ATTACKER:
        case CONDOR_DEFENDER:
        case CONDOR_SHOOTER:
            g_CondorRingInfo = g_CondorRingKinds[place] - 1;
            break;
        default:
            g_CondorRingInfo = 0;
            break;
        }
    } else {
        g_CondorRingInfo = 0;
    }

    if (g_CondorPadPressed & PADRright) {
        if (g_CondorRingKinds[place] != CONDOR_NOT_FOR_HIRE && (u32)g_CondorFunds >= g_CondorUnitCost) {
            CondorClearRing();
            if (g_CondorBattleState == CONDOR_BATTLE_PLACING) {
                g_CondorUploadTextId = CONDOR_TEXT_PLACING;
            }
            CondorSpawnAllyUnit(g_CondorRingKinds[place]);
            CondorUpdateUnitCounts();
        } else {
            CondorPlayMenuSound(CONDOR_SOUND_REFUSED);
        }
    }
    if (g_CondorPadPressed & PADRdown) {
        CondorPlayMenuSound(CONDOR_SOUND_BACK);
        CondorClearRing();
        if (g_CondorBattleState == CONDOR_BATTLE_PLACING) {
            g_CondorUploadTextId = CONDOR_TEXT_PLACING;
        }
        CondorChangeLight(CONDOR_LIGHT_FULL);
        g_CondorPauseFlag = 0;
        g_CondorSubMode = CONDOR_MODE_BATTLE;
    }
}
