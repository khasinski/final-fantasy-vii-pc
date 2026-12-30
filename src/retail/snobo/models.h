#ifndef RETAIL_SNOW_MODELS_H
#define RETAIL_SNOW_MODELS_H

// Numbers of the models that the code places. Those of the riders stand with their bodies, and the ones of the course
// in the tables of the segments. A sum of a name and a small number stands for the next models of the same kind.
#ifdef SNOW_SECOND_COURSE
enum {
    SNOW_MODEL_SHADOW = 0xAD,
    SNOW_MODEL_TREE = 0xAE,
    SNOW_MODEL_SIDE_TREE = 0xAF, // with more snow: at both sides of the course, and the second kind of the trees
    SNOW_MODEL_FIGURE = 0xB2,    // three figures of snow: a snowman, a moogle and a chocobo
    SNOW_MODEL_BALLOON = 0xB8,   // four phases of its movement
    SNOW_MODEL_IGLOO = 0xBC,     // and the three pieces it breaks into
    // The racers are moogles. Most of them are drawn with two models. For a runner the second one is the legs, which
    // move.
    SNOW_MODEL_RUNNER = 0xC9,
    SNOW_MODEL_RUNNER_THROWN = 0xCA,
    SNOW_MODEL_LEGS = 0xCB, // five phases of a run
    SNOW_MODEL_LEGS_THROWN = 0xD0,
    // The menu of the ghosts calls the snowboarder "board" and the sleigher "sleigh".
    SNOW_MODEL_SNOWBOARDER = 0xD1,
    SNOW_MODEL_SNOWBOARDER_2 = 0xD2,
    SNOW_MODEL_SNOWBOARDER_THROWN = 0xD3,
    SNOW_MODEL_SNOWBOARDER_THROWN_2 = 0xD4,
    SNOW_MODEL_STUCK = 0xD5, // legs in the snow, and two phases of their kicking
    SNOW_MODEL_AMBUSHER = 0xD8,
    SNOW_MODEL_AMBUSHER_2 = 0xD9,
    SNOW_MODEL_AMBUSHER_STAND = 0xDA,
    SNOW_MODEL_AMBUSHER_STAND_2 = 0xDB,
    SNOW_MODEL_TABLE = 0xDC,
    SNOW_MODEL_CUP = 0xDD,  // stands on the table
    SNOW_MODEL_MARK = 0xDE, // the sign of anger in a speech bubble
    SNOW_MODEL_SLEIGHER = 0xDF,
    SNOW_MODEL_SLEIGHER_2 = 0xE0,
    SNOW_MODEL_LOST_SLEIGH = 0xE1,
    SNOW_MODEL_LOST_BOARD = 0xE2,
    SNOW_MODEL_RUNNER_LEAVES = 0xE3, // never seen: SnowHiddenRacerRun replaces it at once
    SNOW_MODEL_RUNNER_LEAVES_2 = 0xE4,
    SNOW_MODEL_LEGS_STAND = 0xE5,
    SNOW_MODEL_HOPPER = 0xE6, // a moogle with a red arrow, see SNOW_ARROW_LEFT
    SNOW_MODEL_ROLLER_LARGE = 0xE8,
    SNOW_MODEL_ROLLER = 0xE9,
    // Banners over the course, and the poles that carry them.
    SNOW_MODEL_COURSE_A = 0xEB,
    SNOW_MODEL_COURSE_B = 0xEC,
    SNOW_MODEL_COURSE_C = 0xED,
    SNOW_MODEL_KEEP_OUT = 0xEE,
    SNOW_MODEL_GOAL = 0xEF,
    SNOW_MODEL_PILLAR = 0xF0,
    SNOW_MODEL_ICE_ORB = 0xF1,
    SNOW_MODEL_ROCK_LARGE = 0xF2,
    SNOW_MODEL_ROCK = 0xF3,
    SNOW_MODEL_CACTUS = 0xF4,
    SNOW_MODEL_FLYER = 0xF5, // a dark cube
    SNOW_MODEL_ICICLE = 0xF6,
    SNOW_MODEL_BANNER_POLES = 0xF7,
    SNOW_MODEL_KEEP_OUT_POLES = 0xF8,
    SNOW_MODEL_THIRD_GHOST = 0x118,  // a cactuar, "? ? ?" in the menu
    SNOW_MODEL_THIRD_GHOST_2 = 0x119 // three phases
};
#else
enum {
    SNOW_MODEL_SIDE_TREE = 0xE6, // at both sides of the course
    SNOW_MODEL_ROW_TREE = 0xE7,
    SNOW_MODEL_FIGURE = 0xEA, // three figures of snow: a snowman, a moogle and a chocobo
    SNOW_MODEL_BRANCH = 0xED,
    SNOW_MODEL_LOG = 0xEF,
    SNOW_MODEL_BALLOON = 0xF0, // four phases of its movement
    SNOW_MODEL_IGLOO = 0xF4,   // and the three pieces it breaks into
    // Three groups of crystals, each with the part that flies on and the one that both sides of the split group use.
    SNOW_MODEL_CRYSTAL_1 = 0xF8,
    SNOW_MODEL_CRYSTAL_2 = 0xFB,
    SNOW_MODEL_CRYSTAL_3 = 0xFE,
    SNOW_MODEL_ROCK_1 = 0x101,
    SNOW_MODEL_ROCK_2 = 0x102,
    SNOW_MODEL_ICE_ROCK = 0x103,
    // The walkers are moogles, a head and the rest of the body with the legs.
    SNOW_MODEL_WALKER = 0x104,
    SNOW_MODEL_WALKER_EYES_OPEN = 0x105, // after a hit, or after a look at another one who was hit
    SNOW_MODEL_LEGS_STAND = 0x106,       // and four more phases of a walk
    SNOW_MODEL_LEGS_JUMP = 0x10B,
    SNOW_MODEL_STALACTITE = 0x10C,
    SNOW_MODEL_STALACTITE_LARGE = 0x10D,
    SNOW_MODEL_BALL = 0x10E,
    SNOW_MODEL_WARNING_SIGN = 0x10F, // yellow, with a rider on it
    SNOW_MODEL_SHADOW = 0x110
};
#endif
#endif
