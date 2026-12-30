#ifndef GAME_H
#define GAME_H

#include <common.h>
#include <libgte.h>
#include <libgpu.h>
#include "item.h"
#include "sfx.h"
#include "bgm.h"
#include "akao.h"
#include "release.h"

#ifndef FF7_STR
#define _S(x) x       // tools/str.c puts the bytes of the game's text in its place
#define _SL(len, x) x // same as _S, but filled up with zeros to len bytes
#define _SF(len, x) x // same as _SL, but pads with 0xFF instead of 0
#endif

#define NUM_PARTY 3
#define NUM_CHARACTERS 9
#define NUM_MATERIA_ROW 8 // maximum amount of materia per row (weapon or armor)
#define NUM_BATTLE_COMMANDS 16
#define NUM_MAGICS 56
#define NUM_MAGICS_ALL (NUM_MAGICS + NUM_SUMMONS + NUM_ENEMY_SKILLS)
#define NUM_SUMMONS 16
#define NUM_ENEMY_SKILLS 24
#define MAX_INVENTORY_COUNT 320
#define MAX_INVENTORY_STACK 99
#define MAX_MATERIA_COUNT 200
#define NUM_MENU_COLOR 12
#define STAT_MAX 255
#define MAX_LEVEL 99
#define MAX_HP 9999
#define MAX_MP 999
#define FULL_HEAL 10000         // more than any HP or MP
#define MAX_ENTITIES 48         // in the scripts of a map
#define NUM_BYTE_IDS 256        // length of a table that any u8 number may index, the 0xFF for "none" included
#define NUM_SCRIPT_PRIORITIES 8 // of the scripts of an entity
#define RATE_NORMAL 16          // the gil, encounter and preemptive rates of the party without materia

// Index ranges for spells, summons and enemy skills. The same layout is used by
// enabledMagic[] slots and by attack ids. Ends are exclusive (start + count).
// Useful because these are stored in one long list in the kernel, and code often
// requires operating on specific subregions of this list.
#define MAGIC_START 0
#define MAGIC_END (MAGIC_START + NUM_MAGICS)
#define SUMMON_START MAGIC_END
#define SUMMON_END (SUMMON_START + NUM_SUMMONS)
#define ENEMY_SKILL_START SUMMON_END
#define ENEMY_SKILL_END (ENEMY_SKILL_START + NUM_ENEMY_SKILLS)
#define LIMIT_START 0x80
#define LIMIT_CMD_NONE 0x7F // SysGetLimitCmdId: empty slot or invalid character

#define KAWAI_READ_S16(params, offset) ((s16)((((params)[(offset) + 1] << 8) & 0xFF00) | ((params)[(offset)] & 0xFF)))
#define KAWAI_CLIPPED_VERTICES ((void*)PSX_RAM(0x801AF800))
#define FACE_TEXTURE_DATA ((void*)PSX_RAM(0x801E01F0)) // eyes and mouths of the models of the field
// Lights in the parameters of KAWAI: an ambient colour, then colours and directions of three lights, then the flag
#define KAWAI_LIGHT_COLOR(light) (3 + (light) * 3)
#define KAWAI_LIGHT_DIR(light, axis) (12 + (light) * 6 + (axis) * 2)
#define KAWAI_LIGHT_FORCE 30
#define KAWAI_READ_S32(params, offset)                                                                                 \
    ((s32)((((params)[(offset) + 3] << 24) & 0xFF000000) | (((params)[(offset) + 2] << 16) & 0xFF0000) |               \
           (((params)[(offset) + 1] << 8) & 0xFF00) | ((params)[(offset)] & 0xFF)))
#define KAWAI_WRITE_S16(params, offset, value) ((params)[(offset)] = (value), (params)[(offset) + 1] = (value) >> 8)
#define KAWAI_WRITE_S32(params, offset, value)                                                                         \
    ((params)[(offset)] = (value), (params)[(offset) + 1] = (value) >> 8, (params)[(offset) + 2] = (value) >> 16,      \
     (params)[(offset) + 3] = (value) >> 24)

typedef enum {
    CHAR_CLOUD = 0,
    CHAR_BARRET = 1,
    CHAR_TIFA = 2,
    CHAR_AERITH = 3,
    CHAR_RED = 4,
    CHAR_YUFFIE = 5,
    CHAR_CAITSITH = 6,
    CHAR_VINCENT = 7,
    CHAR_CID = 8,
    CHAR_YOUNGCLOUD = 9,
    CHAR_SEPHIROTH = 10,
    CHAR_CHOCOBO = 11,
    CHAR_EMPTY = 0xFF
} CharacterId;

enum PadButtons {
    PAD_NONE = 0x0000,
    PAD_L2 = 0x0001,
    PAD_R2 = 0x0002,
    PAD_L1 = 0x0004,
    PAD_R1 = 0x0008,
    PAD_TRIANGLE = 0x0010,
    PAD_CIRCLE = 0x0020,
    PAD_CROSS = 0x0040,
    PAD_SQUARE = 0x0080,
    PAD_SELECT = 0x0100,
    PAD_L3 = 0x0200,
    PAD_R3 = 0x0400,
    PAD_START = 0x0800,
    PAD_UP = 0x1000,
    PAD_RIGHT = 0x2000,
    PAD_DOWN = 0x4000,
    PAD_LEFT = 0x8000,
};

#define SOFT_RESET_BUTTONS (PAD_START | PAD_SELECT | PAD_R1 | PAD_R2 | PAD_L1 | PAD_L2)

typedef u8 ff7s[];

typedef enum {
    GAMESTATE_NONE = 0, // the game has just started
    GAMESTATE_FIELD = 1,
    GAMESTATE_BATTLE = 2,
    GAMESTATE_WORLD = 3, // Also used for snowfield
    GAMESTATE_BROM = 4,  // handled like a battle
    GAMESTATE_MENU = 5,
    GAMESTATE_HIGHWAY = 6,
    GAMESTATE_CHOCOBO = 7,
    GAMESTATE_SNOWBOARD1 = 8,
    GAMESTATE_FORTCONDOR = 9,
    GAMESTATE_SUBMARINE = 10,
    GAMESTATE_JET = 11,
    GAMESTATE_CHANGE_DISK = 12,
    GAMESTATE_MENU_COMMAND = 13, // Commands called from field to menus
    GAMESTATE_SNOWBOARD2 = 14,
    GAMESTATE_LOAD_INSTR2 = 16, // Load instrument bank for One-Winged Angel
} GameState;

// Where the player comes from, then where they go from the world map. WORLD_EXIT_TITLE before it: a saved game
typedef enum {
    WORLD_EXIT_FIELD,
    WORLD_EXIT_BATTLE,
    WORLD_EXIT_TITLE,
} WorldMapExitAction;

// The battle asked for by the world map: a scene and these flags
#define WORLD_BATTLE_PREEMPTIVE 0x80000000
#define WORLD_BATTLE_YUFFIE 0x40000000     // a field comes after it, if it is won
#define WORLD_BATTLE_TIMER_FLAG 0x20000000 // the countdown of the world map goes on in it

// g_VSyncRenderMode: what the VSync callback draws while a module loads
typedef enum {
    VSYNC_RENDER_NONE,
    VSYNC_RENDER_BG_FADE,
    VSYNC_RENDER_BATTLE,
    VSYNC_RENDER_SWIRL,
    VSYNC_RENDER_BATTLE_RESULT,
} VSyncRenderMode;

// BattleData.flags, g_BattleModeFlags, g_BattleParams.mode and FieldState.battleParamsMode
typedef enum {
    EVENT_BATTLE_COUNTDOWN = 0x2, // the battle ends with the timer; g_BattleParams.mode has it if time ran out
    EVENT_BATTLE_PREEMPTIVE = 0x4,
    EVENT_BATTLE_NO_ESCAPE = 0x8,
    EVENT_BATTLE_NO_MUSIC_SAVE = 0x10, // the victory and game over music do not remember the battle music
    EVENT_BATTLE_NO_VICTORY_MUSIC = 0x20,
    EVENT_BATTLE_SQUARE = 0x40,
    EVENT_BATTLE_NO_REWARDS = 0x80,
    EVENT_BATTLE_NO_VICTORY_POSE = 0x100,
} BattleEventType;

// g_FieldPreloadState: the background of the map behind the nearest gateway is read ahead
enum { PRELOAD_NONE, PRELOAD_READING, PRELOAD_DONE };

// Parameter of the opcode MGAME
typedef enum {
    MINIGAME_HIGHWAY,
    MINIGAME_CHOCOBO,
    MINIGAME_SNOWBOARD1,
    MINIGAME_FORTCONDOR,
    MINIGAME_SUBMARINE,
    MINIGAME_JET,
    MINIGAME_SNOWBOARD2,
} MinigameId;

// The minigame to start waits in the place of background group 0, which is always visible.
#define FIELD_MINIGAME(state) (state).backgroundGroupStates[0]

typedef enum {
    LABEL_ITEM,
    LABEL_MAGIC,
    LABEL_MATERIA,
    LABEL_EQUIP,
    LABEL_STATUS,
    LABEL_ORDER,
    LABEL_LIMIT,
    LABEL_CONFIG,
    LABEL_PHS,
    LABEL_SAVE,
    LABEL_USO_10,
    LABEL_BEGINNER,
    LABEL_USO_12,
    LABEL_USO_13,
    LABEL_TIME,
    LABEL_GIL,
    LABEL_NEXT_LEVEL,
    LABEL_LIMIT_LEVEL,
    LABEL_TUTORIAL,
    LABEL_UNDER,
    LABEL_LEVEL_UP,
    LABEL_FURY,
    LABEL_SADNESS,
    LABEL_NEW_LIMIT, // Japanese results screen
    LABEL_NEW_MATERIA,
} Labels;

extern u8 g_MenuLabels[][MENU_LABEL_SIZE]; // by Labels

typedef enum {
    INIT_YAMADA,
    INIT_WINDOW,
    INIT_KERNEL,
    BATTLE_BROM,
    BATTLE_TITLE,
    BATTLE_BATTLE,
    BATTLE_BATINI,
    BATTLE_SCENE,
    BATTLE_BATRES,
    BATTLE_CO,
    YAMADA_FILE_NUM,
} YamadaFile;

typedef struct {
    s32 loc; // disk sector where the file can be found
    s32 len; // file size in bytes
} Yamada;

// Words of an entry of the file tables
enum {
    FILE_SECTOR,
    FILE_SIZE,
};

typedef struct {
    s32 len;    // decompressed length
    s32 bssLen; // cleared after the decompressed data
} GzHeader;

typedef enum Lba {
#include "lba.inc"
} Lba;

typedef enum {
    SYNC_NONE = 0x0,
    SYNC_WAITING = 0x1,
    SYNC_DONE = 0x2,
} ScriptSyncState;

// Script controlled movement modes.
typedef enum {
    SMODE_NONE = 0x0,
    SMODE_WALK = 0x1,
    SMODE_JUMP = 0x3,
    SMODE_LADDER_V = 0x4,
    SMODE_LADDER_H = 0x5,
} ScriptedMoveMode;

