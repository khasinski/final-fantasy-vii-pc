//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "sections_data.h"
#include "../snobo/tmd.h"

// Where the props of the second game stand, and the functions that place them.

// Has no model: it only keeps "TIME ATTACK!" or "SPEED UP!" on the screen for a while.
SnowKindSpot g_SnowBalloons3[1] = {{0x800, 767, 119, -254, SNOW_BALLOON_TIME_TRIAL}};
SnowModelSpot g_SnowModels12[1] = {{0x400, 0, 0, 0, SNOW_MODEL_COURSE_A, SNOW_MODEL_BANNER_POLES}};
SnowKindSpot g_SnowBalloons12[1] = {{0xC00, 0, 0, -768, SNOW_BALLOON_SPEED_UP}};
SnowKindSpot g_SnowBalloons18[1] = {{0xC00, -1025, -693, -768, SNOW_BALLOON_3_POINTS}};
SnowKindSpot g_SnowBalloons22[1] = {{0xBE4, -235, 155, -768, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowBalloons29[1] = {{0x855, 720, 179, -701, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowBalloons35[1] = {{0xC56, -703, 178, -723, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowBalloons40[1] = {{0xFAB, -881, 179, 494, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowBalloons48[1] = {{0xFD1, -776, 67, 223, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowBalloons53[1] = {{0xAA0, 252, 55, -745, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowBalloons56[1] = {{0xD98, -672, 67, -454, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowBalloons59[1] = {{0xB5F, -568, 324, -1084, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowBalloons66[1] = {{0xF42, -1394, 243, 733, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowBalloons70[1] = {{0x102F, -501, 58, 200, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowBalloons76[1] = {{0xDC7, -1273, 511, 72, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowBalloons82[1] = {{0x9E3, -441, 670, -1404, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowBalloons90[1] = {{0x153A, 1050, 192, 219, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowBalloons99[1] = {{0x11E5, 58, 190, 1068, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowBalloons106[1] = {{0x138F, 626, 193, 889, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowHoppers108[1] = {{0x128F, 1079, 338, 1663, SNOW_ARROW_LEFT}};
SnowKindSpot g_SnowLooses112[1] = {{0xF8F, -939, 513, 878, 1}};
SnowKindSpot g_SnowLooses113[2] = {{0xF8F, -1232, 264, 305, 1}, {0xF8F, -460, 264, 439, 1}};
SnowKindSpot g_SnowBalloons113[1] = {{0xF8F, -875, 257, 373, SNOW_BALLOON_3_POINTS}};
SnowKindSpot g_SnowBalloons119[1] = {{0x10DB, -37, 326, 1463, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowBalloons125[1] = {{0xC99, -509, 128, -691, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowBalloons137[1] = {{0xF00, -974, 179, 248, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowBalloons140[1] = {{0x1000, -768, 92, 1020, SNOW_BALLOON_3_POINTS}};
SnowSpot g_SnowSnowboarderAcross142[1] = {{0xA00, -2943, 16, 62}};
SnowKindSpot g_SnowTreesPlusZ142[1] = {{0x600, -2943, 0, 0, 0}};
SnowSpot g_SnowSnowboarderAcross143[1] = {{0x600, -128, 15, 54}};
SnowKindSpot g_SnowTreesPlusZ143[1] = {{0xA00, -128, 0, 0, 0}};
SnowKindSpot g_SnowBalloons148[1] = {{0x1000, -1536, 199, 746, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowIgloos149[1] = {{0, -2308, 66, 247, 0}};
SnowRacerSpot g_SnowSnowboarders149[1] = {{0x800, -2308, 66, 247, 2048, 14336}};
SnowKindSpot g_SnowIgloos150[1] = {{0, -764, 67, 252, 0}};
SnowRacerSpot g_SnowSnowboarders150[1] = {{0x800, -764, 67, 252, 0, 14336}};
SnowKindSpot g_SnowBalloons154[1] = {{0x1000, -2049, 132, 494, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowBalloons159[1] = {{0x1000, -1025, 199, 746, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowBalloons167[1] = {{0x1000, -1536, 132, 496, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowTreesPlusZ168[5] = {
    {0xA00, -529, 332, 1240, 0},
    {0x1600, -1040, 332, 1240, 0},
    {0xA00, -1552, 332, 1240, 0},
    {0x1600, -2048, 332, 1240, 0},
    {0xA00, -2568, 332, 1240, 0},
};
SnowKindSpot g_SnowTreesPlusZ169[6] = {
    {0xA00, -262, 65, 240, 0},
    {0x1600, -774, 65, 240, 0},
    {0xA00, -1296, 65, 240, 0},
    {0xA00, -1798, 65, 240, 0},
    {0x1600, -2302, 65, 240, 0},
    {0xA00, -2806, 65, 240, 0},
};
SnowSpot g_SnowSleigherAcross172[1] = {{0xA00, -2943, 16, 62}};
SnowKindSpot g_SnowTreesPlusZ172[1] = {{0x600, -2943, 0, 0, 0}};
SnowSpot g_SnowSleigherAcross173[1] = {{0x600, -128, 15, 54}};
SnowKindSpot g_SnowTreesPlusZ173[1] = {{0xA00, -128, 0, 0, 0}};
SnowKindSpot g_SnowBalloons174[1] = {{0x1000, -2312, 331, 1235, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowBalloons178[1] = {{0x1000, -1536, 265, 990, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowIgloos179[1] = {{0, -2312, 66, 246, 0}};
SnowRacerSpot g_SnowSleighers179[1] = {{0x800, -2312, 66, 246, 2048, 10240}};
SnowKindSpot g_SnowIgloos180[1] = {{0, -768, 65, 243, 0}};
SnowRacerSpot g_SnowSleighers180[1] = {{0x800, -768, 65, 243, 0, 6144}};
SnowKindSpot g_SnowIgloos181[1] = {{0, -1537, 66, 248, 0}};
SnowRacerSpot g_SnowSleighers181[1] = {{0x800, -1537, 66, 248, 2048, 10240}};
SnowKindSpot g_SnowBalloons184[1] = {{0x1000, -776, 331, 1237, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowIgloos194[1] = {{0, -1536, 198, 743, SNOW_IGLOO_RUNNER_RIGHT}};
SnowKindSpot g_SnowIgloos195[2] = {
    {0x1000, -2056, 198, 741, SNOW_IGLOO_THROWN_RACER},
    {0x1000, -1040, 198, 741, SNOW_IGLOO_RUNNER_LEFT},
};
SnowKindSpot g_SnowIgloos196[2] = {
    {0x1000, -2584, 198, 741, SNOW_IGLOO_RUNNER_RIGHT},
    {0x1000, -512, 198, 741, SNOW_IGLOO_THROWN_RACER},
};
SnowKindSpot g_SnowIgloos197[2] = {
    {0x1000, -2047, 200, 747, SNOW_IGLOO_AMBUSHER},
    {0x1000, -1023, 200, 747, SNOW_IGLOO_RUNNER_LEFT},
};
SnowKindSpot g_SnowBalloons200[1] = {{0x1000, -768, -500, 764, SNOW_BALLOON_5_POINTS}};
SnowKindSpot g_SnowBalloons204[1] = {{0x1000, -768, 75, 509, SNOW_BALLOON_1_POINT}};
SnowModelSpot g_SnowModels205[1] = {{0x800, 0, 0, 0, SNOW_MODEL_GOAL, SNOW_MODEL_BANNER_POLES}};
SnowModelSpot g_SnowModels206[1] = {{0xF3F, 40, 9, -126, SNOW_MODEL_KEEP_OUT, SNOW_MODEL_KEEP_OUT_POLES}};
SnowModelSpot g_SnowModels219[1] = {{0, 0, 0, 0, SNOW_MODEL_COURSE_B, SNOW_MODEL_BANNER_POLES}};
SnowKindSpot g_SnowBalloons219[1] = {{0x800, 772, 140, -1278, SNOW_BALLOON_3_POINTS}};
SnowSpot g_SnowPillars219[1] = {{0, 768, 513, -1025}};
SnowKindSpot g_SnowTrialBalloons219[1] = {{0x800, 768, 0, 0, SNOW_BALLOON_SPEED_UP}};
SnowSpot g_SnowPillars221[1] = {{0, 384, 380, -769}};
SnowKindSpot g_SnowBalloons221[1] = {{0x800, 769, 119, -257, SNOW_BALLOON_1_POINT}};
SnowSpot g_SnowPillars222[1] = {{0, 1160, 380, -769}};
SnowSpot g_SnowPillars224[1] = {{0, 640, 380, -769}};
SnowSpot g_SnowPillars225[1] = {{0, 896, 380, -769}};
SnowSpot g_SnowPillars226[1] = {{0, 128, 628, -1273}};
SnowKindSpot g_SnowBalloons226[1] = {{0x800, 769, 513, -1025, SNOW_BALLOON_1_POINT}};
SnowSpot g_SnowPillars227[1] = {{0, 1407, 628, -1273}};
SnowSpot g_SnowPillars228[1] = {{0, 769, 116, -249}};
SnowSpot g_SnowPillars229[2] = {{0, 431, 267, -513}, {0, 1088, 269, -513}};
SnowKindSpot g_SnowBalloons233[1] = {{0xBC5, -563, 412, -966, SNOW_BALLOON_1_POINT}};
SnowSpot g_SnowCacti237[1] = {{0, -1023, 386, 771}};
SnowSpot g_SnowCacti238[1] = {{0, -511, 381, 763}};
SnowSpot g_SnowCacti239[1] = {{0, -1279, 513, 1027}};
SnowSpot g_SnowCacti240[1] = {{0, -767, 372, 763}};
SnowSpot g_SnowCacti241[1] = {{0, -255, 513, 1027}};
SnowKindSpot g_SnowBalloons242[1] = {{0x1000, -773, 513, 1024, SNOW_BALLOON_1_POINT}};
SnowSpot g_SnowCacti242[1] = {{0, -951, 269, 515}};
SnowSpot g_SnowCacti243[1] = {{0, -591, 268, 515}};
SnowSpot g_SnowCacti244[1] = {{0, -1151, 265, 515}};
SnowSpot g_SnowCacti245[1] = {{0, -375, 260, 507}};
SnowKindSpot g_SnowBalloons248[1] = {{0x13C7, 569, 415, 966, SNOW_BALLOON_1_POINT}};
SnowSpot g_SnowCacti252[1] = {{0x800, 768, 376, -770}};
SnowSpot g_SnowCacti253[2] = {{0x800, 1152, 265, -514}, {0x800, 376, 264, -514}};
SnowKindSpot g_SnowBalloons254[1] = {{0x800, 768, 376, -770, SNOW_BALLOON_1_POINT}};
SnowSpot g_SnowCacti255[2] = {{0x800, 1400, 380, -770}, {0x800, 136, 380, -770}};
SnowSpot g_SnowCacti256[1] = {{0x800, 768, 513, -1026}};
SnowSpot g_SnowCacti257[2] = {{0x800, 1024, 385, -770}, {0x800, 512, 385, -770}};
SnowSpot g_SnowCacti258[2] = {{0x800, 1280, 376, -770}, {0x800, 256, 376, -770}};
SnowSpot g_SnowCacti259[1] = {{0x800, 768, 376, -770}};
SnowSpot g_SnowCacti260[2] = {{0x800, 1160, 7, 2}, {0x800, 376, 7, 2}};
SnowKindSpot g_SnowBalloons260[1] = {{0x800, 768, 513, -1026, SNOW_BALLOON_1_POINT}};
SnowSpot g_SnowCacti261[1] = {{0x800, 515, 637, -1276}};
SnowSpot g_SnowCacti262[1] = {{0x800, 1027, 382, -764}};
SnowKindSpot g_SnowBalloons265[1] = {{0xBC7, -567, 413, -967, SNOW_BALLOON_1_POINT}};
SnowSpot g_SnowCacti269[3] = {{0, -509, 637, 1276}, {0, -766, 751, 1533}, {0, -261, 751, 1532}};
SnowKindSpot g_SnowBalloons271[1] = {{0x1000, -773, 252, 506, SNOW_BALLOON_1_POINT}};
SnowSpot g_SnowCacti272[3] = {{0, -1029, 382, 764}, {0, -1277, 513, 1028}, {0, -773, 514, 1028}};
SnowKindSpot g_SnowBalloons274[1] = {{0x1000, -767, -14, 2, SNOW_BALLOON_1_POINT}};
SnowSpot g_SnowCacti275[3] = {{0, -773, 255, 509}, {0, -1029, 382, 764}, {0, -517, 382, 764}};
SnowKindSpot g_SnowBalloons281[1] = {{0x1600, 580, 168, 20, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowBalloons286[1] = {{0x1391, 303, 361, 1312, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowBalloons295[1] = {{0x17C7, 790, 131, -471, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowBalloons301[1] = {{0x14AB, 930, 62, 543, SNOW_BALLOON_3_POINTS}};
SnowKindSpot g_SnowCirclers301[2] = {{0x14AB, 930, 62, 543, 0}, {0xCAB, 930, 62, 543, 2048}};
SnowHovererSpot g_SnowHoverers302[2] = {{0, 697, 49, 894, 64, -32, 0}, {0, 614, 57, 389, 64, 32, 2048}};
SnowHovererSpot g_SnowHoverers303[2] = {{0, 629, 68, 1323, 64, -32, 0}, {0, 767, 80, 308, 64, 32, 2048}};
SnowHovererSpot g_SnowHoverers304[2] = {{0, 801, 89, 1395, 64, -32, 0}, {0, 993, 93, 644, 64, 32, 2048}};
SnowHovererSpot g_SnowHoverers305[2] = {{0, 376, 63, 1560, 64, -32, 0}, {0, 707, 65, 315, 64, 32, 2048}};
SnowHovererSpot g_SnowHoverers306[1] = {{0, 245, 52, 879, 64, 32, 0}};
SnowHovererSpot g_SnowHoverers307[2] = {{0, -207, 46, 1233, 64, -32, 0}, {0, 237, 58, 597, 64, 32, 2048}};
SnowKindSpot g_SnowHoppers309[1] = {{0x1100, 3, 203, 1803, SNOW_ARROW_RIGHT}};
SnowKindSpot g_SnowBalloons309[1] = {{0x1200, -365, 42, 725, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowLooses309[2] = {{0x1200, -92, 37, 447, 2}, {0x1200, -629, 36, 984, 2}};
SnowKindSpot g_SnowFigures314[1] = {{0xA00, 2, 375, -1085, 2}};
SnowKindSpot g_SnowLooses317[1] = {{0xA25, -225, 877, -1718, 2}};
SnowKindSpot g_SnowBalloons318[1] = {{0xA71, -198, 496, -1116, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowLooses319[1] = {{0xAF6, -755, 714, -950, 2}};
SnowKindSpot g_SnowBalloons323[1] = {{0xCD0, -1539, 881, -404, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowLooses323[1] = {{0xC97, -585, 376, -141, 2}};
SnowKindSpot g_SnowLooses326[1] = {{0xDC7, -1219, 275, -652, 2}};
SnowKindSpot g_SnowBalloons328[1] = {{0xCAB, -976, 191, -441, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowLooses328[2] = {{0xCC6, -1059, 189, -690, 2}, {0xCC6, -904, 188, -194, 2}};
SnowKindSpot g_SnowTreesMinusZ332[1] = {{0x5C7, -931, 327, -1111, 1}};
SnowKindSpot g_SnowTreesMinusZ333[1] = {{0x5C7, -974, 512, -598, 1}};
SnowKindSpot g_SnowTreesMinusZ334[1] = {{0x5C7, -941, 334, -986, 1}};
SnowKindSpot g_SnowTreesMinusZ335[1] = {{0x5C7, -486, 255, -295, 1}};
SnowKindSpot g_SnowTreesMinusZ336[1] = {{0x5C7, -408, 161, -1201, 1}};
SnowKindSpot g_SnowTreesMinusZ337[1] = {{0x11C7, -475, 261, -418, 1}};
SnowKindSpot g_SnowTreesMinusZ338[1] = {{0x5C7, -960, 344, -850, 1}};
SnowKindSpot g_SnowTreesMinusZ339[2] = {{0x5C7, -409, 264, -1136, 1}, {0x11C7, -985, 511, -465, 1}};
SnowKindSpot g_SnowTreesMinusZ340[2] = {{0x5C7, -929, 327, -1108, 1}, {0x11C7, -979, 335, -589, 1}};
SnowKindSpot g_SnowBalloons340[1] = {{0xBC7, -961, 344, -854, SNOW_BALLOON_3_POINTS}};
SnowKindSpot g_SnowTreesMinusZ341[1] = {{0x5C7, -995, 510, -340, 1}};
SnowKindSpot g_SnowTreesMinusZ342[1] = {{0x5C7, -429, 167, -940, 1}};
SnowKindSpot g_SnowTreesMinusZ343[1] = {{0x5C7, -1217, 631, -740, 1}};
SnowKindSpot g_SnowTreesMinusZ344[1] = {{0x5C7, -926, 327, -1234, 1}};
SnowKindSpot g_SnowTreesMinusZ345[1] = {{0x11C7, -991, 513, -467, 1}};
SnowKindSpot g_SnowTreesMinusZ346[2] = {{0x5C7, -897, 329, -1468, 1}, {0x11C7, -495, 161, -165, 1}};
SnowKindSpot g_SnowTreesMinusZ347[1] = {{0x5C7, -171, 131, -1047, 1}};
SnowKindSpot g_SnowTreesMinusZ348[1] = {{0x5C7, -481, 157, -416, 1}};
SnowKindSpot g_SnowTreesMinusZ349[1] = {{0x5C7, -415, 267, -1187, 1}};
SnowKindSpot g_SnowBalloons350[1] = {{0xBC7, -958, -320, -855, SNOW_BALLOON_5_POINTS}};
SnowKindSpot g_SnowFigures350[1] = {{0xBC7, -958, 343, -855, 2}};
SnowKindSpot g_SnowBalloons355[1] = {{0xEAA, -882, 112, -48, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowHoppers356[1] = {{0xEAA, -1640, 309, 794, SNOW_ARROW_LEFT}};
SnowKindSpot g_SnowBalloons360[1] = {{0xAE3, -168, 130, -901, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowHoppers361[1] = {{0xAE3, -816, 318, -1057, SNOW_ARROW_RIGHT}};
SnowKindSpot g_SnowFigures364[1] = {{0xD39, -1464, 325, -57, 2}};
SnowKindSpot g_SnowHoppers366[1] = {{0xAE3, -1275, 319, -1188, SNOW_ARROW_LEFT}};
SnowKindSpot g_SnowBalloons371[1] = {{0x939, 590, 49, -538, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowHoppers373[1] = {{0x8C7, 153, 322, -1808, SNOW_ARROW_LEFT}};
SnowKindSpot g_SnowFigures378[1] = {{0x1439, 599, 131, 691, 2}};
SnowKindSpot g_SnowHoppers380[1] = {{0x14C8, 1252, 319, 360, SNOW_ARROW_RIGHT}};
SnowKindSpot g_SnowBalloons384[1] = {{0x88F, 719, 48, -365, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowHoppers385[1] = {{0x9AA, 90, 309, -1322, SNOW_ARROW_LEFT}};
SnowKindSpot g_SnowBalloons390[1] = {{0x150B, 1263, 387, -208, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowBalloons393[1] = {{0x13C7, 870, 394, 808, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowBalloons396[1] = {{0x125F, 361, 467, 1607, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowBalloons402[1] = {{0x12FF, 242, 176, 976, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowHoppers407[1] = {{0x1556, 1494, 426, 23, SNOW_ARROW_LEFT}};
SnowKindSpot g_SnowLooses410[1] = {{0x1172, -538, 49, 586, 2}};
SnowKindSpot g_SnowFigures416[2] = {{0x1156, -354, 208, 1679, 2}, {0x1156, 319, 206, 1284, 2}};
SnowKindSpot g_SnowBalloons418[1] = {{0x1156, -281, 117, 1044, SNOW_BALLOON_1_POINT}};
SnowModelSpot g_SnowModels420[1] = {{0x956, 0, 0, 0, SNOW_MODEL_GOAL, SNOW_MODEL_BANNER_POLES}};
SnowModelSpot g_SnowModels421[1] = {{0xB3E, 136, 10, 43, SNOW_MODEL_KEEP_OUT, SNOW_MODEL_KEEP_OUT_POLES}};
SnowModelSpot g_SnowModels425[1] = {{0x800, 0, 0, 0, SNOW_MODEL_COURSE_C, SNOW_MODEL_BANNER_POLES}};
SnowKindSpot g_SnowBalloons425[1] = {{0x1000, -768, 0, 0, SNOW_BALLOON_SPEED_UP}};
SnowKindSpot g_SnowBalloons431[2] = {
    {0x1239, -299, 119, 752, SNOW_BALLOON_1_POINT},
    {0x1239, 290, 511, 1245, SNOW_BALLOON_1_POINT},
};
SnowKindSpot g_SnowBalloons432[2] = {
    {0x1239, -299, 84, 751, SNOW_BALLOON_1_POINT},
    {0x1239, 290, 340, 1244, SNOW_BALLOON_1_POINT},
};
SnowKindSpot g_SnowBalloons433[2] = {
    {0x1239, -299, 41, 749, SNOW_BALLOON_1_POINT},
    {0x1239, 295, 161, 1247, SNOW_BALLOON_1_POINT},
};
SnowKindSpot g_SnowBalloons434[2] = {
    {0x1239, -294, 1, 755, SNOW_BALLOON_1_POINT},
    {0x1239, 294, 7, 1247, SNOW_BALLOON_1_POINT},
};
SnowKindSpot g_SnowBalloons437[1] = {{0x1239, 480, -650, 1404, SNOW_BALLOON_3_POINTS}};
SnowKindSpot g_SnowBalloons454[1] = {{0x1639, 1479, 375, 234, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowBalloons459[1] = {{0xA38, 1, 246, -736, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowBalloons463[1] = {{0x1639, 261, 17, 142, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowBalloons467[1] = {{0x1239, -215, 126, 659, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowLooses473[1] = {{0x1239, -489, -13, 589, 0}};
SnowKindSpot g_SnowBalloons488[1] = {{0x12A7, 17, 82, 481, SNOW_BALLOON_1_POINT}};
SnowIcicleSpot g_SnowIcicles493[1] = {{0x1356, 130, 42, 292, 544, 0, 1}};
SnowIcicleSpot g_SnowIcicles494[1] = {{0x11C9, -111, 84, 610, 576, 0, 1}};
SnowIcicleSpot g_SnowIcicles495[1] = {{0x10A8, -310, 44, 299, 560, 0, 1}};
SnowIcicleSpot g_SnowIcicles496[1] = {{0xEE4, -415, 128, 465, 576, 0, 1}};
SnowIcicleSpot g_SnowIcicles497[1] = {{0xEAB, -711, 85, -101, 560, 0, 1}};
SnowIcicleSpot g_SnowIcicles498[1] = {{0x1004, -274, 88, 275, 544, 0, 1}};
SnowIcicleSpot g_SnowIcicles499[1] = {{0x1158, -320, 87, 501, 576, 0, 1}};
SnowIcicleSpot g_SnowIcicles500[1] = {{0x12A0, 36, 88, 487, 576, 0, 0}};
SnowIcicleSpot g_SnowIcicles501[1] = {{0x143B, 452, 130, 525, 560, 0, 1}};
SnowIcicleSpot g_SnowIcicles502[1] = {{0x1557, 564, 87, 438, 576, 0, 0}};
SnowIcicleSpot g_SnowIcicles503[1] = {{0x16E4, 443, 129, -233, 592, 0, 0}};
SnowIcicleSpot g_SnowIcicles504[1] = {{0x16C9, 740, 147, -394, 544, 0, 1}};
SnowIcicleSpot g_SnowIcicles505[1] = {{0x15AF, 546, 104, -87, 576, 0, 0}};
SnowIcicleSpot g_SnowIcicles506[1] = {{0x141F, 702, 148, 318, 544, 0, 1}};
SnowIcicleSpot g_SnowIcicles507[1] = {{0x131B, 353, 87, 225, 512, 0, 1}};
SnowIcicleSpot g_SnowIcicles508[1] = {{0x118D, 46, 129, 703, 512, 0, 1}};
SnowIcicleSpot g_SnowIcicles509[1] = {{0x1039, -377, 128, 631, 576, 0, 0}};
SnowIcicleSpot g_SnowIcicles510[1] = {{0xE71, -905, 214, 562, 544, 0, 1}};
SnowIcicleSpot g_SnowIcicles513[1] = {{0xCE4, -398, 1, -1080, 896, 1, 0}};
SnowKindSpot g_SnowBalloons513[1] = {{0xCE4, -1494, 203, -372, SNOW_BALLOON_1_POINT}};
SnowIcicleSpot g_SnowIcicles514[1] = {{0xE05, -931, 217, 6, 576, 0, 1}};
SnowIcicleSpot g_SnowIcicles515[1] = {{0xE77, -298, 46, -30, 544, 0, 0}};
SnowIcicleSpot g_SnowIcicles516[1] = {{0xFCA, -400, 44, 105, 560, 0, 0}};
SnowIcicleSpot g_SnowIcicles519[1] = {{0x1239, -367, 1, 448, 896, 1, 0}};
SnowKindSpot g_SnowBalloons519[1] = {{0x1239, 421, 203, 1484, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowBalloons532[1] = {{0x1239, 532, 240, 952, SNOW_BALLOON_3_POINTS}};
SnowKindSpot g_SnowRocks537[1] = {{0x1239, -424, 129, 1307, 0}};
SnowKindSpot g_SnowRocks540[1] = {{0x12E4, 159, 193, 1486, 1}};
SnowKindSpot g_SnowBalloons540[1] = {{0x12E4, 475, 191, 781, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowRocks543[1] = {{0x138F, 324, 127, 1095, 0}};
SnowKindSpot g_SnowRocks544[1] = {{0x138F, 727, 189, 259, 1}};
SnowKindSpot g_SnowRocks545[1] = {{0x1439, 1199, 256, 56, 0}};
SnowKindSpot g_SnowBalloons546[1] = {{0x1439, 808, 185, 711, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowRocks549[1] = {{0x1556, 1113, 155, 320, 1}};
SnowKindSpot g_SnowRocks552[1] = {{0x14E4, 756, 190, -152, 0}};
SnowKindSpot g_SnowRocks553[1] = {{0x143A, 1649, 250, 669, 1}};
SnowKindSpot g_SnowBalloons553[1] = {{0x1446, 1489, 236, 45, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowRocks560[1] = {{0x1272, 266, 157, 1478, 0}};
SnowKindSpot g_SnowRocks561[1] = {{0x1239, 145, 125, 608, 0}};
SnowKindSpot g_SnowBalloons561[1] = {{0x1239, -494, 5, 587, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowRocks563[2] = {{0x1239, -430, 127, 1306, 0}, {0x1239, 221, 125, 516, 0}};
SnowKindSpot g_SnowLooses574[1] = {{0x1439, 999, 738, 639, 0}};
SnowKindSpot g_SnowBalloons575[1] = {{0x13C7, 870, 736, 804, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowLooses576[1] = {{0x1356, 783, 736, 696, 0}};
SnowKindSpot g_SnowLooses577[1] = {{0x12E4, 433, 760, 1284, 0}};
SnowKindSpot g_SnowBalloons578[1] = {{0x1272, 351, 735, 1128, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowLooses579[1] = {{0x1200, -219, 808, 1536, 0}};
SnowKindSpot g_SnowLooses580[1] = {{0x128F, 369, 676, 893, 0}};
SnowKindSpot g_SnowBalloons581[1] = {{0x111D, -258, 740, 1161, SNOW_BALLOON_1_POINT}};
SnowKindSpot g_SnowLooses582[1] = {{0x10AB, -459, 741, 1099, 0}};
SnowKindSpot g_SnowBalloons589[1] = {{0x1072, -834, 383, 926, SNOW_BALLOON_1_POINT}};
SnowRollerSpot g_SnowRollers603[1] = {{0x1072, -623, 64, 885, 0, 4, 4, 1}};
SnowKindSpot g_SnowBalloons603[1] = {{0x1072, -623, 64, 885, SNOW_BALLOON_1_POINT}};
SnowRollerSpot g_SnowRollers607[1] = {{0x1472, 886, 64, 624, 0, 4, 4, 0}};
SnowRollerSpot g_SnowRollers611[2] = {{0x1072, -370, 64, 841, 0, 5, 4, 0}, {0x1072, -876, 55, 931, 128, 5, 4, 0}};
SnowKindSpot g_SnowBalloons611[1] = {{0x1072, -580, 75, 1130, SNOW_BALLOON_3_POINTS}};
SnowRollerSpot g_SnowRollers616[1] = {{0x1472, 880, 62, 626, 0, 5, 5, 1}};
SnowRollerSpot g_SnowRollers620[2] = {{0x871, 670, 33, -634, 0, 6, 4, 0}, {0x871, 583, 75, -1130, 64, 5, 4, 0}};
SnowKindSpot g_SnowBalloons620[1] = {{0x871, 625, 64, -884, SNOW_BALLOON_5_POINTS}};
SnowRollerSpot g_SnowRollers627[1] = {{0x1072, -622, 62, 879, 0, 5, 4, 0}};
SnowKindSpot g_SnowBalloons627[1] = {{0x1072, -665, 33, 630, SNOW_BALLOON_1_POINT}};
SnowRollerSpot g_SnowRollers631[1] = {{0x1472, 882, 62, 627, 0, 5, 5, 1}};
SnowKindSpot g_SnowBalloons634[1] = {{0x11C8, -259, 77, 886, SNOW_BALLOON_1_POINT}};
SnowModelSpot g_SnowModels635[1] = {{0x9C8, 0, 0, 0, SNOW_MODEL_GOAL, SNOW_MODEL_BANNER_POLES}};

#define SECTION(n) void SnowSection##n(s32 section, s32 enter)
SECTION(3); SECTION(12); SECTION(18); SECTION(22); SECTION(29); SECTION(35); SECTION(40); SECTION(48); SECTION(53);
SECTION(56); SECTION(59); SECTION(66); SECTION(70); SECTION(76); SECTION(82); SECTION(90); SECTION(99); SECTION(106);
SECTION(108); SECTION(112); SECTION(113); SECTION(119); SECTION(125); SECTION(137); SECTION(140); SECTION(142);
SECTION(143); SECTION(148); SECTION(149); SECTION(150); SECTION(154); SECTION(159); SECTION(167); SECTION(168);
SECTION(169); SECTION(172); SECTION(173); SECTION(174); SECTION(178); SECTION(179); SECTION(180); SECTION(181);
SECTION(184); SECTION(194); SECTION(195); SECTION(196); SECTION(197); SECTION(200); SECTION(204); SECTION(205);
SECTION(206); SECTION(219); SECTION(221); SECTION(222); SECTION(224); SECTION(225); SECTION(226); SECTION(227);
SECTION(228); SECTION(229); SECTION(233); SECTION(237); SECTION(238); SECTION(239); SECTION(240); SECTION(241);
SECTION(242); SECTION(243); SECTION(244); SECTION(245); SECTION(248); SECTION(252); SECTION(253); SECTION(254);
SECTION(255); SECTION(256); SECTION(257); SECTION(258); SECTION(259); SECTION(260); SECTION(261); SECTION(262);
SECTION(265); SECTION(269); SECTION(270); SECTION(271); SECTION(272); SECTION(273); SECTION(274); SECTION(275);
SECTION(281); SECTION(286); SECTION(295); SECTION(301); SECTION(302); SECTION(303); SECTION(304); SECTION(305);
SECTION(306); SECTION(307); SECTION(309); SECTION(314); SECTION(317); SECTION(318); SECTION(319); SECTION(323);
SECTION(326); SECTION(328); SECTION(332); SECTION(333); SECTION(334); SECTION(335); SECTION(336); SECTION(337);
SECTION(338); SECTION(339); SECTION(340); SECTION(341); SECTION(342); SECTION(343); SECTION(344); SECTION(345);
SECTION(346); SECTION(347); SECTION(348); SECTION(349); SECTION(350); SECTION(355); SECTION(356); SECTION(360);
SECTION(361); SECTION(364); SECTION(366); SECTION(371); SECTION(373); SECTION(378); SECTION(380); SECTION(384);
SECTION(385); SECTION(390); SECTION(393); SECTION(396); SECTION(402); SECTION(407); SECTION(410); SECTION(416);
SECTION(418); SECTION(420); SECTION(421); SECTION(425); SECTION(431); SECTION(432); SECTION(433); SECTION(434);
SECTION(437); SECTION(454); SECTION(459); SECTION(463); SECTION(467); SECTION(473); SECTION(488); SECTION(493);
SECTION(494); SECTION(495); SECTION(496); SECTION(497); SECTION(498); SECTION(499); SECTION(500); SECTION(501);
SECTION(502); SECTION(503); SECTION(504); SECTION(505); SECTION(506); SECTION(507); SECTION(508); SECTION(509);
SECTION(510); SECTION(513); SECTION(514); SECTION(515); SECTION(516); SECTION(519); SECTION(532); SECTION(537);
SECTION(539); SECTION(540); SECTION(543); SECTION(544); SECTION(545); SECTION(546); SECTION(547); SECTION(548);
SECTION(549); SECTION(550); SECTION(551); SECTION(552); SECTION(553); SECTION(554); SECTION(557); SECTION(560);
SECTION(561); SECTION(563); SECTION(574); SECTION(575); SECTION(576); SECTION(577); SECTION(578); SECTION(579);
SECTION(580); SECTION(581); SECTION(582); SECTION(589); SECTION(603); SECTION(607); SECTION(611); SECTION(616);
SECTION(620); SECTION(627); SECTION(631); SECTION(634); SECTION(635);

#define ON(n) [n] = SnowSection##n
SnowEventHandler g_SnowHandlers[636] = {
    ON(3), ON(12), ON(18), ON(22), ON(29), ON(35), ON(40), ON(48), ON(53), ON(56), ON(59), ON(66), ON(70), ON(76),
    ON(82), ON(90), ON(99), ON(106), ON(108), ON(112), ON(113), ON(119), ON(125), ON(137), ON(140), ON(142), ON(143),
    [144] = SnowSection142, [145] = SnowSection143, [146] = SnowSection142, [147] = SnowSection143, ON(148), ON(149),
    ON(150), ON(154), [155] = SnowSection142, [158] = SnowSection143, ON(159), [161] = SnowSection142,
    [163] = SnowSection143, ON(167), ON(168), ON(169), ON(172), ON(173), ON(174), [175] = SnowSection172,
    [176] = SnowSection173, ON(178), ON(179), ON(180), ON(181), ON(184), ON(194), ON(195), ON(196), ON(197), ON(200),
    ON(204), ON(205), ON(206), ON(219), ON(221), ON(222), ON(224), ON(225), ON(226), ON(227), ON(228), ON(229),
    ON(233), ON(237), ON(238), ON(239), ON(240), ON(241), ON(242), ON(243), ON(244), ON(245), ON(248), ON(252),
    ON(253), ON(254), ON(255), ON(256), ON(257), ON(258), ON(259), ON(260), ON(261), ON(262), ON(265), ON(269),
    ON(270), ON(271), ON(272), ON(273), ON(274), ON(275), ON(281), ON(286), ON(295), ON(301), ON(302), ON(303),
    ON(304), ON(305), ON(306), ON(307), ON(309), ON(314), ON(317), ON(318), ON(319), ON(323), ON(326), ON(328),
    ON(332), ON(333), ON(334), ON(335), ON(336), ON(337), ON(338), ON(339), ON(340), ON(341), ON(342), ON(343),
    ON(344), ON(345), ON(346), ON(347), ON(348), ON(349), ON(350), ON(355), ON(356), ON(360), ON(361), ON(364),
    ON(366), ON(371), ON(373), ON(378), ON(380), ON(384), ON(385), ON(390), ON(393), ON(396), ON(402), ON(407),
    ON(410), ON(416), ON(418), ON(420), ON(421), ON(425), ON(431), ON(432), ON(433), ON(434), ON(437), ON(454),
    ON(459), ON(463), ON(467), ON(473), ON(488), ON(493), ON(494), ON(495), ON(496), ON(497), ON(498), ON(499),
    ON(500), ON(501), ON(502), ON(503), ON(504), ON(505), ON(506), ON(507), ON(508), ON(509), ON(510), ON(513),
    ON(514), ON(515), ON(516), ON(519), ON(532), ON(537), ON(539), ON(540), ON(543), ON(544), ON(545), ON(546),
    ON(547), ON(548), ON(549), ON(550), ON(551), ON(552), ON(553), ON(554), ON(557), ON(560), ON(561), ON(563),
    ON(574), ON(575), ON(576), ON(577), ON(578), ON(579), ON(580), ON(581), ON(582), ON(589), ON(603), ON(607),
    ON(611), ON(616), ON(620), ON(627), ON(631), ON(634), ON(635),
};
