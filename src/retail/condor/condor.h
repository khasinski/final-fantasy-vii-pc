#ifndef RETAIL_CONDOR_H
#define RETAIL_CONDOR_H

// Fort Condor. In this order: the map and the places of the units, the enums, the files in memory, the structures, the
// variables by subject, the functions by source file, and the inline functions that many sources share.

#include <game.h>
#include <libgte.h>
#include <libgpu.h>
#include <libetc.h>
#include <akao.h>

// Places are in pixels of the map, which is 512 wide and 1024 high. The fort is at the top and the enemies come from
// the bottom. The pos of a unit is from the upper left corner and its view from the middle of the map; the files, and
// the point for CondorInitUnit, count y from the bottom instead.
// Steps are in 1/256 of a pixel. An angle has 0x1000 for the whole circle: 0 is down, 0x400 left and 0x800 up.
// Times are in frames, 60 in a second and 50 in the PAL versions. The stepTimer of a fighter passes faster with
// g_CondorSpeedStep. Each time that it is over the unit takes a step, and its waitTimer and searchTimer count these
// steps.
#define CONDOR_MAP_HEIGHT 0x400
#define CONDOR_MIDDLE_X 0x100
#define CONDOR_MIDDLE_Y 0x200
#define CONDOR_SCREEN_MIDDLE_X 160 // the cursor stays here while the map moves
#define CONDOR_SCREEN_MIDDLE_Y 104
#define CONDOR_GEOM_X 160 // where the GTE puts the middle of what it projects
#define CONDOR_GEOM_Y 120
#define CONDOR_VIEW_X (CONDOR_MIDDLE_X - CONDOR_GEOM_X) // from there to the middle of the map
#define CONDOR_VIEW_Y (CONDOR_MIDDLE_Y - CONDOR_GEOM_Y)
#define CONDOR_OUTSIDE_X 0x400         // beside the map, for a mark that is not shown
#define CONDOR_FORT_Y 448              // an enemy that is up here is at the fort
#define CONDOR_PLACING_LINE_Y 672      // before the battle, soldiers can be placed above this line
#define CONDOR_FIRST_DEPLOY_LINE_Y 480 // and in the battle above one between these two
#define CONDOR_LAST_DEPLOY_LINE_Y 928

// Added to places on the ground, so that none of them is below 0 in a comparison.
#define CONDOR_NAV_BIAS 0x4000

// The triangles of the ground where the way into the fort is.
#define CONDOR_FORT_TRI 204
#define CONDOR_FORT_TRI_END 208

#define CONDOR_GAUGE_HEIGHT 96  // of g_CondorEnemyAdvance
#define CONDOR_GAUGE_WARNING 88 // from here on the warning flashes and sounds
#define CONDOR_LOWEST_COST 400  // with less money the player cannot hire anybody

#define CONDOR_STAGES 7
#define CONDOR_LAST_STAGE (CONDOR_STAGES - 1)

#define CONDOR_ALLIES 20
#define CONDOR_FIGHTERS 40 // the allies and then the enemies
// Behind them is what they throw, up to CONDOR_ARROW. The ring uses some of these places, from here on:
#define CONDOR_RING 52 // the first of the soldiers to choose from
#define CONDOR_RING_KINDS 11
#define CONDOR_RING_END (CONDOR_RING + CONDOR_RING_KINDS)
// Three enemies: with the soldier in front of the ring stand the one that it beats and the one that beats it.
#define CONDOR_RING_MARKS 64
#define CONDOR_LANDING_MARK 67 // where a shell comes down
#define CONDOR_PATH_MARK 68    // the way of a stone
#define CONDOR_ARROW 69        // over the current unit
#define CONDOR_UNITS 70

#define CONDOR_TILES_IN_ROW 21
#define CONDOR_TILE_ROWS 14
#define CONDOR_TILES (CONDOR_TILES_IN_ROW * CONDOR_TILE_ROWS)
#define CONDOR_POPUPS 16
#define CONDOR_EXPLOSIONS 8
#define CONDOR_MESH_TRIS 52
#define CONDOR_NAV_TRIS 512
#define CONDOR_PANEL_TILES 300 // of all the panels together

#define CONDOR_NO_TEXT -1      // for g_CondorUploadTextId
#define CONDOR_NO_UNIT 0xFF    // in the target, the opponent and the weapon of a unit
#define CONDOR_NEEDS_ROOM 0x80 // with the slot for CondorInitUnit, behind the fighters
#define CONDOR_SLOT_MASK 0x7F
#define CONDOR_NO_SLOT 0xFFFF // no place in g_CondorUnits is free
#define CONDOR_NO_POPUP 0xFF
#define CONDOR_NO_EXPLOSION 0xFF // in the step of a free place
#define CONDOR_ANIM_OVER 0xFF    // in the frameTimer
#define CONDOR_DEAD 0xFF         // in the deadTimer, until it is the turn of the unit to go away
#define CONDOR_POPUP_HEAL 0x8000 // in the timer of a popup, for a number that was added

// These translations have longer words in the pictures of the panels.
#if defined(RETAIL_PAL_DE) || defined(RETAIL_PAL_FR) || defined(RETAIL_PAL_ES) || defined(RETAIL_PAL_ES_REV1)
#define CONDOR_WIDE_TEXT
#endif

// The kinds of units. Attacker, beast, shooter, wyvern, defender and barbarian each beat the next one, and the
// barbarian beats the attacker. The names of 1 to 8, 12, 13 and 16 to 19 are in the pictures at CONDOR_NAMES.
enum CondorKind {
    CONDOR_FIGHTER = 1,
    CONDOR_ATTACKER = 2,
    CONDOR_DEFENDER = 3,
    CONDOR_SHOOTER = 4,
    CONDOR_STONER = 5,
    CONDOR_TRISTONER = 6,
    CONDOR_CATAPULT = 7,
    CONDOR_FIRE_CATAPULT = 8,
    CONDOR_NOT_FOR_HIRE = 9, // the ring refuses it, but never has it
    CONDOR_BOMB = 11,
    CONDOR_REPAIRER = 12,
    CONDOR_WORKER = 13, // sets bombs
    CONDOR_ENEMY = 16,  // from here on they are enemies
    CONDOR_COMMANDER = CONDOR_ENEMY,
    CONDOR_WYVERN = 17,
    CONDOR_BEAST = 18,
    CONDOR_BARBARIAN = 19, // throws too
    CONDOR_MISSILE = 24,
    CONDOR_POINTER = 26,
    CONDOR_AIM_MARK = 27
};

enum CondorAi {
    CONDOR_AI_NONE = 0,
    CONDOR_AI_FIGHT = 1,
    CONDOR_AI_SHOOT = 2, // a soldier that throws at what comes near
    CONDOR_AI_ROLL = 3,  // a machine
    CONDOR_AI_LOB = 4,   // another machine
    CONDOR_AI_REPAIR = 5,
    CONDOR_AI_WORK = 6,
    CONDOR_AI_ENEMY = 7
};

enum CondorUnitFlag {
    CONDOR_UNIT_USED = 1,
    CONDOR_UNIT_DUEL = 4,
    CONDOR_UNIT_ASIDE = 8, // it goes past another one
    CONDOR_UNIT_HURT = 0x10,
    CONDOR_UNIT_OFF_GROUND = 0x20, // it looks for a way along the edge
    CONDOR_UNIT_HEALED = 0x40
};

// The actionFlags of a unit. The first three are also the lights in its panel.
enum CondorActionFlag { CONDOR_MOVES = 1, CONDOR_FIGHTS = 2, CONDOR_HEALS = 4, CONDOR_HAS_THROWN = 0x80 };

