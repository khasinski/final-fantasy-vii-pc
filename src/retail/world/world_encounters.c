//! PSYQ=3.3 CC1=2.6.3
// The random battles of the world map.
#include <host/enhancements.h>
#include "world_actor.h"
#include "world_battles.h"
#include "world_encounters.h"
#include "world_math.h"
#include "world_movement.h"
#include "world_savemap.h"
#include "world_sound.h"
#include "world_state.h"
#include "world_terrain.h"
#include "world_track.h"
#include <battle/battle.h>
#include <savevars.h>
#include <main/overlay.h>
#include <main/sysmenu.h>

#define PLACE_NAME (0x300 + BANK4_PLACE_NAME) // from the first memory bank
#define MODELS_WITH_BATTLES (CHARACTER_MASK | 1 << MODEL_BUGGY)

// WorldUpdateEncounter tests the counter before incrementing it. From zero, the check is on movement frame 17.
#define ENCOUNTER_CHECK_STEP 16
#define CATS_BELL_STEP 8
#define ENTRY_GRACE_STEPS 140
#define BATTLE_GRACE_STEPS 30

void CopyAreaName(s16 area) {
    u8* from;
    u8* bank;
    u8* to;
    u8* end;
    s32 terminator;
    u8 character;

    from = WorldGetAreaName(area);
    terminator = TEXT_END;
    // memory_bank_4 gives other code
    bank = Savemap.memory_bank_1;
    to = bank + PLACE_NAME;
    end = bank + PLACE_NAME + PLACE_NAME_LENGTH;
    do {
        character = *from++;
        *to++ = character;
    } while (character != terminator && to < end);
}

void WorldSetChocoboRating(s32 rating) { WORLD_SAVE.chocoboRating = rating; }

s32 WorldGetChocoboRating(void) { return WORLD_SAVE.chocoboRating; }

s32 WorldIsBattleEscaped(void) { return (g_BattleParams.mode & BATTLE_RESULT_ESCAPED) != 0; }

// Both Enemy Lure and Pre-emptive double the effective rate above
// normal. Mask the mastery bit before comparing Pre-emptive.
s32 WorldGetEncounterRate(void) {
    u32 rate;
    s32 mode = HostEncounterMode();

    if (mode == 2) {
        return 0;
    }
    rate = g_EncounterRate;
    if (rate > RATE_NORMAL) {
        rate *= 2;
    }
    if (mode == 1) {
        rate >>= 1;
    }
    return rate;
}

s32 WorldGetPreemptiveRate(void) {
    s32 rate;

    rate = PREEMPTIVE_CHANCE(g_PreemptiveRate);
    if (rate > RATE_NORMAL) {
        rate *= 2;
    }
    return rate;
}

// Also fewer pincer attacks
s32 WorldHasLessBackAttacks(void) { return PREEMPTIVE_MASTERED(g_PreemptiveRate); }

s32 WorldGetChocoboRate(void) { return g_ChocoboRate; }

s32 WorldCanMeetYuffie(void) { return Savemap.memory_bank_2[BANK2_YUFFIE_ENCOUNTER] & 1; }

s32 WorldAllowsBackAttacks(void) { return 1; }

s32 WorldAllowsSideAttacks(void) {
    s32 count;
    s32 i;

    count = 0;
    for (i = 0; i < NUM_PARTY; i++) {
        count += Savemap.partyID[i] != CHAR_EMPTY;
    }
    return count >= 2;
}

s32 WorldAllowsPincers(void) { return 1; }

void WorldEncounterInit(void) {
    g_WorldBattleDanger = 0;
    WorldResetStepsAfterEntering();
}

void WorldResetStepsAfterEntering(void) { g_WorldBattleSteps = -ENTRY_GRACE_STEPS; }

void WorldEncounterDelay(void) { g_WorldBattleSteps = -BATTLE_GRACE_STEPS; }

void WorldSetEncounters(s32 on) { g_WorldEncountersOn = on; }

