//! PSYQ=3.3 CC1=2.7.2

#include "battle/battle_private.h"
#include <host/enhancements.h>
#include "main/main_private.h"
#include "main/overlay.h"
#include "menu/levelup.h"

// statuses that the party still shows after the end of the battle, until the results screen
#define RESULT_STATUS_MASK (STATUS_DEATH | STATUS_SADNESS | STATUS_FURY | STATUS_FROG | STATUS_SMALL)

// Savemap.memory_bank_4: AP of all battles, four bytes
#define BANK4_TOTAL_AP 2

#define NO_RESULT_SLOT (-1)

// in BATTLE
void BattleGiveApToEquippedMateria(s32 partyId, s32 ap); // s16 and u16 there, but no conversion is made here

static void CommitBattleResults(s32 sharedHp, s32 sharedMp);
static void LearnEnemySkills(SavePartyMember* c, u32 skills);
static void GiveReserveExp(s32 reserveCharMask);
static void ResetBattleResults(void);
static void GivePartyMemberExp(SavePartyMember* c, s32 exp, s32 slot);
s32 LearnLimitBreaks(SavePartyMember* c, s32 kills, s32 limitUses);

// Ends the battle: plays its last pose and music, writes the inventory and the state of the party back to the save
// data, and hands EXP, AP, gil and items to the results screen.
void BattleResultsMain(void) {
    s32 renderMode;
    s32 reserveCharMask;
    s32 sharedHp;
    s32 sharedMp;
    s32 outcome;
    s32 poseFrames;
    s32 dropCount;
    s32 i;
    s32 j;
    s32 numMerged;
    s32 numPresent;
    s32 musicPending;
    s32 enemyType;
    s32 enemyHpTable;
    s32 skills;
    u16 drop;
    BattleItemEntry* item;
    SceneEnemy* enemy;
    SavePartyMember* c;
    ActiveCharacterData* active;
    u32 exp;

    outcome = g_BattleState.cycleFlags;
    // A bit per character ID. Remove the active party below, including members who earned no EXP.
    reserveCharMask = Savemap.phs_visibility_mask;
    poseFrames = 0;
    dropCount = 0;
    renderMode = VSYNC_RENDER_NONE;
    sharedHp = 0;
    sharedMp = 0;
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        if (g_BattleState.combatant[i].actorId != -1) {
            BattleRunUnitScript(i, AI_SCRIPT_BATTLE_END, PRIORITY_COMMAND);
        }
    }
    if (g_BattleState.setupFlags & BATTLE_MODE_KEEP_ENEMY_HP) {
        enemyHpTable = g_BatresShared.savedEnemyHP.tableIndex;
        for (i = 0; i < NUM_ENEMY; i++) {
            g_BatresShared.savedEnemyHP.enemyHP[enemyHpTable][i] = g_BattleState.combatant[i + START_ENEMY].curHP;
        }
    }
    // The Transform of Cait Sith has merged the party into one unit. Each of the merged members gets an equal share of
    // the HP and MP that are left.
    if (g_BattleWork.mergedPartyMask) {
        numMerged = SysCountActiveBits(g_BattleWork.mergedPartyMask);
        numPresent = 0;
        for (i = 0; i < START_ENEMY; i++) {
            if (g_BattleState.combatant[i].actorId != -1) {
                numPresent++;
                sharedHp += g_BattleState.combatant[i].curHP;
                sharedMp += g_BattleState.combatant[i].curMP;
            }
        }
        sharedHp /= numMerged;
        sharedMp /= numMerged;
        if (numPresent == 0) {
            g_BattleWork.mergedPartyMask = 0;
        }
    }
    // from here on `outcome` has BattleEndFlags and these two of BattleEventType, whose bits are free there
    if (g_BattleData.flags & EVENT_BATTLE_SQUARE) {
        outcome |= EVENT_BATTLE_SQUARE;
    }
    if (g_BattleData.flags & EVENT_BATTLE_NO_REWARDS) {
        outcome |= EVENT_BATTLE_NO_REWARDS;
    }
    if (outcome & EVENT_BATTLE_SQUARE) {
        outcome &= ~BATTLE_END_SIDE_GONE;
    }
    if (outcome & BATTLE_END_SIDE_GONE) {
        outcome &= ~BATTLE_END_ESCAPED;
    }
    if (outcome & BATTLE_END_DEFEAT) {
        outcome &= ~BATTLE_END_ESCAPE_EFFECT;
        // someone was removed from the field instead of falling
        if (g_BattleWork.escapedUnitMask & ALLY_TEAM_MASK) {
            outcome &= ~BATTLE_END_DEFEAT;
            outcome |= BATTLE_END_ESCAPE_EFFECT;
        }
    }
    ResetBattleResults();
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        BattleQueueEvent(EVENT_QUEUE_VSYNC, i, VSYNC_EVENT_CLOSE_MENU, 0);
    }
    for (i = 0; i < NUM_PARTY; i++) {
        g_BattleData.actors[i].status &= RESULT_STATUS_MASK;
        g_BattleData.actors[i].displayStatus = g_BattleData.actors[i].status;
    }
    if (!(outcome & BATTLE_END_ESCAPE_EFFECT)) {
        if (outcome & BATTLE_END_DEFEAT) {
            if (!(outcome & EVENT_BATTLE_SQUARE)) {
                poseFrames = 30;
                BattleQueueMessage(BATTLE_TEXT_DEFEAT);
                g_BattleGameOverMusicPending = 1;
            }
        } else if (outcome & BATTLE_END_ESCAPED) {
            if (!(outcome & EVENT_BATTLE_SQUARE)) {
                poseFrames = 8;
                for (i = 0; i < NUM_PARTY; i++) {
                    g_BattleState.combatant[i].idleActionOverride = IDLE_ESCAPED;
                }
            }
        } else if ((g_BattleData.activeEncounter.setup.flags & SETUP_VICTORY_POSE) &&
                   !(g_BattleData.flags & EVENT_BATTLE_NO_VICTORY_POSE)) {
            for (i = 0; i < NUM_PARTY; i++) {
                g_BattleState.combatant[i].idleActionOverride = IDLE_VICTORY;
            }
            poseFrames = 49;
            g_BattleVictoryMusicPending = 1;
        }
    }
    musicPending = g_BattleVictoryMusicPending | g_BattleGameOverMusicPending;
    if (!musicPending) {
        SysLoadNextModule();
    }
    for (i = 0; i < poseFrames; i++) {
        BattleRunFrame();
    }
    while (g_BattleVictoryMusicPending | g_BattleGameOverMusicPending) {
        BattleRunFrame();
    }
    if (musicPending) {
        SysLoadNextModule();
    }
    if (!(g_BattleState.setupFlags & BATTLE_MODE_LIMIT_ONLY)) {
        BattleActionQueueAdd(0, QUEUE_ENTRY_FADE_OUT, 0, 0);
    }
    if (outcome & BATTLE_END_DEFEAT) {
        g_BattleParams.mode |= BATTLE_RESULT_DEFEAT;
    } else if (outcome & (BATTLE_END_ESCAPED | BATTLE_END_ESCAPE_EFFECT)) {
        g_BattleParams.mode |= BATTLE_RESULT_ESCAPED;
    }
    // every enemy has left the battle alive
    for (i = 0; i < NUM_ENEMY; i++) {
        if (g_BattleState.combatant[i + START_ENEMY].actorId != -1 &&
            !((g_BattleWork.escapedUnitMask >> (i + START_ENEMY)) & 1)) {
            break;
        }
    }
    if (i == NUM_ENEMY) {
        g_BattleParams.mode |= BATTLE_RESULT_ESCAPED;
    }
    for (i = 0; i < 16; i++) {
        BattleRunFrame();
        BattleReleaseUnitReservedItems(BATTLE_UNIT_NONE);
        for (j = 0; j < NUM_PARTY; j++) {
            BattleReleaseUnitReservedItems(j);
        }
    }
    BattleBannerSetMessage(-1);
    for (i = 0; i < MAX_INVENTORY_COUNT; i++) {
        item = &g_BattleItemList[i];
        Savemap.inventory[i] = INV_EMPTY;
        if (item->id != ITEM_NONE) {
            Savemap.inventory[i] = INV_ID(item->id) | (INV_STACK(item->count) & ~0x1FF);
        }
    }
    if (!(outcome & (BATTLE_END_TIME_OUT | BATTLE_END_DEFEAT | BATTLE_END_ESCAPED | BATTLE_END_ESCAPE_EFFECT |
                     EVENT_BATTLE_SQUARE | EVENT_BATTLE_NO_REWARDS)) &&
        !(g_BattleState.setupFlags & BATTLE_MODE_NO_REWARDS)) {
        renderMode = VSYNC_RENDER_BATTLE_RESULT;
        for (i = 0; i < NUM_ENEMY; i++) {
            enemyType = g_BattleData.activeEncounter.formation[i].enemyTypeIndex;
            if (enemyType == -1) {
                continue;
            }
            enemy = &g_BattleWork.enemy[enemyType];
            if ((g_BattleState.combatant[i + START_ENEMY].status & (STATUS_DEATH | STATUS_PETRIFY)) &&
                !((g_BattleWork.escapedUnitMask >> (i + START_ENEMY)) & 1)) {
                g_BattleRewards.exp += g_BattleState.combatant[i + START_ENEMY].exp;
                g_BattleRewards.gil += g_BattleState.combatant[i + START_ENEMY].gil;
                g_BattleRewards.ap += enemy->ap;
                if (!(g_BattleWork.turn[i + START_ENEMY].miscFlags & (BATTLE_MISC_UNSTEALABLE | BATTLE_MISC_MORPHED))) {
                    drop = BattlePickEnemyItem(enemy, ITEM_RATE_DROP, 0, 0x100);
                    if (drop != ITEM_NONE) {
                        for (j = 0; j < dropCount; j++) {
                            if (g_BattleRewards.items[j].id == drop) {
                                g_BattleRewards.items[j].quantity++;
                                break;
                            }
                        }
                        if (j == dropCount) {
                            g_BattleRewards.items[dropCount].id = drop;
                            g_BattleRewards.items[dropCount].quantity = 1;
                            dropCount++;
                        }
                    }
                }
            }
        }
        if (g_GilRate) {
            g_BattleRewards.gil = g_BattleRewards.gil * g_GilRate >> 4;
        }
        SysResetObtainedMateria();
        for (i = 0; i < NUM_PARTY; i++) {
            for (j = 0; j < NUM_CHARACTERS; j++) {
                if (Savemap.partyID[i] == Savemap.party[j].char_id) {
                    exp = 0;
                    reserveCharMask &= ~(1 << Savemap.partyID[i]);
                    c = &Savemap.party[j];
                    active = &g_ActiveCharacters[i];
                    if (!(g_BattleState.combatant[i].status & (STATUS_DEATH | STATUS_PETRIFY))) {
                        BattleGiveApToEquippedMateria(i, g_BattleRewards.ap);
                        exp = g_BattleRewards.exp;
                        if (active->expRate) {
                            exp = exp * active->expRate >> 4;
                        }
                    }
                    GivePartyMemberExp(c, exp, i);
                    g_BattleRewards.levels[i].newLimitBreaks =
                        LearnLimitBreaks(c, g_BattleWork.party[i].killCount, g_BattleWork.party[i].limitCount);
                    skills = g_BattleWork.party[i].enemySkillMateriaData ^ g_BattleWork.party[i].enemySkillsAtStart;
                    if (skills) {
                        LearnEnemySkills(c, skills);
                    }
                }
            }
        }
        GiveReserveExp(reserveCharMask);
    }
    CommitBattleResults(sharedHp, sharedMp);
    BattleStopAllSounds();
    g_VSyncRenderMode = renderMode;
    if (g_VSyncRenderMode == VSYNC_RENDER_BATTLE_RESULT) {
        HostWidescreenSetScene(0);
        SysMenuInitBattleResult();
    }
}