enum CondorUnitState {
    CONDOR_STANDS = 0,
    CONDOR_WALKS = 1,
    CONDOR_SHOOTS = 2,
    CONDOR_CHASES = 3,
    CONDOR_WORKS = 4, // heals, or loads the machine again
    CONDOR_GOES_TO_HEAL = 5,
    CONDOR_SETS_BOMB = 10
};

enum CondorAnim {
    CONDOR_ANIM_STAND = 0,
    CONDOR_ANIM_WALK = 1,
    CONDOR_ANIM_ATTACK = 2,
    CONDOR_ANIM_HURT = 3,
    CONDOR_ANIM_LOAD = 5,
    CONDOR_ANIM_WORK = 6,
    CONDOR_ANIM_BLOW = 7 // the mark of a blow
};

// The lines of the menu of a unit; the numbers are also the places of their pictures.
enum CondorCommand {
    CONDOR_COMMAND_BOMB = 0,
    CONDOR_COMMAND_REMOVE = 2,
    CONDOR_COMMAND_MOVE = 3,
    CONDOR_COMMAND_TURN = 5,
    CONDOR_COMMAND_NONE = 7
};

// g_CondorOrderType, which follows from what is at the goal
enum CondorOrder { CONDOR_ORDER_ATTACK = 0, CONDOR_ORDER_HEAL = 2, CONDOR_ORDER_GO = 3, CONDOR_ORDER_STAY = 4 };

// How an enemy picks its target.
enum CondorTargeting {
    CONDOR_TARGET_CLOSEST = 1,
    CONDOR_TARGET_WEAKEST = 2, // the one that has lost the most points
    CONDOR_TARGET_PREY = 3,    // the kind that it beats
    CONDOR_TARGET_LAST_ONE = 4 // the closest; takes the path to the fort when no other enemy is on the map
};

// The shapes of what is thrown. A stone and an arrow have two frames, a shell has one.
enum CondorMissileFrame {
    CONDOR_FRAME_STONE = 0,
    CONDOR_FRAME_SHELL = 2,
    CONDOR_FRAME_FIRE_SHELL = 3,
    CONDOR_FRAME_ARROW = 4
};

// The steps of a blow, and what CondorDuel says about it.
enum CondorDuelStep {
    CONDOR_DUEL_NONE = 0,
    CONDOR_DUEL_START = 1,
    CONDOR_DUEL_BLOW = 2,
    CONDOR_DUEL_HIT = 3,
    CONDOR_DUEL_HURT = 4,
    CONDOR_DUEL_COUNT = 5
};
enum CondorDuelResult { CONDOR_DUEL_GOES_ON = 0, CONDOR_DUEL_SURVIVED = 1, CONDOR_DUEL_WON = 2 };

// What goes on in g_CondorSubMode.
enum CondorSubMode {
    CONDOR_MODE_BATTLE = 0,
    CONDOR_MODE_TO_UNIT = 2,   // the cursor goes to a unit
    CONDOR_MODE_FROM_GOAL = 3, // and back from the place of an order
    CONDOR_MODE_INTRO = 4,
    CONDOR_MODE_DUEL = 5,
    CONDOR_MODE_DUEL_BACK = 6, // the blow of the other one
    CONDOR_MODE_RING = 7,
    CONDOR_MODE_PLACE = 8,
    CONDOR_MODE_PAUSE = 9,
    CONDOR_MODE_CONFIRM = 10,
    CONDOR_MODE_DEFEAT = 11,
    CONDOR_MODE_VICTORY = 12,
    CONDOR_MODE_CURSOR = 13, // nothing sets it
    CONDOR_MODE_PICTURE = 14,
    CONDOR_MODE_CHOICE = 15,
    CONDOR_MODE_TURN = 16,
    CONDOR_MODE_NOTICE = 17
};

// What the pad moves, in g_CondorUiState.
enum CondorUi { CONDOR_UI_NONE = 0, CONDOR_UI_MAP = 1, CONDOR_UI_COMMANDS = 2, CONDOR_UI_GOAL = 3 };

// g_CondorBattleState
enum CondorBattle {
    CONDOR_BATTLE_GIVEN = 0, // with the soldiers of the file
    CONDOR_BATTLE_PLACING = 1,
    CONDOR_BATTLE_SAVED = 2 // with the soldiers that the player placed
};

// g_CondorOutcome
enum CondorOutcome { CONDOR_WON = 1, CONDOR_LOST = 2 };

// g_CondorResult, which ends what runs now
enum CondorResult {
    CONDOR_RESTART = 1,
    CONDOR_OTHER_HALF = 2, // nothing sets it: from placing to the battle or back
    CONDOR_START_BATTLE = 3,
    CONDOR_END_LOST = 4,
    CONDOR_END_WON = 5
};

// g_CondorNotice
enum CondorNotice { CONDOR_NOTICE_FIGHT = 1, CONDOR_NOTICE_ARRIVED = 4, CONDOR_NOTICE_BEATEN = 11 };

// The texts for the banner.
enum CondorText {
    CONDOR_TEXT_FIGHT = 0,
    CONDOR_TEXT_START = 1,
    CONDOR_TEXT_VICTORY = 2,
    CONDOR_TEXT_ARRIVED = 3,
    CONDOR_TEXT_DEFEAT = 7,
    CONDOR_TEXT_BEATEN = 10,
    CONDOR_TEXT_PLACING = 12,
    CONDOR_TEXT_CONFIRM = 13
};

// How an order or a choice between units went, in g_CondorOrderStatus.
enum CondorOrderStatus { CONDOR_ORDER_OPEN = 0, CONDOR_ORDER_CHOSEN = 1, CONDOR_ORDER_CANCELLED = 2 };

// The steps of a choice, in g_CondorPauseFlag.
enum CondorChoiceStep { CONDOR_CHOICE_SPREADS = 1, CONDOR_CHOICE_OPEN = 2, CONDOR_CHOICE_CLOSES = 3 };

// The light of the map, in g_CondorLight and g_CondorNextLight.
enum CondorLight {
    CONDOR_LIGHT_FULL = 1,
    CONDOR_LIGHT_MENU = 2, // the darkness behind a menu
    CONDOR_LIGHT_PAUSE = 3 // darker still
};

// The colors of the tiles for each of them. The light of a buffer changes by one step in each second frame, when it is
// the current one.
#define CONDOR_FULL_LIGHT 128
#define CONDOR_MENU_LIGHT 80
#define CONDOR_PAUSE_LIGHT 48
#define CONDOR_PICTURE_LIGHT 160 // of the help picture
#define CONDOR_LIGHT_STEP 16

#define CONDOR_MAP_WIDTH 0x200
#define CONDOR_SCREEN_WIDTH 320
#define CONDOR_SCREEN_HEIGHT 240
#define CONDOR_MAP_VRAM_X 0x140 // where the picture of the map is in the video memory
#define CONDOR_FX_VRAM_X 0x340
#define CONDOR_FRAMES_VRAM_X 0x380
#define CONDOR_PANELS_VRAM_X 0x3C0
#define CONDOR_UI_CLUT_Y 0xF0

// The lines of the video memory with the colors of the map. The copy is used while the first one changes.
#define CONDOR_MAP_CLUT_Y 0x1F0
#define CONDOR_MAP_CLUT_COPY_Y 0x1F8

