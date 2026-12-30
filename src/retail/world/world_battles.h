// The lists of the random battles
#ifndef WORLD_BATTLES_H
#define WORLD_BATTLES_H

#include "world_private.h"

#define NUM_REGIONS 16 // the first messages of the world map have their names in the same order
#define NUM_REGION_TERRAINS 4
#define SCENE_ID_BITS 10
#define SCENE_MASK ((1 << SCENE_ID_BITS) - 1)
#define SCENE(id, chance) ((chance) << SCENE_ID_BITS | (id)) // the chance is out of 64
#define RARITY(on, rarity) ((rarity) << 8 | (on))            // the higher, the longer it takes until a battle

typedef struct {
    u16 maxCloudLevel;
    u16 forestScene; // the jungle uses the next scene
} WorldYuffieBattle;

typedef struct {
    u16 scene;
    u16 rating;
} WorldChocoboRating;

typedef struct {
    /* 0x00 */ u16 rarity;        // RARITY
    /* 0x02 */ u16 normal[6];     // SCENE, also those below
    /* 0x0E */ u16 backAttack[2]; // half the chance with a mastered Pre-emptive, also for the pincer
    /* 0x12 */ u16 sideAttack;
    /* 0x14 */ u16 pincer;
    /* 0x16 */ u16 chocobo[4]; // out of 64 with a g_ChocoboRate of 16, the chances grow with it
    /* 0x1E */ u16 unused;
} WorldBattles; // size: 0x20

extern WorldYuffieBattle g_WorldYuffieBattles[8];
extern WorldChocoboRating g_WorldChocoboRatings[32];
extern WorldBattles g_WorldBattles[NUM_REGIONS][NUM_REGION_TERRAINS];
extern u8 g_WorldBattleTerrains[][NUM_REGION_TERRAINS];
extern u8 g_WorldYuffieChances[];

#endif