// Writes the party back to the save data. sharedHp and sharedMp are for the members in mergedPartyMask.
static void CommitBattleResults(s32 sharedHp, s32 sharedMp) {
    SavePartyMember* c;
    SavePartyMember* src;
    SavePartyMember* dst;
    union {
        u8 bytes[4];
        s32 value;
    } totalAp; // not aligned in the save data
    u32 i;
    s32 unitSlot;
    s32 j;
    s32 k;
    s32 hp;
    s32 mp;
    s32 id;
    s32 leader;

    for (i = 0; i < sizeof(totalAp); i++) {
        totalAp.bytes[i] = Savemap.memory_bank_4[BANK4_TOTAL_AP + i];
    }
    totalAp.value += g_BattleRewards.ap;
    for (i = 0; i < sizeof(totalAp); i++) {
        Savemap.memory_bank_4[BANK4_TOTAL_AP + i] = totalAp.bytes[i];
    }
    for (unitSlot = 0; unitSlot < NUM_PARTY; unitSlot++) {
        hp = g_BattleState.combatant[unitSlot].curHP;
        mp = g_BattleState.combatant[unitSlot].curMP;
        id = g_BattlePartyIDs[unitSlot];
        if ((g_BattleWork.mergedPartyMask >> unitSlot) & 1) {
            hp = sharedHp;
            mp = sharedMp;
        }
        if (hp == LUCKY_7777) { // All Lucky 7s do not outlast the battle
            hp = 1;
        }
        for (j = 0; j < NUM_CHARACTERS; j++) {
            c = &Savemap.party[j];
            if (id == c->char_id) {
                c->curHP = hp;
                c->curMP = mp;
                c->limit_charge = g_BattleWork.party[unitSlot].limitBar;
                c->status_flags = g_BattleState.combatant[unitSlot].status & (STATUS_SADNESS | STATUS_FURY);
                if (g_BattleState.setupFlags & BATTLE_MODE_LEARN_LIMITS) {
                    if (c->char_id == CHAR_CLOUD) {
                        for (k = 0; k < NUM_CHARACTER_LIMITS; k++) {
                            if (SysGetLimitCmdId(id, k) != LIMIT_CMD_NONE) {
                                c->limit_learn |= 1 << k;
                            }
                        }
                        c->limit_level = 4;
                        c->limit_charge = 0;
                    }
                }
                break;
            }
        }
    }
    // what happened in the Battle Square does not last
    if (g_BattleData.flags & EVENT_BATTLE_SQUARE) {
        leader = g_BattleSquareSavedMember.char_id;
        for (j = 0; j < NUM_CHARACTERS; j++) {
            if (leader == Savemap.party[j].char_id) {
                dst = &Savemap.party[j];
                src = &g_BattleSquareSavedMember;
                *dst = *src; // a copy without the pointers compiles to other registers
                return;
            }
        }
    }
}