// The commands to the sound driver for its four channels. Each plays one sound, and 0 stops it.
enum CondorSoundCommand {
    CONDOR_SOUND_CHANNEL1 = AKAO_PLAY_SLOT2,
    CONDOR_SOUND_CHANNEL2 = AKAO_PLAY_SLOT1,
    CONDOR_SOUND_CHANNEL3 = AKAO_PLAY_SLOT0,
    CONDOR_SOUND_CHANNEL4 = AKAO_PLAY_SLOT3
};

// The sounds of the battle.
enum CondorSound {
    CONDOR_SOUND_EXPLOSION = 0xF,
    CONDOR_SOUND_DEATH = 0x16,
    CONDOR_SOUND_WARNING = 0xDE,
    CONDOR_SOUND_HIT = 0xE1,
    CONDOR_SOUND_BLOW = 0xE2,
    CONDOR_SOUND_BARBARIAN = 0xE3,
    CONDOR_SOUND_ARROW = 0xE4,
    CONDOR_SOUND_THREE_STONES = 0xE6,
    CONDOR_SOUND_CATAPULT = 0xE7,
    CONDOR_SOUND_WYVERN = 0xE8,
    CONDOR_SOUND_STONE = 0xF3
};

// The sounds of the menus.
enum CondorMenuSound { CONDOR_SOUND_OK = 1, CONDOR_SOUND_NOTICE = 2, CONDOR_SOUND_REFUSED = 3, CONDOR_SOUND_BACK = 4 };

// Where a sound comes from, 0 for the left and 0x7F for the right; the second one is for a place on the map.
#define CONDOR_PAN_MIDDLE AKAO_PAN_CENTER
#define CONDOR_PAN(x) (((x) & 0x1FF) >> 2)

// For CondorDrawPanel: the panel stays where it was before.
#define CONDOR_STAY 0xFFFF

// The pictures on the screen, which are places in g_CondorPanels. Nothing draws 7, 25, 26, 45, 47 and 50; 8 is free.
enum CondorPanelId {
    CONDOR_PANEL_CURSOR = 1,
    CONDOR_PANEL_UNIT_NAME = 2,
    CONDOR_PANEL_UNIT_HP = 3,
    CONDOR_PANEL_UNIT_FRAME = 4,
    CONDOR_PANEL_FORBIDDEN = 5, // over the cursor where nobody can stand
    CONDOR_PANEL_MENU_ARROW = 6,
    CONDOR_PANEL_ORDER = 9, // what the unit will do at the goal
    CONDOR_PANEL_ORDER_SENT = 10,
    CONDOR_PANEL_COMMAND0 = 11,
    CONDOR_PANEL_COMMAND1 = 12,
    CONDOR_PANEL_COMMAND2 = 13,
    CONDOR_PANEL_COMMAND0_FRAME = 14,
    CONDOR_PANEL_COMMAND1_FRAME = 15,
    CONDOR_PANEL_COMMAND2_FRAME = 16,
    CONDOR_PANEL_BANNER_FRAME = 17, // these two show the funds while the ring is open
    CONDOR_PANEL_BANNER_TEXT = 18,
    CONDOR_PANEL_NOTICE_FRAME = 19,
    CONDOR_PANEL_NAME = 20, // of the unit in a notice, or of the kind in front of the ring
    CONDOR_PANEL_BTN_CIRCLE = 21,
    CONDOR_PANEL_LIGHT_MOVES = 22,
    CONDOR_PANEL_LIGHT_FIGHTS = 23,
    CONDOR_PANEL_LIGHT_HEALS = 24,
    CONDOR_PANEL_GAUGE = 27, // how far the enemy has got; 31 to 36 fill it
    CONDOR_PANEL_ALLY_COUNT = 28,
    CONDOR_PANEL_ENEMY_COUNT = 29,
    CONDOR_PANEL_WARNING = 30,
    CONDOR_PANEL_GAUGE_FOOT = 31,
    CONDOR_PANEL_GAUGE_PART0 = 32,
    CONDOR_PANEL_GAUGE_PART1 = 33,
    CONDOR_PANEL_GAUGE_PART2 = 34,
    CONDOR_PANEL_GAUGE_PART3 = 35,
    CONDOR_PANEL_GAUGE_TOP = 36,
    CONDOR_PANEL_INFO_FRAME0 = 37, // the upper and the lower half of the frame around the kind in front
    CONDOR_PANEL_INFO_FRAME1 = 38,
    CONDOR_PANEL_INFO_HP = 39,
    CONDOR_PANEL_INFO_ATTACK = 40,
    CONDOR_PANEL_INFO_RANGE = 41,
    CONDOR_PANEL_CONFIRM_YES = 42,
    CONDOR_PANEL_CONFIRM_NO = 43,
    CONDOR_PANEL_PAUSE = 44,
    CONDOR_PANEL_GOAL = 46, // the cursor that picks the goal
    CONDOR_PANEL_UNIT_DESC = 48,
    CONDOR_PANEL_CONFIRM_FRAME = 49,
    CONDOR_PANEL_BTN_CROSS = 51,
    CONDOR_PANEL_SPEED1 = 52, // four marks above each other for the speed of the battle
    CONDOR_PANEL_SPEED2 = 53,
    CONDOR_PANEL_SPEED3 = 54,
    CONDOR_PANEL_SPEED4 = 55,
    CONDOR_PANEL_SPEED_WORD_UP = 56, // the words above and below them
    CONDOR_PANEL_SPEED_WORD_DOWN = 57,
    CONDOR_PANEL_RING_HINT = 58, // moves in three pictures
    CONDOR_PANEL_POPUPS = 59     // one for each of the CONDOR_POPUPS
};

// The numbers of the files, which are places in g_CondorFiles.
enum CondorFileId {
    CONDOR_FILE_STAGE = 0,   // the camera, the ground and the shapes of the units
    CONDOR_FILE_MAP_TOP = 1, // the upper and the lower half of the map
    CONDOR_FILE_MAP_BOTTOM = 2,
    CONDOR_FILE_SCREEN = 3, // the sounds, and the pictures for the panels
    CONDOR_FILE_DATA = 4,
    CONDOR_FILE_HELP = 5
};

// Places of the files in memory.
#define CONDOR_SAVED_PICTURE PSX_RAM(0x80150000) // the part of the map that the help picture covers
#define CONDOR_HELP_PICTURE PSX_RAM(0x80168000)
#define CONDOR_FILE PSX_RAM(0x801B0000) // where files are unpacked first; in a battle the shapes of the units
#define CONDOR_CLUT 0x14       // the colors and the pixels in a picture
#define CONDOR_PIXELS 0x220
#define CONDOR_DATA PSX_RAM(0x80180000) // starts with the offsets of its parts
#define CONDOR_SOUNDS PSX_RAM(0x80188000)

// The pictures of the texts, in rows of 32 words.
typedef u32 CondorPicture[32];
typedef CondorPicture CondorTextPicture[16];
#define CONDOR_TEXT_FILE PSX_RAM(0x80190000) // each of these four has 0x40 bytes before the picture
#define CONDOR_DIGIT_FILE PSX_RAM(0x80198000)
#define CONDOR_MORE_TEXT_FILE PSX_RAM(0x801A0000)
#define CONDOR_UNIT_DESC_FILE PSX_RAM(0x801A8000)
#define CONDOR_TEXTS ((CondorTextPicture*)(CONDOR_TEXT_FILE + 0x40))
#define CONDOR_TEXT_YES_NO 14 // "Yes   No" confirmation prompt
#define CONDOR_NAMES ((CondorPicture*)(CONDOR_DIGIT_FILE + 0x1040))
#define CONDOR_DIGITS ((CondorPicture*)(CONDOR_DIGIT_FILE + 0x880))
#define CONDOR_UNIT_DESCS (CONDOR_UNIT_DESC_FILE + 0x40)
#define CONDOR_MORE_TEXTS ((CondorTextPicture*)(CONDOR_MORE_TEXT_FILE + 0x40)) // from number 16 on
#define CONDOR_BIG_DIGITS ((CondorPicture*)(CONDOR_DIGIT_FILE + 0x80))