typedef enum {
    EVTCMD_NONE,
    EVTCMD_FIELD_MAP_CHANGE,
    EVTCMD_ENTERING_BATTLE,
    EVTCMD_LOAD_MOVIE,
    EVTCMD_PLAY_MOVIE,
    EVTCMD_PLAY_ENDING_FMV,
    EVTCMD_CHAR_NAME_ENTRY,
    EVTCMD_PARTY_SELECT,
    EVTCMD_SHOP,
    EVTCMD_PARTY_MENU,
    EVTCMD_TITLE_SCREEN,
    EVTCMD_RESERVED,
    EVTCMD_LOAD_MINIGAME,
    EVTCMD_CD_CHANGE,
    EVTCMD_SAVE_SCREEN,
    EVTCMD_YUFFIE_STEALS_MATERIA,
    EVTCMD_YUFFIE_RETURNS_MATERIA,
    EVTCMD_REMOVE_CHARS_MATERIA_ACCESSORY,
    EVTCMD_BACKUP_MATERIA,
    EVTCMD_RESTORE_MATERIA,
    EVTCMD_ABORT_MOVIE,
    EVTCMD_SCALE_PARTY_HP,
    EVTCMD_MASTER_MATERIA_CHECK,
    EVTCMD_ADD_MASTER_MATERIA,
    EVTCMD_JENOVA_SYNTH_COPY_LEVELS,
    EVTCMD_LOAD_INSTR2,
    EVTCMD_GAME_OVER,
} FieldEventCmd;

typedef enum {
    SCRL_OFF,
    // Scroll to center camera on given entity's 3D model.
    // Immediately sets camera to target coordinates.
    SCRL_TO_ENTITY_INSTANT,
    // Constant movement speed determined by number of steps.
    SCRL_TO_ENTITY_LINEAR,
    // Uses a precalculated sine table for a smoother start and stop.
    SCRL_TO_ENTITY_SMOOTH,
    // Scroll to center camera on given coordinates.
    SCRL_TO_COORDS_INSTANT,
    SCRL_TO_COORDS_LINEAR,
    SCRL_TO_COORDS_SMOOTH,
} ScrollMode;

typedef enum {
    SCRLST_INIT,
    SCRLST_ACTIVE,
    SCRLST_DONE,
} ScrollState;

// https://wiki.ffrtt.ru/index.php/FF7/Field/Script/Opcodes/6B_FADE
typedef enum {
    FFT_INSTANT,
    FFT_INV4_TO_FIELD_SUB,
    FFT_FIELD_TO_INV4_SUB,
    // Fade to black when changing field map.
    FFT_SYS_FADE_TO_BLACK_FIELD_CHANGE,
    FFT_INSTANT_BLACK,
    FFT_STANDARD_TO_FIELD_ADD,
    FFT_FIELD_TO_STANDARD_ADD,
    FFT_INSTANT_INV1_SUB_HOLD_FIELD,
    FFT_INSTANT_INV1_SUB_HOLD_COLOR,
    FFT_INSTANT_STANDARD_ADD_HOLD_FIELD,
    FFT_INSTANT_STANDARD_ADD_HOLD_COLOR,
    FFT_FIELD_TO_STANDARD_ADD_HOLD_COLOR,
    FFT_FIELD_TO_STANDARD_SUB_HOLD_COLOR,
    // Fade to black when opening menu.
    FFT_SYS_FADE_TO_BLACK_MENU,
} FieldFadeType;

typedef enum {
    OMODE_INSTANT,
    OMODE_LINEAR,
    OMODE_SMOOTH,
    OMODE_DONE,
} OffsetMode;

typedef enum {
    EVTCMDST_IDLE,
    EVTCMDST_ACTIVE,
    EVTCMDST_DONE,
} EventCmdState;

typedef enum {
    WSTYLE_NORMAL,
    WSTYLE_BACKGROUND_BORDER_OFF,
    WSTYLE_TRANS_BACKGROUND,
} WindowStyle;

typedef enum {
    WNDT_OFF,
    WNDT_CLOCK,
    WNDT_NUMERICAL,
} WindowNumDispType;

typedef enum {
    WSTATE_INIT,
    WSTATE_SHOW,
    WSTATE_TXT,
    WSTATE_PAUSE_TXT,
    WSTATE_WAIT_ROW,
    WSTATE_CLOSE,
    WSTATE_TXT_DONE,
    WSTATE_CLOSING,
    WSTATE_SCROLL_ROW,
    WSTATE_INIT_NEXT,
    WSTATE_RESERVED,
    WSTATE_PAUSE_TXT_SCROLL_UNTIL_OK,
    WSTATE_SCROLL_TXT_WHILE_OK,
    WSTATE_PAUSE_TXT_UNTIL_OK,
    WSTATE_WAIT_NEXT_WINDOW,
} WindowState;

typedef enum {
    ANIMSTATUS_DEFAULT_LOOP,         // Loop the default animation (DFANM).
    ANIMSTATUS_SCRIPTED_LOOP,        // Loop current requested animation without
                                     // re-tracking defaults.
    ANIMSTATUS_PLAY_ONCE_SYNC,       // Blocking one-shot.
    ANIMSTATUS_HOLD_FRAME,           // Freeze on last frame.
    ANIMSTATUS_PLAY_ONCE_SYNC_DONE,  // Blocking one-shot finished, waiting for
                                     // script-side consumption.
    ANIMSTATUS_PLAY_ONCE_THEN_RESET, // Non-blocking one-shot, return to
                                     // DEFAULT_LOOP when done.
    ANIMSTATUS_PLAY_ONCE_THEN_HOLD,  // Non-blocking one-shot, go to HOLD_FRAME
                                     // when done.
} ModelAnimationStatus;

// full standard FF7 status bitmask
typedef enum {
    STATUS_DEATH = 0x1,
    STATUS_NEAR_DEATH = 0x2,
    STATUS_SLEEP = 0x4,
    STATUS_POISON = 0x8,
    STATUS_SADNESS = 0x10,
    STATUS_FURY = 0x20,
    STATUS_CONFUSE = 0x40,
    STATUS_SILENCE = 0x80,
    STATUS_HASTE = 0x100,
    STATUS_SLOW = 0x200,
    STATUS_STOP = 0x400,
    STATUS_FROG = 0x800,
    STATUS_SMALL = 0x1000,
    STATUS_SLOW_NUMB = 0x2000,
    STATUS_PETRIFY = 0x4000,
    STATUS_REGEN = 0x8000,
    STATUS_BARRIER = 0x10000,
    STATUS_M_BARRIER = 0x20000,
    STATUS_REFLECT = 0x40000,
    STATUS_DUAL = 0x80000,
    STATUS_SHIELD = 0x100000,
    STATUS_D_SENTENCE = 0x200000,
    STATUS_MANIPULATE = 0x400000,
    STATUS_BERSERK = 0x800000,
    STATUS_PEERLESS = 0x1000000,
    STATUS_PARALYSIS = 0x2000000,
    STATUS_DARKNESS = 0x4000000,
    STATUS_DUAL_DRAIN = 0x8000000,
    STATUS_DEATH_FORCE = 0x10000000,
    STATUS_RESIST = 0x20000000,
    STATUS_LUCKY_GIRL = 0x40000000,
    STATUS_IMPRISONED = 0x80000000,
} BattleStatusFlags;

typedef struct {
    s16 x1;
    s16 y1;
    s16 z1;
    s16 x2;
    s16 y2;
    s16 z2;
} LinePos;

// What SysKernGetString looks up
typedef enum {
    STRING_MAGIC,
    STRING_SUMMON,
    STRING_ENEMY_SKILL,
    STRING_LIMIT,
    STRING_ITEM, // any item id, weapons to materia included
    STRING_COMMAND,
    STRING_SUMMON_ATTACK,
    STRING_ENEMY, // name, letter and HP if sensed
    STRING_BATTLE_MESSAGE,
    STRING_ENEMY_ATTACK,
    STRING_WEAPON,
    STRING_ARMOR,
    STRING_ACCESSORY,
    STRING_MATERIA,
    STRING_KEY_ITEM,
} StringType;

// Third argument of SysKernGetString
#define KERNEL_DESCRIPTION 0
#define KERNEL_NAME 8

// MenuTable.scrolling
enum { SCROLL_NONE, SCROLL_UP, SCROLL_DOWN };

// MenuTable.wrapModeX and wrapModeY
enum {
    WRAP_NONE, // stop at the edge; vertically, scroll the list
    WRAP_SAME, // back to the other end of the same row or column
    WRAP_NEXT, // horizontally, go on in the row above or below; vertically like WRAP_SAME
};

typedef struct {
    s16 colOffset;       // Horizontal scroll offset (left visible column).
    s16 rowOffset;       // Vertical scroll offset (top visible row).
    s16 numTotalColumns; // Total columns in table.
    s16 numTotalRows;    // Total rows in table.
    s16 scrolling;       // Scroll animation: SCROLL_NONE, SCROLL_UP or SCROLL_DOWN.
    s8 column;           // Selected column index.
    s8 row;              // Selected row index.
    s8 numColumns;       // Visible columns per page.
    s8 numRowsPerPage;   // Visible rows per page.
    s8 scrollAnimX;      // Never set to anything but 0.
    s8 scrollAnimY;      // Frame of the vertical scroll animation, 0 or negative.
    s8 wrapModeX;        // What the cursor does at the left and right edge: WRAP_*.
    s8 wrapModeY;        // The same for the top and bottom edge.
} MenuTable;

typedef struct {
    s16 visibleRows; // rows shown at once, sets slider length
    s16 totalRows;   // rows in the whole list, the divisor
    s16 topRow;      // index of the first visible row
    RECT track;      // full extent of the scrollbar
} MenuScrollbar;

typedef struct {
    u16 x;
    u16 y;
    s16 w;
    u16 h;
    s16 barValue;  // length of the main coloured bar, same scale as max
    s16 max;       // full-scale value; nothing is drawn when zero
    s16 barMode;   // 0: no second bar, 1: rising (green), else falling (red)
    s16 fillValue; // length of the second bar behind barValue, drawn if barMode != 0
    u8 r, g, b;    // colour of the main bar
} MenuHpMpBar;

typedef struct {
    s16 id;
    s16 quantity;
    u16 taken; // picked on the results screen
} BattleItemReward;

typedef struct {
    s32 xpNextLevel;
    s32 xp;
    u8 levelProgressBar;
    u8 level;
    u16 newLimitBreaks;
} CharacterLevelData;

// BATRES writes the new EXP to the save immediately. MAIN animates this copy from the old total to the new one.
// Indexed by active party slot. Column 0 is the threshold of the starting level, followed by up to 11 more.
typedef struct {
    u32 exp[4];          // shown now
    u32 target[4];       // shown at the end
    u32 levelExp[4][12]; // exp at the start of each level, from startLevel on
    u8 fraction[4];      // 1/256ths of exp
    u8 startLevel[4];
} ResultsExp;

