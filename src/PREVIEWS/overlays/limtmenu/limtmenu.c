//! PSYQ=3.3 CC1=2.7.2
#include "menu/menu.h"

#define NUM_LIMIT_LEVELS 4
#define LIMITS_PER_LEVEL 3

typedef enum {
    LIMIT_STATE_SET_LEVEL,   // choosing the level to use
    LIMIT_STATE_COMMAND,     // "Set" or "Check"
    LIMIT_STATE_CHECK_LEVEL, // choosing the level to look at
    LIMIT_STATE_CHECK_LIMIT, // reading the descriptions of its techniques
    LIMIT_STATE_CONFIRM,     // asks whether to change the level, which empties the gauge
} LimitMenuState;

// Rows of g_LimitText, after the names of the four levels.
typedef enum {
    LIMIT_TEXT_SET_HELP = 4,
    LIMIT_TEXT_SET = 5,
    LIMIT_TEXT_CHECK = 6,
    LIMIT_TEXT_CONFIRM = 7, // three lines
    LIMIT_TEXT_YES = 10,
    LIMIT_TEXT_NO = 11,
    LIMIT_TEXT_DONE = 12,
    LIMIT_TEXT_CHECK_HELP = 13,
} LimitText;

#ifndef LIMIT_TEXT_SIZE
#define LIMIT_COMMAND_WIDTH 48
#define LIMIT_LEVEL_X 250
#define LIMIT_CONFIRM_X 18
#define LIMIT_CONFIRM_NEXT_X 14
#endif