// The pathPos of a unit: for an enemy its path and the next point on it, for a worker whether its bomb is set.
#define CONDOR_PATH_PLACE(path, point) ((path) << 8 | (point))
#define CONDOR_BOMB_IS_SET 0x80

// A soldier of either side, a machine, or something thrown.
typedef struct {
    /* 0x00 */ u16 flags; // 0 for a free place
    /* 0x02 */ u8 state;
    /* 0x03 */ u8 order; // never read
    /* 0x04 */ u8 actionFlags;
    /* 0x05 */ u8 deadTimer; // 0 while it lives
    /* 0x06 */ u16 type;     // a CondorKind, from CONDOR_ENEMY on an enemy
    /* 0x08 */ u16 slot;     // its place in g_CondorUnits
    /* 0x0A */ u16 navTri;
    /* 0x0C */ u16 spawnTime; // never read
    /* 0x0E */ u16 fallSpeed; // of something thrown; a soldier has its cost here
    /* 0x10 */ u8 hp;         // of something thrown: how long it still goes on
    /* 0x11 */ u8 maxHp;
    /* 0x12 */ u8 attack;
    /* 0x13 */ u8 aiType;
    /* 0x14 */ u8 range; // how far it throws, in pixels
    /* 0x15 */ u8 pad15;
    /* 0x16 */ u8 sight;    // in 16 pixels; soldiers can be placed that far in front of it
    /* 0x17 */ u8 unused17; // from its kind, never read
    /* 0x18 */ u16 stepTimer;
    /* 0x1A */ u16 stepReload;  // the length of a step
    /* 0x1C */ u16 hitTimer;    // in frames, until it can be hurt again
    /* 0x1E */ u16 searchTimer; // steps until an enemy looks for a target again
    /* 0x20 */ u8 targeting;    // how an enemy picks whom to go for
    /* 0x21 */ u8 serial;
    /* 0x22 */ u8 width;
    /* 0x23 */ u8 height;
    /* 0x24 */ u16 pathPos; // the path of an enemy and its place on it; or CONDOR_BOMB_IS_SET
    /* 0x26 */ u16 targetX;
    /* 0x28 */ u16 targetY;
    /* 0x2A */ u8 anim;
    /* 0x2B */ u8 frame;
    /* 0x2C */ u8 frameTimer; // CONDOR_ANIM_OVER after the last frame
    /* 0x2D */ u8 duelStep;
    /* 0x2E */ u8 damage;   // or the place of what it throws; after a blow 120, which nothing reads
    /* 0x2F */ u8 unused2F; // only cleared
    /* 0x30 */ u16 animScript;
    /* 0x32 */ u16 animPos;
    /* 0x34 */ u16 dir;
    /* 0x36 */ u16 aimDir;
    /* 0x38 */ u16 flash; // counts up and down again, but nothing shows it
    /* 0x3A */ u8 fracX;
    /* 0x3B */ u8 fracY;
    /* 0x3C */ u8 recoverTime; // steps after a throw or while it heals
    /* 0x3D */ u8 reloadTime;  // steps before the next throw
    /* 0x3E */ u16 waitTimer;  // counts the steps of these two, and those until the next look around
    /* 0x40 */ u8 target;
    /* 0x41 */ u8 opponent;  // duel opponent; for a bomb, the worker that placed it
    /* 0x42 */ u8 asideWay;  // the way that CondorResolveUnitCollision moved it
    /* 0x43 */ u8 unitClass; // the kind for the damage; for the mark of a blow the place of the unit that strikes
    /* 0x44 */ s32 weapon;   // the place of the mark of its blow in a duel, CONDOR_NO_UNIT for none
    /* 0x48 */ SVECTOR pos;  // on the map
    /* 0x50 */ SVECTOR view; // from the middle of the map
    /* 0x58 */ SVECTOR vel;
    /* 0x60 */ SVECTOR angle; // vx and vz follow the ground; vy stays 0 for a fighter, which looks along aimDir
    /* 0x68 */ VECTOR scale;
} CondorUnit;

typedef struct {
    /* 0x0 */ CondorUnit* unit;
    /* 0x4 */ s16 index;
    /* 0x6 */ s16 pad6;
} CondorHit;

typedef struct {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 z;
    /* 0x6 */ s16 pad;
} CondorPoint;

// One of the units that stand together, moved to where it can be told from the others.
typedef struct {
    /* 0x00 */ CondorPoint pos;
    /* 0x08 */ CondorPoint home;
    /* 0x10 */ CondorPoint goal;
    /* 0x18 */ CondorUnit* unit;
    /* 0x1C */ s16 pad1C;
    /* 0x1E */ s16 index;
    /* 0x20 */ u16 spin;
    /* 0x22 */ u16 dir;
    /* 0x24 */ u16 stepX; // in 1/256
    /* 0x26 */ u16 stepY;
    /* 0x28 */ u8 fracX;
    /* 0x29 */ u8 fracY;
    /* 0x2A */ s16 pad2A;
} CondorChoice;

#define CONDOR_NO_MORE_SPAWNS 0xFF // the type after the last one

typedef struct {
    /* 0x0 */ u8 type;
    /* 0x1 */ u8 x; // in 16 pixels
    /* 0x2 */ u8 y;
    /* 0x3 */ u8 path;
    /* 0x4 */ u16 time; // in 60 frames at the lowest speed of the battle
    /* 0x6 */ u8 targeting;
} CondorSpawn;

// A soldier that the player placed before the battle.
typedef struct {
    /* 0x0 */ s16 x; // -1 after the last one
    /* 0x2 */ s16 y;
    /* 0x4 */ u16 type;
    /* 0x6 */ u16 dir;
} CondorSavedUnit;

// A triangle of the ground that units walk on.
typedef struct {
    /* 0x00 */ SVECTOR normal;
    /* 0x08 */ SVECTOR verts[3];
    /* 0x20 */ s16 neighbors[3]; // -1 for none
    /* 0x26 */ s16 pad26;
    /* 0x28 */ SVECTOR corners[3]; // from the middle of the map
    /* 0x40 */ s16 minX;           // the box around them, with CONDOR_NAV_BIAS
    /* 0x42 */ s16 maxX;
    /* 0x44 */ s16 minY;
    /* 0x46 */ s16 maxY;
    /* 0x48 */ s16 angleX; // of a unit that stands here
    /* 0x4A */ s16 angleZ;
} CondorNavTri;

// The ground, and the lines that show it to the programmers.
typedef struct {
    /* 0x0000 */ CondorNavTri tris[CONDOR_NAV_TRIS];
    /* 0x9800 */ LINE_F4 lines[2][CONDOR_NAV_TRIS];
} CondorNav;

// The ground as the file has it, with the axes of the modelling program.
typedef struct {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 z;
} CondorFileVec;

typedef struct {
    /* 0x00 */ CondorFileVec normal;
    /* 0x06 */ CondorFileVec verts[3];
    /* 0x18 */ u16 neighbors[3]; // high byte first
    /* 0x1E */ u16 pad1E;
} CondorFileTri;

