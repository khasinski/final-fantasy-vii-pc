//! PSYQ=3.3 COMM=true

#include "highway_private.h"

#define SET_GAUGE_LAYOUT(index, left, top, barLeft, barTop, u0, v0, u1, v1, u2, v2, u3, v3, width, height, size,       \
                         offsetX)                                                                                      \
    {                                                                                                                  \
        g_HighwayGaugeLayout[index].x = left;                                                                          \
        g_HighwayGaugeLayout[index].y = top;                                                                           \
        g_HighwayGaugeLayout[index].barX = barLeft;                                                                    \
        g_HighwayGaugeLayout[index].barY = barTop;                                                                     \
        g_HighwayGaugeLayout[index].iconU[0] = u0;                                                                     \
        g_HighwayGaugeLayout[index].iconV[0] = v0;                                                                     \
        g_HighwayGaugeLayout[index].iconU[1] = u1;                                                                     \
        g_HighwayGaugeLayout[index].iconV[1] = v1;                                                                     \
        g_HighwayGaugeLayout[index].iconU[2] = u2;                                                                     \
        g_HighwayGaugeLayout[index].iconV[2] = v2;                                                                     \
        g_HighwayGaugeLayout[index].iconU[3] = u3;                                                                     \
        g_HighwayGaugeLayout[index].iconV[3] = v3;                                                                     \
        g_HighwayGaugeLayout[index].w = width;                                                                         \
        g_HighwayGaugeLayout[index].h = height;                                                                        \
        g_HighwayGaugeLayout[index].iconSize = size;                                                                   \
        g_HighwayGaugeLayout[index].iconOffsetX = offsetX;                                                             \
    }