// Screen-space geometry of a menu window. Same layout as RECT, but these are
// window coordinates rather than a VRAM region, so they never reach libgpu.
typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} MenuRect;

typedef union {
    void* poly;
    POLY_FT4* ft4;
    POLY_G4* polyg4;
    SPRT* sprt;
    SPRT_8* sprt8;
    TILE* tile;
    TILE_1* tile1;
    BLK_FILL* blk_fill;
    LINE_F2* linef2;
    LINE_F4* linef4;
    DR_MODE* dr_mode;
    DR_ENV* dr_env;
} Gpu;

typedef struct {
    /* 0x00 */ u32 checksum;
    /* 0x04 */ u8 leader_level;
    /* 0x05 */ u8 party_portraits[3]; // lead, 2nd and 3rd character ids, 0xFF = empty
    /* 0x08 */ s8 leader_name[0x10];
    /* 0x18 */ u16 leader_hp;
    /* 0x1A */ u16 leader_hp_max;
    /* 0x1C */ u16 leader_mp;
    /* 0x1E */ u16 leader_mp_max;
    /* 0x20 */ s32 gil;
    /* 0x24 */ s32 time;
    /* 0x28 */ s8 place_name[0x20];
    /* 0x48 */ u8 menu_color[NUM_MENU_COLOR]; // 4 corners x RGB
} SaveHeader;                                 // size:0x54

// partially inspired by Q-Gears 'VI. The Save game format'
typedef struct {
    /* 0x00 */ u8 char_id;
    /* 0x01 */ u8 level;
    /* 0x02 */ u8 strength;
    /* 0x03 */ u8 vitality;
    /* 0x04 */ u8 magic;
    /* 0x05 */ u8 spirit;
    /* 0x06 */ u8 dexterity;
    /* 0x07 */ u8 luck;
    /* 0x08 */ u8 strength_bonus;
    /* 0x09 */ u8 vitality_bonus;
    /* 0x0A */ u8 magic_bonus;
    /* 0x0B */ u8 spirit_bonus;
    /* 0x0C */ u8 dexterity_bonus;
    /* 0x0D */ u8 luck_bonus;
    /* 0x0E */ u8 limit_level;
    /* 0x0F */ u8 limit_charge;
    /* 0x10 */ u8 name[12];
    /* 0x1C */ u8 weapon;
    /* 0x1D */ u8 armor;
    /* 0x1E */ u8 accessory;
    /* 0x1F */ u8 status_flags;       // Status effects that remain after battle. 0x10 = Sadness,
                                      // 0x20 = Fury.
    /* 0x20 */ u8 order;              // 0xFF = front row, 0xFE = back row
    /* 0x21 */ u8 level_progress_bar; // way to the next level, 0 to LEVEL_BAR_WIDTH
    /* 0x22 */ u16 limit_learn;
    /* 0x24 */ u16 kill_count;
    /* 0x26 */ u16 limitUseCount[3]; // uses at Limit levels 1 through 3, compared with KernelCharRecord.limitUses
    /* 0x2C */ u16 curHP;
    /* 0x2E */ u16 hp_base;
    /* 0x30 */ u16 curMP;
    /* 0x32 */ u16 mp_base;
    /* 0x34 */ u32 pad;
    /* 0x38 */ u16 hp_max;
    /* 0x3A */ u16 mp_max;
    /* 0x3C */ u32 exp;
    /* 0x40 */ u32 materia_weapon[8];
    /* 0x60 */ u32 materia_armor[8];
    /* 0x80 */ u32 exp_to_next_level;
} SavePartyMember; // size:0x84

// https://ff7-mods.github.io/ff7-flat-wiki/FF7/Savemap
typedef struct {
    /* 0x0000 */ SaveHeader header;
    /* 0x0054 */ SavePartyMember party[NUM_CHARACTERS];
    /* 0x04F8 */ u8 partyID[4];
    /* 0x04FC */ u16 inventory[MAX_INVENTORY_COUNT];
    /* 0x077C */ s32 materia[MAX_MATERIA_COUNT];
    /* 0x0A9C */ s32 yuffie_stolen_materia[48];
    /* 0x0B5C */ u8 pad_b5c[32];
    /* 0x0B7C */ u32 gil;
    /* 0x0B80 */ volatile u32 time;
    /* 0x0B84 */ volatile u32 countdown_timer_seconds;
    /* 0x0B88 */ volatile u32 game_timer_fraction;
    /* 0x0B8C */ volatile u32 countdown_timer_fraction;
    /* 0x0B90 */ s32 worldmap_exit_action;
    /* 0x0B94 */ u16 current_module;
    /* 0x0B96 */ u16 current_location_id;
    /* 0x0B98 */ u16 padding2;
    /* 0x0B9A */ s16 field_x;
    /* 0x0B9C */ s16 field_y;
    /* 0x0B9E */ u16 field_triangle;
    /* 0x0BA0 */ u8 field_direction;
    /* 0x0BA1 */ u8 step_id;
    /* 0x0BA2 */ u8 step_offset;
    /* 0x0BA3 */ u8 padding3;
    /* 0x0BA4 */ u8 memory_bank_1[256];
    /* 0x0CA4 */ u8 memory_bank_2[256];
    /* 0x0DA4 */ u8 memory_bank_3[256];
    /* 0x0EA4 */ u8 memory_bank_4[256];
    /* 0x0FA4 */ u8 memory_bank_5[256];
    /* 0x10A4 */ u16 phs_locking_mask;
    /* 0x10A6 */ u16 phs_visibility_mask;
    /* 0x10A8 */ u8 pad_10a8[48];
    /* 0x10D8 */ u8 battle_speed; // higher is slower, like the two message speeds
    /* 0x10D9 */ u8 battle_msg_speed;
    /* 0x10DA */ u16 config;
    /* 0x10DC */ u8 button_config[16];
    /* 0x10EC */ u8 field_msg_speed;
    /* 0x10ED */ u8 pad_10ed;
    /* 0x10EE */ u16 pad_10ee;
    /* 0x10F0 */ u32 pad_10f0;
} SaveWork; // size:0x10F4

// Savemap.config: each setting is a field of two bits, the magic order has three.
#define CONFIG_SOUND(config) ((config) & 3)
#define CONFIG_CONTROLLER(config) (((config) >> 2) & 3)
#define CONFIG_CURSOR(config) (((config) >> 4) & 3)
#define CONFIG_ATB(config) (((config) >> 6) & 3)
#define CONFIG_CAMERA(config) (((config) >> 8) & 3)
#define CONFIG_MAGIC_ORDER(config) (((config) >> 10) & 7)

typedef enum {
    SOUND_MONO = 0,
    SOUND_STEREO = 1,
    SOUND_WIDE = 2,
} SoundMode;

// Targeting byte shared by weapons, magic, items and battle commands.
// Bit meanings per https://ff7-mods.github.io/ff7-flat-wiki/FF7/Battle/Targeting_Data.html
typedef enum {
    TARGET_ENABLE_SELECTION = 0x01, // cursor moves to the field; a target can be picked
    TARGET_START_ENEMY_ROW = 0x02,  // cursor starts on the first enemy row
    TARGET_MULTIPLE_DEFAULT = 0x04, // cursor selects every target in a row
    TARGET_TOGGLE_MULTIPLE = 0x08,  // player may switch single/multi (splits damage)
    TARGET_ONE_ROW_ONLY = 0x10,     // cursor is locked to one row
    TARGET_SHORT_RANGE = 0x20,      // halved physical damage unless both are front row
    TARGET_ALL_ROWS = 0x40,         // cursor selects viable targets across every row
    TARGET_RANDOM = 0x80,           // one of the selected targets is picked at random
} TargetFlags;

// MagicRecord.menuOptionFlags and ActiveCharCommandMenu.menuOptionFlags
typedef enum {
    MENU_OPTION_NONE = 0x00,
    MENU_OPTION_EMPTY = 0x01,
    MENU_OPTION_DISABLED = 0x02,     // greyed out and can't be selected
    MENU_OPTION_MULTI_TARGET = 0x10, // shows the multi-target icon (red arrow >)
} BattleMenuOptionFlags;

typedef struct {
    /* 0x00 */ u8 id;
    /* 0x01 */ u8 mpCost;
    /* 0x02 */ u8 allAttacksLeft;
    /* 0x03 */ u8 quadraLevel; // number of linked Quadra Magic, 0 = none
    /* 0x04 */ u8 quadraAttacksLeft;
    /* 0x05 */ u8 targetFlags;
    /* 0x06 */ u8 menuOptionFlags;
    /* 0x07 */ u8 materiaEffectFlags;
} MagicRecord; // size:0x8

// Battle command ids. The "All" versions of Steal, Sense and so on keep the id of the
// command. 0x0E to 0x10 and the ones past 0x1B do nothing
typedef enum {
    CMD_ATTACK = 0x01,
    CMD_MAGIC = 0x02,
    CMD_SUMMON = 0x03,
    CMD_ITEM = 0x04,
    CMD_STEAL = 0x05,
    CMD_SENSE = 0x06,
    CMD_COIN = 0x07,
    CMD_THROW = 0x08,
    CMD_MORPH = 0x09,
    CMD_DEATHBLOW = 0x0A,
    CMD_MANIPULATE = 0x0B,
    CMD_MIME = 0x0C,
    CMD_ENEMY_SKILL = 0x0D,
    CMD_MUG = 0x11, // Steal + attack; Steal materia's second command once mastered
    CMD_CHANGE = 0x12,
    CMD_DEFEND = 0x13,
    CMD_LIMIT = 0x14, // has its own priority
    CMD_W_MAGIC = 0x15,
    CMD_W_SUMMON = 0x16,
    CMD_W_ITEM = 0x17,
    CMD_SLASH_ALL = 0x18, // materia-granted Attack-command replacement
    CMD_2X_CUT = 0x19,    // materia-granted Attack-command replacement
    CMD_FLASH = 0x1A,     // materia-granted Attack-command replacement
    CMD_4X_CUT = 0x1B,    // materia-granted Attack-command replacement
    CMD_ENEMY_ATTACK = 0x20,
    CMD_SHOW_MESSAGE = 0x21,
    CMD_RUN_SCRIPT = 0x22,
    CMD_POISON_TICK = 0x23,
    CMD_WAIT_MESSAGES = 0x24,
    CMD_KO = 0x25,   // default action of a unit killed by a timer or with a KO script
    CMD_NONE = 0xFF, // empty menu slot. In a signed queue entry the same byte means CMD_DEFERRED.
} BattleCommand;

typedef struct {
    /* 0x00 */ u8 abilityId;
    /* 0x01 */ u8 unlockedOrValue; // 0/1 unlocked for magic and commands; stars or percent bonus for others
} MateriaInfoAttribute;            // size:0x2

typedef struct {
    /* 0x00 */ u8 id;
    /* 0x01 */ u8 allCount;
    /* 0x02 */ u8 quadraLevel; // number of linked Quadra Magic
    /* 0x03 */ u8 quadCount;   // uses in a battle
    /* 0x04 */ u8 materiaEffectFlags;
} CurrentCharMagicCommand; // size:0x5

