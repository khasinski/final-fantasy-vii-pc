//! PSYQ=3.3 CC1=2.6.3

#include <game.h>
#include <host/enhancements.h>
#include <libetc.h>
#include "field/field_private.h"

enum FieldSpecialSlot { BACK_ATTACK_FIRST, BACK_ATTACK_SECOND, SIDE_ATTACK, PINCER_ATTACK };

// Only the first five weights are tested. Slot six gets the rest of the roll.
#define STANDARD_FALLBACK 5

// Higher values in the high byte slow the accumulation of danger.
#define ENCOUNTERS_ENABLED(x) ((x) & 1)
#define ENCOUNTER_RATE(x) (((x) & 0xFF00) >> 8)
// Chance out of 64. Bug: the shift keeps the sign, so a chance of 32 or more turns into 224 or more in the u8 sum.
#define ENCOUNTER_PROB(x) ((x) >> 10)
#define ENCOUNTER_MASTERED_PROB(x) ((x) >> 11) // Half the chance if player has equipped mastered Pre-emptive materia.
// Encounters that put the party at a disadvantage
#define ADD_AMBUSH_PROB(threshold, encounter)                                                                          \
    if (!PREEMPTIVE_MASTERED(g_PreemptiveRate)) {                                                                      \
        threshold += ENCOUNTER_PROB(encounter);                                                                        \
    } else {                                                                                                           \
        threshold += ENCOUNTER_MASTERED_PROB(encounter);                                                               \
    }
#define ENCOUNTER_ID(x) ((x) & 0x3FF)

static u8 FieldGetRandomU8FromList(void) {
    g_FieldStepId++;
    if (!g_FieldStepId) {
        g_FieldStepOffset += 13;
    }
    return g_RandomTable[g_FieldStepId] - g_FieldStepOffset;
}

static u8 FieldGetNextRandomU8(void) {
    g_EncounterRandomIndex++;
    return g_RandomTable[g_EncounterRandomIndex];
}

void FieldBattleCheck(void) {
    u8 roll;
    s32 i;
    u8 threshold;
    FieldEncounters* encounters;

    if (!g_FieldState.encounterTableId) {
        encounters = &g_FieldEncounters[0];
    } else {
        encounters = &g_FieldEncounters[1];
    }

    // Check once every eight calls.
    g_EncounterCheckTimer += 32;
    if (g_EncounterCheckTimer) {
        return;
    }

    // Increase HP for party members that have the Cat's Bell accessory.
    SysUpdateCatsBell();

    Savemap.memory_bank_4[STEP_COUNTER]++;
    if (!Savemap.memory_bank_4[STEP_COUNTER] && Savemap.memory_bank_4[STEP_COUNTER + 1] != 255) {
        Savemap.memory_bank_4[STEP_COUNTER + 1]++;
    }
    if (!ENCOUNTERS_ENABLED(encounters->rate) || g_FieldMoviePlaying || g_FieldState.battlesDisabled ||
        HostEncounterMode() == 2) {
        return;
    }

    {
        s32 dangerDelta = g_FieldEntity[g_PlayerModelId].moveSpeed / ENCOUNTER_RATE(encounters->rate);
        if (HostEncounterMode() == 1) {
            dangerDelta >>= 1;
        }
        g_EncounterDanger += dangerDelta;
    }

    // Do we get a pre-emptive encounter?
    roll = FieldGetRandomU8FromList();
    if (roll < PREEMPTIVE_CHANCE(g_PreemptiveRate)) {
        g_BattleModeFlags = EVENT_BATTLE_PREEMPTIVE;
    } else {
        g_BattleModeFlags = 0;
    }

    // Do we get an encounter?
    roll = FieldGetRandomU8FromList();
    if (roll >= ((u32)(g_EncounterDanger * g_EncounterRate) >> 12)) {
        return;
    }

    StopFieldMapPreload();
    g_FieldState.eventCmd = EVTCMD_ENTERING_BATTLE;
    g_EncounterTriggered = 1;

    // Special formations share a six-bit roll. Mastered Pre-emptive
    // halves both back attacks and the pincer, but only back attacks
    // clear the pre-emptive flag set by the independent step roll.
    threshold = 0;
    roll = FieldGetNextRandomU8() >> 2;
    ADD_AMBUSH_PROB(threshold, encounters->special[BACK_ATTACK_FIRST]);
    if (roll < threshold) {
        g_FieldState.eventCmdParam = ENCOUNTER_ID(encounters->special[BACK_ATTACK_FIRST]);
        g_BattleModeFlags = 0;
        return;
    }
    ADD_AMBUSH_PROB(threshold, encounters->special[BACK_ATTACK_SECOND]);
    if (roll < threshold) {
        g_FieldState.eventCmdParam = ENCOUNTER_ID(encounters->special[BACK_ATTACK_SECOND]);
        g_BattleModeFlags = 0;
        return;
    }
    threshold += ENCOUNTER_PROB(encounters->special[SIDE_ATTACK]);
    if (roll < threshold) {
        g_FieldState.eventCmdParam = ENCOUNTER_ID(encounters->special[SIDE_ATTACK]);
        return;
    }
    ADD_AMBUSH_PROB(threshold, encounters->special[PINCER_ATTACK]);
    if (roll < threshold) {
        g_FieldState.eventCmdParam = ENCOUNTER_ID(encounters->special[PINCER_ATTACK]);
        return;
    }

    // Regular formations draw a fresh roll from the formation table.
    threshold = 0;
    roll = FieldGetNextRandomU8() >> 2;
    g_FieldState.eventCmdParam = ENCOUNTER_ID(encounters->standard[STANDARD_FALLBACK]);
    for (i = 0; i < STANDARD_FALLBACK; i++) {
        threshold += ENCOUNTER_PROB(encounters->standard[i]);
        if (roll < threshold) {
            g_FieldState.eventCmdParam = ENCOUNTER_ID(encounters->standard[i]);
            break;
        }
    }

    // Try again with new random number if we get the same encounter twice in a row.
    if (g_FieldState.eventCmdParam != g_PrevEncounterId) {
        g_PrevEncounterId = g_FieldState.eventCmdParam;
        return;
    }

    threshold = 0;
    roll = FieldGetNextRandomU8() >> 2;
    g_FieldState.eventCmdParam = ENCOUNTER_ID(encounters->standard[STANDARD_FALLBACK]);
    for (i = 0; i < STANDARD_FALLBACK; i++) {
        threshold += ENCOUNTER_PROB(encounters->standard[i]);
        if (roll < threshold) {
            g_FieldState.eventCmdParam = ENCOUNTER_ID(encounters->standard[i]);
            g_PrevEncounterId = g_FieldState.eventCmdParam;
            return;
        }
    }
    // Bug: falling through to slot six on the second roll leaves
    // g_PrevEncounterId pointing to the encounter we just rerolled.
}
