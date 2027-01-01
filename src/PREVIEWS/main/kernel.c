//! PSYQ=3.3 CC1=2.7.2 G=8 COMM=true

#include "main/main_private.h"
#include "main/overlay.h"
#include "battle/battle.h"

typedef struct {
    s32 dataOffsets[3];
    u16 itemOffsets[6];
    u8 itemToType[5];
    u8 pad_1[3];
    u8 magicTypeOffsets[4];
    u8 typeToSection[16];
    u8 pad_2[4];
} KernelTextMaps;

static const KernelTextMaps s_KernelMaps = {
    // dataOffsets: first AttackData of each kind
    {MAGIC_START, SUMMON_START, ENEMY_SKILL_START},
    // itemOffsets: first item id of each kind, items, weapons, armor, accessories and materia
    {INV_TYPE_ITEM_START, INV_TYPE_WEAPON_START, INV_TYPE_ARMOR_START, INV_TYPE_ACCESSORY_START, MATERIA_ID_START,
     0xFFFF},
    // itemToType: the string type of each kind of item
    {STRING_ITEM, STRING_WEAPON, STRING_ARMOR, STRING_ACCESSORY, STRING_MATERIA},
    {0, 0, 0},
    // magicTypeOffsets: first name of string types 0 to 3
    {MAGIC_START, SUMMON_START, ENEMY_SKILL_START, LIMIT_START},
    // typeToSection: text block of each string type
    {KERNEL_TEXT_DESC_MAGIC, KERNEL_TEXT_DESC_MAGIC, KERNEL_TEXT_DESC_MAGIC, KERNEL_TEXT_DESC_MAGIC,
     KERNEL_TEXT_DESC_ITEM, KERNEL_TEXT_DESC_COMMAND, KERNEL_TEXT_INVALID, KERNEL_TEXT_INVALID, KERNEL_TEXT_INVALID,
     KERNEL_TEXT_INVALID, KERNEL_TEXT_DESC_WEAPON, KERNEL_TEXT_DESC_ARMOR, KERNEL_TEXT_DESC_ACCESSORY,
     KERNEL_TEXT_DESC_MATERIA, KERNEL_TEXT_DESC_KEY_ITEM, KERNEL_TEXT_DESC_COMMAND},
    {0, 0, 0, 0},
};

#ifdef KERNEL_RETAIL_TEXT
#define TEXT_LETTER_A g_FFTextLetterOffset
#define TEXT_DIGIT_0 g_FFTextNumberOffset
#elif defined(KERNEL_JAPANESE)
#define TEXT_LETTER_A 0xB4
#define TEXT_DIGIT_0 0x33
#else
#define TEXT_LETTER_A 0x21
#define TEXT_DIGIT_0 0x10
#endif
#define EXP_LEVELS 11 // levels the results screen can count through
#define ALL_COUNTED ((1 << NUM_PARTY) - 1)

s32 g_EngineErrorCode;
s32 g_EngineErrorTimer;

// message with the HP and max HP of a sensed enemy
#ifndef KERNEL_RETAIL_TEXT
u8 g_EnemyHpText[16] = {63, 63, 187, 195, 213, 236, 255, 255, 212, 236, 255, 255, 255, 255, 0, 0};
#endif
s32 g_KernelEmptyText = TEXT_END; // just the terminator

static s32 g_KernelTextBlockCount;
static s32 g_KernelTextSize;
static s32 g_ResultsExpFrame;
static s32 g_ResultsExpDoneMask;
static s32 g_ResultsEmptySlotMask;
#ifndef KERNEL_TEXT_CAPACITY
#define KERNEL_TEXT_CAPACITY 0x6800
#endif
static u8 g_KernelTextBuffer[KERNEL_TEXT_CAPACITY];
static u16 g_KernelTextBlockOffsets[18];

// Empties the text buffer before KERNEL.BIN is unpacked
void SysKernTextInit(void) {
    g_KernelTextBlockCount = 0;
    g_KernelTextSize = 0;
}

