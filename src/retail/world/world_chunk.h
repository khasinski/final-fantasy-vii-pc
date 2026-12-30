// The ground of the world map
#ifndef WORLD_CHUNK_H
#define WORLD_CHUNK_H

#include "world_private.h"

struct WorldTriangle {
    u8 vertices[3];
    u8 ground; // terrain in the low 5 bits, script above
    u8 uvs[6];
    u8 texture;
    u8 flags; // bit 0 belongs to the texture, then 5 bits of the region, TRIANGLE_ON_TRACK, tracks of chocobos
}; // size: 0xC

#define TRIANGLE_ON_TRACK 0x40 // of WorldTriangle.flags

// Parts of WorldTriangle.ground
#define TERRAIN(ground) ((ground) & 0x1F)
#define SCRIPT(ground) ((ground) & 0xE0) // SCRIPT_BLOCKED: nobody gets off there, except from the Tiny Bronco
#define SCRIPT_BLOCKED 0xE0
#define IS_ONE_OF(ground, terrains) (((terrains) >> TERRAIN(ground)) & 1)
#define TERRAINS_CHOCOBO 0x321B6F83 // of the wild one, a bit for each terrain

typedef struct WorldChunk {
    /* 0x00 */ struct WorldChunk* next;
    /* 0x04 */ WorldTriangle* triangles;
    /* 0x08 */ SVECTOR* vertices;
    /* 0x0C */ SVECTOR* normals;
    /* 0x10 */ s16 x;
    /* 0x12 */ s16 z;
    /* 0x14 */ s16 numTriangles;
    /* 0x16 */ s16 age; // frames spent waiting for its block to load
} WorldChunk;           // size: 0x18

#define CHUNK_POSITION(chunk) (*(s32*)&(chunk)->x) // x and z in one word, also of a WorldStoredTriangle

s32 WorldIsTerrainPassableByModel(s32 ground, u8 model);
s32 WorldFindTriangle(WorldChunk* chunk, SVECTOR* position, WorldStoredTriangle* last, s16* height,
                      WorldTriangle** triangle, s16* ground, u8 model);

WorldChunk* g_WorldChunks;
WorldChunk* g_WorldFreeChunks;
WorldChunk* g_WorldPlayerChunk;
WorldTriangle* g_WorldPlayerTriangle;
WorldChunk* g_WorldWaitingChunks;

#endif