// Adds the skills to every Enemy Skill materia of the character. They stand in place of its AP.
static void LearnEnemySkills(SavePartyMember* c, u32 skills) {
    u32 bits;
    s32 i;
    u8 id;

    bits = skills << 8;
    for (i = 0; i < LEN(c->materia_weapon); i++) {
        id = c->materia_weapon[i];
        if (id != MATERIA_NONE && (g_MateriaData[id].materiaType & 0xF) == MATERIA_TYPE_ENEMY_SKILL) {
            c->materia_weapon[i] |= bits;
        }
        id = c->materia_armor[i];
        if (id != MATERIA_NONE && (g_MateriaData[id].materiaType & 0xF) == MATERIA_TYPE_ENEMY_SKILL) {
            c->materia_armor[i] |= bits;
        }
    }
}

// Gives half of the EXP to the characters in `reserveCharMask`, who were not in the party.
static void GiveReserveExp(s32 reserveCharMask) {
    SavePartyMember* c;
    s32 oldBaseHp;
    s32 oldBaseMp;
    s32 saveSlot;
    u8 charId;

    for (saveSlot = 0; saveSlot < NUM_CHARACTERS; saveSlot++) {
        charId = Savemap.party[saveSlot].char_id;
        if (charId < NUM_CHARACTERS && ((reserveCharMask >> charId) & 1)) {
            c = &Savemap.party[saveSlot];
            oldBaseHp = c->hp_base;
            oldBaseMp = c->mp_base;
            GivePartyMemberExp(c, g_BattleRewards.exp / 2, NO_RESULT_SLOT);
#ifdef PRESERVE_KO_ON_RESERVE_LEVEL_UP
            if (c->curHP == 0) {
                continue;
            }
#endif
            if (oldBaseHp < c->hp_base) {
                c->curHP += c->hp_base - oldBaseHp;
            }
            if (oldBaseMp < c->mp_base) {
                c->curMP += c->mp_base - oldBaseMp;
            }
        }
    }
}

