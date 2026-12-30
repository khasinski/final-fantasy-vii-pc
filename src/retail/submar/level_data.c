//! PSYQ=3.3 CC1=2.7.2 COMM=true

#include "submar.h"

// The enemies as they are before SubInitEnemies places them. The pointers are still numbers here.
#define ENEMY(x, speed, targetSpeed, flags, model, waypoint)                                                           \
    {{x, 8, -16}, 4096, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, speed, targetSpeed, flags, 0, 0, 0, 0, 0, {0, 0, 0},          \
     (SubModel*)(model), (SubWaypoint*)(waypoint)}

SubEnemy g_SubEnemies[SUB_ENEMIES] = {
    ENEMY(-8, 0, 4096, SUB_ENEMY_ALIVE, SUB_MODEL_LARGE, 0),
    ENEMY(-6, 0, 4608, SUB_ENEMY_ALIVE, SUB_MODEL_YELLOW, 5),
    ENEMY(-4, 0, 2048, SUB_ENEMY_ALIVE, SUB_MODEL_YELLOW, 10),
    ENEMY(-2, 0, 6144, SUB_ENEMY_ALIVE, SUB_MODEL_YELLOW, 14),
    ENEMY(0, 0, 3072, SUB_ENEMY_ALIVE, SUB_MODEL_YELLOW, 0),
    ENEMY(2, 0, 4096, SUB_ENEMY_ALIVE, SUB_MODEL_YELLOW, 5),
    ENEMY(4, 0, 8192, SUB_ENEMY_ALIVE, SUB_MODEL_YELLOW, 10),
    ENEMY(6, 4096, 4096, SUB_ENEMY_ALIVE, SUB_MODEL_YELLOW, 15),
    ENEMY(6, 4096, 4096, 0, SUB_MODEL_YELLOW, 15),
    ENEMY(6, 4096, 4096, 0, SUB_MODEL_YELLOW, 15),
    ENEMY(6, 4096, 4096, 0, SUB_MODEL_YELLOW, 15),
    ENEMY(6, 4096, 4096, 0, SUB_MODEL_YELLOW, 15),
};

// From here on the layout is that of the files of the levels, INITDAT0 to INITDAT5, which are read over it.
// Places are in squares of the map, angles 4096 to a turn, speeds have 12 bits of fraction.

// A flat ground with a higher rim, by the depth.
#define GROUND 55
#define RIM 51
#define TIMES_8(...)                                                                                                   \
    __VA_ARGS__, __VA_ARGS__, __VA_ARGS__, __VA_ARGS__, __VA_ARGS__, __VA_ARGS__, __VA_ARGS__, __VA_ARGS__
#define TIMES_62(...)                                                                                                  \
    TIMES_8(__VA_ARGS__), TIMES_8(__VA_ARGS__), TIMES_8(__VA_ARGS__), TIMES_8(__VA_ARGS__), TIMES_8(__VA_ARGS__),      \
        TIMES_8(__VA_ARGS__), TIMES_8(__VA_ARGS__), __VA_ARGS__, __VA_ARGS__, __VA_ARGS__, __VA_ARGS__, __VA_ARGS__,   \
        __VA_ARGS__
#define RIM_ROW RIM, TIMES_62(RIM), RIM
#define GROUND_ROW RIM, TIMES_62(GROUND), RIM

u8 g_SubFloorDepths[SUB_MAP_CELLS] = {RIM_ROW, TIMES_62(GROUND_ROW), RIM_ROW};

s32 g_SubTimeLimit = 10 * 60 * 60; // frames
s32 g_SubSeaLevel = 8;
s32 g_SubMinDepth = 0;
s32 g_SubMineCount = 350;
s32 g_SubSonarAuto = 1;
SubTorpedoSpec g_SubPlayerSpec = {1024, 0xC000, 0};
SubTorpedoSpec g_SubEnemySpec = {512, 0x4000, 0};
SubPlayerStart g_SubPlayerStart = {
    {0, 8, 0},      // pos, in squares
    SUB_PLAYER_HP,  // hp
    {0, 0, 0},      // rot
    0x3000,         // speed
    1,              // camera
    SUB_MODEL_BLUE, // model
};

#define ENEMY_START(x, y, z, hp, angle, speed, targetSpeed, model, waypoint)                                           \
    {{x, y, z}, hp, {0, angle, 0}, speed, targetSpeed, SUB_ENEMY_ALIVE, model, waypoint}

SubEnemyStart g_SubEnemyStarts[SUB_ENEMIES] = {
    ENEMY_START(20, 13, -25, 4096, -512, 0, 8192, SUB_MODEL_YELLOW, 0),
    ENEMY_START(-8, 13, -15, 4096, 1024, 0, 8192, SUB_MODEL_YELLOW, 2),
    ENEMY_START(-22, 13, -26, 4096, 1024, 0, 8192, SUB_MODEL_YELLOW, 4),
    ENEMY_START(0, 10, -14, 4096, -1024, 0, 8192, SUB_MODEL_YELLOW, 6),
    ENEMY_START(19, 12, -4, 4096, -1024, 0, 9830, SUB_MODEL_YELLOW, 8),
    ENEMY_START(0, 8, 8, 4096, -1024, 0, 12288, SUB_MODEL_YELLOW, 12),
    ENEMY_START(30, 13, 7, 4096, 0, 0, 6144, SUB_MODEL_YELLOW, 21),
    ENEMY_START(6, 12, 31, 6000, 1024, 0, 8192, SUB_MODEL_LARGE, 26),
    ENEMY_START(-3, 11, 27, 5000, 512, 0, 9830, SUB_MODEL_RED, 40),
    ENEMY_START(29, 12, 24, 4096, -1024, 0, 8192, SUB_MODEL_YELLOW, 41),
    ENEMY_START(-20, 10, 10, 4096, 0, 4096, 8192, SUB_MODEL_YELLOW, 45),
    ENEMY_START(0, 9, 20, 4096, 1024, 4096, 12288, SUB_MODEL_YELLOW, 16),
};