// Makes room for the next text block and returns where it goes
u8* SysKernTextAlloc(s32 size) {
    s32 blockId;
    s32 offset;

    blockId = g_KernelTextBlockCount++;
    offset = g_KernelTextSize;
    g_KernelTextBlockOffsets[blockId] = offset;
    g_KernelTextSize = offset + size;
    return g_KernelTextBuffer + offset;
}

// What the battle shows of the targets while one is picked for a spell or an item, -1 for nothing
s32 SysKernGetConditionSubmenu(s32 type, s32 id) {
    s32 result;
    u8 submenu;

    submenu = 0xFF;
    result = -1;
    switch (type) {
    case STRING_MAGIC:
    case STRING_SUMMON:
    case STRING_ENEMY_SKILL:
        submenu = g_AttackTable[s_KernelMaps.dataOffsets[type] + id].conditionSubmenu;
        break;
    case STRING_ITEM:
        if (id < NUM_ITEMS) {
            submenu = g_ItemTable[id].conditionSubmenu;
        }
    }
    if (submenu != 0xFF) {
        result = submenu;
    }
    return result;
}

// Copies src to dst up to (but not including) the 0xFF terminator, stopping
// after limit + 1 bytes (-1 = no limit). Returns the new end of dst
static u8* SysAppendString(u8* dst, const u8* src, s32 limit) {
    while (*src != TEXT_END) {
        *dst++ = *src++;
        if (--limit == -1) {
            break;
        }
    }
    return dst;
}

static u8* SysGetKernTextPtr(s32 blockId, s32 entryId, s32 blockOffset) {
    u8* sectionBase = g_KernelTextBuffer + g_KernelTextBlockOffsets[blockId + blockOffset];
    return &sectionBase[*(u16*)&sectionBase[entryId * 2]];
}

static u8* SysKernAppendText(s32 blockId, s32 entryId, u8* dst) {
    return SysAppendString(dst, SysGetKernTextPtr(blockId, entryId, 0), -1);
}

static u8* SysAppendCharName(s32 charId, u8* dst) {
    s32 i;

    for (i = 0; i < NUM_CHARACTERS; i++) {
        if (Savemap.party[i].char_id == charId) {
            dst = SysAppendString(dst, Savemap.party[i].name, LEN(Savemap.party[i].name));
            break;
        }
    }
    return dst;
}

#define MAX_DIGITS 16U // unsigned for the loop condition

// Copies a battle message and puts names and numbers in place of its arguments
static u8* SysExpandBattleString(u8* dst, const u8* src) {
    s32 digits[MAX_DIGITS];
    u8* cursor = dst;
    u8 value = 0;
    s32 pos = 0;
    s32 i;

    while (value != TEXT_END) {
        value = src[pos++];
        if (value >= BATTLE_MSG_ARG_START && value <= BATTLE_MSG_ARG_END) {
            u16 arg = src[pos++] << 8;
            arg |= src[pos++];
            switch (value) {
            case BATTLE_MSG_ARG_CHAR_NAME:
                cursor = SysAppendCharName(arg, cursor);
                break;
            case BATTLE_MSG_ARG_ITEM_NAME:
                cursor = SysAppendString(cursor, SysKernGetString(STRING_ITEM, arg, KERNEL_NAME), -1);
                break;
            case BATTLE_MSG_ARG_NUMBER:
                i = 0;
                do {
                    digits[i++] = arg % 10;
#ifdef KERNEL_RETAIL_TEXT
                    arg /= 10;
#else
                    {
                        u16 rest = arg / 10;
                        arg = rest;
                    }
#endif
                } while (arg > 0 && i < MAX_DIGITS);
                if (i > 0) {
                    do {
                        *cursor++ = digits[i - 1] + TEXT_DIGIT_0;
                    } while (--i > 0);
                }
                break;
            case BATTLE_MSG_ARG_UNIT_NAME:
                if (arg < NUM_PARTY) {
                    cursor = SysAppendCharName(g_BattleData.actors[arg].charId, cursor);
                } else if (arg >= START_ENEMY) {
                    s16 enemyTypeIndex = g_BattleData.activeEncounter.formation[arg - START_ENEMY].enemyTypeIndex;
                    cursor = SysAppendString(cursor, g_BattleWork.enemy[enemyTypeIndex].name,
                                             LEN(g_BattleWork.enemy[0].name));
                }
                break;
            case BATTLE_MSG_ARG_MAGIC_NAME:
                cursor = SysKernAppendText(KERNEL_TEXT_NAME_MAGIC, arg, cursor);
                break;
            case BATTLE_MSG_ARG_ENEMY_LETTER:
                if (arg < 26) {
                    *cursor++ = arg + TEXT_LETTER_A;
                }
                break;
            case BATTLE_MSG_ARG_BATTLE_TEXT:
                cursor = SysKernAppendText(KERNEL_TEXT_BATTLE_MESSAGES, arg, cursor);
                break;
            case BATTLE_MSG_ARG_KERNEL_TEXT:
                cursor = SysKernAppendText(arg >> 8, arg & 0xFF, cursor);
                break;
            }
        } else {
            *cursor++ = value;
            if (value == TEXT_BACK_REF) {
                *cursor++ = src[pos++];
            }
        }
    }
    return dst;
}

