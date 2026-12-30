//! PSYQ=3.3 CC1=2.7.2
#include "namemenu.h"
#include "menu/levelup.h"
#include "main/overlay.h"

// Brings a new member to the average level of the others, shifted by half of the
// character's own bias. An odd bias starts from level 1 up to the level the field
// script has set.
void JoinParty(SavePartyMember* member) {
    LevelUpRow row;
    s32 targetLevel = 0;
    s32 memberCount = 0;
    s8 bias = 0;
    s32 i;
    s32 saveSlot;

    if (member->char_id < NUM_CHARACTERS) {
        bias = g_CharacterTable[member->char_id].startLevelBias;
    }
    // PHS bits identify characters. Find each one in the save before reading its level.
    for (i = 0; i < NUM_CHARACTERS; i++) {
        if ((Savemap.phs_visibility_mask >> i) & 1) {
            for (saveSlot = 0; saveSlot < NUM_CHARACTERS; saveSlot++) {
                if (Savemap.party[saveSlot].char_id == i) {
                    if (i != member->char_id) {
                        memberCount++;
                        targetLevel += Savemap.party[saveSlot].level;
                    }
                    break;
                }
            }
        }
    }
    if (memberCount == 0) {
        memberCount = 1;
        targetLevel = member->level;
    }
    targetLevel /= memberCount;
    if (bias & 1) {
        targetLevel = Savemap.memory_bank_1[BANK1_JOIN_LEVEL];
    } else {
        targetLevel += bias / 2;
    }
    if (targetLevel <= 0) {
        targetLevel = 1;
    }
    LoadLevelUpRow(&row, member);
    if (bias & 1) {
        row.expBeforeGain = 0;
        row.level = 1;
        for (i = 0; i < LEN(row.baseStat); i++) {
            row.baseStat[i] = 0;
        }
    }
    InitLevelUpRow(&row);
    // This is a gain, so the existing EXP counts too. Only the scripted path cleared it.
    row.expGain = SelectGrowthTierAndCalcExp(&row, targetLevel - 1);
    GiveExp(&row);
    StoreLevelUpRow(&row, member);
}

#include "../level_up.inc"