// Returns the scene with the flags of WORLD_BATTLE_ (game.h), or -1. Add the entire packed SCENE word to each
// threshold. The low ten bits of each scene id bias the roll, leaving less of the range for the last entry.
s32 WorldSelectBattle(void) {
    WorldBattles* set;
    // Reuse the terrain register for the selected list. Separate locals change the branches and delay slots.
    union {
        s32 id;
        s32 setIndex;
    } terrain;
    s32 region;
    s32 rarity;
    s32 cloudLevel;
    s32 forestScene;
    s32 roll;
    s32 packedThreshold;
    s32 i;
    s32 rerolls;
    s32 scene;
    s32 preemptive;
    s32 chocobo;
    s32 yuffie;

    preemptive = 0;
    chocobo = 0;
    yuffie = 0;
    scene = -1;
    terrain.id = WorldGetPcEntityTerrainId();
    region = WorldGetPcEntityWalkmeshRegion();
    if (WorldGetEncounterRate()) {
        if (region < 0) {
            region = 0;
        } else if (region >= NUM_REGIONS) {
            region = NUM_REGIONS - 1;
        }
        if (terrain.id == 16) {
            terrain.id = TERRAIN_GRASS;
        }
        if (terrain.id == TERRAIN_QUICKSAND) {
            terrain.id = TERRAIN_DESERT;
        }
        // The first match wins. Unlisted terrain falls back to the region's grass encounters.
        if (g_WorldBattleTerrains[region][0] == terrain.id) {
            terrain.setIndex = 0;
        } else if (g_WorldBattleTerrains[region][1] == terrain.id) {
            terrain.setIndex = 1;
        } else if (g_WorldBattleTerrains[region][2] == terrain.id) {
            terrain.setIndex = 2;
        } else if (g_WorldBattleTerrains[region][3] == terrain.id) {
            terrain.setIndex = 3;
        } else {
            terrain.setIndex = 0;
        }
        set = &g_WorldBattles[region][terrain.setIndex];
        rarity = set->rarity >> 8;
        if (rarity) {
            g_WorldBattleDanger += (WorldGetEncounterRate() << 10) / rarity;
        } else { // no battles here, but the first check on a terrain with some may well start one
            g_WorldBattleDanger += 0x7FFF;
        }
        if (WorldRandom() < g_WorldBattleDanger >> 8 && (set->rarity & 1)) {
            // The Yuffie roll consumes a random byte even outside forests and jungles.
            if (WorldRandom() < g_WorldYuffieChances[region] &&
                (WorldGetPcEntityTerrainId() == TERRAIN_FOREST || WorldGetPcEntityTerrainId() == TERRAIN_JUNGLE) &&
                WorldCanMeetYuffie()) {
                cloudLevel = SysGetCloudLevel(0);
                for (i = 0; i < LEN(g_WorldYuffieBattles); i++) {
                    if (cloudLevel <= g_WorldYuffieBattles[i].maxCloudLevel) {
                        break;
                    }
                }
                if (i >= LEN(g_WorldYuffieBattles)) {
                    i = LEN(g_WorldYuffieBattles) - 1;
                }
                forestScene = g_WorldYuffieBattles[i].forestScene;
                forestScene &= SCENE_MASK;
                if (WorldGetPcEntityTerrainId() == TERRAIN_JUNGLE) {
                    scene = forestScene + 1;
                } else {
                    scene = forestScene;
                }
                yuffie = 1;
            } else {
                g_WorldBattleDanger = 0;
                if (WorldGetPcEntityWalkmeshFlag() && WorldGetChocoboRate() &&
                    WorldIsPcEntityModelInMask(CHARACTER_MASK)) {
                    roll = (WorldRandom() << 12) / WorldGetChocoboRate();
                    packedThreshold = set->chocobo[0];
                    if (roll < packedThreshold) {
                        scene = set->chocobo[0] & SCENE_MASK;
                    } else if (roll < (packedThreshold += set->chocobo[1])) {
                        scene = set->chocobo[1] & SCENE_MASK;
                    } else if (roll < (packedThreshold += set->chocobo[2])) {
                        scene = set->chocobo[2] & SCENE_MASK;
                    } else if (roll < (packedThreshold += set->chocobo[3])) {
                        scene = set->chocobo[3] & SCENE_MASK;
                    }
                    for (i = 0; i < LEN(g_WorldChocoboRatings); i++) {
                        if (g_WorldChocoboRatings[i].scene == scene) {
                            break;
                        }
                    }
                    if (i < LEN(g_WorldChocoboRatings)) {
                        WorldSetChocoboRating(g_WorldChocoboRatings[i].rating);
                    }
                    chocobo = scene != -1;
                }
                // A chocobo battle still gets a preemptive roll. Only a missing scene can draw a special formation.
                preemptive = WorldRandom() < WorldGetPreemptiveRate();
                if (!preemptive) {
                    if (WorldAllowsBackAttacks() && scene < 0) {
                        roll = WorldRandom() << (WorldHasLessBackAttacks() + 8);
                        packedThreshold = set->backAttack[0];
                        if (roll < packedThreshold) {
                            scene = set->backAttack[0] & SCENE_MASK;
                        } else if (roll < (packedThreshold += set->backAttack[1])) {
                            scene = set->backAttack[1] & SCENE_MASK;
                        }
                    }
                    if (WorldAllowsSideAttacks() && scene < 0 &&
                        (roll = WorldRandom() << 8) < (packedThreshold = set->sideAttack)) {
                        scene = set->sideAttack & SCENE_MASK;
                    }
                    if (WorldAllowsPincers() && scene < 0) {
                        roll = WorldRandom() << (WorldHasLessBackAttacks() + 8);
                        packedThreshold = set->pincer;
                        if (roll < packedThreshold) {
                            scene = set->pincer & SCENE_MASK;
                        }
                    }
                }
                if (scene < 0) {
                    // Only normal encounters reroll a repeat, and only once.
                    rerolls = 0;
                    do {
                        roll = WorldRandom() << 8;
                        packedThreshold = set->normal[0];
                        if (roll < packedThreshold) {
                            scene = set->normal[0] & SCENE_MASK;
                        } else if (roll < (packedThreshold += set->normal[1])) {
                            scene = set->normal[1] & SCENE_MASK;
                        } else if (roll < (packedThreshold += set->normal[2])) {
                            scene = set->normal[2] & SCENE_MASK;
                        } else if (roll < (packedThreshold += set->normal[3])) {
                            scene = set->normal[3] & SCENE_MASK;
                        } else if (roll < (packedThreshold += set->normal[4])) {
                            scene = set->normal[4] & SCENE_MASK;
                        } else if (roll < (packedThreshold += set->normal[5])) {
                            scene = set->normal[5] & SCENE_MASK;
                        }
                    } while (rerolls++ < 1 && scene == WORLD_SAVE.lastBattle);
                }
            }
        }
    }
    if (scene != -1) {
        WORLD_SAVE.lastBattle = scene;
        WorldSetMusicForced(1);
        PlayMusicTrack(chocobo ? MUSIC_CHOCOBO_BATTLE : MUSIC_BATTLE);
    }
    return scene | (preemptive * WORLD_BATTLE_PREEMPTIVE) | (yuffie * WORLD_BATTLE_YUFFIE);
}