void HighwayTexturesInit(void) {
    TIM_IMAGE timimg;
    s32 i;
    u32** tims;

    for (i = 0, tims = g_HighwayTimAddr; i < LEN(g_HighwayTimAddr); i++) {
        RideLoadTim(*tims);
        OpenTIM(*tims++);
        ReadTIM(&timimg);
    }
    g_HighwaySpriteTPage[0] = GetTPage(1, 1, 0x2C0, 0x100);
    g_HighwaySpriteClut[0] = GetClut(0, 0x1FD);
    g_HighwaySpriteTPage[1] = GetTPage(1, 1, 0x2C0, 0x100);
    g_HighwaySpriteClut[1] = GetClut(0, 0x1FD);
    g_HighwaySpriteTPage[2] = GetTPage(1, 1, 0x2C0, 0x100);
    g_HighwaySpriteClut[2] = GetClut(0, 0x1FD);
    g_HighwayRoadTPage[0] = GetTPage(0, 1, 0x280, 0);
    g_HighwayRoadClut[0] = GetClut(0, 0x1E0);
    g_HighwayRoadTPage[1] = GetTPage(0, 1, 0x280, 0x40);
    g_HighwayRoadClut[1] = GetClut(0, 0x1E1);
    g_HighwayRoadTPage[2] = GetTPage(0, 1, 0x280, 0x80);
    g_HighwayRoadClut[2] = GetClut(0x20, 0x1E0);
    g_HighwayRoadTPage[3] = GetTPage(0, 1, 0x280, 0xC0);
    g_HighwayRoadClut[3] = GetClut(0x10, 0x1E0);
    g_HighwayRoadTPage[4] = GetTPage(1, 1, 0x2C0, 0x40);
    g_HighwayRoadClut[4] = GetClut(0, 0x1FE);
    g_HighwayRoadTPage[5] = GetTPage(0, 1, 0x240, 0xC0);
    g_HighwayRoadClut[5] = GetClut(0xF0, 0x1E3);
    g_HighwayRoadTPage[6] = GetTPage(0, 1, 0x240, 0x40);
    g_HighwayRoadClut[6] = GetClut(0xF0, 0x1E2);
    g_HighwayRoadTPage[7] = GetTPage(0, 1, 0x240, 0x80);
    g_HighwayRoadClut[7] = GetClut(0xF0, 0x1E4);
    g_HighwayRoadTPage[8] = GetTPage(0, 1, 0x2C0, 0);
    g_HighwayRoadClut[8] = GetClut(0xF0, 0x1E1);
    g_HighwayRoadTPage[9] = GetTPage(0, 1, 0x2C0, 0xC0);
    g_HighwayRoadClut[9] = GetClut(0xF0, 0x1E5);
    g_HighwayRoadTPage[10] = GetTPage(0, 1, 0x300, 0xC0);
    g_HighwayRoadClut[10] = GetClut(0xF0, 0x1E0);
    g_HighwayWallClut[0] = GetClut(0x30, 0x1E0);
    g_HighwayWallTPage[0] = GetTPage(0, 1, 0x300, 0);
    g_HighwayWallClut[1] = GetClut(0x40, 0x1E0);
    g_HighwayWallTPage[1] = GetTPage(0, 1, 0x300, 0);
    g_HighwayWallClut[2] = GetClut(0x50, 0x1E0);
    g_HighwayWallTPage[2] = GetTPage(0, 1, 0x300, 0);
    g_HighwayWallClut[3] = GetClut(0x60, 0x1E0);
    g_HighwayWallTPage[3] = GetTPage(0, 1, 0x300, 0);
    g_HighwayWallClut[4] = GetClut(0x70, 0x1E0);
    g_HighwayWallTPage[4] = GetTPage(0, 1, 0x300, 0);
    g_HighwayWallClut[5] = GetClut(0x80, 0x1E0);
    g_HighwayWallTPage[5] = GetTPage(0, 1, 0x300, 0);
    g_HighwayWallClut[6] = GetClut(0x90, 0x1E0);
    g_HighwayWallTPage[6] = GetTPage(0, 1, 0x300, 0);
    g_HighwayWallClut[7] = GetClut(0xA0, 0x1E0);
    g_HighwayWallTPage[7] = GetTPage(0, 1, 0x300, 0);
    g_HighwayClut1E5 = GetClut(0, 0x1E5);
    g_HighwayTexturePage240 = GetTPage(0, 1, 0x240, 0);
    g_HighwayClut1E2 = GetClut(0x30, 0x1E2);
    g_HighwayTexturePage208 = GetTPage(0, 1, 0x208, 0);

    SET_GAUGE_LAYOUT(HIGHWAY_GAUGE_LOWER_RIGHT, 0xD9, 0x28, 0xDC, 0x31, 0, 0, 0x5C, 0x2A, 0x6A, 0x2A, 0x78, 0x2A, 0x54,
                     0x10, 0xE, 0x45);

    SET_GAUGE_LAYOUT(HIGHWAY_GAUGE_UPPER_RIGHT, 0xD9, 0x14, 0xDC, 0x1D, 0, 0, 0x5C, 0xE, 0x6A, 0xE, 0x78, 0xE, 0x54,
                     0x10, 0xE, 0x45);

    SET_GAUGE_LAYOUT(HIGHWAY_GAUGE_UPPER_LEFT, 0x14, 0x14, 0x25, 0x1D, 0, 0x10, 0x5C, 0x1C, 0x6A, 0x1C, 0x78, 0x1C,
                     0x54, 0x10, 0xE, 1);

    SET_GAUGE_LAYOUT(HIGHWAY_GAUGE_LOWER_LEFT, 0x14, 0x28, 0x25, 0x31, 0, 0x10, 0x5C, 0, 0x6A, 0, 0x78, 0, 0x54, 0x10,
                     0xE, 1);

    // The gauge of the player, HIGHWAY_GAUGE_PLAYER. Only -> in exactly the first three lines gives the addressing of
    // the original; SET_GAUGE_LAYOUT, a pointer, an index variable and -> in one, two, four or all lines do not.
    g_HighwayGaugeLayout->x = 0x74;
    g_HighwayGaugeLayout->y = 0xC8;
    g_HighwayGaugeLayout->barX = 0x8D;
    g_HighwayGaugeLayout[HIGHWAY_GAUGE_PLAYER].barY = 0xD9;
    g_HighwayGaugeLayout[HIGHWAY_GAUGE_PLAYER].iconU[0] = 0;
    g_HighwayGaugeLayout[HIGHWAY_GAUGE_PLAYER].iconV[0] = 0x20;
    g_HighwayGaugeLayout[HIGHWAY_GAUGE_PLAYER].iconU[1] = 0x5C;
    g_HighwayGaugeLayout[HIGHWAY_GAUGE_PLAYER].iconV[1] = 0x38;
    g_HighwayGaugeLayout[HIGHWAY_GAUGE_PLAYER].iconU[2] = 0x72;
    g_HighwayGaugeLayout[HIGHWAY_GAUGE_PLAYER].iconV[2] = 0x38;
    g_HighwayGaugeLayout[HIGHWAY_GAUGE_PLAYER].iconU[3] = 0x88;
    g_HighwayGaugeLayout[HIGHWAY_GAUGE_PLAYER].iconV[3] = 0x38;
    g_HighwayGaugeLayout[HIGHWAY_GAUGE_PLAYER].w = 0x5C;
    g_HighwayGaugeLayout[HIGHWAY_GAUGE_PLAYER].h = 0x18;
    g_HighwayGaugeLayout[HIGHWAY_GAUGE_PLAYER].iconSize = 0x16;
    g_HighwayGaugeLayout[HIGHWAY_GAUGE_PLAYER].iconOffsetX = 1;

    g_HighwayGaugeTPage = GetTPage(1, 1, 0x140, 0x100);
    g_HighwayGaugeClut = GetClut(0, 0x1F4);
}

