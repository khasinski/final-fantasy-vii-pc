#ifndef WORLD_ENCOUNTERS_H
#define WORLD_ENCOUNTERS_H

#include "world_private.h"

s32 g_WorldBattleSteps;  // frames of movement since the last check, negative for a while after entering
s32 g_WorldBattleDanger; // grows until there is a battle
s32 g_WorldEncountersOn;

void CopyAreaName(s16 area);
s32 WorldGetChocoboRating(void);
s32 WorldIsBattleEscaped(void);
void WorldEncounterInit(void);
void WorldResetStepsAfterEntering(void);
void WorldEncounterDelay(void);
void WorldSetEncounters(s32 on);
void WorldUpdateEncounter(void);

#endif
