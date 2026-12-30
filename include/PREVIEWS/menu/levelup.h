#ifndef MENU_LEVELUP_H
#define MENU_LEVELUP_H

#include <game.h>

#define MAX_EXP 999999999

// The entries of LevelUpRow.stat, baseStat and curve after those of StatIndex up to STAT_LUCK
enum { ROW_HP = STAT_LUCK + 1, ROW_MP, CURVE_EXP };

// A character being levelled up (shared by namemenu and batres).
typedef struct {
    s32 growthTier; // level bracket, 0..7, indexes the growth curve
    u8 charId;
    u8 level;
    u8 pad[2];
    u16 baseStat[8];
    u16 stat[8];
    u8* curve;
    u32 expBeforeGain;
    u32 exp;
    s32 expGain;
    s32 initialLevelThreshold;
    s32 levelThresholds[16]; // successive thresholds above the starting level, including the first one not reached
    u32 currentLevelThreshold;
    u32 nextLevelThreshold;
} LevelUpRow;

// Each overlay compiles its own copy of level_up.inc.
static void LoadLevelUpRow(LevelUpRow* p, SavePartyMember* c);
static void StoreLevelUpRow(LevelUpRow* p, SavePartyMember* c);
static void InitLevelUpRow(LevelUpRow* p);
static void GiveExp(LevelUpRow* p);
static s32 SelectGrowthTierAndCalcExp(LevelUpRow* p, s32 level);

#endif