#include "../ride_tim.inc"

#define INIT_ROAD_UV(i, v)                                                                                             \
    {                                                                                                                  \
        setUV4(&g_HighwayRoadUv[i], 0, v, 0xFF, v, 0, v + 0x3F, 0xFF, v + 0x3F);                                       \
        g_HighwayRoadUv[i].tpage = g_HighwayRoadTPage[i];                                                              \
        g_HighwayRoadUv[i].clut = g_HighwayRoadClut[i];                                                                \
        HighwayQuadUvSplit8(&g_HighwayRoadUv[i], i);                                                                   \
        HighwayQuadUvSplitH(&g_HighwayRoadUv[i], i);                                                                   \
    }

#define INIT_WALL_UV(i, u, v)                                                                                          \
    {                                                                                                                  \
        setUV4(&g_HighwayWallUv[i], u, v, u + 0x3F, v, u, v + 0x1F, u + 0x3F, v + 0x1F);                               \
        g_HighwayWallUv[i].tpage = g_HighwayWallTPage[i];                                                              \
        g_HighwayWallUv[i].clut = g_HighwayWallClut[i];                                                                \
    }

void HighwayRoadUvInit(void) {
    s32 i;

    INIT_ROAD_UV(0, 0);
    INIT_ROAD_UV(1, 0x40);
    INIT_ROAD_UV(2, 0x80);
    INIT_ROAD_UV(3, 0xC0);
    INIT_ROAD_UV(4, 0x40);
    INIT_ROAD_UV(5, 0xC0);
    INIT_ROAD_UV(6, 0x40);
    INIT_ROAD_UV(7, 0x80);
    INIT_ROAD_UV(8, 0);
    INIT_ROAD_UV(9, 0xC0);
    INIT_ROAD_UV(10, 0xC0);
    INIT_WALL_UV(0, 0, 0);
    INIT_WALL_UV(1, 0x40, 0);
    INIT_WALL_UV(2, 0x80, 0);
    INIT_WALL_UV(3, 0xC0, 0);
    INIT_WALL_UV(4, 0, 0x20);
    INIT_WALL_UV(5, 0x40, 0x20);
    INIT_WALL_UV(6, 0x80, 0x20);
    INIT_WALL_UV(7, 0xC0, 0x20);
    for (i = 0; i < LEN(g_HighwayWallUvUpper); i++) {
        HighwayQuadUvSplitV(&g_HighwayWallUv[i], &g_HighwayWallUvUpper[i], &g_HighwayWallUvLower[i]);
    }
}