s32 g_LimitFlag = 0; // unused in the original
// by limit command id
AttackData g_LimitAttackData[128] = {
    {255, 255, 0, 255, 0, -1, {50, 50}, 19, 0, 17, 48, 255, 255, 255, 255, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {52, 52}, 19, 1, 17, 52, 255, 63, 255, 255, 0x2000000, 0, 65535},
    {255, 255, 0, 255, 0, -1, {51, 51}, 19, 2, 17, 56, 255, 255, 26, 122, 0xFFFFFFFF, 0, 65471},
    {255, 255, 0, 255, 0, -1, {53, 53}, 19, 3, 17, 70, 255, 255, 255, 255, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {54, 54}, 151, 4, 17, 26, 255, 255, 0, 6, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {57, 57}, 23, 5, 17, 0, 255, 63, 24, 120, 1, 0, 65535},
    {255, 255, 0, 255, 0, -1, {59, 60}, 151, 6, 17, 12, 255, 255, 0, 15, 0xFFFFFFFF, 0, 57343},
    {255, 255, 0, 255, 0, -1, {70, 70}, 19, 7, 17, 52, 255, 255, 255, 255, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {72, 72}, 23, 8, 17, 54, 255, 255, 255, 255, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {73, 73}, 19, 9, 35, 32, 255, 255, 255, 255, 0xFFFFFFFF, 32, 65534},
    {255, 255, 0, 255, 0, -1, {75, 75}, 19, 10, 17, 0, 255, 63, 255, 255, 1, 0, 65535},
    {255, 255, 0, 255, 0, -1, {77, 77}, 23, 11, 17, 35, 255, 255, 255, 255, 0xFFFFFFFF, 0, 57343},
    {255, 255, 0, 255, 0, -1, {78, 78}, 151, 12, 17, 8, 255, 255, 0, 18, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {79, 79}, 151, 13, 17, 20, 255, 255, 0, 10, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {90, 90}, 21, 14, 36, 16, 255, 255, 255, 255, 0xFFFFFFFF, 512, 65535},
    {255, 255, 0, 255, 0, -1, {91, 91}, 23, 15, 34, 0, 255, 63, 255, 255, 1152, 0, 65535},
    {255, 255, 0, 255, 0, -1, {94, 94}, 21, 16, 34, 0, 255, 127, 255, 255, 0x36807EFC, 0, 65535},
    {255, 255, 0, 255, 0, -1, {98, 98}, 21, 17, 0, 255, 255, 255, 20, 255, 0xFFFFFFFF, 32768, 65535},
    {255, 255, 0, 255, 0, -1, {96, 96}, 21, 18, 34, 0, 255, 63, 255, 255, 0x1000000, 0, 65535},
    {255, 255, 0, 255, 0, -1, {97, 97}, 21, 19, 8, 32, 255, 127, 255, 255, 1, 512, 63487},
    {255, 255, 0, 255, 0, -1, {99, 99}, 21, 20, 8, 32, 255, 63, 255, 255, 0x1000000, 512, 65535},
    {255, 255, 0, 255, 0, -1, {62, 62}, 151, 21, 177, 20, 255, 255, 19, 255, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {66, 66}, 151, 21, 177, 22, 255, 255, 19, 255, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {64, 64}, 151, 21, 177, 24, 255, 255, 19, 255, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {65, 65}, 151, 21, 177, 26, 255, 255, 19, 255, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {67, 67}, 151, 21, 177, 28, 255, 255, 19, 255, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {68, 68}, 151, 21, 177, 30, 255, 255, 19, 255, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {69, 69}, 151, 21, 177, 42, 255, 255, 19, 255, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {100, 100}, 19, 28, 17, 52, 255, 255, 255, 255, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {101, 101}, 19, 29, 17, 20, 255, 255, 255, 255, 0xFFFFFFFF, 0, 65487},
    {255, 255, 0, 255, 0, -1, {103, 103}, 23, 30, 17, 56, 255, 5, 255, 255, 1, 0, 65535},
    {255, 255, 0, 255, 0, -1, {104, 104}, 23, 31, 17, 36, 255, 255, 255, 255, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {106, 106}, 151, 32, 17, 23, 255, 7, 0, 6, 1, 0, 65535},
    {255, 255, 0, 255, 0, -1, {108, 108}, 151, 33, 17, 18, 255, 255, 0, 8, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {109, 109}, 151, 34, 17, 11, 255, 255, 0, 18, 0xFFFFFFFF, 0, 65535},
    {255, 39, 0, 255, 0, 35, {80, 80}, 19, 35, 17, 48, 255, 255, 255, 255, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {81, 81}, 0, 36, 34, 0, 255, 63, 23, 160, 0x800100, 0, 65535},
    {255, 255, 0, 255, 0, -1, {83, 83}, 19, 37, 17, 20, 255, 255, 255, 255, 0xFFFFFFFF, 0, 65487},
    {255, 255, 0, 255, 0, -1, {85, 85}, 151, 38, 17, 10, 255, 255, 0, 10, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {86, 86}, 21, 39, 34, 0, 255, 63, 22, 150, 256, 0, 65535},
    {255, 255, 0, 255, 0, -1, {88, 88}, 151, 40, 17, 30, 255, 255, 0, 5, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {89, 89}, 23, 41, 17, 125, 255, 255, 255, 255, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {120, 120}, 19, 42, 104, 255, 255, 255, 255, 255, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {121, 121}, 19, 70, 17, 255, 255, 255, 8, 255, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {122, 122}, 23, 44, 0, 255, 255, 255, 15, 255, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {130, 130}, 0, 45, 0, 255, 255, 255, 3, 0, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {132, 132}, 0, 46, 0, 255, 255, 255, 3, 1, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {134, 134}, 0, 47, 0, 255, 255, 255, 3, 2, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {136, 136}, 0, 48, 0, 255, 255, 255, 3, 3, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {110, 110}, 19, 49, 17, 50, 255, 255, 255, 255, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {115, 115}, 21, 50, 36, 16, 255, 255, 255, 255, 0xFFFFFFFF, 512, 65535},
    {255, 255, 0, 255, 0, -1, {113, 113}, 23, 51, 17, 48, 255, 255, 255, 255, 0xFFFFFFFF, 8, 65535},
    {255, 255, 0, 255, 0, -1, {114, 114}, 151, 52, 17, 10, 255, 255, 0, 10, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {116, 116}, 23, 53, 17, 28, 255, 255, 255, 255, 0xFFFFFFFF, 0, 56319},
    {255, 255, 0, 255, 0, -1, {118, 118}, 151, 54, 17, 10, 255, 255, 0, 15, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {119, 119}, 23, 55, 17, 128, 255, 255, 255, 255, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {126, 126}, 21, 56, 34, 0, 255, 255, 16, 255, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {123, 123}, 21, 57, 8, 32, 255, 255, 255, 255, 0xFFFFFFFF, 512, 65535},
    {255, 255, 0, 255, 0, -1, {124, 124}, 23, 58, 17, 80, 255, 255, 255, 255, 0xFFFFFFFF, 0, 65535},
    {255, 255, 0, 255, 0, -1, {125, 125}, 21, 59, 34, 0, 255, 63, 255, 255, 0x40000000, 0, 65535},
    {255, 255, 0, 255, 0, -1, {128, 128}, 21, 60, 34, 0, 255, 63, 255, 255, 1, 0, 65407},
    {255, 255, 0, 255, 0, -1, {129, 129}, 23, 61, 34, 0, 255, 63, 255, 255, 1, 0, 65407},
    {120, 37, 0, 255, 0, 35, {127, 127}, 19, 255, 17, 24, 255, 255, 255, 255, 0xFFFFFFFF, 0, 65535},
    {100, 255, 0, 255, 0, -1, {131, 131}, 23, 63, 34, 60, 255, 255, 255, 255, 0xFFFFFFFF, 1, 65535},
    {120, 44, 0, 255, 0, 20, {138, 138}, 19, 255, 17, 42, 255, 255, 255, 255, 0xFFFFFFFF, 0, 65535},
    {100, 255, 0, 255, 0, -1, {133, 133}, 23, 65, 34, 70, 255, 255, 255, 255, 0xFFFFFFFF, 4, 65535},
    {120, 35, 0, 255, 0, 226, {139, 139}, 19, 255, 17, 8, 255, 255, 0, 5, 0xFFFFFFFF, 0, 65535},
    {100, 255, 0, 255, 0, -1, {135, 135}, 19, 67, 34, 0, 255, 63, 255, 255, 6348, 0, 65535},
    {120, 25, 0, 255, 0, 419, {147, 147}, 23, 255, 17, 40, 255, 255, 255, 255, 0xFFFFFFFF, 0, 65535},
    {100, 255, 0, 255, 0, -1, {137, 137}, 23, 69, 34, 0, 255, 7, 24, 121, 1, 0, 65535},
    {255, 255, 255, 255, 0, -1, {65535, 65535}, 23, 77, 17, 50, 255, 255, 255, 255, 0xFFFFFFFF, 0, 65535},
    {100, 255, 255, 255, 0, -1, {65535, 65535}, 23, 78, 34, 90, 255, 255, 255, 255, 0xFFFFFFFF, 0, 65535},
    {255, 255, 255, 255, 0, -1, {65535, 65535}, 22, 79, 17, 16, 255, 255, 255, 255, 0xFFFFFFFF, 16384, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
    {255, 255, 255, 255, 65535, -1, {65535, 65535}, 255, 255, 255, 255, 255, 255, 255, 255, 0xFFFFFFFF, 65535, 65535},
};
u8 g_LimitEmptyText[4] = {255, 0, 0, 0}; // unused in the original
#ifdef LIMIT_TEXT_SIZE
#include "../../../retail/limtmenu/labels.inc"
#else
u8 g_LimitText[14][25] = {
    {0xBF, 0xB8, 0xC9, 0xB8, 0xBF, 0x3F, 0x34, 0xFF} /* "ＬＥＶＥＬ　１" */,
    {0xBF, 0xB8, 0xC9, 0xB8, 0xBF, 0x3F, 0x35, 0xFF} /* "ＬＥＶＥＬ　２" */,
    {0xBF, 0xB8, 0xC9, 0xB8, 0xBF, 0x3F, 0x36, 0xFF} /* "ＬＥＶＥＬ　３" */,
    {0xBF, 0xB8, 0xC9, 0xB8, 0xBF, 0x3F, 0x37, 0xFF} /* "ＬＥＶＥＬ　４" */,
    {0xB5, 0xC5, 0xB8, 0xB4, 0xBE, 0x3F, 0xBF, 0xB8, 0xC9, 0xB8, 0xBF, 0x9B, 0x5A, 0x9C, 0x66, 0x57, 0x65, 0x4F, 0x1F, 0x55, 0x6D, 0x3E, 0xFF} /* "ＢＲＥＡＫ　ＬＥＶＥＬをセットしてください。" */,
    {0x5A, 0x9C, 0x66, 0xFF} /* "セット" */,
    {0x60, 0xAA, 0x9C, 0x4E, 0xFF} /* "チェック" */,
    {0xB5, 0xC5, 0xB8, 0xB4, 0xBE, 0x3F, 0xBF, 0xB8, 0xC9, 0xB8, 0xBF, 0x9B, 0x4B, 0x6F, 0x8B, 0x67, 0x3D, 0xFF} /* "ＢＲＥＡＫ　ＬＥＶＥＬをかえると、" */,
    {0x88, 0x7E, 0x9C, 0x66, 0x31, 0x6C, 0x98, 0x66, 0x0B, 0x33, 0x4B, 0x87, 0x75, 0x73, 0x89, 0x7D, 0x59, 0xFF} /* "リミットポイントが０からになります" */,
    {0xB5, 0xC5, 0xB8, 0xB4, 0xBE, 0x3F, 0xBF, 0xB8, 0xC9, 0xB8, 0xBF, 0x9B, 0x4B, 0x6F, 0x7D, 0x59, 0x4B, 0xAF, 0xFF} /* "ＢＲＥＡＫ　ＬＥＶＥＬをかえますか？" */,
    {0x41, 0x6D, 0xFF} /* "はい" */,
    {0x6D, 0x6D, 0x6F, 0xFF} /* "いいえ" */,
    {0x88, 0x7E, 0x9C, 0x66, 0x5A, 0x9C, 0x66, 0xAE, 0xFF} /* "リミットセット！" */,
    {0xBF, 0xB8, 0xC9, 0xB8, 0xBF, 0x9B, 0x6F, 0x87, 0x99, 0x25, 0x4F, 0x1F, 0x55, 0x6D, 0x3E, 0xFF} /* "ＬＥＶＥＬをえらんでください。" */,
};
#endif
s32 g_LimitMenuState = -1;
MenuRect g_LimitWindows[4] = {
    {0, 5, 364, 56},
    {0, 61, 364, 24},
    {0, 81, 364, 143},
#if defined(RETAIL_PAL_FR)
    {78, 37, 209, 83},
#elif defined(RETAIL_PAL_ES)
    {76, 37, 213, 83},
#else
    {88, 37, 189, 83},
#endif
};
LimitGaugeColor g_LimitGaugeColors[8] = {LIMIT_GAUGE_COLORS};
MenuTable g_LimitMenuTables[10]; // by LimitMenuState
s32 g_LimitPartySlot;

#include "../menu_sound.inc"

void LIMTMENU_Init(void) {
    SysMenuSetCursorMovement(&g_LimitMenuTables[LIMIT_STATE_SET_LEVEL], 0, 0, 2, 2, 0, 0, 2, 2, 0, 0, WRAP_SAME,
                             WRAP_SAME, SCROLL_NONE);
    SysMenuSetCursorMovement(&g_LimitMenuTables[LIMIT_STATE_COMMAND], 0, 0, 2, 1, 0, 0, 2, 1, 0, 0, WRAP_SAME,
                             WRAP_NONE, SCROLL_NONE);
    g_LimitMenuState = LIMIT_STATE_COMMAND;
    g_LimitPartySlot = g_MenuPartySlot;
}

// Draws the character, the limit gauge (flashing when full, in another colour
// for sadness and fury), the current limit level and the two commands.
static void LimitDrawHeader(s32 frame) {
    RECT rect;
    s32 charId;
    s32 r;
    s32 g;
    s32 b;

    SysMenuDrawPartyStatus(62, 14, g_LimitPartySlot);
    SysMenuDrawPartyPortrait(10, 9, g_LimitPartySlot);
#ifdef LIMIT_TEXT_SIZE
    SysMenuDrawString(186, 14, g_MenuLabels[LABEL_LIMIT_LEVEL], TEXT_WHITE);
#endif
    charId = (u8)g_BattleCharIdToCharId[Savemap.partyID[g_LimitPartySlot]]; // GCC only matches with the cast
    if (Savemap.party[charId].limit_charge == LIMIT_GAUGE_FULL) {
        r = g_LimitGaugeColors[(frame >> 1) & 7].r;
        g = g_LimitGaugeColors[(frame >> 1) & 7].g;
        b = g_LimitGaugeColors[(frame >> 1) & 7].b;
    } else if (Savemap.party[charId].status_flags & STATUS_SADNESS) {
        r = g_LimitGaugeColors[LIMIT_COLOR_SADNESS].r;
        g = g_LimitGaugeColors[LIMIT_COLOR_SADNESS].g;
        b = g_LimitGaugeColors[LIMIT_COLOR_SADNESS].b;
    } else if (Savemap.party[charId].status_flags & STATUS_FURY) {
        r = g_LimitGaugeColors[LIMIT_COLOR_FURY].r;
        g = g_LimitGaugeColors[LIMIT_COLOR_FURY].g;
        b = g_LimitGaugeColors[LIMIT_COLOR_FURY].b;
    } else {
        r = 128;
        g = 32;
        b = 80;
    }
#ifndef LIMIT_TEXT_SIZE
    SysMenuDraw8widthFont(202, 43, g_LimitText[LIMIT_TEXT_SET], TEXT_WHITE);
    SysMenuDraw8widthFont(250, 43, g_LimitText[LIMIT_TEXT_CHECK], TEXT_WHITE);
    SysMenuDraw8widthFont(186, 16, g_MenuLabels[LABEL_LIMIT_LEVEL], TEXT_WHITE);
#endif
    SysMenuDrawProgressBar(203, 26, Savemap.party[charId].limit_charge * LEVEL_BAR_WIDTH / 256, 6, r, g, b);
    SysMenuDrawTexturedRect(202, 25, 136, 8, 64, 8, 7, 0);
    SysMenuDrawDigitsWithoutLeadingZeroes(
        LIMIT_LEVEL_X, 16, Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[g_LimitPartySlot]]].limit_level, 1,
        TEXT_WHITE);
    setRECT(&rect, 0, 0, 256, 256);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(1), &rect);
