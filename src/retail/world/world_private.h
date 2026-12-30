// Names shared by the retail sources of the world map.
#ifndef WORLD_PRIVATE_H
#define WORLD_PRIVATE_H

#include <game.h>
#include <kawai.h>
#include <libgpu.h>
#include <libgte.h>

// The memory of the world map. The textures are only there until they are in the video memory; the packets of the
// models take their place.
#define WORLD_TEXTURES PSX_RAM(0x80117000) // unpacked from the copy which the field loaded in advance
// Parts of g_HostPacketPool: the triangles of both frames, then the packets of the models of the map, of the leader and
// of the other members.
#define WORLD_TRIANGLES(frame) ((POLY_GT3*)(g_HostPacketPool + (frame) * 0x40000))
#define WORLD_MODEL_PACKETS (g_HostPacketPool + 0x80000)
#define WORLD_DATA PSX_RAM(0x8013A7CC)                      // the unpacked file: the number of offsets, WorldDataHeader
#define WORLD_MODELS PSX_RAM(0x8013A800)                    // right after the header in that file
#define WORLD_CHARACTER_FILE ((u32*)PSX_RAM(0x8014A600)) // the model of the leader is unpacked here
#define WORLD_CHARACTER_PACKETS (g_HostPacketPool + 0x180000)
#define WORLD_MEMBER_PACKETS (g_HostPacketPool + 0x200000)
#define WORLD_BLOCK_DATA ((u8*)PSX_RAM(0x80156000))
#define WORLD_REST_DATA PSX_RAM(0x80190000) // the short file, when the field loaded the other images
#define WORLD_PACKETS_END (g_HostPacketPool + HOST_PACKET_POOL_SIZE - 1)

#define NUM_STORED_TRIANGLES 6

typedef struct WorldTriangle WorldTriangle; // in world_chunk.h

typedef struct {
    WorldTriangle* tri;
    s16 x; // of the chunk
    s16 z;
} WorldStoredTriangle; // size: 0x8

enum {
    ACTOR_MOVED = 1,
    ACTOR_VISIBLE = 2,
    ACTOR_Y_SET = 4, // the height was set in this frame
    ACTOR_HIDDEN = 8,
    ACTOR_IGNORED = 0x10,
    ACTOR_HOLDS_FRAME = 0x20,
    ACTOR_FAST = 0x40,
    ACTOR_FLIES = 0x80 // keeps its own height instead of following the ground
};

enum {
    MODEL_CLOUD,
    MODEL_TIFA,
    MODEL_CID,
    MODEL_HIGHWIND,
    MODEL_WILD_CHOCOBO,
    MODEL_TINY_BRONCO,
    MODEL_BUGGY,
    MODEL_CARGO_SHIP = 8,
    MODEL_PROPELLERS,
    MODEL_DIAMOND_WEAPON,
    MODEL_ULTIMATE_WEAPON,
    MODEL_SUBMARINE = 13,
    MODEL_CHOCOBO = 19,
    MODEL_FLAG = 21,
    MODEL_NEVER_SINKS = 25,   // stands on the ground of a forest, others are lower there
    MODEL_RUBY_WEAPON = 29,   // not in the first release
    MODEL_EMERALD_WEAPON,     // under water, not in the first release
    MODEL_FIRST_CHOCOBO = 41, // two more, each with a place of its own on the track
    MODEL_SECOND_CHOCOBO
};
#define NUM_MODELS 64
#define NUM_COLLIDING_MODELS 26
#define MODEL_ZOLOM 100 // not an actor
#define CHARACTER_MASK (1 << MODEL_CLOUD | 1 << MODEL_TIFA | 1 << MODEL_CID)
#define MODEL_SUBMARINE_MASK (1 << MODEL_SUBMARINE)
#define NUM_SNOW_FLAGS 3
#define NUM_MAP_MODELS 32 // those before the members; the masks of the models have a bit for each of them
#define NUM_WORLD_MODELS 43
#define MODEL_MEMBERS NUM_MAP_MODELS // the members of the party, then two chocobos
// Parameters of the effects of the model engine, and what KawaiBuildBoneMatrices applies: KAWAI_MOVE_BONES and
// so on
#define PACKET ((u8*)PSX_SCRATCHPAD(0x000))
#define PACKET_BONES (*(s32*)PSX_SCRATCHPAD(0x000))
// g_WorldControlMode
enum {
    CONTROL_PLAYER,
    CONTROL_CAMERA_MOVES, // with the speeds of the script
    CONTROL_CAMERA_FIXED  // does not follow the player
};
// Why the player has no control. It comes back only for the same reason, after INPUT_OFF_CHOCOBO for any.
enum {
    INPUT_OFF_LEAVING,
    INPUT_OFF_MENU,
    INPUT_OFF_BOARDING,
    INPUT_OFF_SCRIPT,
    INPUT_OFF_LOADING,
    INPUT_OFF_TRACK,
    INPUT_OFF_CHOCOBO
};
// g_WorldTrackEvent
enum {
    TRACK_EVENT_NONE,
    TRACK_EVENT_ARRIVES, // an actor comes along the track from its end
    TRACK_EVENT_LEAVES,  // the actors go away along the track
    TRACK_EVENT_CHOCOBO  // the wild chocobo walks on it
};
// g_WorldEnterState: the request waits for the landing, then ENTER_LEAVES lasts until the player gets off a frame later
enum { ENTER_NONE, ENTER_REQUESTED, ENTER_LEAVES };