typedef struct {
    /* 0x00 */ u8 countLow;
    /* 0x01 */ u8 countHigh;
    /* 0x02 */ u8 pad02[14];
    /* 0x10 */ CondorFileTri tris[1];
} CondorNavFile;

typedef struct {
    /* 0x00 */ DR_MODE drMode;
    /* 0x0C */ POLY_F4 poly[2];
    /* 0x3C */ SVECTOR verts[4];
} CondorChoiceBox;

typedef struct {
    /* 0x0 */ DR_OFFSET prim;
    /* 0xC */ u16 pos[2];
} CondorOffset;

#define CONDOR_OT_SIZE 0x1000 // from 0 in front to what is behind everything

// What is drawn in one frame.
typedef struct {
    /* 0x0000 */ DRAWENV draw;
    /* 0x005C */ DISPENV disp;
    /* 0x0070 */ OT_TYPE ot[CONDOR_OT_SIZE];
    /* 0x4070 */ SPRT_16 sprites[CONDOR_PANEL_TILES];
    /* 0x5330 */ SPRT_16 tiles[CONDOR_TILES]; // the map
    /* 0x6590 */ DR_MODE drModes[8];
    /* 0x65F0 */ DR_MODE deployLineMode;
    /* 0x65FC */ u8 pad65FC[0x0C];
    /* 0x6608 */ CondorOffset offsets[6];
    /* 0x6668 */ u8 pad6668[0x120];
    /* 0x6788 */ CondorChoiceBox choiceBox;
    /* 0x67E4 */ POLY_F3 debugPolys[4];
    /* 0x6834 */ POLY_FT4 explosionPolys[CONDOR_EXPLOSIONS];
    /* 0x6974 */ POLY_FT4 ringPoly;
    /* 0x699C */ LINE_F2 deployLine; // how far the player can place soldiers
    /* 0x69AC */ u8 pad69AC[0x10];
} CondorBuffer;

typedef struct {
    /* 0x00 */ u16 firstTile;
    /* 0x02 */ u16 w;
    /* 0x04 */ u16 h;
    /* 0x06 */ u16 x;
    /* 0x08 */ u16 y;
    /* 0x0A */ u16 pad0A;
    /* 0x0C */ s16* offset;
    /* 0x10 */ DR_MODE drMode;
} CondorPanel;

typedef struct {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 z;
    /* 0x6 */ s16 pad6;
    /* 0x8 */ u8 step;
    /* 0x9 */ u8 timer;
    /* 0xA */ u8 image;
    /* 0xB */ u8 attack;
    /* 0xC */ u8 unitClass;
    /* 0xD */ u8 padD[3];
} CondorExplosion;

typedef struct {
    /* 0x0 */ s16 timer;
    /* 0x2 */ s16 value;
    /* 0x4 */ u16 x;
    /* 0x6 */ u16 y;
} CondorPopup;

// The triangles of a unit are drawn with the two buffers in turn.
typedef struct {
    /* 0x00 */ POLY_G3 polys[2];
    /* 0x38 */ SVECTOR verts[3];
} CondorUnitTri;

typedef struct {
    /* 0x0000 */ s32 triCount;
    /* 0x0004 */ CondorUnitTri tris[CONDOR_MESH_TRIS];
} CondorUnitMesh;

// These are see-through.
typedef struct {
    /* 0x00 */ POLY_GT3 polys[2];
    /* 0x50 */ SVECTOR verts[3];
} CondorFxTri;

typedef struct {
    /* 0x0000 */ s32 triCount;
    /* 0x0004 */ CondorFxTri tris[CONDOR_MESH_TRIS];
} CondorFxMesh;

enum CondorFxMeshId {
    CONDOR_FX_DYING = 0, // the unit that goes away
    CONDOR_FX_PATH = 1,
    CONDOR_FX_LANDING = 2,
    CONDOR_FX_MESHES = 3
};

typedef struct {
    /* 0x0 */ CondorFxTri* tris;
    /* 0x4 */ s16 count;
    /* 0x6 */ s16 pad6;
} CondorFxShape;

// Three colors and three numbers of vertices.
typedef struct {
    /* 0x0 */ u8 r0, g0, b0;
    /* 0x3 */ u8 r1, g1, b1;
    /* 0x6 */ u8 r2, g2, b2;
    /* 0x9 */ u8 v0, v1, v2;
} CondorShapeTri;

// The file of the shapes. A half-word for each kind gives the place of its frames, which are offsets of shapes.
typedef union {
    u16 kinds[1];
    s32 frames[1];
    u16 halves[1];
} CondorShapeFile;

#define CONDOR_IS_BLUE 0x8000

// The colors that the buffer of the next frame still needs.
typedef struct {
    /* 0x0 */ CondorUnitTri* tris;
    /* 0x4 */ CondorShapeTri* shape;
    /* 0x8 */ s16 count; // with CONDOR_IS_BLUE for shades of blue
    /* 0xA */ s16 padA;
} CondorColorJob;

// What a kind of unit starts with.
typedef struct {
    /* 0x00 */ u16 cost;
    /* 0x02 */ u8 hp;
    /* 0x03 */ u8 pad03[2];
    /* 0x05 */ u8 attack;
    /* 0x06 */ u8 aiType;
    /* 0x07 */ u8 range; // in 16 pixels
    /* 0x08 */ u8 pad08[2];
    /* 0x0A */ u8 sight;
    /* 0x0B */ u8 unused0B; // copied to the unit, never read
    /* 0x0C */ u8 stepReload;
    /* 0x0D */ u8 width;
    /* 0x0E */ u8 height;
    /* 0x0F */ u8 recoverTime;
    /* 0x10 */ u8 reloadTime;
    /* 0x11 */ u8 pad11[15];
} CondorUnitKind;

// The file at CONDOR_DATA starts with half-words. All but the last are the offsets of its parts.
enum CondorDataPart {
    CONDOR_DATA_KINDS = 0,      // a CondorUnitKind for each kind of unit
    CONDOR_DATA_PATHS = 2,      // the offsets of the paths of the enemies
    CONDOR_DATA_ANIMS = 3,      // the offsets of 8 scripts for each kind of unit
    CONDOR_DATA_ALLIES = 4,     // a list of CondorSpawn
    CONDOR_DATA_ENEMIES = 5,    // one for each of the 7 stages
    CONDOR_DATA_STRENGTHS = 12, // in percent
    CONDOR_DATA_HEAL_AMOUNT = 14
};

#define CONDOR_DATA_HEADER ((u16*)CONDOR_DATA)
#define CONDOR_PART(part) (CONDOR_DATA + CONDOR_DATA_HEADER[part])
#define CONDOR_KINDS ((CondorUnitKind*)CONDOR_PART(CONDOR_DATA_KINDS))

