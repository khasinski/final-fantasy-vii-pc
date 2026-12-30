#ifndef RETAIL_SNOW_COURSE_LAYOUT_H
#define RETAIL_SNOW_COURSE_LAYOUT_H

#include "tile.h"

// What every segment of the courses is, all courses in a row. See SnowCourse, whose pointers lead here.
extern u8 g_SnowSectionTiles[];
extern s32 g_SnowSectionModels[];
extern s16 g_SnowSectionHeadings[];
extern u8 g_SnowSectionFlags[];
extern u8 g_SnowSectionTilesAhead[];

#endif
