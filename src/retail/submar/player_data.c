//! PSYQ=3.3 CC1=2.7.2 COMM=true

#include "submar.h"

// The speeds of the player in sixteenths of the speed in the file of the level; SubStartPlayer multiplies them.
s32 g_SubSpeeds[SUB_SPEEDS] = {-32, -16, -12, -9, -6, -4, -3, -2, -1, 0, 1, 2, 3, 4, 6, 9, 12, 16, 32};

// How far the picture, and in g_SubRoll the submarine, leans in a turn, by the steps from -16 to 16.
s16 g_SubTiltX[33] = {
    -64, -60, -56, -52, -48, -44, -40, -36, -32, -28, -24, -20, -16, -12, -8, -4, 0,
    4, 8, 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64,
};
s16 g_SubTiltY[33] = {
    -128, -120, -112, -104, -96, -88, -80, -72, -64, -56, -48, -40, -32, -24, -16, -8, 0,
    8, 16, 24, 32, 40, 48, 56, 64, 72, 80, 88, 96, 104, 112, 120, 128,
};
s16 g_SubTiltZ[33] = {
    -32, -30, -28, -26, -24, -22, -20, -18, -16, -14, -12, -10, -8, -6, -4, -2, 0,
    2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 32,
};
s16 g_SubRoll[33] = {
    -128, -120, -112, -104, -96, -88, -80, -72, -64, -56, -48, -40, -32, -24, -16, -8, 0,
    8, 16, 24, 32, 40, 48, 56, 64, 72, 80, 88, 96, 104, 112, 120, 128,
};

// The cameras of the player; the last one is the view from afar. rot, dist, fov, mode, fixed, tubeSide, tubeUp,
// sonarRange, sonarWidth, sonarSpeed, -
SubCamPreset g_SubCamPresets[SUB_CAMERAS + 1] = {
    {{-341, 0, 0}, 256, 128, 1, 0, 16, 4, 512, 512, 16, 0},
    {{-170, 0, 0}, 128, 144, 1, 0, 16, 4, 512, 512, 16, 0},
    {{-910, 0, 0}, 128, 80, 0, 1, 16, 4, 512, 512, 16, 0},
    {{-113, 0, 0}, 32, 144, 0, 0, 64, 48, 512, 512, 16, 0},
    {{-967, 0, 0}, 2048, 128, 0, 1, 16, 4, 4096, 512, 16, 0},
};

SubPlayer g_SubPlayer = {
    {0, 11, -28},             // pos, in squares
    SUB_PLAYER_HP,            // hp
    {0, 0, 0},                // rot
    {SUB_ONE, 0, 0},          // right
    {0, SUB_ONE, 0},          // up
    {0, 0, SUB_ONE},          // dir
    {0, 0, 0},                // turn
    {0, 0, 0},                // camTilt
    {-341, 0, 0},             // camRot
    {0, 0, 0},                // heading
    {0, 0, 0},                // pad54
    {-682, 0, 0},             // lightRot
    {0, 0, 0},                // lightDir
    0,                        // camera
    0,                        // farCamera
    256,                      // camDist
    {0, 0, 0, 0},             // pad78
    {0, 0, 0},                // viewPos
    0,                        // cell
    1,                        // camMode
    0,                        // camFixed
    0,                        // alerts
#ifndef RETAIL_JP
    0,                        // turnsAway
    SUB_TURN_RIGHT,           // lastTurn
#endif
    SUB_SPEED_STOP,           // speedLevel
    0,                        // speed
    (SubModel*)SUB_MODEL_BLUE, // the number of the model; SubStartPlayer puts the address here
    {0, 0, 0, 0},             // tubes
};

// The colours of a torpedo by its state, as BGR. Only the first of each four is used, for the front of the trail.
#define HEAD(front, middle, back) {front, middle, middle, back}
u32 g_SubTrailHeads[5][4] = {
    HEAD(0xC0C0C0, 0x606060, 0x202020), // running
    HEAD(0x008080, 0x004040, 0x002020), // straight on
    HEAD(0xFF0000, 0x800000, 0x200000), // spent
    HEAD(0x0000FF, 0x000080, 0x000020), // hit
    HEAD(0x00A000, 0x005000, 0x002800), // grounded
};
// The trail behind it from the front to the end. SubDrawTrails puts a colour of g_SubTrailHeads over the first two.
u32 g_SubTrailShades[SUB_TRAIL_POINTS + 1] = {0xC0C0C0, 0x006060, 0x004040, 0x002020, 0x001010, 0x000000};

s32 g_SubMisses = 0;
s32 g_SubTubeSide = 16;
s32 g_SubTubeUp = 4;
s32 g_SubTrailTime = 16;
s32 g_SubSonarOn = 0;
s32 g_SubSonarRange = 512;
s32 g_SubSonarWidth = 512;
s32 g_SubSonarSpeed = 16;
s32 g_SubSonarDist = 0;

// A mine is an octahedron. The three low bytes of a face are the numbers of its corners.
#define FACE(a, b, c) ((a) | (b) << 8 | (c) << 16)
SVECTOR g_SubMineCorners[6] = {
    {-16, 0, 16}, {16, 0, 16}, {-16, 0, -16}, {16, 0, -16}, {0, 32, 0}, {0, -32, 0},
};
u32 g_SubMineFaces[8] = {
    FACE(5, 0, 1), FACE(4, 1, 0), FACE(5, 1, 3), FACE(4, 3, 1),
    FACE(5, 3, 2), FACE(4, 2, 3), FACE(5, 2, 0), FACE(4, 0, 2),
};
// Red and yellow as BGR.
u32 g_SubMineColors[8] = {
    0x0000FF, 0x008080, 0x008080, 0x0000FF, 0x0000FF, 0x008080, 0x008080, 0x0000FF,
};