typedef struct {
    /* 0x00 */ s16 expRate;
    /* 0x02 */ s16 coverChance;
    /* 0x04 */ s16 strength;
    /* 0x06 */ s16 vitality;
    /* 0x08 */ s16 magic;
    /* 0x0A */ s16 spirit;
    /* 0x0C */ s16 dexterity;
    /* 0x0E */ s16 luck;
    /* 0x10 */ s16 physAttack;
    /* 0x12 */ s16 physDefence;
    /* 0x14 */ s16 magAttack;
    /* 0x16 */ s16 magDefence;
    /* 0x18 */ s16 maxHp;
    /* 0x1A */ s16 maxMp;
} CurrentCharStats; // size:0x1C

typedef struct {
    /* 0x00 */ u8 id;
    /* 0x01 */ u8 allCount;
    /* 0x02 */ u8 materiaEffectFlags;
} CurrentCharBattleMenuCommand; // size:0x3

// What picking a command does: BattleCommandData.initialCursorAction
typedef enum {
    CURSOR_ACTION_TARGET,
    CURSOR_ACTION_MAGIC,
    CURSOR_ACTION_SUMMON,
    CURSOR_ACTION_ITEM,
    CURSOR_ACTION_ENEMY_SKILL,
    CURSOR_ACTION_THROW,
    CURSOR_ACTION_LIMIT,
    CURSOR_ACTION_TARGET_IN_REACH, // like TARGET, without the enemies that stand behind others
    CURSOR_ACTION_W_MAGIC,
    CURSOR_ACTION_W_SUMMON,
    CURSOR_ACTION_W_ITEM,
    CURSOR_ACTION_COIN,
} BattleCursorAction;

typedef struct {
    u8 initialCursorAction; // BattleCursorAction
    u8 targetFlags;
    u16 unknown;
    u16 cameraMovementSingleTarget;
    u16 cameraMovementMultipleTargets;
} BattleCommandData;

// Used with AttackData.cameraIDs[]
typedef enum {
    BATTLE_ATK_CAMERA_SINGLE,
    BATTLE_ATK_CAMERA_MULTI,
    NUM_BATTLE_ATK_CAMERAS,
} BattleAttackCameraIndex;

typedef struct {
    /* 0x00 */ u8 accuracyRate;
    /* 0x01 */ u8 impactEffectID;
    /* 0x02 */ u8 impactAnimID;
    /* 0x03 */ u8 unused;
    /* 0x04 */ u16 mpCost;
    /* 0x06 */ s16 impactSfxID;
    /* 0x08 */ u16 cameraIDs[NUM_BATTLE_ATK_CAMERAS]; // Use BattleAttackCameraIndex
    /* 0x0C */ u8 targetFlags;
    /* 0x0D */ u8 attackEffectID;
    /* 0x0E */ u8 damageCalcID; // Packed byte contains hit and damage formulas (hit formula << 4 | damage formula)
    /* 0x0F */ u8 strength;
    /* 0x10 */ u8 conditionSubmenu;
    /* 0x11 */ u8 statusChange;
    /* 0x12 */ u8 additionalEffects;
    /* 0x13 */ u8 effectsModifier;
    /* 0x14 */ u32 statuses;
    /* 0x18 */ u16 elements;
    /* 0x1A */ u16 attackFlags;
} AttackData; // size:0x1C

// Kernel item record, one per item id below 0x80 (g_ItemTable). From 0x0C on it
// has AttackData's layout and field names.
typedef struct {
    /* 0x00 */ u8 unused[8]; // unused, filled with 0xFF
    /* 0x08 */ u16 cameraID;
    /* 0x0A */ u16 restrictionMask; // same bits as WeaponRecord.restrictionMask
    /* 0x0C */ u8 targetFlags;
    /* 0x0D */ u8 attackEffectID;
    /* 0x0E */ u8 damageCalcID; // Packed byte contains hit and damage formulas (hit formula << 4 | damage formula)
    /* 0x0F */ u8 strength;
    /* 0x10 */ u8 conditionSubmenu;
    /* 0x11 */ u8 statusChange;
    /* 0x12 */ u8 additionalEffects;
    /* 0x13 */ u8 effectsModifier;
    /* 0x14 */ u32 statuses;
    /* 0x18 */ u16 elements;
    /* 0x1A */ u16 attackFlags;
} ItemRecord; // size:0x1C

// Kernel armor record, one per armor id (g_ArmorTable).
typedef struct {
    u8 unused0;         // 0 on every armor except Wizard Bracelet (0xFF)
    u8 elementalEffect; // "damage type": 0xFF=none, 0=absorb, 1=nullify,
                        // 2=halve
    u8 defense;
    u8 magicDefense;
    u8 defensePercent;
    u8 magicDefensePercent;
    u8 statusDefense; // index of the status bit this armor guards against;
                      // 0xFF (none) on every armor (a mostly-accessory field)
    u8 unused1;
    u8 unused2;           // 0 on every armor except Four Slots (0xFF)
    u8 materiaSlot[8];    // one byte per possible slot; 0=none, else slot present
                          // (5=single/6,7=linked-pair when materiaGrowth!=None;
                          //  1=single/2,3=linked-pair when materiaGrowth==None)
    u8 materiaGrowth;     // 0=None, 1=Normal, 2=Double
    u16 equipMask;        // equippable-by-character bitmask (bit0=Cloud,1=Barret,
                          // 2=Tifa,3=Aeris,4=RedXIII,5=Yuffie,6=CaitSith,7=Vincent,
                          // 8=Cid,9=Young Cloud). 0x01FF=all; Minerva=0x002C
                          // (women), Escort Guard=0x03D3 (men + Young Cloud).
    u16 elementalMask;    // bit0=Fire,1=Ice,2=Lightning,3=Earth,4=Poison,5=Gravity,
                          // 6=Water,7=Wind,8=Holy,10=Cut,11=Hit,12=Punch,13=Shoot
    u16 unused3;          // unknown, always 0xFF00
    u8 statBonusId[4];    // stat each slot boosts: 0=Str,1=Vit,2=Mag,3=Spr,
                          // 4=Dex,5=Lck; 0xFF = unused
    u8 statBonusValue[4]; // bonus amount; 0 = slot unused
    u16 restrictionMask;  // restriction flags (see ItemRestrictionFlags, 0xFFFE on armor)
    u16 unused4;          // unknown, always 0xFFFF
} ArmorRecord;

// Kernel weapon record, one per weapon id (g_WeaponTable).
typedef struct {
    /* 0x00 */ u8 targetFlags;       // 0x23 = melee, 0x03 = long-range (hits back row)
    /* 0x01 */ u8 attackEffectId;    // always 0xFF (unused by weapons)
    /* 0x02 */ u8 damageCalcID;      // 0x11 = physical; 0xA0-0xA8 select a special formula
                                     // (HP/MP/AP/Limit/kills/status/dead-allies), shared by
                                     // formula across weapons
    /* 0x03 */ u8 unused0;           // always 0xFF (unused)
    /* 0x04 */ u8 attack;            // attack power
    /* 0x05 */ u8 statusAttack;      // index of the status this attack inflicts; 0xFF (none)
                                     // on every weapon (cf. ArmorRecord.statusDefense)
    /* 0x06 */ u8 materiaGrowth;     // 0=None, 1=Normal, 2=Double, 3=Triple
    /* 0x07 */ u8 criticalPercent;   // bonus critical-hit %
    /* 0x08 */ u8 attackPercent;     // hit rate
    /* 0x09 */ u8 weaponModel;       // lo nibble = model index, hi nibble = kind of gun: picks
                                     // the model file of Barret and Vincent
    /* 0x0A */ u8 alignmentA;        // always 0xFF (alignment padding)
    /* 0x0B */ u8 soundIdMask;       // bit i adds 0x100 to attackSound[i]
    /* 0x0C */ u16 cameraMovementId; // attack camera; always 0xFFFF
    /* 0x0E */ u16 equipMask;        // equippable-by-character bitmask (see ArmorRecord);
                                     // Cloud weapons add bit9 (Young Cloud) = 0x0201,
                                     // Masamune = 0x0400 (Sephiroth)
    /* 0x10 */ u16 attackElement;    // 0x0400=Cut,0x0800=Hit,0x1000=Punch,0x2000=Shoot
    /* 0x12 */ u16 unused1;          // unknown, always 0xFFFF
    /* 0x14 */ u8 statBonusId[4];    // stat each slot boosts: 0=Str,1=Vit,2=Mag,3=Spr,
                                     // 4=Dex,5=Lck; 0xFF = unused (the Mag column is id 2)
    /* 0x18 */ u8 statBonusValue[4]; // bonus amount, paired with statBonusId; 0xFF unused
    /* 0x1C */ u8 materiaSlot[8];    // one byte per slot; same encoding as ArmorRecord
                                     // (5=single/6,7=linked-pair when materiaGrowth!=None;
                                     //  1=single/2,3=linked-pair when materiaGrowth==None)
    /* 0x24 */ u8 attackSound[3];    // sound-effect ids: [0] normal hit (by weapon class,
                                     // three of them for Barret), [1] critical hit, [2] miss (0x2F on firearms,
                                     // else 0x05)
    /* 0x27 */ u8 impactEffect;      // impact-effect id (varies per weapon)
    /* 0x28 */ u16 attackFlags;      // always 0xFFFF
    /* 0x2A */ u16 restrictionMask;  // a set bit forbids: see ItemRestrictionFlags (0xFFF6 if it
                                     // can be sold and thrown, 0xFFFE on gloves and clips: no throwing,
                                     // 0xFFFF on a few: neither)
} WeaponRecord;                      // size:0x2C

// Kernel accessory record, one per accessory id (g_AccessoryTable).
typedef struct {
    u8 statBonusId[2];    // stat each slot boosts: 0=Str,1=Vit,2=Mag,3=Spr,
                          // 4=Dex,5=Lck; 0xFF = unused
    u8 statBonusValue[2]; // bonus amount, paired with statBonusId
    u8 elementalEffect;   // 0=absorb, 1=nullify, 2=halve; 0xFF = none
    u8 specialEffect;     // 0xFF none; 0=Haste, 1=Berserk, 2=Curse, 3=Reflect,
                          // 4=raise steal rate, 5=raise manipulate rate,
                          // 6=Barrier/MBarrier
    u16 elementalMask;    // elements the elementalEffect applies to (same
                          // element bits as ArmorRecord.elementalMask)
    u32 statusProtect;    // status-immunity bitmask; e.g. Ribbon sets most
    u16 equipMask;        // equippable-by-character bitmask (see ArmorRecord);
                          // 0x01FF (all nine) on every accessory
    u16 restrictionMask;  // a set bit forbids: see ItemRestrictionFlags (0xFFFE on every accessory)
} AccessoryRecord;

