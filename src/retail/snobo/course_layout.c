//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "assets.h"
#include "course_layout.h"

// The shape of the courses: the tiles, and the lists that put them together.

SnowTile g_SnowTiles[g_SnowTiles_SIZE / sizeof(SnowTile)]; // from the disc

u8 g_SnowSectionTiles[g_SnowSectionTiles_SIZE / sizeof(u8)]; // from the disc

s32 g_SnowSectionModels[g_SnowSectionModels_SIZE / sizeof(s32)]; // from the disc

SnowPoint g_SnowSectionOrigins[g_SnowSectionOrigins_SIZE / sizeof(SnowPoint)]; // from the disc

s16 g_SnowSectionHeadings[g_SnowSectionHeadings_SIZE / sizeof(s16)]; // from the disc

// SNOW_SEGMENT_*. One segment of the first game also has 0x40, which no code reads.
u8 g_SnowSectionFlags[g_SnowSectionFlags_SIZE / sizeof(u8)]; // from the disc

u8 g_SnowSectionTilesAhead[g_SnowSectionTilesAhead_SIZE / sizeof(u8)]; // from the disc