static void ResetBattleResults(void) {
    s32 emptySlotMask;
    s32 i;

    emptySlotMask = 0;
    g_BattleRewards.exp = 0;
    g_BattleRewards.ap = 0;
    g_BattleRewards.gil = 0;
    for (i = 0; i < LEN(g_BattleRewards.items); i++) {
        g_BattleRewards.items[i].id = -1;
        g_BattleRewards.items[i].taken = 0;
    }
    for (i = 0; i < NUM_PARTY; i++) {
        g_BattleRewards.levels[i].newLimitBreaks = 0;
        g_BattleRewards.levels[i].level = 0;
    }
    for (i = 0; i < NUM_PARTY; i++) {
        if (Savemap.partyID[i] == CHAR_EMPTY) {
            emptySlotMask |= 1 << i;
        }
    }
    SysResultsExpInit(emptySlotMask);
}

// Active members get a row in MAIN's animation. Reserves use the same growth rules without a row.
// MAIN only has room for the first 11 thresholds after the starting level.
static void GivePartyMemberExp(SavePartyMember* c, s32 exp, s32 slot) {
    LevelUpRow row;
    s32 i;

    LoadLevelUpRow(&row, c);
    if (slot != NO_RESULT_SLOT) {
        g_ResultsExp.fraction[slot] = 0;
        g_ResultsExp.startLevel[slot] = row.level;
    }
    InitLevelUpRow(&row);
    row.expGain = exp;
    GiveExp(&row);
    if (slot != NO_RESULT_SLOT) {
        g_ResultsExp.target[slot] = row.exp;
        g_ResultsExp.exp[slot] = row.expBeforeGain;
        g_ResultsExp.levelExp[slot][0] = row.initialLevelThreshold;
        for (i = 0; i < LEN(g_ResultsExp.levelExp[0]) - 1; i++) {
            g_ResultsExp.levelExp[slot][i + 1] = row.levelThresholds[i];
        }
    }
    StoreLevelUpRow(&row, c);
}

