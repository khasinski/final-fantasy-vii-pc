// Sprites of the world map: smoke, splashes, dust
#ifndef WORLD_SPRITE_H
#define WORLD_SPRITE_H

#include "world_private.h"

typedef struct WorldSprite {
    /* 0x00 */ struct WorldSprite* next;
    /* 0x04 */ VECTOR position;
    /* 0x14 */ s16 speedX;
    /* 0x16 */ s16 speedY;
    /* 0x18 */ s16 speedZ;
    /* 0x1A */ s16 angle;
    /* 0x1C */ u8 frame;
    /* 0x1D */ u8 frameTime;
    /* 0x1E */ u8 flat; // lies on the ground, others face the camera
    /* 0x1F */ u8 gravity;
    /* 0x20 */ s16 brightness;
    /* 0x24 */ POLY_FT4 prims[2];
} WorldSprite;

// Set once a sprite is at its brightest or falls; the position has a word to spare
#define HAS_PEAKED(sprite) ((sprite)->position.pad)

typedef struct {
    u8 frame;
    u8 flat;
    u16 unused; // always 0
} WorldSpriteKind;

// Index into g_WorldSpriteKinds. The names say where a sprite is used. 20 to 23 are EFFECT_ABOVE_1 to
// EFFECT_ABOVE_RISING, the other numbers left out are used by no code.
enum {
    SPRITE_WASH, // of the Highwind low over water
    SPRITE_WASH_MIRRORED,
    SPRITE_FOOTPRINT, // in snow
    SPRITE_FOOTPRINT_OTHER,
    SPRITE_CHOCOBO_FOOTPRINT,
    SPRITE_CHOCOBO_SNOW, // thrown up by its feet
    SPRITE_CHOCOBO_DUST,
    SPRITE_GROWING, // rises and grows
    SPRITE_DESERT_DUST,
    SPRITE_BRONCO_WAKE,
    SPRITE_FOREST,
    SPRITE_MARSH = 12,
    SPRITE_CHOCOBO_SPLASH,
    SPRITE_BUGGY_FOREST,
    SPRITE_BUGGY_SPLASH,
    SPRITE_BUGGY_DUST,
    SPRITE_BUBBLES,
    SPRITE_SHIP_WAKE,
    SPRITE_RING = 28,        // 8 parts, one for every eighth of the turn
    SPRITE_SIDE_ENGINE = 36, // of the Highwind; 3 pictures each, added to the background
    SPRITE_SIDE_ENGINE_MIRRORED = 39,
    SPRITE_REAR_ENGINE = 42,
    SPRITE_SUBMARINE_WAKE = 45, // 4 pictures
    SPRITE_THROWN = 49,
    SPRITE_ENGINE_SMOKE = 50, // 6 pictures, subtracted from the background
    SPRITE_DRIFTING = 56,
    SPRITE_FRONT_SMALL,
    SPRITE_FRONT
};

// Effects that the scripts of the world map start. EFFECT_ABOVE_ is the number of the sprite too.
enum {
    EFFECT_RING = 1, // moves outwards on the ground
    EFFECT_THROWN,   // flies up near the actor and falls, sideways only along the x axis
    EFFECT_DRIFTING, // rises behind the actor, then sinks
    EFFECT_FRONT_SMALL,
    EFFECT_FRONT,
    EFFECT_GROWING,
    EFFECT_ABOVE_1 = 20, // stays above the actor
    EFFECT_ABOVE_2,
    EFFECT_ABOVE_3,
    EFFECT_ABOVE_RISING
};

typedef struct {
    u8 time;  // with FRAME_FIRST
    u8 flags; // blending in the low 2 bits, then a FRAME_ kind
    u8 width; // in units of 16
    u8 height;
    u8 u0;
    u8 v0;
    u8 u1;
    u8 v1;
    s32 clut;
} WorldSpriteFrame; // size: 0xC

// Where the next sprite starts, in the scratchpad
#define EMITTER_POSITION ((VECTOR*)PSX_SCRATCHPAD(0x000))
#define EMITTER_SPEED ((SVECTOR*)PSX_SCRATCHPAD(0x010))
#define EMITTER_OFFSET ((SVECTOR*)PSX_SCRATCHPAD(0x018))
#define EMITTER_ANGLE (*(u16*)PSX_SCRATCHPAD(0x020))

enum { FRAME_FIRST = 0x80 };
enum {
    FRAME_GROW = 4,
    FRAME_LIGHT_UP = 8,
    FRAME_FALL = 12, // jumps up first; no frame has it
    FRAME_FADE_FAST = 16,
    FRAME_FADE = 20,
    FRAME_REPEAT = 24, // starts again without end; the size grows to 32
    FRAME_KIND = 0x1C
};

// An effect which starts again and again at the place of a model
typedef struct {
    s8 model;
    s8 effect;   // EFFECT_
    s8 interval; // frames, 0 when it is off
    s8 timer;
} WorldSmoke;

#define NUM_SPRITES 32

WorldSprite g_WorldSpritePool[NUM_SPRITES];
WorldSmoke g_WorldSmoke[2];
WorldSprite* g_WorldFreeSprites;
WorldSprite* g_WorldSprites;
WorldSprite* g_WorldFinishedSprites;
WorldSprite* g_WorldLastFinishedSprite;
u32 g_WorldSpriteTime;
extern WorldSpriteKind g_WorldSpriteKinds[];
extern WorldSpriteFrame g_WorldSpriteFrames[];

void WorldSpriteCreate(s16 offsetAngle, s16 speedAngle, s16 kind, u8 gravity);

#endif