// Per-character record of KERNEL.BIN section 3 (battle and growth data).
typedef struct {
    u8 curve[9]; // growth curve ids: str, vit, mag, spr, dex, lck, hp, mp, exp
    u8 unused0;
    s8 startLevelBias; // half of it is added to the average level of the others; odd: the field script sets the level
    u8 unused1;
    u8 limitCmdId[12];   // 3 per limit level; attack ids from LIMIT_START, 0xFF none
    u16 killsToLevel[2]; // kills that open limit levels 2 and 3, 0xFFFF none
    u16 limitUses[3][2]; // by limit level: uses that teach the next limits, 0xFFFF none
    s32 hpDivisor[4];    // by limit level
} KernelCharRecord;

typedef struct {
    u32 materiaId : 8;
    u32 ap : 24;
} Materia;

enum MateriaType {
    MATERIA_TYPE_STAT = 0,
    MATERIA_TYPE_FIELD = 1,
    MATERIA_TYPE_COMMAND_REPLACE = 2,
    MATERIA_TYPE_W_COMMAND = 3,
    MATERIA_TYPE_MEGA_ALL = 4,
    MATERIA_TYPE_SUPPORT = 5,
    MATERIA_TYPE_COMMAND = 6,
    MATERIA_TYPE_ENEMY_SKILL = 7,
    MATERIA_TYPE_MASTER_COMMAND = 8,
    MATERIA_TYPE_MAGIC = 9,
    MATERIA_TYPE_MASTER_MAGIC = 10,
    MATERIA_TYPE_SUMMON = 11,
    MATERIA_TYPE_MASTER_SUMMON = 12,
};

typedef enum {
    MATERIA_SUPPORT_ALL = 0x51,
    MATERIA_SUPPORT_COUNTER = 0x54,
    MATERIA_SUPPORT_MAGIC_COUNTER = 0x55,
    MATERIA_SUPPORT_SNEAK_ATTACK = 0x56,
    MATERIA_SUPPORT_FINAL_ATTACK = 0x57,
    MATERIA_SUPPORT_MP_TURBO = 0x58,
    MATERIA_SUPPORT_MP_ABSORB = 0x59,
    MATERIA_SUPPORT_HP_ABSORB = 0x5A,
    MATERIA_SUPPORT_ADDED_CUT = 0x5C,
    MATERIA_SUPPORT_STEAL = 0x5D,
    MATERIA_SUPPORT_ELEMENTAL = 0x5E,
    MATERIA_SUPPORT_ADDED_EFFECT = 0x5F,
    MATERIA_SUPPORT_QUADRA_MAGIC = 0x63,
} MateriaSupportAbility;

// Indexes of g_StatPercents; the first six are also the ones of g_StatBonuses
typedef enum {
    /* 0x00 */ STAT_STRENGTH,
    /* 0x01 */ STAT_VITALITY,
    /* 0x02 */ STAT_MAGIC,
    /* 0x03 */ STAT_SPIRIT,
    /* 0x04 */ STAT_DEXTERITY,
    /* 0x05 */ STAT_LUCK,
    /* 0x06 */ STAT_ATTACK,
    /* 0x07 */ STAT_DEFENCE,
    /* 0x08 */ STAT_HP,
    /* 0x09 */ STAT_MP,
    /* 0x0A */ STAT_EXP,
    /* 0x0B */ STAT_COVER,
    /* 0x0C */ NUM_STATS,
} StatIndex;

// In the equipment table, the two percentages follow the six point bonuses.
// STAT_HP and STAT_MP index a different table which also contains Attack and Defence.
#define NUM_PRIMARY_STATS (STAT_LUCK + 1)
#define EQUIP_EFFECT_NONE 0xFF
typedef struct {
    /* 0x00 */ s16 points[NUM_PRIMARY_STATS];
    /* 0x0C */ s16 hpPercent;
    /* 0x0E */ s16 mpPercent;
} MateriaEquipEffect; // size:0x10

enum {
    MATERIA_PANEL_HP = NUM_PRIMARY_STATS,
    MATERIA_PANEL_MP,
    NUM_MATERIA_PANEL_STATS,
};

// ActiveCharCommandMenu.materiaEffectFlags and MagicRecord.materiaEffectFlags
typedef enum {
    MATERIA_EFFECT_MP_ABSORB = 0x1,
    MATERIA_EFFECT_HP_ABSORB = 0x2,
    MATERIA_EFFECT_STEAL = 0x8,
    MATERIA_EFFECT_ADDED_CUT = 0x10,
    MATERIA_EFFECT_POWER = 0xE0, // MP Turbo: per step +10% power, and +10% MP cost
} BattleMateriaEffects;

typedef struct {
    /* 0x00 */ u16 levelUpApLimits[4];
    /* 0x08 */ u8 equipEffect; // index in g_EquipEffectTable or EQUIP_EFFECT_NONE
    /* 0x09 */ u8 statusEffects[3];
    /* 0x0C */ u8 elementIndex;
    /* 0x0D */ u8 materiaType;
    /* 0x0E */ u8 materiaAttributes[6];
} MateriaData; // size:0x14

// MAIN packs a trigger and an action kind into one byte. BATTLE scans the
// matching group of three, in the order of g_BattleAutoActionKindTable.
typedef enum {
    COUNTER_TRIGGER_FINAL_ATTACK,
    COUNTER_TRIGGER_SNEAK_ATTACK,
    COUNTER_TRIGGER_HIT,
} CounterTrigger;

typedef enum {
    COUNTER_KIND_MAGIC, // spells and summons share the attack table
    COUNTER_KIND_COMMAND,
    COUNTER_KIND_ATTACK,
    NUM_COUNTER_KINDS,
} CounterActionKind;

#define COUNTER_TYPE_BASE(trigger) ((trigger) * NUM_COUNTER_KINDS + 1)

typedef enum {
    COUNTER_NONE = 0,
    COUNTER_FINAL_ATTACK = COUNTER_TYPE_BASE(COUNTER_TRIGGER_FINAL_ATTACK),
    COUNTER_SNEAK_ATTACK = COUNTER_TYPE_BASE(COUNTER_TRIGGER_SNEAK_ATTACK),
    COUNTER_MAGIC = COUNTER_TYPE_BASE(COUNTER_TRIGGER_HIT) + COUNTER_KIND_MAGIC,
    COUNTER_COMMAND = COUNTER_TYPE_BASE(COUNTER_TRIGGER_HIT) + COUNTER_KIND_COMMAND,
    COUNTER_ATTACK = COUNTER_TYPE_BASE(COUNTER_TRIGGER_HIT) + COUNTER_KIND_ATTACK,
} CounterType;

// Master materia defer the choice of action to g_BattleRndMasterJmpTbl.
#define COUNTER_ANY_COMMAND 0xFD
#define COUNTER_ANY_MAGIC 0xFE
#define COUNTER_ANY_SUMMON 0xFF

typedef struct {
    /* 0x00 */ u8 counterType;  // CounterType, plus the linked kind for Final Attack and Sneak Attack
    /* 0x01 */ u8 actionId;     // command or attack id, or COUNTER_ANY_*
    /* 0x02 */ u8 chanceOrUses; // remaining uses for Final Attack, percent for all others
} ActiveCharEnabledCounter;     // size:0x3

typedef struct {
    /* 0x00 */ u8 id;
    /* 0x01 */ u8 initialCursorAction;
    /* 0x02 */ u8 targetFlags;
    /* 0x03 */ u8 menuOptionFlags;
    /* 0x04 */ u8 allCount;
    /* 0x05 */ u8 materiaEffectFlags;
} ActiveCharCommandMenu; // size:0x6

// The character's three limit techniques: their ids, the learned-limit filter
// applied by BattleInitLimits, and the 0x1C-byte record behind each one.
typedef struct {
    u8 limitId[3];
    u8 targetFlags[3];
    u8 activeLimits;
    u8 reserved;
    AttackData limitData[3];
} BattleLimitData;

// ActiveCharacterData.characterFlags bits.
// https://ff7-mods.github.io/ff7-flat-wiki/FF7/Battle/Battle_Mechanics.html
typedef enum {
    CHARFLAG_UNDERWATER = 0x01,
    CHARFLAG_LONG_RANGE = 0x04, // clears TARGET_SHORT_RANGE on the character's attacks
    CHARFLAG_HP_MP_SWAP = 0x08, // HP<->MP materia: swaps the HP and MP caps
} CharacterFlags;

// Field names and offsets per the "Active Character Data" table in
// https://ff7-mods.github.io/ff7-flat-wiki/FF7/Battle/Battle_Mechanics.html
typedef struct {
    /* 0x000 */ u8 expRate;     // in 1/16, 0 = unchanged
    /* 0x001 */ u8 coverChance; // percent
    /* 0x002 */ u8 strength;
    /* 0x003 */ u8 vitality;
    /* 0x004 */ u8 magic;
    /* 0x005 */ u8 spirit;
    /* 0x006 */ u8 dexterity;
    /* 0x007 */ u8 luck;
    /* 0x008 */ u16 physAttack;
    /* 0x00A */ u16 physDefence;
    /* 0x00C */ u16 magAttack;
    /* 0x00E */ u16 magDefence;
    /* 0x010 */ s16 hp;
    /* 0x012 */ s16 maxHp;
    /* 0x014 */ s16 mp;
    /* 0x016 */ s16 maxMp;
    /* 0x018 */ u16 atbGauge;   // seeded from BattleWork.turn[].atbGauge
    /* 0x01A */ u16 limitGauge; // limitBar << 8
    /* 0x01C */ u16 barrierGauge;
    /* 0x01E */ u16 mBarrierGauge;
    /* 0x020 */ s8 limitLevel; // 1-based, unlike BattlePartyWork.limitLevel
    /* 0x021 */ u8 commandColumns;
    /* 0x022 */ s8 reserved;
    /* 0x023 */ u8 characterFlags;
    /* 0x024 */ ActiveCharEnabledCounter enabledCounters[8];
    /* 0x03C */ u16 physicalAttackElements;
    /* 0x03E */ u16 halvedElements;
    /* 0x040 */ u16 nullifiedElements;
    /* 0x042 */ u16 absorbedElements;
    /* 0x044 */ u32 physicalAttackStatuses;
    /* 0x048 */ u32 immuneStatuses;
    /* 0x04C */ ActiveCharCommandMenu commandMenu[NUM_BATTLE_COMMANDS];
    /* 0x0AC */ BattleLimitData limits;
    /* 0x108 */ MagicRecord enabledMagic[NUM_MAGICS_ALL];
    /* 0x408 */ WeaponRecord weapon;
    /* 0x434 */ s16 pad0;
    /* 0x436 */ u8 pad1;
    /* 0x437 */ u8 encounterDownRate;
    /* 0x438 */ s16 pad2;
    /* 0x43A */ s16 pad3;
    // added to the rates of the party by SysCalcTotalLureGilPreempVal
    /* 0x43C */ u8 gilBonus;
    /* 0x43D */ u8 encounterUpRate;
    /* 0x43E */ u8 chocoboChance;
    /* 0x43F */ u8 preemptiveChance;
} ActiveCharacterData; // size:0x440

