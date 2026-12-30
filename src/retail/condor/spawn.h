#ifndef CONDOR_SPAWN_H
#define CONDOR_SPAWN_H

#include "condor.h"

// The unit gets the next number of its kind, from 1 to 99.
static inline void CondorNumberUnit(CondorUnit* unit) {
    u8 serial;

    serial = g_CondorUnitSerials[unit->type];
    unit->serial = serial;
    serial++;
    if (serial >= 100) {
        serial = 1;
    }
    g_CondorUnitSerials[unit->type] = serial;
}

// The first free place from start on and before end, CONDOR_NO_SLOT for none.
static inline u16 CondorFindFreeUnit(s32 start, s32 end) {
    s32 i;
    CondorUnit* unit;

    unit = &g_CondorUnits[start];
    for (i = start; i < end; i++, unit++) {
        if (unit->flags == 0) {
            return i;
        }
    }
    return CONDOR_NO_SLOT;
}

// Puts something where a unit is.
static inline void CondorCopyPlace(CondorUnit* unit, CondorUnit* owner) {
    setVector(&unit->pos, owner->pos.vx, owner->pos.vy, owner->pos.vz);
    setVector(&unit->view, owner->view.vx, owner->view.vy, owner->view.vz);
}

// Sets up g_CondorSpawnBuf for something without a place or a time of its own.
static inline void CondorClearSpawn(CondorPoint* point) {
    g_CondorSpawnBuf->time = g_CondorSpawnBuf->path = 0;
    g_CondorSpawnBuf->x = g_CondorSpawnBuf->y = 0;
    point->x = g_CondorSpawnBuf->x;
    point->y = g_CondorSpawnBuf->y;
}

#endif