// Functions of the scripts, of the system and of each model
enum {
    FUNCTION_START,
    FUNCTION_END,
    FUNCTION_MAIN, // starts again when it returns
    FUNCTION_TOUCHED,
    FUNCTION_TOUCHED_OK, // while the button is held
    FUNCTION_LEFT        // the player got off, or the actor has come along the track
};
// More functions of the system
enum { EVENT_HIGHWIND_INSIDE = 6, EVENT_ZOLOM_BITES, EVENT_TRACK_READY, EVENT_ENTER_CRATER };

typedef struct {
    s16 script;
    u8 waitFrames;
    u8 priority;
} WorldScriptCall;

typedef struct WorldActor {
    /* 0x00 */ struct WorldActor* next;
    /* 0x04 */ struct WorldActor* collide;
    /* 0x08 */ struct WorldActor* rider; // the one on it, or the propellers of the Highwind
    /* 0x0C */ VECTOR pos;
    /* 0x1C */ VECTOR previous;          // pos of the last frame
    /* 0x2C */ WorldScriptCall calls[4]; // scripts that wait for the running one
    /* 0x3C */ s16 angle;                // follows the direction smoothly
    /* 0x3E */ u16 turn;                 // added to the angle: the way around an obstacle, also smooth
    /* 0x40 */ s16 direction;            // where it looks
    /* 0x42 */ s16 ground;               // height of the ground below
    /* 0x44 */ s16 offsetY;              // only for the drawing
    /* 0x46 */ s16 script;               // the next word of the code, 0 when none runs
    /* 0x48 */ s16 drawnGround;          // lower near the horizon
    /* 0x4A */ s16 walkmesh;             // ground and flags of the triangle below
    /* 0x4C */ s16 walkDirection;        // of the steps in the scripts, which can also go backwards
    /* 0x4E */ s16 unused4E;             // only written
    /* 0x50 */ u8 model;
    /* 0x51 */ u8 flags;
    /* 0x52 */ u8 calledModel; // its script was started by this one
    /* 0x53 */ u8 frame;
    /* 0x54 */ u8 callDepth;
    /* 0x55 */ u8 walkSpeed; // 16 times as fast with ACTOR_FAST
    /* 0x56 */ u8 waitFrames;
    /* 0x57 */ u8 priority;      // of the running script, 0 for FUNCTION_START to FUNCTION_MAIN and when there is none
    /* 0x58 */ u8 frameDuration; // of the animation, in sixteenths of a step; below 16 it stops
    /* 0x59 */ u8 frameTime;     // steps since the last frame
    /* 0x5A */ u8 unused5A[2];
    /* 0x5C */ s8 sinkSpeed;                                        // of offsetY
    /* 0x5D */ s8 animation;                                        // 0 follows the movement, below 0 the first one
    /* 0x5E */ s8 kawaiType;                                        // KawaiType
    /* 0x5F */ s8 riseSpeed;                                        // of pos.vy, falls when it is negative
    /* 0x60 */ WorldStoredTriangle triangles[NUM_STORED_TRIANGLES]; // the last ones it stood on
    /* 0x90 */ POLY_FT4 shadow[2];
} WorldActor; // size: 0xE0

#define DEFAULT_FRAME_DURATION 32 // two steps for each frame of an animation

// Where a quad lies on the ground, from the camera target. The packet has room for it after the texture coordinates
#define GROUND_X(quad) ((quad)->pad1)
#define GROUND_Z(quad) ((quad)->pad2)