// What the menu shows about a materia, filled by SysParseMateriaEquip
typedef struct {
    /* 0x00 */ u8 stars;
    /* 0x01 */ u8 maxStars;
    /* 0x02 */ u8 pad0[2];
    /* 0x04 */ s32 apToNextStar;
    /* 0x08 */ u16 pad1;
    /* 0x0A */ s16 statBonus[NUM_MATERIA_PANEL_STATS]; // six points, then HP and MP percentages
    /* 0x1A */ MateriaInfoAttribute attributes[5];
} MateriaInfo; // size:0x24

typedef enum {
    CAMRAIL_NONE = 0,
    CAMRAIL_TL_BR = 1,
    CAMRAIL_BL_TR = 2,
} FieldCameraRailModes;

typedef struct {
    s16 left;
    s16 top;
    s16 right;
    s16 bottom;
} FieldCameraRange;

typedef struct {
    LinePos pos;
    DVECTOR destFieldPos;
    s16 pcPosI;
    u16 fieldMapId;
    u8 pcDirection;
    u8 pad[3];
} FieldGateway;

typedef struct {
    LinePos pos;
    u8 backgroundGroupId;
    u8 backgroundFrameId;
    u8 behaviour;
    u8 soundId; // Index into the trigger sound table.
} FieldBgTrigger;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 type;
} FieldArrow;

typedef struct {
    char name[9];
    u8 controlDirection;
    s16 viewOffset;
    FieldCameraRange cameraRange;
    u8 cameraRailMode; // FieldCameraRailModes
    u8 pad0[3];
    s16 layer2AnimWidth;
    s16 layer2AnimHeight;
    s16 layer3AnimWidth;
    s16 layer3AnimHeight;
    s16 layer2ScrollPhaseX;
    s16 layer2ScrollPhaseY;
    s16 layer3ScrollPhaseX;
    s16 layer3ScrollPhaseY;
    s16 layer2ParallaxFactorX;
    s16 layer2ParallaxFactorY;
    s16 layer3ParallaxFactorX;
    s16 layer3ParallaxFactorY;
    u8 pad1[8];
    FieldGateway gateways[12];
    FieldBgTrigger triggers[12];
    u8 showArrow[12];
    FieldArrow arrows[12];
} FieldTriggers;

typedef struct {
    LinePos pos;
    u8 isActive;
    u8 entityId;
    u8 touch;
    u8 across;
    u8 requestPushScript;
    u8 requestTalkScript;
    u8 touchOn;
    u8 touchOff;
    u8 proximityAngle; // direction from the player to the nearest point of the line
    u8 isOnLine;       // the player is near the line and moves towards it
    u8 slipDisabled;
    u8 pad;
} FieldLine;

typedef struct {
    s16 kawaiState; // KAWAI_IDLE, KAWAI_REQUESTED or KAWAI_FINISHED
    u16 kawaiOp0;   // only cleared
    u8* kawaiParams;
    u8 blinkOff;
    u8 blinkTimer; // frames to the next blink
    u8 KawaiB;     // not used, like KawaiC
    u8 KawaiC;
    s32 posX;
    s32 posY;
    s32 posZ;
    s32 moveStartX;
    s32 moveStartY;
    s32 moveStartZ;
    s8 pad24[8];
    s32 jumpSpeed; // vertical speed at the start of the jump
    s16 moveSteps;
    s16 moveStep;
    u8 pad34;
    u8 moveDirAdd;
    u8 moveDir;
    u8 dirLock;
    u8 dir;
    u8 turnSteps;
    u8 turnStep;
    u8 turnType;
    s16 turnStart;
    s16 turnEnd;
    s16 offsetX;
    s16 offsetStartX;
    s16 offsetEndX;
    s16 offsetY;
    s16 offsetStartY;
    s16 offsetEndY;
    s16 offsetZ;
    s16 offsetStartZ;
    s16 offsetEndZ;
    u16 offsetSteps;
    u16 offsetStep;
    u8 offsetType;
    u8 entityId; // 0x57 - entity model is attached to
    u8 requestPushScript;
    u8 solidOff;
    u8 requestTalkScript;
    u8 talkOff;
    u8 visible;
    u8 scriptedMoveMode; // 0x5D - enum ScriptedMoveMode
    u8 activeAnimId;
    s8 pad;
    s16 animSpeed;
    s16 animCurrentFrame;
    s16 animLastFrame;
    u16 charId;    // 0x66 - operand of CHAR, never read
    s16 actionArg; // walking: radius of the target; on a ladder: 1 = the keys are exchanged
    s16 actionState;
    u16 solidRange;
    u16 talkRange;
    u16 moveSpeed; // 256 = 1 unit per frame
    u16 posI;      // triangle of the walkmesh, like MoveEndI
    u16 moveEndI;
    u16 Pad76;
    s32 moveEndX;
    s32 moveEndY;
    s32 moveEndZ;
} FieldEntity;

typedef struct {
    u8 textureFaceId;   // texture face/palette id
    u8 boneCount;       // number of bones
    u8 partCount;       // number of model parts
    u8 animationCount;  // number of animations
    u8 modelEntryIndex; // index into FieldModelData->models
    u8 used;            // an entity of the map owns the model; only then it is loaded
    u8 globalModelLoaded;
    s8 globalModelId; // BCX/global model lookup id
} FieldModelLoaderData;

// Start of the model file; the models follow
typedef struct {
    u8 pad[2];
    u16 modelCount;
} FieldModelLoaderHeader;

typedef struct {
    s16 length;
    s8 parentIndex;
    s8 hasPart;
} FieldModelBone;

typedef struct {
    u16 frameCount;
    u8 boneCount;
    u8 translationCount;
    u8 staticTranslationCount;
    u8 rotationCount;
    u16 translationOffset;
    u16 staticTranslationsOffset;
    u16 rotationOffset;
    u32 data; // for PART_DATA
} FieldModelAnimation;

typedef struct {
    u8 visible;
    u8 boneIndex;
    u8 vertexCount;
    u8 texCoordCount;
    u8 polyGT4Count;
    u8 polyGT3Count;
    u8 polyFT4Count;
    u8 polyFT3Count;
    u8 polyF3Count;
    u8 polyF4Count;
    u8 polyG3Count;
    u8 polyG4Count;
    u8 textureCount;
    u8 texturedPolygonCount;
    u16 polygonsOffset;
    u16 texCoordsOffset;
    u16 texturesOffset;
    u16 textureFlagsOffset;
    u16 packetBufferSize;
    u32 data;    // for PART_DATA
    u32 packets; // for PART_PACKETS
} FieldModelPart;
// The size of the packets for one picture. packetBufferSize of the file counts the shorter packets of the PS1.
#define PART_PACKET_SIZE(part)                                                                                         \
    ((part)->polyGT4Count * sizeof(POLY_GT4) + (part)->polyGT3Count * sizeof(POLY_GT3) +                               \
     (part)->polyFT4Count * sizeof(POLY_FT4) + (part)->polyFT3Count * sizeof(POLY_FT3) +                               \
     (part)->polyF3Count * sizeof(POLY_F3) + (part)->polyF4Count * sizeof(POLY_F4) +                                   \
     (part)->polyG3Count * sizeof(POLY_G3) + (part)->polyG4Count * sizeof(POLY_G4))
#define PART_PACKETS(part) ((u8*)HostPtr((part)->packets))

typedef struct {
    u8 visible;
    s8 kawaiType; // KAWAI second byte
    u8 boneCount;
    u8 partCount;
    u8 animationCount;
    u8 rotationX;
    u8 rotationY;
    u8 rotationZ;
    s32 translationX;
    s32 translationY;
    s32 translationZ;
    u8 globalModelId;
    u8 textureFaceId;
    s16 scale;
    u16 partsOffset;
    u16 animationOffset;
    u32 modelData;    // for MODEL_DATA
    u32 partMatrices; // for MODEL_MATRICES
} FieldModel;
// The records of a model come from the disc with its pointers, which are words for HostPtr.
#define MODEL_DATA(model) ((u8*)HostPtr((model)->modelData))
#define MODEL_MATRICES(model) ((MATRIX*)HostPtr((model)->partMatrices))
#define PART_DATA(part) ((u8*)HostPtr((part)->data)) // of a part or an animation

typedef struct {
    u8 modelCount;
    u8 reserved0;       // (initialized to 0)
    u16 reserved1;      // (initialized to 0)
    u32 models;         // for MODEL_LIST, per-model-file records
    u32 reserved2;      // (initialized to 0)
} FieldModelData;

#define GET_ANIMATIONS(model) ((FieldModelAnimation*)(MODEL_DATA(model) + (model)->animationOffset))

// The start of a file with models of this engine
typedef struct {
    u8 count;
    u32 models; // for MODEL_LIST
} FieldModelFile;
#define MODEL_LIST(file) ((FieldModel*)HostPtr((file)->models))

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 normalIndex;
} FieldModelColor;

typedef struct {
    u8 vertexIndices[4];
    FieldModelColor colors[4];
    u8 texCoordIndices[4];
} FieldModelPolyGT4;

typedef struct {
    u8 vertexIndices[3];
    u8 pad0;
    FieldModelColor colors[3];
    u8 texCoordIndices[3];
    u8 pad1;
} FieldModelPolyGT3;

typedef struct {
    u8 vertexIndices[4];
    FieldModelColor color;
    u8 texCoordIndices[4];
} FieldModelPolyFT4;

typedef struct {
    u8 vertexIndices[3];
    u8 pad0;
    FieldModelColor color;
    u8 texCoordIndices[3];
    u8 pad1;
} FieldModelPolyFT3;

typedef struct {
    u8 vertexIndices[3];
    u8 pad;
    FieldModelColor color;
} FieldModelPolyF3;

typedef struct {
    u8 vertexIndices[4];
    FieldModelColor color;
} FieldModelPolyF4;

typedef struct {
    u8 vertexIndices[3];
    u8 pad;
    FieldModelColor colors[3];
} FieldModelPolyG3;

typedef struct {
    u8 vertexIndices[4];
    FieldModelColor colors[4];
} FieldModelPolyG4;

typedef struct {
    s16 normal[3];
    s16 distance;
    s16 unitNormal[3];
    s16 anchor[3];
    s16 rotation[3][3];
} KawaiClipPlane;

typedef struct {
    s32 screen;
    u32 depth;
    SVECTOR position;
} KawaiClippedVertex;

typedef struct {
    DR_MODE mode;
    TILE tile[2];
    s32 pad;
} FadePrims;

typedef struct {
    u8 enabled;
    u8 segmentActive;
    u8 rngId;
    s8 currentOffset;
    s16 amplitude;
    s16 start;
    s16 target;
    s16 numStepsPerSegment;
    s16 currentStep;
} FieldShakeData;