// The routes begin at 0x1800 in the file; the room before them is empty.
u8 g_SubLevelFree[1388] = {0};

// The points of the routes. Each block is a round trip: its last point leads back to the first one.
#define WAYPOINT(x, y, z, radius, speed, next) {{x, y, z}, radius, speed, {next}, 0}

SubWaypoint g_SubWaypoints[SUB_WAYPOINTS] = {
    // 0
    WAYPOINT(-6, 15, -22, 128, 9830, 1),
    WAYPOINT(-6, 12, -16, 128, 6144, 2),
    WAYPOINT(22, 15, -14, 128, 8192, 3),
    WAYPOINT(22, 12, -24, 128, 6144, 0),
    // 4
    WAYPOINT(7, 14, -25, 128, 9830, 5),
    WAYPOINT(4, 12, -14, 128, 9830, 6),
    WAYPOINT(-25, 9, -15, 128, 8192, 7),
    WAYPOINT(-26, 13, -24, 128, 9830, 4),
    // 8
    WAYPOINT(-4, 14, -4, 128, 12288, 9),
    WAYPOINT(-4, 8, -13, 128, 9830, 10),
    WAYPOINT(18, 9, -13, 128, 9830, 11),
    WAYPOINT(13, 15, -4, 128, 6144, 8),
    // 12
    WAYPOINT(-16, 8, 8, 192, 12288, 13),
    WAYPOINT(16, 8, -20, 192, 12288, 14),
    WAYPOINT(-16, 8, -20, 192, 12288, 15),
    WAYPOINT(16, 8, 8, 192, 14000, 12),
    // 16
    WAYPOINT(16, 9, 20, 192, 12288, 17),
    WAYPOINT(-16, 9, -8, 192, 12288, 18),
    WAYPOINT(16, 9, -8, 192, 12288, 19),
    WAYPOINT(-16, 9, 20, 192, 14000, 16),
    // 20
    WAYPOINT(31, 13, 10, 128, 6144, 21),
    WAYPOINT(18, 14, 10, 128, 6144, 22),
    WAYPOINT(11, 13, 10, 128, 14000, 23),
    WAYPOINT(-3, 13, 10, 128, 6144, 24),
    WAYPOINT(-3, 13, 4, 128, 8192, 25),
    WAYPOINT(30, 13, 4, 128, 6144, 20),
    // 26
    WAYPOINT(11, 15, 30, 128, 12288, 27),
    WAYPOINT(18, 14, 23, 128, 12288, 28),
    WAYPOINT(16, 15, 18, 128, 9830, 29),
    WAYPOINT(12, 16, 13, 128, 9830, 30),
    WAYPOINT(15, 15, 9, 128, 9830, 31),
    WAYPOINT(14, 16, 6, 128, 9830, 32),
    WAYPOINT(13, 14, 1, 128, 9830, 33),
    WAYPOINT(8, 13, -3, 128, 12288, 34),
    WAYPOINT(-5, 12, -4, 128, 14000, 35),
    WAYPOINT(-7, 10, 1, 128, 12288, 36),
    WAYPOINT(-3, 12, 12, 128, 9830, 37),
    WAYPOINT(-5, 13, 17, 128, 16000, 38),
    WAYPOINT(-3, 12, 23, 128, 16000, 39),
    WAYPOINT(-3, 11, 27, 128, 12288, 40),
    WAYPOINT(6, 13, 29, 128, 12288, 26),
    // 41
    WAYPOINT(12, 11, 22, 128, 8192, 42),
    WAYPOINT(0, 10, 23, 128, 9830, 43),
    WAYPOINT(0, 10, 17, 128, 8192, 44),
    WAYPOINT(15, 11, 18, 128, 9830, 41),
    // 45
    WAYPOINT(-19, 12, 14, 128, 8192, 46),
    WAYPOINT(-22, 12, 22, 128, 6144, 47),
    WAYPOINT(-17, 13, 24, 128, 2457, 48),
    WAYPOINT(-20, 14, 26, 128, 2457, 49),
    WAYPOINT(-22, 14, 27, 128, 2457, 50),
    WAYPOINT(-21, 15, 30, 128, 2457, 51),
    WAYPOINT(-18, 12, 30, 128, 2457, 52),
    WAYPOINT(-4, 12, 30, 128, 4096, 53),
    WAYPOINT(-1, 15, 20, 128, 8192, 54),
    WAYPOINT(-7, 15, -1, 128, 9830, 55),
    WAYPOINT(-17, 15, -1, 128, 8192, 56),
    WAYPOINT(-16, 14, 8, 128, 9830, 45),
    // 57
    WAYPOINT(0, 12, -7, 128, 4096, 58),
    WAYPOINT(2, 11, 6, 128, 16000, 59),
    WAYPOINT(-9, 10, 3, 128, 4096, 60),
    WAYPOINT(-10, 12, -3, 128, 8192, 61),
    WAYPOINT(1, 10, -8, 128, 8192, 62),
    WAYPOINT(0, 12, -7, 128, 8192, 57),
};