#define ABS(x) ((x) < 0 ? -(x) : (x))
#define PAD_ARROWS (PAD_UP | PAD_RIGHT | PAD_DOWN | PAD_LEFT)
#define DISTANCE(a, b) ((a) - (b) > 0 ? (a) - (b) : (b) - (a))
#define FULL_TURN 0x1000
#define HALF_TURN 0x800

// Sounds of ToggleAmbientSound
#define SOUND_BUGGY SFX_1EC
#define SOUND_TINY_BRONCO SFX_1ED

#define NUM_WORLD_POINTS 3 // positions which the scripts store

// Kinds of the ground, the low 5 bits of WorldTriangle.ground
enum {
    TERRAIN_GRASS,
    TERRAIN_FOREST,
    TERRAIN_SEA = 3,
    TERRAIN_FORD, // shallow water, which the buggy can cross
    TERRAIN_MARSH = 7,
    TERRAIN_DESERT = 8,
    TERRAIN_SNOW = 10,
    TERRAIN_RIVERSIDE, // between the ford and the dry ground
    TERRAIN_BRIDGE = 13,
    TERRAIN_ROPE_BRIDGE = 14, // swings
    TERRAIN_INLET = 18,       // where the submarine is boarded and left
    TERRAIN_QUICKSAND = 24,
    TERRAIN_JUNGLE = 25,
    TERRAIN_CRATER = 27, // the Highwind flies in, nobody can get off
    TERRAIN_QUICKSAND_EDGE = 28
};

#define CHUNK_SHIFT 13
#define CHUNK_SIZE (1 << CHUNK_SHIFT)
#define CHUNK_COLUMNS 36
#define CHUNK_ROWS 28
#define WORLD_WIDTH (CHUNK_COLUMNS * CHUNK_SIZE)
#define WORLD_HEIGHT (CHUNK_ROWS * CHUNK_SIZE)

// A block of the map file holds 4 x 4 chunks.
#define BLOCK_SHIFT (CHUNK_SHIFT + 2)
#define BLOCK_SIZE (1 << BLOCK_SHIFT)
#define BLOCK_BYTES 0xB800
#define BLOCK_SECTORS 23
#define BLOCK_COLUMNS 9
#define BLOCK_ROWS 7
#define BLOCK_PAUSE 5 // after a block until the next one is read, times g_WorldFrameSteps: in frames

WorldActor* g_WorldActiveActor;
WorldActor* g_WorldPlayer;
s16 g_WorldPlayerEvent;        // of the ground below the player
WorldActor g_WorldSystemActor; // runs the scripts without a model
WorldActor* g_WorldActors;     // the first of the list

typedef struct {
    // Last position on the WORLD ground plane (X, Z) and signed height Y. Bit fields give other code.
    /* 0x0 */ s32 xModelDir; // bits 0..18 X, 19..23 model, 24..31 upper eight bits of the 12-bit direction
    /* 0x4 */ s32 yz;        // bits 0..17 Z, 18..31 Y (arithmetic shift on restore)
} WorldSavedActor;           // size: 0x8

enum { LOADS_MAP, LOADS_MODEL = 2, LOADS_PARTY }; // kinds of loading; a higher one stops the lower

enum { WORLD_MAP_OVERWORLD, WORLD_MAP_UNUSED, WORLD_MAP_UNDERWATER, WORLD_MAP_SNOW }; // the map of 1 is an empty file
enum {
    WORLD_STATE_STARTING, // counts up from FIRST_FRAME, then WORLD_STATE_RUNNING follows at once
    WORLD_STATE_RUNNING,
    WORLD_STATE_MENU,
    WORLD_STATE_ENDING,
    WORLD_STATE_SINKING,
    WORLD_STATE_SURFACING,
    WORLD_STATE_UNDERWATER, // the map to load next
    WORLD_STATE_SURFACE,
    WORLD_STATE_FIELD, // starts the map again, as if the player came from a field
    WORLD_STATE_LEAVING
};
enum { WAIT_OFF, WAIT_START, WAIT_BLINKING, WAIT_STILL, WAIT_END }; // of the sign for slow loading

#define OVERWORLD_CEILING 2000
#define HIGHWIND_CEILING 4000