typedef struct {
    u8 renderBuffer;
    // enum FieldEventCmd.
    u8 eventCmd;
    // Used by some event commands to carry extra info, ie. shop id
    // for shop menu, char id for name entry screen.
    s16 eventCmdParam;
    // Stores player position when exiting field or jumping between field maps.
    s16 pcPosX;
    s16 pcPosY;
    s16 pcPosZ; // Unused.
    // Set by SCR2D, SCR2DC and SCR2DL: target coordinates of the camera scroll.
    s16 cameraScrollTargetX;
    s16 cameraScrollTargetY;
    s16 cameraScrollTargetZ; // Unused.
    // Scale of current field map. Affects 3D model sizes, movement speed, and
    // collision and interaction radius.
    s16 currentFieldScale;
    // viewOffset* are set by VWOFT opcode which applies viewOffset to
    // Z axis of the player, or of the entity the camera scrolls to.
    u8 viewOffsetNumSteps;
    u8 viewOffsetCurrentStep;
    u8 viewOffsetMode; // enum OffsetMode.
    u8 pad0;
    u16 viewOffset;
    s16 viewOffsetStart;
    s16 viewOffsetTarget;
    u8 pad1;
    u8 cameraScrollMode; // enum ScrollMode.
    u8 cameraScrollTargetId;
    u8 cameraScrollState; // enum ScrollState.
    u16 cameraScrollNumSteps;
    // Following two variables are set when exiting from field to mini games,
    // world map, or another field map.
    u16 pcPosI;        // Walk mesh triangle id player is inside of.
    s16 pcDirection;   // Direction player is facing.
    s16 eventCmdState; // enum EventCmdState.
    s16 modelCount;
    s16 pcModelId;
    s16 idleAnimId;
    s16 walkAnimId;
    s16 runAnimId;
    u8 characterLock;
    u8 suspendWalkAndAnim;
    u8 menuDisabled; // Set by MENU2.
    u8 reserved0;
    u8 mapJumpDisabled; // Set by MPJPO. Disables gateways to other maps.
    u8 scrloSet;        // Set by SCRLO, never read.
    // Set by MPDSP in field map junbin5. Also set to 1 if
    // fadeType == FFT_INSTANT_BLACK. Only the dialogs are drawn.
    u8 mapDisplayDisabled;
    // Set by MVCAM. Static field map camera is used instead of dynamic movie
    // camera.
    u8 movieCamDisabled;
    // Set by BGMOVIE. The background follows the player during a movie too.
    // Increases movement speed by half.
    u8 backgroundMovieEnabled;
    // Set by BTLON to disable or enable random encounters.
    u8 battlesDisabled;
    // Set by BTLTB.
    // Each field map has two sets of encounters BTLTB can switch between.
    u8 encounterTableId;
    // Set by BTLMD and BTMD2.
    u8 defeatAllowed;     // the game goes on after a lost battle
    u16 battleParamsMode; // for g_BattleParams.mode
    u16 reserved1;
    u8 pad2;
    u8 pad3;
    u8* nextBattleMusic;
    u8* nextFieldMusic;
    // Set by FADE or NFADE to start fades.
    volatile s16 fadeType;   // enum FieldFadeType.
    volatile s16 fadeAdjust; // level of the fade; for NFADE the steps done
    volatile s16 fadeSpeed;  // step of the level; for NFADE the number of steps
    s16 fadeRed;
    s16 fadeGreen;
    s16 fadeBlue;
    u16 nFadeRedStart;
    u16 nFadeGreenStart;
    u16 nFadeBlueStart;
    s16 nFadeRedTarget;
    s16 nFadeGreenTarget;
    s16 nFadeBlueTarget;
    u16 prevFieldId;
    u8 pad4;
    u8 pad5;
    // Raw states ignore custom key mapping set by player.
    s32 activeKeysRaw;     // Currently active keys.
    s32 activeKeysPrevRaw; // activeKeysRaw from last frame.
    s32 pressedKeysRaw;    // Was inactive last frame.
    s32 releasedKeysRaw;   // Was active last frame.
    s32 activeKeys;
    s32 activeKeysPrev;
    s32 pressedKeys;
    s32 releasedKeys;
    s16 currentMovieFrame;
    // Set by SHAKE to enable a randomized camera shake effect.
    FieldShakeData shakeX;
    FieldShakeData shakeY;
    // Set by BGSCR. The layers move on their own, in 1/16 pixels per frame.
    u16 layer2ScrollXSpeed;
    u16 layer2ScrollYSpeed;
    u16 layer3ScrollXSpeed;
    u16 layer3ScrollYSpeed;
    // Can be overridden by BGDPH.
    u16 layer3Depth; // Default: 1.
    u16 layer2Depth; // Default: 4095.
    // One bit for each walk mesh triangle that can't be entered. Set by IDLCK.
    u8 blockedAccesses[64];
    // A bit for each state of a background group that is shown. Set by BGON, BGOFF, BGCLR, BGROL, BGROL2 and the
    // triggers of the map.
    u8 backgroundGroupStates[64];
    u16 pad6; // Necessary with 4 byte alignment?
} FieldState;

typedef struct {
    u8 eventDataVersion;
    u8 eventVersion;
    u8 numEntities;
    u8 numModels;
    u16 stringOffset; // Offset to strings
    u16 numExtras;    // Akao and tutorials
    u16 scale;
    u16 pad[3];
    char author[8];
    char name[8];
    /*
    char entityNames[numEntities][8];
    u32 extras[numExtras]; // Offsets to akao/tutorial blocks
    u16 entityScripts[numEntities][32]; // Offsets to entity scripts
    */
} FieldScriptHeader; // size:Varies

typedef struct {
    MATRIX lookAt;
    DVECTOR offset;
    s16 zoom;
    u16 rgb24; // movies: the picture is 24 bit
} FieldCamera;

FieldCamera* g_MovieCamera;

// Frame header of a streamed movie, laid out like libcd's StHEADER.
typedef struct {
    u16 id;
    u16 type;
    u16 secCount;
    u16 nSectors;
    u32 frameCount;
    u32 frameSize;
    u16 width;
    u16 height;
    u32 dummy1;
    u32 dummy2;
} MovieFrameHeader;

typedef struct {
    u16 sceneId;
    u16 mode;
} BattleParams;

typedef struct WindowData {
    u8* text;
    s16 x;
    s16 y;
    s16 width;
    s16 height;
    s16 currentWidth;
    s16 currentHeight;
    s16 textScrollY;
    s16 stringLength;
    s16 stringByteLength;
    s16 currentRow;
    u8 isFull;
    u8 style; // enum WindowStyle
    u8 pointerEnabled;
    u8 numDisplayType; // enum WindowNumDispType
    u8 numDisplayMode;
    u8 numDisplayLength;
    s16 pad;
    s32 numDisplayValue;
    s16 pointerX;
    s16 pointerY;
    s16 numDisplayX;
    s16 numDisplayY;
    s16 state; // enum WindowState
    u16 flags;
} WindowData;

typedef struct {
    u16 opcode;
    u16 pad;
    uintptr_t params[8];
} AkaoCmd;

extern u8* g_SpriteFrameHeader;
extern u8* g_SpriteFrameParts;
extern u16 g_Pad0Keys;
extern u16 g_Pad0KeysPressed;
extern u16 g_Pad0KeysRepeat;

// Map between battle character IDs and index into character record array.
// Battle characters have IDs 0-10. 9 and 10 are young Cloud and Sephiroth from
// flashback sequence and they use same character records as Cait Sith and
// Vincent.
extern s32 g_BattleCharIdToCharId[14];
extern u8 g_MenuColors[NUM_MENU_COLOR]; // 4 corners x RGB
extern FieldModelData* g_FieldModelData;
extern volatile u8 g_BattlePaused;
// Set while time stands still: during a transfer from or to the memory card, when
// the savemap must not be touched, and while the player has paused a battle.
extern volatile u8 g_SavemapBusy;
extern s32 g_MemcardInitialized;
extern u8 g_MenuDrawModePerString;
u8 g_GilRate;
u8 g_EncounterRate; // Enemy Lure/Away Modifier
u8 g_ChocoboRate;
// Chance of a preemptive attack; the top bit, of a mastered Pre-Emptive, halves the odds of the bad encounters
u8 g_PreemptiveRate;
#define PREEMPTIVE_MASTERED_FLAG 0x80
#define PREEMPTIVE_CHANCE(x) ((x) & 0x7F)
#define PREEMPTIVE_MASTERED(x) (((x) & PREEMPTIVE_MASTERED_FLAG) != 0)
s32 g_BattleSceneID;
Gpu g_PolyPtr;
#ifdef RETAIL_JP_INT
u32 g_SaveFileMask;
#else
u16 g_SaveFileMask;
#endif
extern s32 g_MenuRenderBufferIndex;
extern s32 g_BattleLoadFlags;
extern OT_TYPE* g_CurrentOT;
extern struct BattleCurrentAction* g_CurrentAction;
DRAWENV g_MenuDrawEnvs[2];
u8 g_FieldMusicLock; // set by the opcode MULCK: the other music opcodes do not reach the sound engine
u8 g_DebugStepRequest;
u8 g_MovieLock;
u8 g_EntityToLine[MAX_ENTITIES];
BattleParams g_BattleParams;
u16 g_FieldWaitCounter[MAX_ENTITIES];                          // Used by WAIT opcode to pause script
u16 g_SavedFieldScriptPC[MAX_ENTITIES][NUM_SCRIPT_PRIORITIES]; // Program counters of paused scripts
u8 g_FieldScriptSyncWaitEntity[MAX_ENTITIES][NUM_SCRIPT_PRIORITIES];
u8 g_FieldDebugCurPage;
u8 g_DebugActorFlags;
u8 g_WindowCount;
u8 g_BattleLock;
u8 g_PartyUpdatedByFieldScript;
u8 g_CurrentEntity; // entity owning the currently executing script
MateriaData g_MateriaData[100];

u8* g_FontWidths;
BattleCommandData g_BattleCommandTable[32];
AttackData g_AttackTable[128];
ItemRecord g_ItemTable[128];            // by item id
FieldEntity g_FieldEntity[16];
u8 g_FieldModelAnimStatus[16]; // enum ModelAnimationStatus, by field model id
u32 g_PartyPortraitClut[384];
MovieFrameHeader* g_MovieFrameHeader;
volatile s16 g_RenderBufferIndex; // buffer index, also updated by the VSync callback
u8 g_FieldMapVars[256];           // map-local memory bank for field scripts
_Alignas(16) s8 g_MenuPolyBuffers[2][HOST_PACKETS(MENU_POLY_BUFFER_SIZE)];
OT_TYPE g_FadeOT[2];
u8* g_FieldText;
FieldLine g_FieldLines[32];
DRAWENV g_DrawEnvs[2];
DISPENV g_DispEnvs[2];
u8 g_EntityToModel[NUM_BYTE_IDS]; // entity id -> model id (0xFF: none), also for NO_ENTITY
s8 g_FieldDebugMenuCursor;        // only written, like g_FieldDebugRowCount
DRAWENV* g_CurrentDrawEnv;
DISPENV* g_CurrentDispEnv;
s8 g_FieldDebugRowCount;
u8 g_FieldEventReinit;                   // reset the windows and debug pages at the next field event update
u8 g_CharacterLock;                      // mirror of the UC opcode's control-lock flag
u8 g_EntitySplitJoinState[NUM_BYTE_IDS]; // states for SPLIT and JOIN opcodes
s16 g_FieldModelDefaultAnimSpeed[16];    // per-model speed of the default animation (DFANM)
u16 g_FieldScriptPC[MAX_ENTITIES]; // program counters for active entity scripts
u8 g_FieldModelAnimId[16];         // per-model default animation id (DFANM)
u8 g_WindowToEntity[4];
WindowData g_WindowData[4];

