//! PSYQ=3.3
#include "spawn.h"

// The units that a stage starts with, and the enemies that come later.

#define CONDOR_FIRST_ALLIES ((CondorSpawn*)CONDOR_PART(CONDOR_DATA_ALLIES))
#define CONDOR_ENEMIES(stage) ((CondorSpawn*)CONDOR_PART(CONDOR_DATA_ENEMIES + (stage)))

static inline void CondorCopySpawn(CondorSpawn* spawn, CondorPoint* point) {
    g_CondorSpawnBuf->type = spawn->type;
    g_CondorSpawnBuf->x = spawn->x;
    g_CondorSpawnBuf->y = spawn->y;
    g_CondorSpawnBuf->path = spawn->path;
    g_CondorSpawnBuf->time = spawn->time;
    g_CondorSpawnBuf->targeting = spawn->targeting;
    point->x = g_CondorSpawnBuf->x << 4;
    point->y = g_CondorSpawnBuf->y << 4;
}

void CondorSpawnInitialAllies(void) {
    CondorUnit* unit;
    CondorSpawn* spawn;
    CondorSavedUnit* saved;
    CondorPoint unused; // the frame of the original has room for a second point
    CondorPoint point;
    s16 failed;
    s32 slot;
    u16 dir;

    if (g_CondorBattleState == CONDOR_BATTLE_GIVEN) {
        unit = g_CondorUnits;
        spawn = CONDOR_FIRST_ALLIES;
        while (spawn->type != CONDOR_NO_MORE_SPAWNS) {
            slot = g_CondorAllyCount;
            CondorCopySpawn(spawn, &point);
            if (CondorInitUnit(unit, g_CondorSpawnBuf, slot, &point) == 0) {
                CondorNumberUnit(unit);
                unit++;
                g_CondorAllyCount++;
            }
            spawn++;
        }
    }
    if (g_CondorBattleState == CONDOR_BATTLE_SAVED) {
        unit = g_CondorUnits;
        saved = g_CondorSavedUnits;
        while (saved->x != -1) {
            slot = g_CondorAllyCount;
            g_CondorSpawnBuf->type = saved->type;
            g_CondorSpawnBuf->x = 0;
            g_CondorSpawnBuf->y = 0;
            g_CondorSpawnBuf->path = 0;
            g_CondorSpawnBuf->time = g_CondorSpawnBuf->targeting = 0;
            point.x = saved->x;
            point.y = saved->y;
            failed = CondorInitUnit(unit, g_CondorSpawnBuf, slot, &point);
            if (unit->flags != 0) {
                dir = saved->dir;
                unit->dir = dir;
                unit->aimDir = dir;
            }
            if (failed == 0) {
                CondorNumberUnit(unit);
                unit++;
                g_CondorAllyCount++;
            }
            saved++;
        }
    }
    CondorUpdateUnitCounts();
}

void CondorSpawnNextEnemy(void) {
    CondorSpawn* spawn;
    s32 seconds;
    u16 slot;
    CondorPoint point;
    CondorUnit* unit;

    if (g_CondorBattleState == CONDOR_BATTLE_PLACING) {
        return;
    }
    spawn = CONDOR_ENEMIES(g_CondorStageId);
    spawn += g_CondorEnemiesSent;
    if (spawn->type == CONDOR_NO_MORE_SPAWNS) {
        return;
    }
    if (g_CondorEnemyCount >= CONDOR_FIGHTERS - CONDOR_ALLIES) {
        return;
    }
    g_CondorSpawnTimer = g_CondorSpeedStep + g_CondorSpawnTimer;
    seconds = g_CondorSpawnTimer;
    if (seconds != 0) {
        seconds /= 60;
    }
    g_CondorCurTimeSec = seconds;
    g_CondorNextSpawnSec = spawn->time;
    if (seconds < spawn->time) {
        return;
    }
    slot = CondorFindFreeUnit(CONDOR_ALLIES, CONDOR_FIGHTERS);
    if (slot == CONDOR_NO_SLOT) {
        return;
    }
    CondorCopySpawn(spawn, &point);
    unit = &g_CondorUnits[slot];
    if (CondorInitUnit(unit, g_CondorSpawnBuf, slot, &point) == 0) {
        g_CondorEnemyCount++;
        CondorUpdateUnitCounts();
        CondorNumberUnit(unit);
        g_CondorEnemiesSent++;
    }
}