// The units.
CondorUnit g_CondorUnits[CONDOR_UNITS];
CondorUnitMesh g_CondorUnitMeshes[CONDOR_UNITS];
CondorFxMesh g_CondorFxMeshes[CONDOR_FX_MESHES];
CondorFxShape g_CondorFxShapes[CONDOR_FX_MESHES]; // what is in the meshes with the same numbers
u8 g_CondorUnitTops[24];                          // by the kind of unit, where the arrow over it stands
u8 g_CondorUnitSerials[32];                       // by the kind of unit, the number of the next one
s32 g_CondorAllyCount;
s32 g_CondorEnemyCount;
u16 g_CondorScaleDivisor; // of the distance, for the scale of a unit
s32 g_CondorScreenDist;   // from the eye to the screen, where the units stand too
CondorSpawn g_CondorSpawnBuf[1]; // the original has a pointer that nothing sets, and writes to address 0
CondorSavedUnit g_CondorSavedUnits[21];
s32 g_CondorEnemiesSent; // so far, and the place of the next one in the list
s32 g_CondorSpawnTimer;  // grows by g_CondorSpeedStep in a frame
u8 g_CondorPrevFracX;    // where the unit was before a step
u8 g_CondorPrevFracY;
SVECTOR g_CondorPrevPos;
SVECTOR g_CondorPrevView;
s16 g_CondorDyingActive;
s16 g_CondorDyingIdx; // only one unit goes away at a time
s16 g_CondorBlueTint;
s32 g_CondorColorQueueCount;
CondorColorJob g_CondorColorQueue[70];

// What a search found: the units that are close, those of them that have lost points, and those that an enemy beats.
CondorHit g_CondorHits[32];
s16 g_CondorHitCount;
CondorHit g_CondorWounded[32]; // filled, but nothing reads it
s16 g_CondorWoundedCount;
CondorHit g_CondorPrey[32]; // that the unit is strong against
s16 g_CondorPreyCount;

// The battle.
s32 g_CondorBattleState;
s32 g_CondorSubMode;
s32 g_CondorUiState;
s32 g_CondorResult; // ends what runs now, 0 for nothing
s16 g_CondorOutcome;
s16 g_CondorStageId;
s16 g_CondorKindSet; // which machines the player can hire
s32 g_CondorFunds;
s32 g_CondorUnitCost;     // of the kind in front of the ring
s32 g_CondorEnemyAdvance; // the height of the gauge, 96 when an enemy is at the fort
s32 g_CondorDeployLineY;
s32 g_CondorWarningTimer; // counts from 0 to 16 all the time and makes the warning flash
s16 g_CondorSpeedStep;    // how fast the battle goes, from 1 to 4
s16 g_CondorPauseFlag;    // not 0 while the battle stands still; in a choice its CondorChoiceStep
s16 g_CondorNotice;
s16 g_CondorIntroStep; // and how long a banner has been there
u16 g_CondorMessageTimer;
s32 g_CondorFrameCount;
u16 g_CondorFrameTimer;
s16 g_CondorAnimTick;
s16 g_CondorFocusUnit;      // the soldier in the last duel that began
s16 g_CondorLeaveAfterDuel; // 1 when the player goes back to the map after the duel, 0 for the menu of the unit

// The pad and the cursor.
u32 g_CondorPadHeld;
u32 g_CondorPadPressed;
u32 g_CondorPadPrev;
u32 g_CondorPadRepeat;   // the directions and the shoulder buttons, again and again while they are held
s16 g_CondorRepeatTimer; // until a button that is held counts again
s32 g_CondorAutoPad;
CondorPoint g_CondorCursor;
s16 g_CondorCursorMoved; // looks again for a unit under the cursor
u16 g_CondorCursorHeld;  // how long the cursor has been moving
s16 g_CondorCursorSpeed; // steps in a frame when it moves by itself
s16 g_CondorCursorMaxSpeed;
s32 g_CondorCursorStepX; // the step of the line that it follows, 0 when it is there
s32 g_CondorCursorStepY;
CondorPoint g_CondorSnapFrom; // where the cursor was before it went to a unit
s16 g_CondorCurUnit;          // under the cursor or with an open menu, -1 for none
s16 g_CondorNextCurUnit;
u16 g_CondorCanPlace; // a soldier at the cursor, or an order goal on valid ground

// The menu of a unit and its orders.
CondorPoint g_CondorMenuPlace;
s16 g_CondorMenuCursor;
s16 g_CondorMenuTop; // where the finger is at the first line
s16 g_CondorFingerX;
s16 g_CondorFingerY;
u8 g_CondorCmdCount;
u8 g_CondorCmd0;
u8 g_CondorCmd1;
u8 g_CondorCmd2;
CondorPoint g_CondorGoal;
u8 g_CondorOrderType;
s16 g_CondorOrderStatus;
s16 g_CondorSelectedTarget;

// The choice between units that stand together, and the box behind them.
CondorChoice g_CondorChoices[32];
s16 g_CondorChoiceCount;
s16 g_CondorChoice;
s16 g_CondorChoiceDone;
s16 g_CondorChoiceOldUnit; // chosen before
s16 g_CondorBoxX;
s16 g_CondorBoxY;
s16 g_CondorBoxW;
s16 g_CondorBoxH;

// The ring of soldiers to choose from, and the aim of a machine.
u8 g_CondorRingKinds[CONDOR_RING_KINDS];
s16 g_CondorRingCount; // soldiers in the ring
s16 g_CondorRingSlice; // the angle between two of them
s16 g_CondorRingTurn;  // how far it turns in a frame
s16 g_CondorRingFront; // the place of the soldier in front
s16 g_CondorListTop;   // the place in g_CondorRingKinds of the one that starts in front, always 0
s16 g_CondorRingInfo;  // which row of enemies CondorDrawRing shows, 0 for none
SVECTOR g_CondorRingAngle;
VECTOR g_CondorRingScale;
SVECTOR g_CondorRingCenter;
MATRIX g_CondorRingMatrix[1]; // the original has a pointer that it never sets
s16 g_CondorSoldierSpin;
s16 g_CondorMarkSpin;
s16 g_CondorSpawnPending; // the player asked for the ring, which CondorUpdateFrame opens
s16 g_CondorPlacedSlot;
s16 g_CondorAimAngle; // of a machine, 0 for down to the right and 0x400 for down to the left; and of the ring
u16 g_CondorOldAim;   // before the player turned the unit
s16 g_CondorRangeRadius;

// What was there before a pause or the help picture.
s16 g_CondorPauseStage;
u16 g_CondorPauseLight;
u16 g_CondorPauseX;
u16 g_CondorPauseY;
u16 g_CondorSavedCamX;
u16 g_CondorSavedCamY;

// The screen, the camera and the light.
CondorBuffer g_CondorBuffers[2];
CondorBuffer* g_CondorDrawBuf;
s32 g_CondorBufIdx;
u16 g_CondorCamX;
u16 g_CondorCamY;
u16 g_CondorDrawnCamX;
u16 g_CondorDrawnCamY;
u16 g_CondorScreenY; // of the half that is drawn
VECTOR g_CondorBgTrans;
SVECTOR g_CondorViewAngle;
MATRIX g_CondorViewMatrix;
MATRIX g_CondorMapMatrix;
u32 g_CondorRingDepth; // of the unit of the ring that is the furthest away
CondorExplosion g_CondorExplosions[CONDOR_EXPLOSIONS];
s16 g_CondorLight;
s16 g_CondorNextLight;
s16 g_CondorBufDirty0; // the light of this buffer still changes
s16 g_CondorBufDirty1;
u16 g_CondorMapLight;        // while the battle starts
s16 g_CondorDeployLineLight; // fades from red to nothing