void HighwayQuadUvSplitV(HighwayQuadUv* src, HighwayQuadUv* top, HighwayQuadUv* bottom) {
    u8 mid;

    mid = (src->v0 + src->v2 - 1) >> 1;
    setUV4(top, src->u0, src->v0, src->u1, src->v1, src->u2, mid, src->u3, mid);
    top->tpage = src->tpage;
    top->clut = src->clut;
    setUV4(bottom, src->u0, mid, src->u1, mid, src->u2, src->v2, src->u3, src->v3);
    bottom->tpage = src->tpage;
    bottom->clut = src->clut;
}

#define SET_ROAD_EIGHTH(piece, left, right, top, bottom)                                                               \
    {                                                                                                                  \
        i = piece;                                                                                                     \
        g_HighwayRoadUvEighths[i].u0 = left;                                                                           \
        g_HighwayRoadUvEighths[i].v0 = top;                                                                            \
        g_HighwayRoadUvEighths[i].u1 = right;                                                                          \
        g_HighwayRoadUvEighths[i].v1 = top;                                                                            \
        g_HighwayRoadUvEighths[i].u2 = left;                                                                           \
        g_HighwayRoadUvEighths[i].v2 = bottom;                                                                         \
        g_HighwayRoadUvEighths[i].u3 = right;                                                                          \
        g_HighwayRoadUvEighths[i].v3 = bottom;                                                                         \
        g_HighwayRoadUvEighths[i].clut = src->clut;                                                                    \
        g_HighwayRoadUvEighths[i].tpage = src->tpage;                                                                  \
    }

void HighwayQuadUvSplit8(HighwayQuadUv* src, s32 index) {
    u8 midU;
    u8 left;
    u8 right;
    u8 midV;
    s32 i;

    midU = (src->u0 + src->u1 - 1) >> 1;
    left = (src->u0 + midU - 1) >> 1;
    right = (src->u1 + midU - 1) >> 1;
    midV = (src->v0 + src->v2 - 1) >> 1;
    SET_ROAD_EIGHTH(index * 8, src->u0, left, src->v0, midV);
    SET_ROAD_EIGHTH(index * 8 + 1, left + 1, midU, src->v0, midV);
    SET_ROAD_EIGHTH(index * 8 + 2, midU + 1, right, src->v0, midV);
    SET_ROAD_EIGHTH(index * 8 + 3, right + 1, src->u1, src->v0, midV);
    SET_ROAD_EIGHTH(index * 8 + 4, src->u0, left, midV + 1, src->v2);
    SET_ROAD_EIGHTH(index * 8 + 5, left + 1, midU, midV + 1, src->v2);
    SET_ROAD_EIGHTH(index * 8 + 6, midU + 1, right, midV + 1, src->v2);
    SET_ROAD_EIGHTH(index * 8 + 7, right + 1, src->u1, midV + 1, src->v2);
}

#define SET_ROAD_HALF(piece, topLeft, topRight, bottomLeft, bottomRight)                                               \
    {                                                                                                                  \
        g_HighwayRoadUvHalves[piece].u0 = topLeft;                                                                     \
        g_HighwayRoadUvHalves[piece].v0 = src->v0;                                                                     \
        g_HighwayRoadUvHalves[piece].u1 = topRight;                                                                    \
        g_HighwayRoadUvHalves[piece].v1 = src->v1;                                                                     \
        g_HighwayRoadUvHalves[piece].u2 = bottomLeft;                                                                  \
        g_HighwayRoadUvHalves[piece].v2 = src->v2;                                                                     \
        g_HighwayRoadUvHalves[piece].u3 = bottomRight;                                                                 \
        g_HighwayRoadUvHalves[piece].v3 = src->v3;                                                                     \
        g_HighwayRoadUvHalves[piece].clut = src->clut;                                                                 \
        g_HighwayRoadUvHalves[piece].tpage = src->tpage;                                                               \
    }