#ifdef LIMIT_TEXT_SIZE
    SysMenuDrawString(202, 43, g_LimitText[LIMIT_TEXT_SET], TEXT_WHITE);
    SysMenuDrawString(202 + LIMIT_COMMAND_WIDTH, 43, g_LimitText[LIMIT_TEXT_CHECK], TEXT_WHITE);
#endif
}

static inline s32 LimitCheckRowY(s32 row) { return row * 16 + 45; }
static inline s32 LimitLevelRowY(s32 row) { return row * 64 + 6; }
static inline s32 LimitCheckLevelY(s32 row) { return row * 64 + 4; }
static inline s32 LimitNameRowY(s32 row) { return row * 16 + 8; }

// Returns nothing, but GCC only matches with s32.
s32 LIMTMENU_Update(s32 frame) {
    RECT rect;
    u8 hasLevel[NUM_LIMIT_LEVELS];
    const char* name;
    s32 i;
    s32 j;
    s32 k;
    s32 color;
    s32 count;
    AttackData* attacks;

    attacks = g_LimitAttackData;
    for (j = 0; j < NUM_LIMIT_LEVELS; j++) {
        hasLevel[j] = 0;
        for (i = 0; i < LIMITS_PER_LEVEL; i++) {
            if ((Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[g_LimitPartySlot]]].limit_learn >>
                 (j * LIMITS_PER_LEVEL + i)) &
                1) {
                hasLevel[j] = 1;
            }
        }
    }
    SysMenuDrawMenuList(g_MenuRenderBufferIndex);
    if (SysMenuGetMenuListState() == MENU_LIST_CLOSED) {
        switch (g_LimitMenuState) {
        case LIMIT_STATE_SET_LEVEL:
            if (frame & 2) {
                SysMenuDrawCursor(g_LimitMenuTables[LIMIT_STATE_COMMAND].column * LIMIT_COMMAND_WIDTH + 176, 44);
            }
            SysMenuDrawCursor(g_LimitMenuTables[LIMIT_STATE_SET_LEVEL].column * 166,
                              g_LimitWindows[1].y + LimitLevelRowY(g_LimitMenuTables[LIMIT_STATE_SET_LEVEL].row) + 32);
            SysMenuDrawString(24, g_LimitWindows[1].y + 6, g_LimitText[LIMIT_TEXT_SET_HELP], TEXT_WHITE);
            break;
        case LIMIT_STATE_COMMAND:
            SysMenuDrawCursor(g_LimitMenuTables[LIMIT_STATE_COMMAND].column * LIMIT_COMMAND_WIDTH + 176, 44);
            break;
        case LIMIT_STATE_CHECK_LEVEL:
            if (frame & 2) {
                SysMenuDrawCursor(g_LimitMenuTables[LIMIT_STATE_COMMAND].column * LIMIT_COMMAND_WIDTH + 176, 44);
            }
            SysMenuDrawCursor(g_LimitMenuTables[LIMIT_STATE_CHECK_LEVEL].column * 166,
                              g_LimitWindows[1].y + LimitLevelRowY(g_LimitMenuTables[LIMIT_STATE_CHECK_LEVEL].row) +
                                  32);
            SysMenuDrawString(24, g_LimitWindows[1].y + 6, g_LimitText[LIMIT_TEXT_CHECK_HELP], TEXT_WHITE);
            break;
        case LIMIT_STATE_CHECK_LIMIT:
            if (frame & 2) {
                SysMenuDrawCursor(g_LimitMenuTables[LIMIT_STATE_COMMAND].column * LIMIT_COMMAND_WIDTH + 176, 44);
            }
            {
                s32 x = g_LimitMenuTables[LIMIT_STATE_CHECK_LEVEL].column * 166 + 16;
                s32 y = g_LimitWindows[1].y + LimitCheckLevelY(g_LimitMenuTables[LIMIT_STATE_CHECK_LEVEL].row);

                SysMenuDrawCursor(x, y + LimitCheckRowY(g_LimitMenuTables[LIMIT_STATE_CHECK_LIMIT].row));
            }
            SysMenuDrawString(
                24, g_LimitWindows[1].y + 6,
                SysKernGetString(
                    STRING_LIMIT,
                    SysGetLimitCmdId(g_BattleCharIdToCharId[Savemap.partyID[g_LimitPartySlot]],
                                     g_LimitMenuTables[LIMIT_STATE_CHECK_LEVEL].column * LIMITS_PER_LEVEL +
                                         g_LimitMenuTables[LIMIT_STATE_CHECK_LEVEL].row * (2 * LIMITS_PER_LEVEL) +
                                         g_LimitMenuTables[LIMIT_STATE_CHECK_LIMIT].row),
                    KERNEL_DESCRIPTION),
                TEXT_WHITE);
            break;
        case LIMIT_STATE_CONFIRM:
            SysMenuDrawCursor(g_LimitWindows[3].x + 50,
                              g_LimitMenuTables[LIMIT_STATE_CONFIRM].row * 12 + g_LimitWindows[3].y + 56);
            SysMenuDrawString(g_LimitWindows[3].x + LIMIT_CONFIRM_X, g_LimitWindows[3].y + 6,
                              g_LimitText[LIMIT_TEXT_CONFIRM], TEXT_WHITE);
            SysMenuDrawString(g_LimitWindows[3].x + LIMIT_CONFIRM_NEXT_X, g_LimitWindows[3].y + 22,
                              g_LimitText[LIMIT_TEXT_CONFIRM + 1], TEXT_WHITE);
            SysMenuDrawString(g_LimitWindows[3].x + 8, g_LimitWindows[3].y + 38, g_LimitText[LIMIT_TEXT_CONFIRM + 2],
                              TEXT_WHITE);
            SysMenuDrawString(g_LimitWindows[3].x + 76, g_LimitWindows[3].y + 54, g_LimitText[LIMIT_TEXT_YES],
                              TEXT_WHITE);
            SysMenuDrawString(g_LimitWindows[3].x + 76, g_LimitWindows[3].y + 66, g_LimitText[LIMIT_TEXT_NO],
                              TEXT_WHITE);
            setRECT(&rect, 0, 0, 256, 256);
            SysMenuSetDrawMode(0, 1, MENU_TPAGE(1), &rect);
            SysMenuDrawWindow(&g_LimitWindows[3]);
            break;
        }
    }
    LimitDrawHeader(frame);
    SysMenuDebugMark(8);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            color = hasLevel[i * 2 + j] ? TEXT_WHITE : TEXT_GREY;
            SysMenuDrawString(j * 166 + 32, g_LimitWindows[2].y + LimitLevelRowY(i) + 8, g_LimitText[i * 2 + j], color);
            for (k = 0; k < LIMITS_PER_LEVEL; k++) {
                if ((Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[g_LimitPartySlot]]].limit_learn >>
                     (i * (2 * LIMITS_PER_LEVEL) + j * LIMITS_PER_LEVEL + k)) &
                    1) {
                    name = SysKernGetString(STRING_LIMIT,
                                            SysGetLimitCmdId(g_BattleCharIdToCharId[Savemap.partyID[g_LimitPartySlot]],
                                                             i * (2 * LIMITS_PER_LEVEL) + j * LIMITS_PER_LEVEL + k),
                                            KERNEL_NAME);
                    SysMenuDrawString(j * 166 + 45, g_LimitWindows[2].y + LimitLevelRowY(i) + LimitNameRowY(k) + 12,
                                      name, color);
                }
            }
        }
    }
    for (k = 0; k < 3; k++) {
        SysMenuDrawWindow(&g_LimitWindows[k]);
    }
    if (SysMenuGetMenuListState() == MENU_LIST_CLOSED && !SysMenuIsWindowActive()) {
        SysMenuHandleButtons(&g_LimitMenuTables[g_LimitMenuState]);
        switch (g_LimitMenuState) {
        case LIMIT_STATE_SET_LEVEL:
            if (g_Pad0KeysRepeat & PAD_CROSS) {
                g_LimitMenuState = LIMIT_STATE_COMMAND;
            } else if (g_Pad0KeysPressed & PAD_CIRCLE) {
                if (hasLevel[g_LimitMenuTables[LIMIT_STATE_SET_LEVEL].column +
                             g_LimitMenuTables[LIMIT_STATE_SET_LEVEL].row * 2]) {
                    SysMenuSetCursorMovement(&g_LimitMenuTables[LIMIT_STATE_CONFIRM], 0, PROMPT_NO, 1, 2, 0, 0, 1, 2, 0,
                                             0, WRAP_NONE, WRAP_SAME, SCROLL_NONE);
                    g_LimitMenuState = LIMIT_STATE_CONFIRM;
                } else {
                    PlaySfx(SFX_MENU_BAD);
                }
            }
            break;
        case LIMIT_STATE_COMMAND:
            if (g_Pad0KeysRepeat & PAD_CROSS) {
                PlaySfx(SFX_MENU_BACK);
                SysMenuSetMenuListAnimation(MENU_LIST_LEAVING_MENU, YAMA_NONE);
                SysMenuLoadMenuFileById(YAMA_NONE);
            } else if (g_Pad0KeysRepeat & PAD_CIRCLE) {
                if (g_LimitMenuTables[LIMIT_STATE_COMMAND].column == 0) {
                    SysMenuSetCursorMovement(&g_LimitMenuTables[LIMIT_STATE_SET_LEVEL], 0, 0, 2, 2, 0, 0, 2, 2, 0, 0,
                                             WRAP_SAME, WRAP_SAME, SCROLL_NONE);
                    g_LimitMenuState = LIMIT_STATE_SET_LEVEL;
                } else {
                    SysMenuSetCursorMovement(&g_LimitMenuTables[LIMIT_STATE_CHECK_LEVEL], 0, 0, 2, 2, 0, 0, 2, 2, 0, 0,
                                             WRAP_SAME, WRAP_SAME, SCROLL_NONE);
                    g_LimitMenuState = LIMIT_STATE_CHECK_LEVEL;
                }
            } else if (g_Pad0KeysRepeat & PAD_L1) {
                PlaySfx(SFX_MENU_CURSOR_MOVE);
                do {
                    g_LimitPartySlot--;
                    if (g_LimitPartySlot < 0) {
                        g_LimitPartySlot = NUM_PARTY - 1;
                    }
                } while (Savemap.partyID[g_LimitPartySlot] == CHAR_EMPTY);
            } else if (g_Pad0KeysRepeat & PAD_R1) {
                PlaySfx(SFX_MENU_CURSOR_MOVE);
                do {
                    g_LimitPartySlot++;
                    if (g_LimitPartySlot >= NUM_PARTY) {
                        g_LimitPartySlot = 0;
                    }
                } while (Savemap.partyID[g_LimitPartySlot] == CHAR_EMPTY);
            }
            break;
        case LIMIT_STATE_CHECK_LEVEL:
            if (g_Pad0KeysRepeat & PAD_CIRCLE) {
                if (hasLevel[g_LimitMenuTables[LIMIT_STATE_CHECK_LEVEL].row * 2 +
                             g_LimitMenuTables[LIMIT_STATE_CHECK_LEVEL].column]) {
                    g_LimitMenuState = LIMIT_STATE_CHECK_LIMIT;
                    for (i = 0, count = 0; i < LIMITS_PER_LEVEL; i++) {
                        if ((Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[g_LimitPartySlot]]].limit_learn >>
                             ((g_LimitMenuTables[LIMIT_STATE_CHECK_LEVEL].row * 2 +
                               g_LimitMenuTables[LIMIT_STATE_CHECK_LEVEL].column) *
                                  LIMITS_PER_LEVEL +
                              i)) &
                            1) {
                            count++;
                        }
                    }
                    SysMenuSetCursorMovement(&g_LimitMenuTables[LIMIT_STATE_CHECK_LIMIT], 0, 0, 1, count, 0, 0, 1,
                                             count, 0, 0, WRAP_NONE, WRAP_SAME, SCROLL_NONE);
                } else {
                    PlaySfx(SFX_MENU_BAD);
                }
            } else if (g_Pad0KeysRepeat & PAD_CROSS) {
                g_LimitMenuState = LIMIT_STATE_COMMAND;
                PlaySfx(SFX_MENU_BACK);
            }
            break;
        case LIMIT_STATE_CHECK_LIMIT:
            if (g_Pad0KeysRepeat & PAD_CROSS) {
                g_LimitMenuState = LIMIT_STATE_CHECK_LEVEL;
                PlaySfx(SFX_MENU_BACK);
            }
            break;
        case LIMIT_STATE_CONFIRM:
            if (g_Pad0KeysPressed & PAD_CIRCLE) {
                if (g_LimitMenuTables[g_LimitMenuState].row == PROMPT_YES) {
                    PlaySfx(SFX_MENU_CURSOR_MOVE);
                    Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[g_LimitPartySlot]]].limit_charge = 0;
                    for (k = 0; k < LIMITS_PER_LEVEL; k++) {
                        g_ActiveCharacters[g_LimitPartySlot].limits.limitId[k] = SysGetLimitCmdId(
                            g_BattleCharIdToCharId[Savemap.partyID[g_LimitPartySlot]],
                            g_LimitMenuTables[LIMIT_STATE_SET_LEVEL].column * LIMITS_PER_LEVEL +
                                g_LimitMenuTables[LIMIT_STATE_SET_LEVEL].row * (2 * LIMITS_PER_LEVEL) + k);
                        g_ActiveCharacters[g_LimitPartySlot].limits.limitData[k] = attacks[SysGetLimitCmdId(
                            g_BattleCharIdToCharId[Savemap.partyID[g_LimitPartySlot]],
                            g_LimitMenuTables[LIMIT_STATE_SET_LEVEL].column * LIMITS_PER_LEVEL +
                                g_LimitMenuTables[LIMIT_STATE_SET_LEVEL].row * (2 * LIMITS_PER_LEVEL) + k)];
                    }
                    Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[g_LimitPartySlot]]].limit_level =
                        g_LimitMenuTables[LIMIT_STATE_SET_LEVEL].column +
                        g_LimitMenuTables[LIMIT_STATE_SET_LEVEL].row * 2 + 1;
                    SysMenuRequestAddWindow(g_LimitText[LIMIT_TEXT_DONE], TEXT_WHITE);
                    g_LimitMenuState = LIMIT_STATE_COMMAND;
                } else {
                    PlaySfx(SFX_MENU_CURSOR_MOVE);
                    g_LimitMenuState = LIMIT_STATE_SET_LEVEL;
                }
            } else if (g_Pad0KeysPressed & PAD_CROSS) {
                PlaySfx(SFX_MENU_BACK);
                g_LimitMenuState = LIMIT_STATE_SET_LEVEL;
            }
            break;
        }
    }
    return 0;
}

void LIMTMENU_Exit(void) {}

// Fills in the three limit techniques of every party member for their current
// limit level.
void LIMTMENU_SetPartyLimits(void) {
    s32 i;
    s32 j;
    s32 charId;
    s32 firstLimit;

    for (i = 0; i < NUM_PARTY; i++) {
        if (Savemap.partyID[i] != CHAR_EMPTY) {
            charId = g_BattleCharIdToCharId[Savemap.partyID[i]];
            firstLimit = (Savemap.party[charId].limit_level - 1) * LIMITS_PER_LEVEL;
            for (j = 0; j < LIMITS_PER_LEVEL; j++) {
                g_ActiveCharacters[i].limits.limitId[j] = SysGetLimitCmdId(charId, firstLimit + j);
                g_ActiveCharacters[i].limits.limitData[j] = g_LimitAttackData[SysGetLimitCmdId(charId, firstLimit + j)];
            }
        }
    }
}
