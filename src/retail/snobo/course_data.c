//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "course_layout.h"

// The courses are pieces of one long row of segments. A course begins with a segment of that row and says which
// courses it joins.

#define COURSE(first, count, previous, next, nextBranch) \
    {count, 0, previous, next, nextBranch, {0}, &g_SnowSectionTiles[first], &g_SnowSectionFlags[first], \
     &g_SnowSectionTilesAhead[first], &g_SnowSectionModels[first], &g_SnowSectionHeadings[first], \
     &g_SnowSectionOrigins[first]}

SnowCourse g_SnowCourses[] = {
#ifdef SNOW_SECOND_COURSE
    COURSE(0, 8, SNOW_NO_COURSE, 1, 2),
    COURSE(8, 198, 0, 0, 0),
    COURSE(206, 9, 0, 3, 4),
    COURSE(215, 206, 2, 0, 0),
    COURSE(421, 215, 2, 0, 0),
#else
    COURSE(0, 301, SNOW_NO_COURSE, 1, 2),
    COURSE(301, 50, 0, 3, 4),
    COURSE(451, 50, 0, 5, 6),
    COURSE(351, 50, 1, 0, 0),
    COURSE(401, 50, 1, 0, 0),
    COURSE(501, 50, 2, 0, 0),
    COURSE(551, 50, 2, 0, 0),
#endif
};

// The names of the models that the tiles come from, by the number of the tile. No code uses them, but they explain the
// tiles: S and W are straight, J is a jump, B is the fork, L and R are bends, L to the right of the rider and R to the
// left. The digits are the slope (about 128 down for every 5), the angle of a bend in degrees and its radius in units
// of 256, two for each. A letter for the variant follows.
char* g_SnowTileNames[] = {
#ifdef SNOW_SECOND_COURSE
    "B150000N", "J100000A", "J300000A",
    "L052509A", "L101518A", "L103006A", "L103006T", "L151518A", "L152509A", "L153006A", "L153006D",
    "L153006E", "L153006F", "L203006A", "L203006B", "L203006C", "L304503A", "L304503B", "L304503C",
    "L451036A", "L451036B", "L451036C",
    "R051518A", "R052509A", "R101518A", "R103006T", "R151036A", "R151036B", "R151036C", "R151518A",
    "R152509A", "R153006A", "R153006D", "R153006E", "R153006F", "R301518A", "R304503A", "R304503B",
    "R451036A", "R451036B", "R451036C",
    "S000000A", "S050000A", "S100000A", "S100000P", "S150000A", "S200000A", "S250000A", "S300000A",
    "S300000H", "S300000I",
    "W050000B", "W100000U", "W100000V", "W150000A", "W150000B", "W150000C", "W150000M",
#else
    "B150000N", "J300000A",
    "L051518A", "L052509A", "L053006A", "L102509A", "L103006A", "L103006T", "L151518A", "L152509A",
    "L153006A", "L153006D", "L153006E", "L153006F", "L203006A", "L203006B", "L203006C", "L304503A",
    "L304503B", "L304503C", "L451036A", "L451036B", "L451036C",
    "R051518A", "R052509A", "R053006A", "R102509A", "R103006T", "R151036A", "R151036B", "R151036C",
    "R151518A", "R152509A", "R153006A", "R153006D", "R153006E", "R153006F", "R201518A", "R203006A",
    "R203006B", "R203006C", "R301518A", "R304503A", "R304503B", "R304503C",
    "S000000A", "S050000A", "S100000A", "S100000B", "S100000P", "S100000S", "S100000T", "S100000Z",
    "S150000A", "S200000A", "S200000K", "S200000Q", "S250000A", "S300000A", "S300000H", "S300000I",
    "W050000B", "W100000U", "W100000V", "W100000X", "W100000Y", "W100000Z", "W150000A", "W150000B",
    "W150000C", "W150000I", "W150000J", "W150000K", "W150000L", "W150000M", "W150000T",
#endif
};