void HighwayQuadUvSplitH(HighwayQuadUv* src, s32 index) {
    u8 mid;

    mid = (src->u0 + src->u1 - 1) >> 1;
    SET_ROAD_HALF(index * 2, src->u0, mid, src->u2, mid);
    SET_ROAD_HALF(index * 2 + 1, mid, src->u1, mid, src->u3);
}

void HighwayTrackReset(void) {
    s32 i;
    s32 j;

    HighwayPropsInit();
    if (!g_HighwayArcadeMode) {
        g_HighwayTrackCommand = g_HighwayCourses[HIGHWAY_COURSE_STORY].trackCommands;
    }
    if (g_HighwayArcadeMode == 1) {
        g_HighwayTrackCommand = g_HighwayCourses[HIGHWAY_COURSE_ARCADE].trackCommands;
    }
    g_HighwayTrackGenYaw = 0;
    g_HighwayTrackTurnAcc = 0;
    g_HighwayTrackGenPos.vx = 0;
    g_HighwayTrackGenPos.vy = 0;
    g_HighwayTrackGenPos.vz = 0;
    g_HighwayTrackNextCommand = 1;
    g_HighwayTrackCommandIndex = 0;
    g_HighwayTrackTurnStep = 0;
    g_HighwayTrackGenYaw = 0;
    g_HighwayTrackPitchTo = 0;
    g_HighwayTrackPitchFrom = 0;
    g_HighwayTrackPitchStep = 0;
    g_HighwayTrackPitchAcc = 0;
    g_HighwayTrackRollTo = 0;
    g_HighwayTrackRollFrom = 0;
    g_HighwayTrackRollStep = 0;
    g_HighwayTrackRollAcc = 0;
    if (!g_HighwayArcadeMode) {
        g_HighwayRoadPatterns = g_HighwayCourses[HIGHWAY_COURSE_STORY].roadPatterns;
    }
    if (g_HighwayArcadeMode == 1) {
        g_HighwayRoadPatterns = g_HighwayCourses[HIGHWAY_COURSE_ARCADE].roadPatterns;
    }
    g_HighwayRoadPatternLen = 0;
    g_HighwayRoadPatternLenCopy = 0;
    g_HighwayRoadPatternPos = 0;
    g_HighwayRoadPatternPosCopy = 0;
    for (i = 0; i < LEN(g_HighwayRoad); i++) {
        for (j = LEN(g_HighwayRoad[i].attributes) - 1; j >= 0; j--) {
            g_HighwayRoad[i].attributes[j] = 0;
        }
    }
    for (i = 0; i < LEN(g_HighwayPropAnchors); i++) {
        g_HighwayPropAnchors[i].vx = 0;
        g_HighwayPropAnchors[i].vy = 0;
        g_HighwayPropAnchors[i].vz = 0;
    }
    g_HighwayRoadEnded = 0;
}

