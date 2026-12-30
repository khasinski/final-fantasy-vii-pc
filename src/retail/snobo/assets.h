#ifndef RETAIL_SNOW_ASSETS_H
#define RETAIL_SNOW_ASSETS_H

// Bytes of the tables that come from the disc: the two games have their own.
#ifdef SNOW_SECOND_COURSE
#define g_SnowSectionFlags_SIZE 636
#define g_SnowSectionHeadings_SIZE 1272
#define g_SnowSectionModels_SIZE 2544
#define g_SnowSectionOrigins_SIZE 7632
#define g_SnowSectionTiles_SIZE 636
#define g_SnowSectionTilesAhead_SIZE 636
#define g_SnowTiles_SIZE 51272
#else
#define g_SnowSectionFlags_SIZE 601
#define g_SnowSectionHeadings_SIZE 1202
#define g_SnowSectionModels_SIZE 2404
#define g_SnowSectionOrigins_SIZE 7212
#define g_SnowSectionTiles_SIZE 601
#define g_SnowSectionTilesAhead_SIZE 601
#define g_SnowTiles_SIZE 67184
#endif

#endif
