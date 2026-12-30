#ifndef SAVEMENU_H
#define SAVEMENU_H

#include "menu/menu.h"

typedef enum {
    START_MENU_MODE_SELECT_SLOT = 0,
    START_MENU_MODE_SELECT_FILE = 1,
    START_MENU_MODE_CHECKING_FILES = 2,
    START_MENU_MODE_CHECKING_WAIT = 3,
    START_MENU_MODE_LOADING = 4,
    START_MENU_MODE_FORMAT_PROMPT = 6,
    START_MENU_MODE_TITLE = 7,
} StartMenuMode;

typedef enum {
    TITLE_OPTION_NEW_GAME = 0,
    TITLE_OPTION_CONTINUE = 1,
} TitleMenuOption;

typedef enum {
    CARD_STATUS_INSERTED = 0,
    CARD_STATUS_ERROR = 1, // never read
    CARD_STATUS_UNFORMATTED = 2,
} CardStatusFlag;

// Also the order of the software and of the hardware events in g_MemcardEvents, 4 each
typedef enum {
    CARD_EVENT_SUCCESS = 0,
    CARD_EVENT_ERROR = 1,
    CARD_EVENT_TIMEOUT = 2,
    CARD_EVENT_NEW_CARD = 3,
} CardEventCode;

// g_TitleMenuTables, by the StartMenuMode that uses the table
typedef enum {
    TITLE_TABLE_SLOTS = 0,
    TITLE_TABLE_FILES = 1,
    TITLE_TABLE_FORMAT = 6,
    TITLE_TABLE_TITLE = 7,
} TitleMenuTableIndex;

#define NUM_CARD_SLOTS 2
#define CARD_SLOT_1 0
#define CARD_SLOT_2 1
#define CARD_PORT_STRIDE 0x10 // set in a saveId: the card in slot 2; the low 4 bits are the file, 0 to 14
#define NUM_SAVE_FILES_PER_CARD 15
#define SAVE_HEADER_MAX_RETRIES 20
#define SAVE_TRANSITION_DELAY 10 // frames
#define SAVE_FADE_STEP 15

// g_SaveLabels
typedef enum {
    SAVE_STR_LOAD = 0,
    SAVE_STR_SELECT_SLOT = 1,
    SAVE_STR_SELECT_FILE = 2,
    SAVE_STR_SLOT_1 = 3,
    SAVE_STR_SLOT_2 = 4,
    SAVE_STR_ARE_YOU_SURE = 5,
    SAVE_STR_LOADING = 6,
    SAVE_STR_SAVING = 7,
    SAVE_STR_EMPTY = 8,
    SAVE_STR_FILE = 9,
    SAVE_STR_CONTINUE = 10,
    SAVE_STR_OF_15 = 11, // "/15"
    SAVE_STR_CHECKING_CARD = 12,
    SAVE_STR_NUMBERS = 13, // "01" to "15"
    SAVE_STR_SAVED = 28,
    SAVE_STR_COULD_NOT_SAVE = 29,
    SAVE_STR_COULD_NOT_LOAD = 30,
    SAVE_STR_FILE_RUINED = 31,
    SAVE_STR_NEW_GAME = 32,
    SAVE_STR_CONFIRM_SAVE = 33,
    SAVE_STR_YES = 34,
    SAVE_STR_NO = 35,
} SaveMenuStringId;

// g_SaveFormatStrings
typedef enum {
    SAVE_FORMAT_STR_COMPLETED = 0,
    SAVE_FORMAT_STR_DONE = 3,
    SAVE_FORMAT_STR_FAILED = 4,
    SAVE_FORMAT_STR_UNFORMATTED = 5,
    SAVE_FORMAT_STR_PROMPT = 6,
    SAVE_FORMAT_STR_DETECTING = 7, // in English "No Memory card."
} SaveFormatStringId;