void HighwayTrackGenerateSegment(void) {
    SVECTOR forward = {0, 0, 256, 0};
    SVECTOR step = {0, 0, 256, 0};
    SVECTOR rot = {0, 0, 0, 0};
    MATRIX m;
    s32 pitch;
    s32 roll;
    s32 radius;
    s32 dist;
    HighwayTrackCommand* command;

    if (g_HighwayTrackNextCommand) {
        g_HighwayTrackRollFrom = g_HighwayTrackRollTo;
        g_HighwayTrackPitchFrom = g_HighwayTrackPitchTo;
        command = g_HighwayTrackCommand;
        g_HighwayTrackCmdLeft = command->length;
        g_HighwayTrackRollAcc = 0;
        g_HighwayTrackPitchAcc = 0;
        g_HighwayTrackTurn = command->turn;
        g_HighwayTrackWidth = command->width;
        g_HighwayTrackPitchTo = command->pitch;
        g_HighwayTrackRollTo = command->roll;
        g_HighwayTrackPattern = command->pattern;
        // A segment is a chord of the circle; the radius counts segments.
        radius = command->radius;
        dist = csqrt(((radius * radius) << 12) - 0x400);
        g_HighwayTrackPitchStep = ((g_HighwayTrackPitchTo - g_HighwayTrackPitchFrom) << 16) / g_HighwayTrackCmdLeft;
        g_HighwayTrackRollStep = ((g_HighwayTrackRollTo - g_HighwayTrackRollFrom) << 16) / g_HighwayTrackCmdLeft;
        g_HighwayTrackTurnStep = ratan2(0x800, dist) * 2;
        g_HighwayTrackNextCommand = 0;
        g_HighwayTrackTurnAcc = 0;
        g_HighwayTrackRadius = radius;
        g_HighwayRoadPatternPos = 0;
        g_HighwayRoadPatternPosCopy = 0;
        // The data have the number of patterns, a byte with the length of each and two bytes with the place of each, of
        // which only the lower one is used. The sums stand before the brackets because the code adds in this order.
        g_HighwayRoadPatternLen = (g_HighwayRoadPatterns + g_HighwayTrackPattern)[1];
        g_HighwayRoadPatternLenCopy = (g_HighwayRoadPatterns + g_HighwayTrackPattern)[1];
        g_HighwayRoadPatternCopy = g_HighwayRoadPatternPtr =
            g_HighwayRoadPatterns + (g_HighwayRoadPatterns + g_HighwayRoadPatterns[0])[g_HighwayTrackPattern * 2 + 1];
        g_HighwayTrackCommand++;
        g_HighwayTrackCommandIndex++;
    }
    g_HighwayRoadPatternPos++;
    g_HighwayRoadPatternPosCopy++;
    g_HighwayRoadPatternPos %= g_HighwayRoadPatternLen;
    g_HighwayRoadPatternPosCopy %= g_HighwayRoadPatternLen;
    g_HighwayRoad[g_HighwayRoadHead].attributes[HIGHWAY_ROAD_TEXTURE] =
        g_HighwayRoadPatternPtr[g_HighwayRoadPatternPos];
    if (g_HighwayRoadEnded == 1) {
        g_HighwayRoad[g_HighwayRoadHead].attributes[HIGHWAY_ROAD_HIDDEN] = 1;
    }
    if (g_HighwayRoad[g_HighwayRoadHead].attributes[HIGHWAY_ROAD_TEXTURE] == HIGHWAY_ROAD_TEXTURE_LAST) {
        g_HighwayRoadEnded = 1;
    }
    if (g_HighwayTrackTurn == HIGHWAY_TURN_YAW_UP) {
        g_HighwayTrackGenYaw += g_HighwayTrackTurnStep;
        g_HighwayTrackTurnAcc += g_HighwayTrackTurnStep;
    }
    if (g_HighwayTrackTurn == HIGHWAY_TURN_YAW_DOWN) {
        g_HighwayTrackGenYaw -= g_HighwayTrackTurnStep;
        g_HighwayTrackTurnAcc += g_HighwayTrackTurnStep;
    }
    if (!--g_HighwayTrackCmdLeft) {
        g_HighwayTrackNextCommand = 1;
    }
    if (g_HighwayTrackGenYaw < 0) {
        g_HighwayTrackGenYaw += 0x1000;
    }
    g_HighwayTrackGenYaw %= 0x1000;
    g_HighwayTrackRollAcc += g_HighwayTrackRollStep;
    g_HighwayTrackPitchAcc += g_HighwayTrackPitchStep;
    pitch = (g_HighwayTrackPitchAcc >> 16) + g_HighwayTrackPitchFrom;
    roll = (g_HighwayTrackRollAcc >> 16) + g_HighwayTrackRollFrom;
    rot.vx = pitch;
    rot.vy = g_HighwayTrackGenYaw;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    ApplyMatrixSV(&m, &forward, &step);
    g_HighwayTrackGenPos.vx += step.vx;
    g_HighwayTrackGenPos.vy += step.vy;
    g_HighwayTrackGenPos.vz += step.vz;
    g_HighwayRoad[g_HighwayRoadHead].pos.vx = g_HighwayTrackGenPos.vx;
    g_HighwayRoad[g_HighwayRoadHead].pos.vy = g_HighwayTrackGenPos.vy;
    g_HighwayRoad[g_HighwayRoadHead].pos.vz = g_HighwayTrackGenPos.vz;
    g_HighwayRoad[g_HighwayRoadHead].radius = g_HighwayTrackRadius;
    g_HighwayRoad[g_HighwayRoadHead].turn = g_HighwayTrackTurn;
    g_HighwayRoad[g_HighwayRoadHead].width = g_HighwayTrackWidth;
    g_HighwayRoad[g_HighwayRoadHead].rot.vx = 0;
    g_HighwayRoad[g_HighwayRoadHead].rot.vy = g_HighwayTrackGenYaw;
    g_HighwayRoad[g_HighwayRoadHead].rot.vz = roll;
    RotMatrix(&g_HighwayRoad[g_HighwayRoadHead].rot, &g_HighwayRoad[g_HighwayRoadHead].m);
    g_HighwayRoad[g_HighwayRoadHead].rot.vx = pitch;
    HighwayTrackSpawnProps();
    g_HighwayRoadHead = (g_HighwayRoadHead + 1) % LEN(g_HighwayRoad);
}