// Unpacks a string into a buffer of its own. The back references copy from packed
static u8* SysDecompKernStringWithF9(u8* src, u8* packed) {
    static u8 unpacked[0x100];
    u8 value;
    s32 pos;
    s32 len;
    s32 count;
    u32 i;
    s32 off;
#ifndef KERNEL_RETAIL_TEXT
    s32 start;
#endif

    i = 0;
    pos = 0;
    do {
#ifdef KERNEL_RETAIL_TEXT
        value = *src++;
        pos++;
        if (value == TEXT_BACK_REF) {
            value = *src++;
            pos++;
            off = pos - 3;
            off -= value & 0x3F;
#else
        value = src[pos++];
        if (value == TEXT_BACK_REF) {
            value = src[pos++];
            start = pos - 3;
            off = start - (value & 0x3F);
#endif
            len = (value >> 6) * 2 + 4;
            for (count = 0; count < len; count++) {
                value = packed[off++];
                unpacked[i++] = value;
            }
#ifdef KERNEL_RETAIL_TEXT
        } else if (value >= BATTLE_MSG_ARG_START && value <= BATTLE_MSG_ARG_END) {
            // The next two bytes are arguments, even if they contain 0xF9 or 0xFF.
            unpacked[i++] = value;
            pos++;
            unpacked[i++] = *src++;
            pos++;
            unpacked[i++] = *src++;
#endif
        } else {
            unpacked[i++] = value;
        }
    } while (value != TEXT_END && i < LEN(unpacked));
    return unpacked;
}

u8* SysGetKernBattleTextPtr(s32 textId) { return SysGetKernTextPtr(KERNEL_TEXT_BATTLE_MESSAGES, textId, 0); }

#ifdef KERNEL_RETAIL_TEXT
u8* SysGetKernBattleTextById(s32 textId) {
#else
static inline u8* SysUnpackKernBattleText(s32 textId) {
#endif
    u8* text = SysGetKernBattleTextPtr(textId);
    return SysDecompKernStringWithF9(text, text);
}
#if defined(__psyz) && !defined(KERNEL_RETAIL_TEXT)
u8* SysGetKernBattleTextById(s32 textId) { return SysUnpackKernBattleText(textId); }
#endif

// Returns a pointer to an 0xFF-terminated string
// type: Which string is returned depends on the type
// index: Meaning changes depending on the type
// blockOffset values when type maps to a valid section:
//  0: Resolves the desc of the respective KERNEL_TEXT_DESC_* blockId entry
//  8: Resolves the name of the respective KERNEL_TEXT_NAME_* blockId entry
const char* SysKernGetString(s32 type, s32 index, s32 blockOffset) {
#ifdef KERNEL_RETAIL_TEXT
    static u8 enemyName[48];
#else
    static u8 enemyName[32];
#endif
    u8 buffer[0x100];
    u8* result;
    u8* str;
    u8* text;
    s32 blockId;
    s32 slot;
    s32 i;

    result = (u8*)&g_KernelEmptyText;

    if (type == STRING_ITEM) {
        for (i = 0; i < sizeof(s_KernelMaps.itemToType); i++) {
            if (index < s_KernelMaps.itemOffsets[i + 1]) {
                type = s_KernelMaps.itemToType[i];
                index -= s_KernelMaps.itemOffsets[i];
                break;
            }
        }
    }

    if (type == STRING_LIMIT && index == LIMIT_CMD_NONE) {
        index = 0xFF;
    }

    if (index != 0xFF) {
        if (type < 4U && index + s_KernelMaps.magicTypeOffsets[type] < 0xE0) {
            index += s_KernelMaps.magicTypeOffsets[type];
        }

        if (s_KernelMaps.typeToSection[type] != KERNEL_TEXT_INVALID) {
            result = SysGetKernTextPtr(s_KernelMaps.typeToSection[type] + blockOffset, index, 0);
            if (blockOffset == 0) {
                result = SysDecompKernStringWithF9(result, result);
            }
        } else {
            switch (type) {
            case STRING_SUMMON_ATTACK:
                blockId = KERNEL_TEXT_NAME_MAGIC;
                if (index < NUM_SUMMONS) {
                    blockId = KERNEL_TEXT_NAME_SUMMON;
                }
                result = SysGetKernTextPtr(blockId, index, 0);
                break;

            case STRING_ENEMY: // index is the enemy slot
                if (index >= NUM_ENEMY) {
                    break;
                }

                slot = index + START_ENEMY;
                str = enemyName;
                str = SysAppendString(
                    str, g_BattleWork.enemy[g_BattleData.activeEncounter.formation[index].enemyTypeIndex].name,
#ifdef KERNEL_RETAIL_TEXT
                    ENEMY_NAME_SIZE);
#else
                    -1);
#endif

                if (g_BattleWork.turn[slot].nameLetterIndex != 0xFF) {
                    *str++ = g_BattleWork.turn[slot].nameLetterIndex + TEXT_LETTER_A;
                }

                if (g_BattleState.combatant[slot].stateFlags & UNIT_BACK_ROW) {
#ifdef KERNEL_RETAIL_TEXT
                    str = SysAppendString(str, SysGetKernBattleTextById(BATTLE_TEXT_BACK_ROW), -1);
#else
                    str = SysAppendString(str, SysUnpackKernBattleText(BATTLE_TEXT_BACK_ROW), -1);
#endif
                }

                if (g_BattleWork.turn[slot].miscFlags & BATTLE_MISC_SENSED) {
#ifdef KERNEL_RETAIL_TEXT
                    u16 strArgs[2];
                    strArgs[0] = g_BattleWork.turn[slot].prevHP;
                    strArgs[1] = g_BattleState.combatant[slot].maxHP;
                    str = SysAppendString(str, SysGetKernBattleTextById(BATTLE_TEXT_SPACES), -1);
                    BattleCopyMessageWithArgs(str, SysGetKernBattleTextById(BATTLE_TEXT_SENSE_HP), strArgs);
                    SysExpandBattleString(buffer, str);
                    str = SysAppendString(str, buffer, -1);
#else
                    u8 hpText[0x100];
                    u16 strArgs[2]; // not used; the stack frame has room for it
                    u16 hp = g_BattleWork.turn[slot].prevHP;

                    *(u16*)&g_EnemyHpText[6] = (hp << 8) | (hp >> 8);
                    *(u16*)&g_EnemyHpText[10] =
                        (g_BattleState.combatant[slot].maxHP << 8) | ((u8*)&g_BattleState.combatant[slot].maxHP)[1];
                    str = SysAppendString(str, SysExpandBattleString(hpText, g_EnemyHpText), -1);
#endif
                }
                *str = TEXT_END;
                result = enemyName;
                break;

            case STRING_BATTLE_MESSAGE: // from 0x100 on, a string of the battle's own buffer
                if (index >= 0x100) {
                    text = BattleGetStringPtrFromStringBuffer(index - 0x100);
                } else {
                    text = SysGetKernBattleTextPtr(index);
                }
                // BUG: a back reference behind an argument copies from the wrong place, the distance is
                // counted in the expanded string but the bytes come from the packed one
                result = SysDecompKernStringWithF9(SysExpandBattleString(buffer, text), text);
                break;

            case STRING_ENEMY_ATTACK:
                result = g_BattleWork.attackNames[index];
                break;
            }
        }
    }
    return result;
}

// Reports an error that stops the battle, see SysShowEngineError
void SysSetEngineErrorCode(s32 errorCode) { g_EngineErrorCode = errorCode; }

// Shows the error in the battle banner until L1+R1+SELECT are held, then ends the battle like an escape
void SysShowEngineError(void) {
    if (g_EngineErrorCode >= 0 && !(g_BattleState.cycleFlags & BATTLE_END_ESCAPE_EFFECT)) {
        g_EngineErrorCode |= 0x100;
        g_EngineErrorTimer = 0;
        // the VSync callback of the battle updates the keys
        while (*(volatile u16*)&g_Pad0BattleKeys != (PAD_L1 | PAD_R1 | PAD_SELECT)) {
            BattleActionQueueReset();
            BattleQueue1Execute();
        }
        g_BattleState.cycleFlags |= BATTLE_END_ESCAPE_EFFECT;
    }
}

// Starts the exp count of the results screen; emptySlotMask has a bit for each empty party slot
void SysResultsExpInit(s32 emptySlotMask) {
    g_ResultsExpFrame = 0;
    g_ResultsExpDoneMask = 0;
    g_ResultsEmptySlotMask = emptySlotMask;
}

// Counts the exp up towards its new total and works out the levels to show.
// Returns 0 when every member is done, which finishAll asks for at once
s32 SysResultsExpUpdate(s32 finishAll) {
    s32 slot;
    s32 saveSlot;
    s32 thresholdIndex;
    s32 thresholdRow;
    u32 levelStart;
    u32 levelEnd;
    u32 progress256;
    s32 charId;

    if (finishAll) {
        g_ResultsExpDoneMask |= ALL_COUNTED;
    }
    for (slot = 0; slot < NUM_PARTY; slot++) {
        charId = Savemap.partyID[slot];
        if (charId == CHAR_EMPTY) {
            g_ResultsExpDoneMask |= 1 << slot;
            continue;
        }

        for (saveSlot = 0; saveSlot < NUM_CHARACTERS; saveSlot++) {
            if (Savemap.party[saveSlot].char_id == charId) {
                thresholdIndex = 1;
                levelStart = g_ResultsExp.levelExp[slot][0];
                levelEnd = g_ResultsExp.levelExp[slot][thresholdIndex];
                thresholdRow = slot;
                while (thresholdIndex < EXP_LEVELS) {
                    if (g_ResultsExp.exp[slot] < levelEnd) {
                        break;
                    }
                    levelStart = levelEnd;
                    thresholdIndex++;
                    levelEnd = g_ResultsLevelExp[thresholdRow][thresholdIndex];
                }
                if (thresholdIndex == EXP_LEVELS) {
                    g_ResultsExp.exp[slot] = g_ResultsExp.target[slot];
                }
                // Frame zero displays the old total. Carry the low byte between frames to spread one
                // level over 256 steps. Stop at a threshold for the level-up notice.
                if (g_ResultsExpFrame) {
                    if (g_ResultsExp.target[slot] > g_ResultsExp.exp[slot]) {
                        if (g_ResultsExp.exp[slot] < levelEnd) {
                            progress256 = g_ResultsExp.fraction[slot] + (levelEnd - levelStart);
                            g_ResultsExp.exp[slot] += progress256 >> 8;
                            g_ResultsExp.fraction[slot] = progress256;
                            if (g_ResultsExp.exp[slot] >= levelEnd) {
                                g_ResultsExp.exp[slot] = levelEnd;
                                g_ResultsExp.fraction[slot] = 0;
                            }
                        } else {
                            g_ResultsExp.exp[slot] = levelEnd;
                            g_ResultsExp.fraction[slot] = 0;
                        }
                    } else {
                        g_ResultsExpDoneMask |= 1 << slot;
                        g_ResultsExp.exp[slot] = g_ResultsExp.target[slot];
                    }
                }
                if (((g_ResultsExpDoneMask >> slot) & 1) ||
                    g_ResultsExp.startLevel[slot] + thresholdIndex - 1 >= MAX_LEVEL) {
                    g_BattleRewards.levels[slot].level = Savemap.party[saveSlot].level;
                    g_BattleRewards.levels[slot].xp = Savemap.party[saveSlot].exp;
                    g_BattleRewards.levels[slot].xpNextLevel = Savemap.party[saveSlot].exp_to_next_level;
                    g_BattleRewards.levels[slot].levelProgressBar = Savemap.party[saveSlot].level_progress_bar;
                } else {
                    g_BattleRewards.levels[slot].level = g_ResultsExp.startLevel[slot] + thresholdIndex - 1;
                    g_BattleRewards.levels[slot].xp = g_ResultsExp.exp[slot];
                    g_BattleRewards.levels[slot].xpNextLevel = levelEnd - g_ResultsExp.exp[slot];
                    g_BattleRewards.levels[slot].levelProgressBar = 0;
                    if (levelEnd != levelStart) {
                        g_BattleRewards.levels[slot].levelProgressBar =
                            (g_ResultsExp.exp[slot] - levelStart) * LEVEL_BAR_WIDTH / (levelEnd - levelStart);
                    }
                }
                break;
            }
        }
        if ((g_ResultsEmptySlotMask >> slot) & 1) {
            g_BattleRewards.levels[slot].level = 0;
        }
    }
    g_ResultsExpFrame++;
    return g_ResultsExpDoneMask != ALL_COUNTED;
}

// Puts the items taken in the inventory
void SysAddBattleEarnedItems(void) {
    s32 i;
    s32 j;
    s32 freeSlot;
    s16 id;
    s32 quantity;
    u16 entry;

    for (i = 0; i < LEN(g_BattleRewards.items); i++) {
        if (g_BattleRewards.items[i].taken == 0) {
            continue;
        }
        id = g_BattleRewards.items[i].id;
        if (id == -1) {
            continue;
        }
        quantity = g_BattleRewards.items[i].quantity;
        freeSlot = -1;
        if (id < MATERIA_ID_START) {
            for (j = 0; j < MAX_INVENTORY_COUNT; j++) {
                entry = Savemap.inventory[j];
                if (INV_ID(entry) == id) {
                    quantity += INV_COUNT(entry);
                    if (quantity > MAX_INVENTORY_STACK) {
                        quantity = MAX_INVENTORY_STACK;
                    }
                    Savemap.inventory[j] = INV_ENTRY(quantity, id);
                    break;
                }
                if (entry == INV_EMPTY && freeSlot == -1) {
                    freeSlot = j;
                }
            }
            if (j == MAX_INVENTORY_COUNT && freeSlot != -1) {
                Savemap.inventory[freeSlot] = INV_ENTRY(quantity, id);
            }
        } else {
            // BUG: goes past the MAX_MATERIA_COUNT slots, into the materia Yuffie has stolen and the bytes behind it
            for (j = 0; j < 0x100; j++) {
                if (Savemap.materia[j] != MATERIA_EMPTY) {
                    continue;
                }
                quantity--;
                Savemap.materia[j] = id - MATERIA_ID_START;
                if (!quantity) {
                    break;
                }
            }
        }
    }
}

// Attack of a limit, counted from LIMIT_START, or LIMIT_CMD_NONE
s32 SysGetLimitCmdId(s32 charId, s32 limitIndex) {
    s32 unused[12]; // not used; the stack frame has room for it
    s32 cmdId;

    cmdId = LIMIT_CMD_NONE;
    if (charId >= 0 && charId < NUM_CHARACTERS) {
        cmdId = g_CharacterTable[charId].limitCmdId[limitIndex] - LIMIT_START;
    }
    return cmdId;
}