u8 g_FieldScriptSyncState[MAX_ENTITIES][NUM_SCRIPT_PRIORITIES]; // sync states of entity scripts per
                                                                       // priority level
FieldModelLoaderData* g_FieldModelLoaderData;
s16 g_VSyncFlag; // only written
FieldModelLoaderHeader* g_FieldModelLoaderHeader;
s16 g_FieldLineCount;
u16 g_FieldPaletteBuffer[64][16];
s8 g_FieldDebugErrorShown; // only written
volatile s16 g_VSyncRenderMode;
s16 g_PlayerModelId;
s16 g_FieldPreloadState;
volatile s16 g_PrevGameState;
u8 g_FieldDebugRunMode;
AkaoCmd g_AkaoCmd;
s32 g_MemcardEvents[8];
u8 g_FieldCurrentOpcode;
s16 g_FieldCurrentMap;
s32 g_DebugStepCount;
FadePrims g_FadePrims[2];
MenuTable g_PartyMenuTables[3];
u8 g_FieldScriptPriority[MAX_ENTITIES]; // active scripts execution priority
FieldState g_FieldState;
u8 g_FieldStepOffset;
u8 g_CharIdToEntity[NUM_BYTE_IDS]; // the scripts also use characters 9 and 10
u8 g_FieldStepId;
FieldEntity* g_FieldEntityPtr; // loaded field models
volatile s16 g_GameState;
u8 g_FieldModelCount; // number of allocated field models
FieldScriptHeader* g_FieldScripts;
// The offsets in the file count bytes from its start
#define FIELD_SCRIPT_BYTES ((u8*)g_FieldScripts)
FieldState* g_FieldStatePtr; // points to g_FieldState
SaveWork Savemap;
u32 g_GteSinCos[4096]; // the sine and the cosine of every angle, from the library of the SDK in the executable
u8 g_DebugLevel; // field debug related
ResultsExp g_ResultsExp;
u32 g_ResultsLevelExp[4][12]; // levelExp of g_ResultsExp
u8 g_FieldDebugRedraw;
s16 g_FieldModelBaseAnimSpeed[16]; // per-model base animation speed
ActiveCharacterData g_ActiveCharacters[9];
u8 g_DebugCtrlPageOn;

// PSXSDK funcs
SVECTOR* ApplyMatrixSV(MATRIX* m, SVECTOR* v0, SVECTOR* v1);
MATRIX* RotMatrixYXZ(SVECTOR* r, MATRIX* m);
MATRIX* ScaleMatrix(MATRIX*, VECTOR*);
s32 SetGraphDebug(s32);

void SystemError(char c, long n);
void SysNextRndTablePos(void);
void SysShowEngineError(void);
u16 SysRandomTwoBytes(void);
u8* SysGetKernBattleTextById(s32 textId);
u8* SysGetKernBattleTextPtr(s32 textId);
const char* SysKernGetString(s32 type, s32 index, s32 blockOffset);
void SysSetEngineErrorCode(); // battle passes values the function ignores
u32 SysAddSubWithMaxMinBound(u32 value, u32 addend, u32 max, u32 isAdd);
void SysGiveApToEquippedMateria(s16 partySlot, u16 earnedAp);
void SysLoadYamadaFile(s32 fileNo, void* dst, void (*cb)(void));
void SystemCdWaitCallback(void (*cb)(void));
void SysGzipBinDecompress(GzHeader* src, u8* dst);
void SysLoadUncompressImg(u8* tim);
s32 SysGetHighestBitNumber(u32 mask);
s32 SysSelectRandomBit(u32 mask);
void SysGzipSetDataBlock(u8* bin);
u16 SysGzipGetType(void);
u32 SysGzipPackDecompressNextBlock(u8* dst);
void SysNop(void);
u32 InputReadPadsRaw(void);
u32 InputReadPads(void);
void SysMenuCreateDrawenvDispenv(DRAWENV* drawEnv, DISPENV* dispEnv);
s32 SysMenuGetMenuListState(void);
void SysMenuSetMenuListAnimation(s32 state, s32 menuId);
u8* GetCharacterName(s32 battleCharId);
void SysUpdateCatsBell(void);
void SysMenuSetCursorMovement(MenuTable* table, s32 column, s32 row, s32 numColumns, s32 numRowsPerPage, s32 colOffset,
                              s32 rowOffset, s32 numTotalColumns, s32 numTotalRows, s32 scrollAnimX, s32 scrollAnimY,
                              s32 wrapModeX, s32 wrapModeY, u16 scrolling);
void SysMenuHandleButtons(MenuTable* table);
void SysMenuSetPoly(void* prim);
void SysMenuSavePoly(void);
void SysMenuRestorePoly(void);
void SysMenuDrawAddWindow(void);
void SysMenuStoreFontPageVram(u32* image);
void SysMenuRestoreFontPageVram(u32* image);
void SysMenuStoreAvatarClutVram(u32* image);
void SysMenuRestoreAvatarClutVram(u32* image);
void SysMenuLoadPartyPortraits(void);
void SysMenuDebugMark(s32 color);
void SysMenuDrawDigitsWithoutLeadingZeroes(/* s32 x, s32 y, u32 value, s32 digits, s32 clutY */); // some pass a 6th
s32 SysGetSingleStringWidth(u8* str);
void SysMenuDrawString(s32 x, s32 y, const char* str, s32 color); // print FF7 string
s32 AkaoExec(void);
void AkaoPlaySoundEffect(u16 soundId);
void SysInitRndTablePos(s32 seed);
void SysInitPlayerStatFromEquip(s32 partyId);
void SysInitPlayerStatFromMateria(s32 slot);
void SysCalcTotalLureGilPreempVal(void);
s32 SysMenuGetMateriaColor(s32 materiaId);
void SysMenuSetDrawMode(/* s32 dfe, s32 dtd, s32 tpage, RECT* tw */);
void SysMovieAbortPlay(void);
s32 SysCdromGetOp(void);
void* SysMoviePlay(void* buffer, s32 movie);
void* SysCdromGetPackPointer(void* pack, s32 index);
void SysCdromSetLzsExtract(void* src, void* dst);
s32 SysCdromContinueLzsExtract(void);
s32 SysGetSpriteFrame(void* anim, s32 frame);
s32 SysMovieStartPlay(void);
void MENU_LoadTim(u32* addr, s32 px, s32 py, s32 cx, s32 cy);
void MENU_SetWindowColors(u8* menuColors);

int SysCdromStartSeek(int sectorNo, void (*cb)());
int SysCdromSetLocation(int sectorNo);
int SystemLoadFileBySector(int sectorNo, size_t size, u32* dst, void (*cb)());
int SysCdromStartLoadLzs(int sectorNo, size_t size, u32* dst, void (*cb)());
int SysCdromSeek(int sectorNo, void (*cb)());
int SysCdromLoadFile(int sectorNo, size_t size, u32* dst, void (*cb)());
int SysCdromLoadLzs(int sectorNo, size_t size, u32* dst, void (*cb)());
void SystemLzsDecompress(u8* src, u8* dst);
u32 SystemCdromReadChain(void);
s32 SysGetLimitCmdId(s32 charId, s32 limitIndex);
int SYS_GetDiskNo(void);

// from overlays
u16 MINI_Jet(void);

extern s32 g_EngineErrorCode; // engine error code, -1 = none; set by SysSetEngineErrorCode
extern s32 g_EngineErrorTimer;
s16 g_FieldPreloadedMapId;
WeaponRecord g_WeaponTable[128];       // by weapon id
AccessoryRecord g_AccessoryTable[32]; // by accessory id
ArmorRecord g_ArmorTable[32];         // by armor id
void SysMemCopy32(void* dst, const void* src, const s32 len);
void SysMenuSetOtag(OT_TYPE* otag);
u8 SysMenuIsWindowActive(void);
ActiveCharacterData* SysGetPartyPlayerStructureAddressByPartyId(s32 partyId);
void InputUpdateKeyStates(void);
s32 SysGetHoursFromSeconds(s32 seconds);
s32 SysGetMinutesFromSeconds(s32 seconds);
s32 BattleMenuVsyncUpdate(void);
u8 g_BattleModeFlags;
u16 g_EncounterDanger;
u8 g_EncounterTriggered;
u8 g_EncounterCheckTimer;
volatile s16 g_FieldMoviePlaying;
void SystemMenuAddHpByPartyId(s32 partySlot, s32 amount);
void SystemMenuAddMpByPartyId(s32 partySlot, s32 amount);
u16 SaveCalcChecksum(u16 len, u8* data);
extern MateriaInfo* g_MateriaInfo;
extern u8 g_MateriaInfoType; // MateriaInfoType
extern u16 g_Pad1Keys;
u8* GetPartySlotArmorMateriaSlots(s32 partySlot);
void SysAddMateriaReplacingLowest(s32 materia);

// What the battle has earned, for the results screen.
typedef struct {
    s32 exp;
    s32 ap;
    s32 gil;
    CharacterLevelData levels[NUM_PARTY];
    BattleItemReward items[4];
} BattleRewards;

BattleRewards g_BattleRewards;

// Growth curves are stored as a multiplier and an offset per curve (KernelCharRecord.curve) and level bracket.
typedef struct {
    u8 mul;
    s8 add;
} StatGrowth;

// One section of KERNEL.BIN, which is unpacked as a whole.
typedef struct {
    /* 0x000 */ KernelCharRecord characters[9]; // by character id
    /* 0x1F8 */ u8 growthRolls[3][12];          // what a level adds to the primary stats, HP and MP, by RollGrowthRank
    /* 0x21C */ StatGrowth growthCurves[64][8];
    /* 0x61C */ u16 partyAiScripts[1024];
    /* 0xE1C */ u8 randomTable[256];
    /* 0xF1C */ u8 scenePackStarts[64];
    /* 0xF5C */ u8 magicSortPlaces[56]; // group and position of each magic, for the menu order
} KernelBattleData;                     // size: 0xF94

KernelBattleData g_KernelBattleData;
#define g_CharacterTable g_KernelBattleData.characters
#define g_StatGrowthRolls g_KernelBattleData.growthRolls
#define g_StatGrowthCurves g_KernelBattleData.growthCurves
#define g_PartyAIScripts g_KernelBattleData.partyAiScripts
#define g_KernRndTable g_KernelBattleData.randomTable
#define g_BattleScenePackStarts g_KernelBattleData.scenePackStarts
#define g_MagicSortPlaces g_KernelBattleData.magicSortPlaces
_Static_assert(sizeof(KernelBattleData) == 0xF94, "the section of KERNEL.BIN");

s32 g_MovieFromMemory;
s32 g_MovieDrawBackground;
u8 g_BgFadeMode; // FieldFadeType of the fade run from the VSync callback, 0 = none

#endif