// Free the nodes attached to a track segment.
void HighwayTrackFreeSegment(void) {
    s32 i;

    for (i = 0; i < g_HighwayRoad[g_HighwayRoadHead].nodeCount; i++) {
        RideNodeFree(g_HighwayRoad[g_HighwayRoadHead].nodes[i]);
    }
    g_HighwayRoad[g_HighwayRoadHead].nodeCount = 0;
}

// The point at a place of the track, between two segments. The offset to the side is shifted up for the precision of
// ApplyMatrixLV. The macros use the variables of the functions below.
// A place before the start of the road gives a negative number: the original then reads in front of the array.
#define ROAD_SEGMENT(n) (&g_HighwayRoad[(u32)((n) % (s32)LEN(g_HighwayRoad) + (s32)LEN(g_HighwayRoad)) % LEN(g_HighwayRoad)])
#define SAMPLE_TRACK(pos, offset, out, shift)                                                                          \
    {                                                                                                                  \
        g_HighwayScratchpad->localOffset.vx = offset << shift;                                                         \
        g_HighwayScratchpad->localOffset.vy = 0;                                                                       \
        g_HighwayScratchpad->localOffset.vz = 0;                                                                       \
        frac = pos & 0xFF;                                                                                             \
        cur = ROAD_SEGMENT(pos >> 8);\
        next = ROAD_SEGMENT((pos >> 8) + 1);\
        ApplyMatrixLV(&cur->m, &g_HighwayScratchpad->localOffset, &g_HighwayScratchpad->currentOffset);                \
        ApplyMatrixLV(&next->m, &g_HighwayScratchpad->localOffset, &g_HighwayScratchpad->nextOffset);                  \
        g_HighwayScratchpad->currentPoint.vx = (g_HighwayScratchpad->currentOffset.vx >> shift) + cur->pos.vx;         \
        g_HighwayScratchpad->currentPoint.vy = (g_HighwayScratchpad->currentOffset.vy >> shift) + cur->pos.vy;         \
        g_HighwayScratchpad->currentPoint.vz = (g_HighwayScratchpad->currentOffset.vz >> shift) + cur->pos.vz;         \
        g_HighwayScratchpad->nextPoint.vx = (g_HighwayScratchpad->nextOffset.vx >> shift) + next->pos.vx;              \
        g_HighwayScratchpad->nextPoint.vy = (g_HighwayScratchpad->nextOffset.vy >> shift) + next->pos.vy;              \
        g_HighwayScratchpad->nextPoint.vz = (g_HighwayScratchpad->nextOffset.vz >> shift) + next->pos.vz;              \
        out->vx = (((g_HighwayScratchpad->nextPoint.vx - g_HighwayScratchpad->currentPoint.vx) * frac) >> 8) +         \
                  g_HighwayScratchpad->currentPoint.vx;                                                                \
        out->vy = (((g_HighwayScratchpad->nextPoint.vy - g_HighwayScratchpad->currentPoint.vy) * frac) >> 8) +         \
                  g_HighwayScratchpad->currentPoint.vy;                                                                \
        out->vz = (((g_HighwayScratchpad->nextPoint.vz - g_HighwayScratchpad->currentPoint.vz) * frac) >> 8) +         \
                  g_HighwayScratchpad->currentPoint.vz;                                                                \
    }

