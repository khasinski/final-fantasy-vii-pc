#ifndef RETAIL_SNOW_SYSTEM_H
#define RETAIL_SNOW_SYSTEM_H

#include "region.h"
#include "snow.h"
#include <libgte.h>
#include <libgpu.h>

typedef struct {
    s32 sector;
    s32 size;
} SnowFile;

// Pictures in the texture file.
#ifndef SNOW_SECOND_COURSE
#define SNOW_TEXTURE_COUNT 7
#elif defined(RETAIL_JP)
#define SNOW_TEXTURE_COUNT 16
#elif defined(RETAIL_JP_INT)
#define SNOW_TEXTURE_COUNT 17
#elif defined(RETAIL_USA) || defined(RETAIL_PAL)
#define SNOW_TEXTURE_COUNT 18
#else
#define SNOW_TEXTURE_COUNT 19
#endif

extern DRAWENV g_SnowDrawEnv[2];
extern DISPENV g_SnowDispEnv[2];
extern SnowFile g_SnowSoundFile;
extern SnowFile g_SnowTextureFile;
extern SnowFile g_SnowModelFile;
extern s32 g_SnowTextureOffsets[SNOW_TEXTURE_COUNT];

#endif