#define WORLD_OT_SIZE 0x1000
#define WORLD_OT_FAR 2500 // the sky; what is farther away is not drawn
#define DRAW_DISTANCE 30000
#define SEA_LEVEL (-3000)
#define MAX_TRIANGLES 0xD00 // of one frame
#define PALETTE_WORDS 0x200

typedef struct {
    /* 0x0000 */ DRAWENV draw;
    /* 0x005C */ DISPENV display;
    /* 0x0070 */ OT_TYPE ot[WORLD_OT_SIZE];
    /* 0x4070 */ POLY_GT3* triangles;
} WorldBuffer; // size: 0x4074

// WorldSetFadeIn and WorldSetFadeOut fade the screen
enum { FADE_SCREEN, FADE_SNOW1, FADE_SNOW2, NUM_FADES };
#define FADE_BLACK 1 // others fade to white

enum { MUSIC_OVERWORLD = 1, MUSIC_CHOCOBO, MUSIC_HIGHWIND, MUSIC_BATTLE, MUSIC_CHOCOBO_BATTLE };
#define NUM_WORLD_TRACKS 7
#define FIRST_LATE_TRACK 6 // the music of the last days goes on

enum { UI_MAP_SMALL, UI_MAP_LARGE, UI_MAP_OFF }; // g_WorldUiMode
#define NUM_MARKERS 6

WorldBuffer* g_WorldBuffer;
extern OT_TYPE* g_WorldOt; // the nearest entry of this frame
s32 g_WorldState;
s32 g_WorldProgress;
s32 g_WorldFrameSteps;
s32 g_WorldMapId;

#define NUM_BRIDGE_VERTICES 12

typedef struct {
    /* 0x0 */ s16 x; // of the middle, in the chunk
    /* 0x2 */ s16 z;
    /* 0x4 */ s16 angle;
    /* 0x6 */ s16 swing;
    /* 0x8 */ s8 vertices[NUM_BRIDGE_VERTICES]; // -1 ends the list
} WorldBridge;                                  // size: 0x14

#define NUM_WORLD_LIGHTS 16

typedef struct {
    /* 0x00 */ VECTOR position;
    /* 0x10 */ CVECTOR color; // cd: is it on?
    /* 0x14 */ CVECTOR skyTop;
    /* 0x18 */ CVECTOR skyBottom;
    /* 0x1C */ s32 range;  // how far behind the radius the light ends, in units of 1024
    /* 0x20 */ s32 radius; // where it starts to fade, in the same units
} WorldLight;              // size: 0x24

// Every word is an offset in bytes from the header. The short file, which follows a preload, lacks some of the images
typedef struct {
    /* 0x00 */ u32 models;
    /* 0x04 */ u32 textures;
    /* 0x08 */ u32 palettes; // then a list of images
    /* 0x0C */ u32 animations;
    /* 0x10 */ u32 scripts;
    /* 0x14 */ u32 music[NUM_WORLD_TRACKS];
} WorldDataHeader;

#define SECTION(file, offset) ((u32*)(file) + ((offset) >> 2))

extern s32 g_WorldDataFiles[];
extern s32 g_WorldRestFiles[];      // what is loaded when the textures are there already
extern s32 g_WorldMapQuarters[];    // groups of four blocks, one for each position
extern s32 g_WorldCharacterFiles[]; // pairs of sector and size
extern s32 g_WorldMapFiles[];
extern s32 g_WorldScriptFiles[];
extern Yamada g_WorldFieldTableFile;

// g_WorldPlayerStep: a submarine that has dived or surfaced goes forward when its place is not free
enum { STEP_NONE, STEP_FORWARD, STEP_REQUESTED };
enum { VIEW_HIGH, VIEW_LOW, VIEW_BEHIND, VIEW_AIRSHIP }; // VIEW_LOW: near, but never turned; nothing selects it

typedef struct WorldBlock {
    struct WorldBlock* next;
    s16 id;    // column + row * BLOCK_COLUMNS
    s16 index; // of a request: its place in g_WorldBlocks
} WorldBlock;

typedef struct {
    u16 width;
    u16 height;
    u16 x;
    u16 y;
    s32 offset;
} WorldTexture;

typedef union {
    struct {
        s32 size;
        u8 count;
        WorldTexture textures[1];
    } header;
    u8 bytes[1];
} WorldTextures;

typedef struct {
    u16 id;
    u16 start;
} WorldScriptFunction;

typedef struct {
    WorldScriptFunction functions[256]; // sorted by the id
    u16 code[0x3600];                   // 0x3A00 in the first release
} WorldScripts;

#endif