// Turn towards the angle of the next segment, the short way round.
#define ADD_ANGLE_STEP(axis)                                                                                           \
    {                                                                                                                  \
        a = cur->rot.axis;                                                                                             \
        b = next->rot.axis;                                                                                            \
        if (b - cur->rot.axis > 0x800) {                                                                               \
            a += 0x1000;                                                                                               \
        }                                                                                                              \
        if (a - b > 0x800) {                                                                                           \
            b += 0x1000;                                                                                               \
        }                                                                                                              \
        rot->axis += ((b - a) * frac) >> 8;                                                                            \
    }

void HighwayTrackSamplePos(s32 pos, s32 offset, VECTOR* out) {
    HighwayRoadSegment* cur;
    HighwayRoadSegment* next;
    s32 frac;

    SAMPLE_TRACK(pos, offset, out, 18);
}

void HighwayTrackSample(s32 pos, s32 offset, VECTOR* out, SVECTOR* rot) {
    HighwayRoadSegment* cur;
    HighwayRoadSegment* next;
    s32 frac;
    s16 a;
    s16 b;

    SAMPLE_TRACK(pos, offset, out, 18);
    rot->vx = cur->rot.vx;
    rot->vy = cur->rot.vy;
    rot->vz = cur->rot.vz;
    ADD_ANGLE_STEP(vx);
    ADD_ANGLE_STEP(vy);
    ADD_ANGLE_STEP(vz);
}

void HighwayTrackSampleNoRoll(s32 pos, s32 offset, VECTOR* out, SVECTOR* rot) {
    HighwayRoadSegment* cur;
    HighwayRoadSegment* next;
    s32 frac;
    s16 a;
    s16 b;

    SAMPLE_TRACK(pos, offset, out, 16);
    rot->vx = cur->rot.vx;
    rot->vy = cur->rot.vy;
    rot->vz = 0;
    ADD_ANGLE_STEP(vx);
    ADD_ANGLE_STEP(vy);
}

void HighwayTrackSpawnProps(void) {
    VECTOR pos;
    SVECTOR rot;
    s32 count = 0;
    SVECTOR unusedRot = {0, 0, 0, 0}; // No code reads it, but the function fills it.
    u8 modelId;
    s16 offset;
    s16 height;
    u16 flags;
    u16 yaw;
    s32 i;

    for (i = 0; i < LEN(g_HighwayPropAnchors); i++) {
        HighwayPropScriptStep(i, &modelId, &offset, &height, &flags, &yaw);
        if (!modelId) {
            if (flags & HIGHWAY_PROP_SET_ANCHOR) {
                HighwayTrackSampleNoRoll(g_HighwayRoadHead << 8, offset, &pos, &rot);
                g_HighwayPropAnchors[i].vx = pos.vx;
                g_HighwayPropAnchors[i].vy = pos.vy;
                g_HighwayPropAnchors[i].vz = pos.vz;
            }
        }
        if (modelId) {
            // The first six scripts place what stands upright, the others what leans with the road.
            if (i < 6) {
                HighwayTrackSampleNoRoll(g_HighwayRoadHead << 8, offset, &pos, &rot);
                rot.vx = 0;
                rot.vz = 0;
                rot.vy += yaw;
            } else {
                HighwayTrackSample(g_HighwayRoadHead << 8, offset, &pos, &rot);
                rot.vy += yaw;
            }
            if (flags & HIGHWAY_PROP_FROM_ANCHOR) {
                pos.vy = g_HighwayPropAnchors[i].vy - height;
            } else {
                pos.vy -= height;
            }
            g_HighwayRoad[g_HighwayRoadHead].nodes[count++] = RideNodeAllocYXZ(modelId, &g_RideRootNode, &pos, &rot);
            g_HighwayRoad[g_HighwayRoadHead].nodeCount++;
        }
    }
}