#include "../level_up.inc"

// Counts kills and Limit Break uses and sets the Limits they teach, three bits per level. Returns the new ones.
s32 LearnLimitBreaks(SavePartyMember* c, s32 kills, s32 limitUses) {
    s32 killCount;
    s32 learned;
    s32 charId;
    s32 level;
    u16 before;
    s32 uses;

    // The save numbers levels from 1. Only the first three have a use counter.
    level = (c->limit_level - 1) & 3;
    charId = c->char_id;
    learned = c->limit_learn;
    killCount = c->kill_count;
    before = learned;
    killCount += kills;
    if (killCount > 0xFFFF) {
        killCount = 0xFFFF;
    }
    if (charId < NUM_CHARACTERS) {
        s32 bit;
        s32 i;

        // kills open the first limit of the next level
        bit = 1 << 3;
        for (i = 0; i < LEN(g_CharacterTable[charId].killsToLevel); i++) {
            if (!(learned & bit) && g_CharacterTable[charId].killsToLevel[i] != 0xFFFF &&
                killCount >= g_CharacterTable[charId].killsToLevel[i]) {
                learned |= bit;
            }
            bit <<= 3;
        }
    }
    if (level < LEN(c->limitUseCount)) {
        uses = c->limitUseCount[level];
        uses += limitUses;
        if (uses > 0xFFFF) {
            uses = 0xFFFF;
        }
        if (charId < NUM_CHARACTERS) {
            u16* need;
            s32 bit;
            s32 i;

            // using the Limits of a level teaches its second and third one
            bit = 1 << 1;
            need = g_CharacterTable[charId].limitUses[level];
            for (i = 0; i < level; i++) {
                bit <<= 3;
            }
            for (i = 0; i < LEN(g_CharacterTable[charId].limitUses[level]); i++) {
                if (!(learned & bit) && need[i] != 0xFFFF && uses >= need[i]) {
                    learned |= bit;
                }
                bit <<= 1;
            }
        }
        c->limitUseCount[level] = uses;
    }
    c->kill_count = killCount;
    c->limit_learn = learned;
    return (u16)(before ^ learned);
}