// The panels, the banner and the texts.
CondorPanel g_CondorPanels[CONDOR_PANEL_POPUPS + CONDOR_POPUPS];
s16 g_CondorPanelTiles; // tiles of the panels so far
s32 g_CondorPanelColor;
s16 g_CondorBannerY;
s16 g_CondorBannerEnd;
CondorPopup g_CondorPopups[CONDOR_POPUPS];
u32 g_CondorPopupImage[8][32]; // the numbers that float up
s16 g_CondorUploadPopups;      // not 0 when the numbers have changed
s16 g_CondorUploadTextId;      // for the banner
RECT g_CondorUploadRect;
u32 g_CondorImage[512]; // where texts are put together
u32 g_CondorFundsImage[512];
RECT g_CondorUnitDescRect;
#ifdef RETAIL_JP // the first version uploads the names with the common rectangle
#define g_CondorNameRect g_CondorUploadRect
#else
RECT g_CondorNameRect;
#endif
s16 g_CondorHpTextX;     // always 0
s16 g_CondorAttackTextX; // moves short numbers to the middle
s16 g_CondorDigitCount;  // digits written before this one
u32 g_CondorNumber;      // what is left of the number

// The ground.
CondorNav g_CondorNav;
s32 g_CondorNavTriCount;
s16 g_CondorPointAngle; // from a corner of a triangle to a point
s16 g_CondorSideAngle0; // and from there to the other two corners
s16 g_CondorSideAngle1;
s32 g_CondorDebugTriIdx;
s32 g_CondorDebugMode; // always 0; 2 draws the triangles of the ground and 3 the map too

// A line and the steps along it, which CondorStartLine finds.
s32 g_CondorLineStepX; // in 1/256 of a pixel
s32 g_CondorLineStepY;
s32 g_CondorLineDx; // what is left of the way
s32 g_CondorLineDy;
s32 g_CondorLineErrX; // the part of a pixel so far
s32 g_CondorLineErrY;
s32 g_CondorLineSignX; // 1 to the left
s32 g_CondorLineSignY; // 1 up

// These are set, but nothing reads them.
u16 g_CondorMinuteTimer;
s16 g_CondorMenuLeft;
s16 g_CondorNextSpawnSec;
s16 g_CondorCurTimeSec;
s16 g_CondorPreviewAngle;
s16 g_CondorPreviewTilt;
SVECTOR g_CondorRingSpin;
VECTOR g_CondorRingTrans;
SVECTOR g_CondorModelAngle;
VECTOR g_CondorModelTrans;
VECTOR g_CondorViewScale;
s32 g_CondorSelectionScale;
s32 g_CondorSelectionAngle;
s32 g_CondorVSync1;
s32 g_CondorVSync0;
s32 g_CondorUnusedTimer;
s32 g_CondorUnusedCount;
s16 g_CondorUnusedUnit;
s32 g_CondorUnusedFrame;
s32 g_CondorUnusedStep;
s16 g_CondorUnusedLight;

// The files, by CondorFileId: sector and size.
extern s32 g_CondorFiles[][2];

// The parts of g_AkaoCmd, which this program sets as separate variables too.
// Parts of the sound command: where the sound comes from (for music its address) and its number
#define g_CondorSoundCmd g_AkaoCmd.opcode
#define g_CondorSoundParam1 g_AkaoCmd.params[0]
#define g_CondorSoundId g_AkaoCmd.params[1]

// draw.c
void CondorDrawChoiceBox(OT_TYPE* ot, s32 bufIdx);
void CondorDrawUnits(OT_TYPE* ot, s32 bufIdx);
void CondorDrawRing(OT_TYPE* ot, s32 bufIdx);
void CondorDrawDeployLine(void);
void CondorDrawNavDebug(OT_TYPE* ot, s32 bufIdx);

// target_search.c
s16 CondorFindUnitsAt(CondorPoint* point);
s16 CondorFindOverlaps(CondorUnit* self, s16 start, s16 end);
s16 CondorFindInReach(CondorUnit* self, s16 start, s16 end);
void CondorCountOverlaps(CondorUnit* self, s16 start, s16 end);
s16 CondorOverlapAt(CondorUnit* self, s16 index);

// popups.c
void CondorUpdatePopups(void);
void CondorInitPopupDigits(s32 slot, s32 value);

// text.c
void CondorUpdateUnitCounts(void);
void CondorUploadName(s16 type, s16 index);
u8 CondorNextDigit(u32 unit);
void CondorDrawFunds(CondorUnitKind* kind);
void CondorDrawKindInfo(s16 type);
void CondorDrawUnitHpText(void);

// panel.c
void CondorInitPanel(u16 id, u16 w, u16 h, u16 u, u16 v, u16 mode, u16 blend, u16 pageX, u16 pageY, u16 clutX,
                     u16 clutY, s16* offset);
void CondorDrawPanel(u16 id, u16 x, u16 y);
void CondorSetPanelClut(u16 id, u16 color);

// fade.c
s32 CondorDrawMap(OT_TYPE* ot);
void CondorStartDarkFade(void);
void CondorStepDarkFade(void);
void CondorUpdateColorQueue(void);
void CondorPlaySound(s16 sound, s16 channel);

// choose_unit.c
s16 CondorUpdateChoice(void);

// sub_modes.c
s32 CondorUpdatePicture(void);
s16 CondorUpdatePause(void);
void CondorUpdateConfirmMenu(void);
s16 CondorMoveCursorToUnit(void);
s16 CondorMoveCursorFromGoal(void);
s16 CondorUpdateStageIntro(void);

// duel.c
void CondorPlayAttackSound(CondorUnit* unit);
s16 CondorDuel(s32 index, s32 other);
void CondorEndMeleeDuel(s32 index, s32 other);

// direction.c
void CondorStepAutoCursor(void);
void CondorInitLineStep(s32 x0, s32 y0, s32 x1, s32 y1);
s16 CondorDirToAngle(SVECTOR* vel);
void CondorAngleToVector(s32 angle);

// update_sub_mode.c
void CondorUpdateSubMode(void);

// nav.c
s16 CondorCalcDirAngle(SVECTOR* from, SVECTOR* to);
s16 CondorPointOutsideTri(CondorNavTri* tri, s16 x, s16 y);
s16 CondorFindNav(CondorUnit* unit);
s16 CondorFindNeighborNav(CondorUnit* unit);
s16 CondorSlideAlongEdge(CondorUnit* unit);

// collision.c
s16 CondorCheckCollision(CondorUnit* unit, CondorUnit* other, s16 dir);
s16 CondorResolveUnitCollision(CondorUnit* unit);

// input.c
void CondorChooseUnit(void);
s32 CondorOpenCommands(void);
s32 CondorCheckCursorPlace(void);
void CondorClearSelection(void);
void CondorShowPicture(void);
s32 CondorPollInput(MATRIX* view, MATRIX* map);
void CondorSetupCommands(void);

// commands.c
void CondorExecMenuSelection(void);
void CondorConfirmGoal(void);
void CondorStartPath(CondorUnit* unit);
void CondorGiveOrder(s32 index);

// cursor.c
void CondorMoveCursor(s32 pad);
void CondorMovePoint(u32 pad, CondorPoint* point);
void CondorScroll(u32 pad);

// unit_mesh.c
void CondorBuildFxMesh(CondorUnit* unit, s16 mesh);
void CondorShowUnitFrame(CondorUnit* unit);

// init_unit.c
void CondorAdvancePath(CondorUnit* unit);
s32 CondorResetUnitAnim(CondorUnit* unit);
s16 CondorCheckPlace(s16 type, CondorPoint* point);
s16 CondorCheckNoGround(s16 type, CondorPoint* point);
s16 CondorInitUnit(CondorUnit* unit, CondorSpawn* spawn, s32 slot, CondorPoint* point);

// spawn_units.c
void CondorSpawnInitialAllies(void);
void CondorSpawnNextEnemy(void);

// ring.c
s16 CondorOpenRing(void);
s32 CondorSpawnAllyUnit(u8 type);
void CondorUpdateRing(void);