void WorldUpdateEncounter(void) {
    VECTOR position;
    VECTOR previous;
    s32 map;
    s32 kind;
    s32 beforeCheckStep;
    s32 battle;

    map = WorldGetMapId();
    if (g_FieldState.battlesDisabled == 0 && map != WORLD_MAP_UNDERWATER && !WorldTrackIsMoving() && WorldIsInputOn()) {
        kind = WorldGetPcEntityWalkmeshKind();
        WorldGetPosFromPcEntity(&position);
        WorldGetPos2FromPcEntity(&previous);
        if (WorldIsPcEntityModelInMask(MODELS_WITH_BATTLES) && g_WorldEncountersOn) {
            if ((kind == 0) && (position.vx != previous.vx || position.vz != previous.vz)) {
                if ((g_WorldBattleSteps == CATS_BELL_STEP) || (g_WorldBattleSteps == ENCOUNTER_CHECK_STEP)) {
                    SysUpdateCatsBell();
                }
                beforeCheckStep = g_WorldBattleSteps < ENCOUNTER_CHECK_STEP;
                g_WorldBattleSteps += 1;
                if (beforeCheckStep == 0) {
                    g_WorldBattleSteps = 0;
                    battle = WorldSelectBattle();
                    if (battle != -1) {
                        WorldSetPcEntityPos(&previous);
                        WorldStartBattle(battle);
                    }
                }
            }
        } else {
            g_WorldBattleSteps = 0;
        }
    }
}