// g_SaveErrorStrings
typedef enum {
    SAVE_ERROR_STR_NO_CARD = 0,
    SAVE_ERROR_STR_CARD_FULL = 3,
    SAVE_ERROR_STR_UNREADABLE = 8,
} SaveErrorStringId;

// PlayStation memory-card file header: a 0x80 title frame followed by three
// 0x80 icon frames. Built in g_SaveFileHeader, then copied to the head of the
// block that gets written to the card.
typedef struct {
    u8 magic[2]; // "SC"
    u8 iconFlag; // 0x11..0x13, low nibble = icon frame count
    u8 blockCount;
    u8 title[0x40]; // Shift-JIS, shown by the card manager
    u8 reserved[0x1C];
    u16 iconPalette[16];
    u8 iconFrame[3][0x80];
} MemcardFileHeader;

// The 8 KiB block written to the memory card.
typedef struct {
    MemcardFileHeader header;
    SaveWork save;
    u8 pad[0xD0C];
} MemcardSaveFile;

_Alignas(16) u8 g_SavePolys[2][HOST_PACKETS(0x5000)]; // of the file list; in the original over g_BusterTim
#define SAVE_ICON_SIZE 0x3F6
#define SAVE_ICON_BITMAP 0x2C

extern u8 g_SaveIconTims[];
#define g_SaveIcons (g_SaveIconTims + 0x14) // SAVE_ICON_SIZE each: palette at 0, bitmap at SAVE_ICON_BITMAP
extern u8 g_BusterTim[];                    // also the two polygon buffers of the file list
extern StartMenuMode g_MenuStartMode;
#ifndef SAVE_LABEL_SIZE
#define SAVE_LABEL_SIZE 24
#define SAVE_MESSAGE_SIZE 30
#endif
extern u8 g_SaveLabels[][SAVE_LABEL_SIZE];
extern u8 g_SaveFormatStrings[8][SAVE_MESSAGE_SIZE];
extern u8 g_SaveErrorStrings[][SAVE_MESSAGE_SIZE];
extern MenuRect g_TitleSlotWindowRects[3]; // time and gil, place, whole file
extern s32 g_TitleResult;
u32 g_SaveCharClutBackup[CLUT_BACKUP_WORDS + 3];
u32 g_SaveAvatarClutVramBackup[AVATAR_CLUT_BACKUP_WORDS];
MemcardFileHeader g_SaveFileHeader;
MemcardSaveFile g_SaveFile;
u8 g_MemCardSlotStatus[NUM_CARD_SLOTS][3]; // by CardStatusFlag
s32 g_SaveBytesRemaining;
u32 g_SaveFontVramBackup[FONT_BACKUP_WORDS];

s32 SAVEMENU_Title(void);
s32 SAVEMENU_Main(void);
void SaveInitCardEvents(void);
void SaveCleanupCardEvents(void);
#ifdef RETAIL_JP_INT
// Two directory entries can correspond to the same slot number on International.
#define SAVE_ORIGINAL 1
#define SAVE_INTERNATIONAL 2
#define SAVE_FILE_BITS(slot) (3 << ((slot) * 2))
static inline u32 SaveFilePresent(s32 slot) { return g_SaveFileMask & SAVE_FILE_BITS(slot); }
u32 GetSaveFileMask(s32 cardSlot);
#else
#define SaveFilePresent(slot) ((g_SaveFileMask >> (slot)) & 1)
u16 GetSaveFileMask(s32 cardSlot);
#endif
SaveHeader* SaveGetHeader(s32 file);
void SaveFetchAllCardStatus(s32 frame);      // asks the cards every 64 frames
s32 SaveFetchHeader(s32 cardSlot, s32 file); // 0, or 1 if it cannot be read
void SaveDrawSlot(s32 x, s32 y, s32 file);
void SaveHandleScrollCursor(MenuTable* menu);
// Return 0, 1 if the file cannot be opened or 2 if it cannot be read.
s32 LoadSaveHeader(s32 saveId);
s16 LoadSaveFile(s32 saveId);

#endif