// place.c
void CondorUpdatePlaceAim(void);
void CondorUpdateRotateAim(void);
void CondorRemoveSelectedUnit(void);

// combat.c
void CondorApplyDamage(CondorUnit* target);
s16 CondorHitEnemies(CondorUnit* weapon);
s16 CondorHitAllies(CondorUnit* weapon);

// explosion.c
void CondorDrawExplosion(POLY_FT4* poly, CondorExplosion* explosion);
void CondorDrawSmallExplosion(POLY_FT4* poly, CondorExplosion* explosion);
s32 CondorAddExplosion(CondorUnit* unit);

// projectile.c
s16 CondorMoveProjectile(CondorUnit* unit);
s16 CondorUpdateProjectiles(void);
void CondorAngleToVectorScaled(s32 angle, s16 length);
void CondorStartProjectile(CondorUnit* owner, CondorUnit* unit);
s16 CondorSpawnProjectile(CondorUnit* owner, s16 type);

// markers.c
void CondorPlaceArrows(void);
void CondorInitMarkers(void);
s16 CondorSpawnMark(CondorUnit* owner, s16 type);

// init_buf_prims.c
// tpage and clut are not used.
void CondorInitBufPrims(CondorBuffer* buf, u16 tpage, u16 clut, s16 bufIdx);

// stage_load.c
void CondorSetNavBounds(CondorNavTri* tri);
void CondorLoadNav(CondorNavFile* file, CondorNav* nav);
void CondorLoadStageAssets(s32 x, s32 y, s32 one); // the last one is not used
void CondorInitStageUnits(void);
s32 CondorLoadTimImage(u32 offset, s32 x, s32 y, s32 clutX, s32 clutY);
s32 CondorLoadMapVram(s32 x, s32 y, s32 clutX, s32 clutY);
void CondorLoadFile(s32 index, s32 size, u32* dst);
void CondorLoadFileLzs(s32 index, s32 size, u32* dst);

// unit_update.c
s16 CondorCanFight(CondorUnit* unit);
void CondorUpdateDeathDissolve(CondorUnit* unit);
void CondorUpdateUnitAnims(void);
s32 CondorUpdateAllUnits(void);
void CondorUpdateHurtTimer(CondorUnit* unit);
void CondorHealUnit(CondorUnit* unit);
void CondorUpdateUnitAction(CondorUnit* unit, s32 index);
void CondorUpdateMeleeDuel(CondorUnit* unit, s32 index);
void CondorStepUnitAnim(CondorUnit* unit);

// unit_move.c
void CondorResumeMove(CondorUnit* unit);
void CondorChooseUnitAction(CondorUnit* unit, s32 index); // the index is not used
s16 CondorTurnAside(CondorUnit* unit);
void CondorGoAround(CondorUnit* unit);
void CondorStepUnitMove(CondorUnit* unit);
void CondorUpdateUnitMove(CondorUnit* unit);
void CondorApplyVelocity(CondorUnit* unit);

// unit_ai.c
void CondorCheckMeleeStart(CondorUnit* unit, s32 index);
s16 CondorFindTarget(CondorUnit* unit);
s32 CondorUpdateEnemyUnit(CondorUnit* unit);
void CondorUpdateMachineUnit(CondorUnit* unit);
void CondorUpdateUnitState(CondorUnit* unit);
void CondorUpdateFighterUnit(CondorUnit* unit);
s16 CondorShootAt(CondorUnit* unit, s32 index);
s16 CondorShootTarget(CondorUnit* unit);
s16 CondorShootNearby(CondorUnit* unit);
s16 CondorUpdateShooting(CondorUnit* unit);
void CondorUpdateShooterUnit(CondorUnit* unit);
void CondorHealTarget(CondorUnit* unit);
void CondorUpdateRepairerUnit(CondorUnit* unit);
void CondorUpdateWorkerUnit(CondorUnit* unit);

// main_loop.c
void CondorMainLoop(void);
void CondorRunFrame(s16 input);
void CondorInitBattle(void);

// frame.c
void CondorFileLoaded(void);
void CondorStopBattle(void);
void CondorStartDefeat(void);
void CondorSwapFrame(void);
void CondorUpdateFrame(void);

// screen.c
void CondorDrawUnitPanel(s16 x, s16 y);
s32 CondorDrawCommands(void);
void CondorDrawScene(void);
void CondorDrawBanner(s16 end);
void CondorDrawScreenPanelY(s16 id, s16 y);
void CondorDrawScreenPanel(s16 id, s16 x, s16 y);
void CondorDrawButtonPrompt(s32 y);
void CondorDrawHud(void);
void CondorInitPanels(void);
void CondorUpdateDebugTri(void);

static inline void CondorCopyFileVec(SVECTOR* out, CondorFileVec* in) {
    out->vx = in->x;
    out->vy = in->y;
    out->vz = in->z;
}

static inline void CondorPlayMenuSound(s32 sound) {
    g_AkaoCmd.opcode = CONDOR_SOUND_CHANNEL4;
    g_CondorSoundParam1 = CONDOR_PAN_MIDDLE;
    g_CondorSoundId = sound;
    AkaoExec();
}

// An inline function gives other code here, also with the variables that CondorStopChannel sets in input.c.
#define CONDOR_STOP_CHANNEL(command)                                                               \
    g_AkaoCmd.opcode = command;                                                                    \
    g_AkaoCmd.params[0] = CONDOR_PAN_MIDDLE;                                                       \
    g_AkaoCmd.params[1] = 0;                                                                       \
    AkaoExec()

// The same through the separate variables instead of the members of g_AkaoCmd. The code differs, and the original has
// both.
#define CONDOR_STOP_SOUND_CHANNEL(command)                                                         \
    g_CondorSoundCmd = command;                                                                    \
    g_CondorSoundParam1 = CONDOR_PAN_MIDDLE;                                                       \
    g_CondorSoundId = 0;                                                                           \
    AkaoExec()

// Changes the light of the map in both buffers.
static inline void CondorChangeLight(s16 light) {
    g_CondorNextLight = light;
    g_CondorBufDirty1 = 1;
    g_CondorBufDirty0 = 1;
}

// Makes the map dark behind a menu.
static inline void CondorDarkenMap(void) {
    if (g_CondorBuffers[g_CondorBufIdx].tiles[0].r0 > CONDOR_MENU_LIGHT) {
        g_CondorLight = CONDOR_LIGHT_FULL;
    } else {
        g_CondorLight = CONDOR_LIGHT_PAUSE;
    }
    CondorChangeLight(CONDOR_LIGHT_MENU);
}

// Closes the menu of a unit.
static inline void CondorLeaveUnit(void) {
    g_CondorUiState = CONDOR_UI_MAP;
    CondorChangeLight(CONDOR_LIGHT_FULL);
    g_CondorCurUnit = -1;
    g_CondorCursorMoved = 1;
}

// Moves the arrow or one of the two marks off the map.
static inline void CondorHideMark(s32 index) {
    g_CondorUnits[index].pos.vx = g_CondorUnits[index].view.vx = CONDOR_OUTSIDE_X;
    g_CondorUnits[index].angle.vx = 0;
    g_CondorUnits[index].angle.vy = 0;
    g_CondorUnits[index].angle.vz = 0;
}

// The panels of an enemy have another color.
static inline void CondorPickPanelColor(void) {
    if (g_CondorCurUnit >= CONDOR_ALLIES) {
        g_CondorPanelColor = 1;
    } else {
        g_CondorPanelColor = 0;
    }
}

#endif
