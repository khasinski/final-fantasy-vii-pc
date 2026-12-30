// Most openings travel from a fixed point to the formation's camera placement.
// Each track waits for the move to finish. Explicit array sizes preserve padding.
#define OPENING_POS(x, y, z, frames) \
    CAM_POS_SET, CAM_XYZ(x, y, z), CAM_POS_MOVE_TO_PLACEMENT, (frames), CAM_POS_HOLD(frames), CAM_POS_END
#define OPENING_TARGET(x, y, z, frames) \
    CAM_TARGET_SET, CAM_XYZ(x, y, z), CAM_TARGET_MOVE_TO_PLACEMENT, (frames), CAM_TARGET_HOLD(frames), CAM_TARGET_END

static u8 s_OpeningCamera0[16] = {OPENING_POS(1000, -32000, 1000, 60)};
static u8 s_OpeningTarget0[16] = {OPENING_TARGET(-1000, -1000, -1000, 60)};
static u8 s_OpeningCamera1[16] = {OPENING_POS(5000, -100, 8000, 60)};
static u8 s_OpeningTarget1[16] = {OPENING_TARGET(1000, -1000, 5000, 60)};
static u8 s_OpeningCamera2[16] = {OPENING_POS(5000, -100, 4000, 60)};
static u8 s_OpeningTarget2[16] = {OPENING_TARGET(-5000, -100, -5000, 60)};
static u8 s_OpeningCamera3[16] = {OPENING_POS(5000, -100, -4000, 60)};
static u8 s_OpeningTarget3[16] = {OPENING_TARGET(-1000, -2000, -1000, 60)};
static u8 s_OpeningCamera4[16] = {OPENING_POS(5000, -100, -8000, 60)};
static u8 s_OpeningTarget4[16] = {OPENING_TARGET(-2000, -100, 10000, 60)};
static u8 s_OpeningCamera5[16] = {OPENING_POS(5000, -5000, 8000, 60)};
static u8 s_OpeningTarget5[16] = {OPENING_TARGET(-3000, -4000, 2000, 60)};
static u8 s_OpeningCamera6[16] = {OPENING_POS(5000, -5000, 4000, 60)};
static u8 s_OpeningTarget6[16] = {OPENING_TARGET(-3000, -5000, 4000, 60)};
static u8 s_OpeningCamera7[16] = {OPENING_POS(5000, -5000, -4000, 60)};
static u8 s_OpeningTarget7[16] = {OPENING_TARGET(1000, -2000, 4000, 60)};
static u8 s_OpeningCamera8[16] = {OPENING_POS(5000, -5000, -8000, 60)};
static u8 s_OpeningTarget8[16] = {OPENING_TARGET(1000, -6000, 5000, 60)};
static u8 s_OpeningCamera9[16] = {OPENING_POS(5000, -12000, 8000, 60)};
static u8 s_OpeningTarget9[16] = {OPENING_TARGET(-5000, -8000, 3000, 60)};
static u8 s_OpeningCamera10[16] = {OPENING_POS(5000, -12000, 4000, 60)};
static u8 s_OpeningTarget10[16] = {OPENING_TARGET(-1000, -1000, 5000, 60)};
static u8 s_OpeningCamera11[16] = {OPENING_POS(5000, -12000, -4000, 60)};
static u8 s_OpeningTarget11[16] = {OPENING_TARGET(1000, -4000, 8000, 60)};
static u8 s_OpeningCamera12[16] = {OPENING_POS(5000, -12000, -8000, 60)};
static u8 s_OpeningTarget12[16] = {OPENING_TARGET(-3000, -1000, 3000, 60)};
static u8 s_OpeningCamera13[16] = {OPENING_POS(5000, -20000, 8000, 60)};
static u8 s_OpeningTarget13[16] = {OPENING_TARGET(-1000, -6000, 6000, 60)};
static u8 s_OpeningCamera14[16] = {OPENING_POS(5000, -20000, 4000, 60)};
static u8 s_OpeningTarget14[16] = {OPENING_TARGET(-2000, -1000, -12000, 60)};
static u8 s_OpeningCamera15[16] = {OPENING_POS(5000, -20000, -4000, 60)};
static u8 s_OpeningTarget15[16] = {OPENING_TARGET(10, -8000, 1000, 60)};
static u8 s_OpeningCamera16[16] = {OPENING_POS(5000, -20000, -8000, 60)};
static u8 s_OpeningTarget16[16] = {OPENING_TARGET(-1000, -1000, 3000, 60)};
static u8 s_OpeningCamera17[16] = {OPENING_POS(2000, -100, 8000, 60)};
static u8 s_OpeningTarget17[16] = {OPENING_TARGET(-1000, -1000, 5000, 60)};
static u8 s_OpeningCamera18[16] = {OPENING_POS(2000, -100, 4000, 60)};
static u8 s_OpeningTarget18[16] = {OPENING_TARGET(-5000, -100, -5000, 60)};
static u8 s_OpeningCamera19[16] = {OPENING_POS(2000, -100, -4000, 60)};
static u8 s_OpeningTarget19[16] = {OPENING_TARGET(-3000, -1200, -1000, 60)};
static u8 s_OpeningCamera20[16] = {OPENING_POS(2000, -100, -8000, 60)};
static u8 s_OpeningTarget20[16] = {OPENING_TARGET(-2000, -100, 10000, 60)};
static u8 s_OpeningCamera21[16] = {OPENING_POS(2000, -5000, 8000, 60)};
static u8 s_OpeningTarget21[16] = {OPENING_TARGET(-3000, -4000, 2000, 60)};
static u8 s_OpeningCamera22[16] = {OPENING_POS(2000, -5000, 4000, 60)};
static u8 s_OpeningTarget22[16] = {OPENING_TARGET(-5000, -2000, 3000, 60)};
static u8 s_OpeningCamera23[16] = {OPENING_POS(2000, -5000, -4000, 60)};
static u8 s_OpeningTarget23[16] = {OPENING_TARGET(1000, -3000, 10000, 60)};
static u8 s_OpeningCamera24[16] = {OPENING_POS(2000, -5000, -8000, 60)};
static u8 s_OpeningTarget24[16] = {OPENING_TARGET(2000, -5000, 20000, 60)};
static u8 s_OpeningCamera25[16] = {OPENING_POS(2000, -12000, 8000, 60)};
static u8 s_OpeningTarget25[16] = {OPENING_TARGET(-5000, -8000, -3000, 60)};
static u8 s_OpeningCamera26[16] = {OPENING_POS(2000, -12000, 4000, 60)};
static u8 s_OpeningTarget26[16] = {OPENING_TARGET(-3000, -1000, 5000, 60)};
static u8 s_OpeningCamera27[16] = {OPENING_POS(2000, -12000, -4000, 60)};
static u8 s_OpeningTarget27[16] = {OPENING_TARGET(1000, -4000, 8000, 60)};
static u8 s_OpeningCamera28[16] = {OPENING_POS(2000, -12000, -8000, 60)};
static u8 s_OpeningTarget28[16] = {OPENING_TARGET(-3000, -1000, 3000, 60)};
static u8 s_OpeningCamera29[16] = {OPENING_POS(2000, -20000, 8000, 60)};
static u8 s_OpeningTarget29[16] = {OPENING_TARGET(-1000, -6000, 6000, 60)};
static u8 s_OpeningCamera30[16] = {OPENING_POS(2000, -20000, 4000, 60)};
static u8 s_OpeningTarget30[16] = {OPENING_TARGET(-2000, -1000, -12000, 60)};
static u8 s_OpeningCamera31[16] = {OPENING_POS(2000, -20000, -4000, 60)};
static u8 s_OpeningTarget31[16] = {OPENING_TARGET(-3000, -8000, 10000, 60)};
static u8 s_OpeningCamera32[16] = {OPENING_POS(2000, -20000, -8000, 60)};
static u8 s_OpeningTarget32[16] = {OPENING_TARGET(-1000, -1000, 3000, 60)};
static u8 s_OpeningCamera33[16] = {OPENING_POS(-2000, -100, 8000, 60)};
static u8 s_OpeningTarget33[16] = {OPENING_TARGET(-1000, -100, -1000, 60)};
static u8 s_OpeningCamera34[16] = {OPENING_POS(-2000, -100, 4000, 60)};
static u8 s_OpeningTarget34[16] = {OPENING_TARGET(-5000, -100, -5000, 60)};
static u8 s_OpeningCamera35[16] = {OPENING_POS(-2000, -100, -4000, 60)};
static u8 s_OpeningTarget35[16] = {OPENING_TARGET(-7000, -1000, 1000, 60)};
static u8 s_OpeningCamera36[16] = {OPENING_POS(-2000, -100, -8000, 60)};
static u8 s_OpeningTarget36[16] = {OPENING_TARGET(-9000, -1000, 10000, 60)};
static u8 s_OpeningCamera37[16] = {OPENING_POS(-2000, -5000, 8000, 60)};
static u8 s_OpeningTarget37[16] = {OPENING_TARGET(-3000, -4000, 2000, 60)};
static u8 s_OpeningCamera38[16] = {OPENING_POS(-2000, -5000, 4000, 60)};
static u8 s_OpeningTarget38[16] = {OPENING_TARGET(-5000, -2000, 5000, 60)};
static u8 s_OpeningCamera39[16] = {OPENING_POS(-2000, -5000, -4000, 60)};
static u8 s_OpeningTarget39[16] = {OPENING_TARGET(1000, -3000, 10000, 60)};
static u8 s_OpeningCamera40[16] = {OPENING_POS(-2000, -5000, -8000, 60)};
static u8 s_OpeningTarget40[16] = {OPENING_TARGET(4000, -5000, 15000, 60)};
static u8 s_OpeningCamera41[16] = {OPENING_POS(-2000, -12000, 8000, 60)};
static u8 s_OpeningTarget41[16] = {OPENING_TARGET(-5000, -8000, -3000, 60)};
static u8 s_OpeningCamera42[16] = {OPENING_POS(-2000, -12000, 4000, 60)};
static u8 s_OpeningTarget42[16] = {OPENING_TARGET(5000, -1000, 15000, 60)};
static u8 s_OpeningCamera43[16] = {OPENING_POS(-2000, -12000, -4000, 60)};
static u8 s_OpeningTarget43[16] = {OPENING_TARGET(1000, -4000, 8000, 60)};
static u8 s_OpeningCamera44[16] = {OPENING_POS(-2000, -12000, -8000, 60)};
static u8 s_OpeningTarget44[16] = {OPENING_TARGET(-3000, -1000, 3000, 60)};
static u8 s_OpeningCamera45[16] = {OPENING_POS(-2000, -20000, 8000, 60)};
static u8 s_OpeningTarget45[16] = {OPENING_TARGET(-2000, -1000, -8000, 60)};
static u8 s_OpeningCamera46[16] = {OPENING_POS(-2000, -20000, 4000, 60)};
static u8 s_OpeningTarget46[16] = {OPENING_TARGET(-5000, -6000, 3000, 60)};
static u8 s_OpeningCamera47[16] = {OPENING_POS(-2000, -20000, -4000, 60)};
static u8 s_OpeningTarget47[16] = {OPENING_TARGET(-3000, -3000, 10000, 60)};
static u8 s_OpeningCamera48[16] = {OPENING_POS(-2000, -20000, -8000, 60)};
static u8 s_OpeningTarget48[16] = {OPENING_TARGET(-1000, -1000, 3000, 60)};
static u8 s_OpeningCamera49[20] = {
    CAM_POS_SET, CAM_XYZ(0, -1376, 1664),
    CAM_POS_HOLD(30),
    CAM_POS_SELECT_PLACEMENT, 1,
    CAM_POS_MOVE_TO_PLACEMENT, 120,
    CAM_POS_HOLD(120),
    CAM_POS_END,
};
static u8 s_OpeningTarget49[20] = {
    CAM_TARGET_SET, CAM_XYZ(0, -1808, 128),
    CAM_TARGET_HOLD(30),
    CAM_TARGET_SELECT_PLACEMENT, 1,
    CAM_TARGET_MOVE_TO_PLACEMENT, 120,
    CAM_TARGET_HOLD(120),
    CAM_TARGET_END,
};
static u8 s_OpeningCamera50[20] = {
    CAM_POS_SET, CAM_XYZ(0, -3232, 2552),
    CAM_POS_HOLD(30),
    CAM_POS_SELECT_PLACEMENT, 2,
    CAM_POS_MOVE_TO_PLACEMENT, 120,
    CAM_POS_HOLD(120),
    CAM_POS_END,
};
static u8 s_OpeningTarget50[20] = {
    CAM_TARGET_SET, CAM_XYZ(0, -3761, -1800),
    CAM_TARGET_HOLD(30),
    CAM_TARGET_SELECT_PLACEMENT, 2,
    CAM_TARGET_MOVE_TO_PLACEMENT, 120,
    CAM_TARGET_HOLD(120),
    CAM_TARGET_END,
};
static u8 s_OpeningCamera51[16] = {OPENING_POS(-12895, -8420, 24305, 60)};
static u8 s_OpeningTarget51[16] = {OPENING_TARGET(-4960, -718, 2128, 60)};
static u8 s_OpeningCamera52[16] = {OPENING_POS(10535, -605, 19102, 60)};
static u8 s_OpeningTarget52[16] = {OPENING_TARGET(-2232, -875, -2195, 60)};
static u8 s_OpeningCamera53[16] = {OPENING_POS(17825, -6536, -8486, 60)};
static u8 s_OpeningTarget53[16] = {OPENING_TARGET(0, -3326, -4940, 60)};
static u8 s_OpeningCamera54[16] = {OPENING_POS(0, -5380, 32767, 60)};
static u8 s_OpeningTarget54[16] = {OPENING_TARGET(0, -2000, 1000, 60)};
static u8 s_OpeningCamera55[16] = {OPENING_POS(17574, -5064, -7068, 60)};
static u8 s_OpeningTarget55[16] = {OPENING_TARGET(0, -1776, -3572, 60)};
static u8 s_OpeningCamera56[16] = {OPENING_POS(-14370, -5434, 18474, 60)};
static u8 s_OpeningTarget56[16] = {OPENING_TARGET(-7186, -3146, 7723, 60)};
static u8 s_OpeningCamera57[28] = {
    CAM_POS_HOLD(25),
    CAM_POS_MOVE_TO, CAM_XYZ(0, -2335, -264), 60,
    CAM_POS_HOLD(60),
    CAM_POS_HOLD(15),
    CAM_POS_SELECT_PLACEMENT, 1,
    CAM_POS_MOVE_TO_PLACEMENT, 80,
    CAM_POS_HOLD(80),
    CAM_POS_END,
};
static u8 s_OpeningTarget57[28] = {
    CAM_TARGET_HOLD(25),
    CAM_TARGET_MOVE_TO, CAM_XYZ(0, -2559, -1800), 60,
    CAM_TARGET_HOLD(60),
    CAM_TARGET_HOLD(15),
    CAM_TARGET_SELECT_PLACEMENT, 1,
    CAM_TARGET_MOVE_TO_PLACEMENT, 80,
    CAM_TARGET_HOLD(80),
    CAM_TARGET_END,
};
static u8 s_OpeningCamera58[12] = {
    CAM_POS_SET_CURRENT,
    CAM_POS_HOLD(30),
    CAM_POS_SELECT_PLACEMENT, 1,
    CAM_POS_MOVE_TO_PLACEMENT, 100,
    CAM_POS_HOLD(100),
    CAM_POS_END,
};
static u8 s_OpeningTarget58[12] = {
    CAM_TARGET_SET_CURRENT,
    CAM_TARGET_HOLD(30),
    CAM_TARGET_SELECT_PLACEMENT, 1,
    CAM_TARGET_MOVE_TO_PLACEMENT, 100,
    CAM_TARGET_HOLD(100),
    CAM_TARGET_END,
};
static u8 s_OpeningCamera59[16] = {
    CAM_POS_SET_CURRENT,
    CAM_POS_SELECT_PLACEMENT, 1,
    CAM_POS_MOVE_TO_PLACEMENT, 50,
    CAM_POS_HOLD(50),
    CAM_POS_SELECT_PLACEMENT, 2,
    CAM_POS_MOVE_TO_PLACEMENT, 50,
    CAM_POS_HOLD(50),
    CAM_POS_END,
};
static u8 s_OpeningTarget59[16] = {
    CAM_TARGET_SET_CURRENT,
    CAM_TARGET_SELECT_PLACEMENT, 1,
    CAM_TARGET_MOVE_TO_PLACEMENT, 50,
    CAM_TARGET_HOLD(50),
    CAM_TARGET_SELECT_PLACEMENT, 2,
    CAM_TARGET_MOVE_TO_PLACEMENT, 50,
    CAM_TARGET_HOLD(50),
    CAM_TARGET_END,
};
static u8 s_OpeningCamera60[12] = {
    CAM_POS_SET_CURRENT,
    CAM_POS_SELECT_PLACEMENT, 0,
    CAM_POS_MOVE_TO_PLACEMENT, 1,
    CAM_POS_HOLD(1),
    CAM_POS_END,
};
static u8 s_OpeningTarget60[12] = {
    CAM_TARGET_SET_CURRENT,
    CAM_TARGET_SELECT_PLACEMENT, 0,
    CAM_TARGET_MOVE_TO_PLACEMENT, 1,
    CAM_TARGET_HOLD(1),
    CAM_TARGET_END,
};
static u8 s_OpeningCamera61[12] = {
    CAM_POS_SET_CURRENT,
    CAM_POS_SELECT_PLACEMENT, 1,
    CAM_POS_MOVE_TO_PLACEMENT, 1,
    CAM_POS_HOLD(1),
    CAM_POS_END,
};
static u8 s_OpeningTarget61[12] = {
    CAM_TARGET_SET_CURRENT,
    CAM_TARGET_SELECT_PLACEMENT, 1,
    CAM_TARGET_MOVE_TO_PLACEMENT, 1,
    CAM_TARGET_HOLD(1),
    CAM_TARGET_END,
};
static u8 s_OpeningCamera62[12] = {
    CAM_POS_SET_CURRENT,
    CAM_POS_SELECT_PLACEMENT, 2,
    CAM_POS_MOVE_TO_PLACEMENT, 1,
    CAM_POS_HOLD(1),
    CAM_POS_END,
};
static u8 s_OpeningTarget62[12] = {
    CAM_TARGET_SET_CURRENT,
    CAM_TARGET_SELECT_PLACEMENT, 2,
    CAM_TARGET_MOVE_TO_PLACEMENT, 1,
    CAM_TARGET_HOLD(1),
    CAM_TARGET_END,
};
static u8 s_OpeningCamera63[12] = {
    CAM_POS_SET_CURRENT,
    CAM_POS_SELECT_PLACEMENT, 3,
    CAM_POS_MOVE_TO_PLACEMENT, 1,
    CAM_POS_HOLD(1),
    CAM_POS_END,
};
static u8 s_OpeningTarget63[12] = {
    CAM_TARGET_SET_CURRENT,
    CAM_TARGET_SELECT_PLACEMENT, 3,
    CAM_TARGET_MOVE_TO_PLACEMENT, 1,
    CAM_TARGET_HOLD(1),
    CAM_TARGET_END,
};
static u8 s_OpeningCamera64[16] = {OPENING_POS(30000, -8520, -11973, 60)};
static u8 s_OpeningTarget64[16] = {OPENING_TARGET(0, 3167, 172, 60)};
static u8 s_OpeningCamera65[16] = {OPENING_POS(-15000, -30000, 30000, 60)};
static u8 s_OpeningTarget65[16] = {OPENING_TARGET(-5000, 0, 10000, 49)};
static u8 s_OpeningCamera66[16] = {OPENING_POS(32000, 1000, -10000, 60)};
static u8 s_OpeningTarget66[16] = {OPENING_TARGET(0, -2000, 500, 60)};
static u8 s_OpeningCamera67[16] = {OPENING_POS(0, -25000, 28000, 60)};
static u8 s_OpeningTarget67[16] = {OPENING_TARGET(0, -13000, -4000, 60)};
static u8 s_OpeningCamera68[44] = {
    CAM_POS_MOVE_TO, CAM_XYZ(0, -200, 4000), 28,
    CAM_POS_HOLD(28),
    CAM_POS_MOVE_TO, CAM_XYZ(0, -800, -15000), 50,
    CAM_POS_HOLD(50),
    CAM_POS_MOVE_TO, CAM_XYZ(0, -900, -5000), 40,
    CAM_POS_HOLD(40),
    CAM_POS_SELECT_PLACEMENT, 2,
    CAM_POS_MOVE_TO_PLACEMENT, 30,
    CAM_POS_HOLD(30),
    CAM_POS_END,
};
static u8 s_OpeningTarget68[48] = {
    CAM_TARGET_MOVE_TO, CAM_XYZ(0, -400, 8000), 23,
    CAM_TARGET_HOLD(23),
    CAM_TARGET_MOVE_TO, CAM_XYZ(0, -700, -8000), 55,
    CAM_TARGET_HOLD(55),
    CAM_TARGET_MOVE_TO, CAM_XYZ(0, -1000, 1000), 40,
    CAM_TARGET_HOLD(40),
    CAM_TARGET_HOLD(20),
    CAM_TARGET_LINEAR,
    CAM_TARGET_SELECT_PLACEMENT, 2,
    CAM_TARGET_MOVE_TO_PLACEMENT, 10,
    CAM_TARGET_HOLD(10),
    CAM_TARGET_EASED,
    CAM_TARGET_END,
};
static u8 s_OpeningCamera69[36] = {
    CAM_POS_MOVE_TO, CAM_XYZ(2156, -1907, -8070), 37,
    CAM_POS_HOLD(37),
    CAM_POS_MOVE_TO, CAM_XYZ(0, -1543, -4700), 1,
    CAM_POS_HOLD(1),
    CAM_POS_HOLD(20),
    CAM_POS_SELECT_PLACEMENT, 1,
    CAM_POS_MOVE_TO_PLACEMENT, 40,
    CAM_POS_HOLD(40),
    CAM_POS_SET_TOGGLE, 0, 0,
    CAM_POS_END,
};
static u8 s_OpeningTarget69[36] = {
    CAM_TARGET_MOVE_TO, CAM_XYZ(0, -887, -2043), 37,
    CAM_TARGET_HOLD(37),
    CAM_TARGET_MOVE_TO, CAM_XYZ(0, -248, 1700), 1,
    CAM_TARGET_HOLD(1),
    CAM_TARGET_HOLD(20),
    CAM_TARGET_SELECT_PLACEMENT, 1,
    CAM_TARGET_MOVE_TO_PLACEMENT, 40,
    CAM_TARGET_HOLD(40),
    CAM_TARGET_END,
};
static u8 s_OpeningCamera70[12] = {
    CAM_POS_SET_CURRENT,
    CAM_POS_SELECT_PLACEMENT, 0,
    CAM_POS_MOVE_TO_PLACEMENT, 60,
    CAM_POS_HOLD(60),
    CAM_POS_END,
};
static u8 s_OpeningTarget70[12] = {
    CAM_TARGET_SET_CURRENT,
    CAM_TARGET_SELECT_PLACEMENT, 0,
    CAM_TARGET_MOVE_TO_PLACEMENT, 60,
    CAM_TARGET_HOLD(60),
    CAM_TARGET_END,
};
static u8 s_OpeningCamera71[12] = {
    CAM_POS_SET_CURRENT,
    CAM_POS_SELECT_PLACEMENT, 1,
    CAM_POS_MOVE_TO_PLACEMENT, 60,
    CAM_POS_HOLD(60),
    CAM_POS_END,
};
static u8 s_OpeningTarget71[12] = {
    CAM_TARGET_SET_CURRENT,
    CAM_TARGET_SELECT_PLACEMENT, 1,
    CAM_TARGET_MOVE_TO_PLACEMENT, 60,
    CAM_TARGET_HOLD(60),
    CAM_TARGET_END,
};
static u8 s_OpeningCamera72[12] = {
    CAM_POS_SET_CURRENT,
    CAM_POS_SELECT_PLACEMENT, 2,
    CAM_POS_MOVE_TO_PLACEMENT, 60,
    CAM_POS_HOLD(60),
    CAM_POS_END,
};
static u8 s_OpeningTarget72[12] = {
    CAM_TARGET_SET_CURRENT,
    CAM_TARGET_SELECT_PLACEMENT, 2,
    CAM_TARGET_MOVE_TO_PLACEMENT, 60,
    CAM_TARGET_HOLD(60),
    CAM_TARGET_END,
};
static u8 s_OpeningCamera73[12] = {
    CAM_POS_SET_CURRENT,
    CAM_POS_SELECT_PLACEMENT, 3,
    CAM_POS_MOVE_TO_PLACEMENT, 60,
    CAM_POS_HOLD(60),
    CAM_POS_END,
};
static u8 s_OpeningTarget73[12] = {
    CAM_TARGET_SET_CURRENT,
    CAM_TARGET_SELECT_PLACEMENT, 3,
    CAM_TARGET_MOVE_TO_PLACEMENT, 60,
    CAM_TARGET_HOLD(60),
    CAM_TARGET_END,
};
static u8 s_OpeningCamera74[16] = {OPENING_POS(-1000, -30000, 1000, 60)};
static u8 s_OpeningTarget74[16] = {OPENING_TARGET(1000, 0, -10000, 60)};
static u8 s_OpeningCamera75[12] = {
    CAM_POS_SET_CURRENT,
    CAM_POS_SELECT_PLACEMENT, 1,
    CAM_POS_MOVE_TO_PLACEMENT, 30,
    CAM_POS_HOLD(30),
    CAM_POS_END,
};
static u8 s_OpeningTarget75[12] = {
    CAM_TARGET_SET_CURRENT,
    CAM_TARGET_SELECT_PLACEMENT, 1,
    CAM_TARGET_MOVE_TO_PLACEMENT, 30,
    CAM_TARGET_HOLD(30),
    CAM_TARGET_END,
};
static u8 s_OpeningCamera76[16] = {OPENING_POS(-8000, -14000, 0, 60)};
static u8 s_OpeningTarget76[16] = {OPENING_TARGET(-25000, -9000, 0, 60)};
static u8 s_OpeningCamera77[20] = {
    CAM_POS_SET_CURRENT,
    CAM_POS_SELECT_PLACEMENT, 1,
    CAM_POS_MOVE_TO_PLACEMENT, 1,
    CAM_POS_HOLD(1),
    CAM_POS_HOLD(53),
    CAM_POS_SELECT_PLACEMENT, 2,
    CAM_POS_MOVE_TO_PLACEMENT, 100,
    CAM_POS_HOLD(100),
    CAM_POS_END,
};
static u8 s_OpeningTarget77[20] = {
    CAM_TARGET_SET_CURRENT,
    CAM_TARGET_SELECT_PLACEMENT, 1,
    CAM_TARGET_MOVE_TO_PLACEMENT, 1,
    CAM_TARGET_HOLD(1),
    CAM_TARGET_HOLD(50),
    CAM_TARGET_SELECT_PLACEMENT, 2,
    CAM_TARGET_MOVE_TO_PLACEMENT, 100,
    CAM_TARGET_HOLD(100),
    CAM_TARGET_END,
};
static u8 s_OpeningCamera78[16] = {OPENING_POS(0, -1000, -10000, 60)};
static u8 s_OpeningTarget78[16] = {OPENING_TARGET(0, -4000, -20000, 60)};
static u8 s_OpeningCamera79[16] = {OPENING_POS(0, -5000, 30000, 60)};
static u8 s_OpeningTarget79[16] = {OPENING_TARGET(0, -300, 15000, 60)};
static u8 s_OpeningCamera80[12] = {
    CAM_POS_SET_CURRENT,
    CAM_POS_SELECT_PLACEMENT, 0,
    CAM_POS_MOVE_TO_PLACEMENT, 30,
    CAM_POS_HOLD(30),
    CAM_POS_END,
};
static u8 s_OpeningTarget80[12] = {
    CAM_TARGET_SET_CURRENT,
    CAM_TARGET_SELECT_PLACEMENT, 0,
    CAM_TARGET_MOVE_TO_PLACEMENT, 30,
    CAM_TARGET_HOLD(30),
    CAM_TARGET_END,
};
static u8 s_OpeningCamera81[12] = {
    CAM_POS_SET_CURRENT,
    CAM_POS_SELECT_PLACEMENT, 1,
    CAM_POS_MOVE_TO_PLACEMENT, 30,
    CAM_POS_HOLD(30),
    CAM_POS_END,
};
static u8 s_OpeningTarget81[12] = {
    CAM_TARGET_SET_CURRENT,
    CAM_TARGET_SELECT_PLACEMENT, 1,
    CAM_TARGET_MOVE_TO_PLACEMENT, 30,
    CAM_TARGET_HOLD(30),
    CAM_TARGET_END,
};
static u8 s_OpeningCamera82[12] = {
    CAM_POS_SET_CURRENT,
    CAM_POS_SELECT_PLACEMENT, 2,
    CAM_POS_MOVE_TO_PLACEMENT, 30,
    CAM_POS_HOLD(30),
    CAM_POS_END,
};
static u8 s_OpeningTarget82[12] = {
    CAM_TARGET_SET_CURRENT,
    CAM_TARGET_SELECT_PLACEMENT, 2,
    CAM_TARGET_MOVE_TO_PLACEMENT, 30,
    CAM_TARGET_HOLD(30),
    CAM_TARGET_END,
};
static u8 s_OpeningCamera83[12] = {
    CAM_POS_SET_CURRENT,
    CAM_POS_SELECT_PLACEMENT, 3,
    CAM_POS_MOVE_TO_PLACEMENT, 30,
    CAM_POS_HOLD(30),
    CAM_POS_END,
};
static u8 s_OpeningTarget83[12] = {
    CAM_TARGET_SET_CURRENT,
    CAM_TARGET_SELECT_PLACEMENT, 3,
    CAM_TARGET_MOVE_TO_PLACEMENT, 30,
    CAM_TARGET_HOLD(30),
    CAM_TARGET_END,
};
static u8 s_OpeningCamera84[12] = {
    CAM_POS_SET_CURRENT,
    CAM_POS_SELECT_PLACEMENT, 0,
    CAM_POS_MOVE_TO_PLACEMENT, 30,
    CAM_POS_HOLD(30),
    CAM_POS_END,
};
static u8 s_OpeningTarget84[12] = {
    CAM_TARGET_SET_CURRENT,
    CAM_TARGET_SELECT_PLACEMENT, 0,
    CAM_TARGET_MOVE_TO_PLACEMENT, 30,
    CAM_TARGET_HOLD(30),
    CAM_TARGET_END,
};
static u8 s_OpeningCamera85[16] = {OPENING_POS(0, -28000, 26000, 60)};
static u8 s_OpeningTarget85[16] = {OPENING_TARGET(0, -4000, 8000, 60)};
static u8 s_OpeningCamera86[16] = {OPENING_POS(31000, -30000, 0, 60)};
static u8 s_OpeningTarget86[16] = {OPENING_TARGET(0, 2000, 0, 60)};
static u8 s_OpeningCamera87[16] = {OPENING_POS(0, -7000, 25000, 60)};
static u8 s_OpeningTarget87[16] = {OPENING_TARGET(0, -1000, 1000, 60)};
static u8 s_OpeningCamera88[220] = {
    CAM_POS_SET_TOGGLE, 0, 88,
    CAM_POS_LINEAR,
    CAM_POS_SET, CAM_XYZ(32767, 8888, 704),
    CAM_POS_MOVE_TO, CAM_XYZ(25134, 6584, 725), 59,
    CAM_POS_HOLD(59),
    CAM_POS_MOVE_TO, CAM_XYZ(789, 56, 382), 1,
    CAM_POS_HOLD(1),
    CAM_POS_FLASH,
    CAM_POS_HOLD(6),
    CAM_POS_MOVE_TO, CAM_XYZ(25134, 6584, 725), 1,
    CAM_POS_HOLD(1),
    CAM_POS_MOVE_TO, CAM_XYZ(17501, 4280, 746), 40,
    CAM_POS_HOLD(40),
    CAM_POS_MOVE_TO, CAM_XYZ(1128, -456, -501), 1,
    CAM_POS_HOLD(1),
    CAM_POS_FLASH,
    CAM_POS_HOLD(5),
    CAM_POS_MOVE_TO, CAM_XYZ(17501, 4280, 746), 1,
    CAM_POS_HOLD(1),
    CAM_POS_MOVE_TO, CAM_XYZ(9867, 1976, 766), 30,
    CAM_POS_HOLD(30),
    CAM_POS_MOVE_TO, CAM_XYZ(379, -520, 1386), 1,
    CAM_POS_HOLD(1),
    CAM_POS_FLASH,
    CAM_POS_HOLD(4),
    CAM_POS_MOVE_TO, CAM_XYZ(759, -904, -1281), 1,
    CAM_POS_HOLD(1),
    CAM_POS_FLASH,
    CAM_POS_HOLD(4),
    CAM_POS_MOVE_TO, CAM_XYZ(-50, -712, 1030), 1,
    CAM_POS_HOLD(1),
    CAM_POS_FLASH,
    CAM_POS_HOLD(4),
    CAM_POS_MOVE_TO, CAM_XYZ(9867, 1976, 766), 1,
    CAM_POS_HOLD(1),
    CAM_POS_MOVE_TO, CAM_XYZ(2234, -328, 787), 20,
    CAM_POS_HOLD(20),
    CAM_POS_MOVE_TO, CAM_XYZ(82, -904, -755), 1,
    CAM_POS_HOLD(1),
    CAM_POS_FLASH,
    CAM_POS_HOLD(3),
    CAM_POS_MOVE_TO, CAM_XYZ(0, -648, 1316), 1,
    CAM_POS_HOLD(1),
    CAM_POS_FLASH,
    CAM_POS_HOLD(3),
    CAM_POS_MOVE_TO, CAM_XYZ(57, -904, -849), 1,
    CAM_POS_HOLD(1),
    CAM_POS_FLASH,
    CAM_POS_HOLD(3),
    CAM_POS_EASED,
    CAM_POS_MOVE_TO_PLACEMENT, 30,
    CAM_POS_HOLD(30),
    CAM_POS_SET_TOGGLE, 0, 0,
    CAM_POS_END,
};
static u8 s_OpeningTarget88[204] = {
    CAM_TARGET_LINEAR,
    CAM_TARGET_SET, CAM_XYZ(0, -464, 224),
    CAM_TARGET_MOVE_TO, CAM_XYZ(0, -464, 224), 59,
    CAM_TARGET_HOLD(59),
    CAM_TARGET_MOVE_TO, CAM_XYZ(0, -544, 1700), 1,
    CAM_TARGET_HOLD(1),
    CAM_TARGET_HOLD(6),
    CAM_TARGET_MOVE_TO, CAM_XYZ(0, -464, 224), 1,
    CAM_TARGET_HOLD(1),
    CAM_TARGET_MOVE_TO, CAM_XYZ(0, -464, 224), 40,
    CAM_TARGET_HOLD(40),
    CAM_TARGET_MOVE_TO, CAM_XYZ(0, -786, -1104), 1,
    CAM_TARGET_HOLD(1),
    CAM_TARGET_HOLD(5),
    CAM_TARGET_MOVE_TO, CAM_XYZ(0, -464, 224), 1,
    CAM_TARGET_HOLD(1),
    CAM_TARGET_MOVE_TO, CAM_XYZ(0, -464, 224), 30,
    CAM_TARGET_HOLD(30),
    CAM_TARGET_MOVE_TO, CAM_XYZ(0, -664, 1680), 1,
    CAM_TARGET_HOLD(1),
    CAM_TARGET_HOLD(4),
    CAM_TARGET_MOVE_TO, CAM_XYZ(0, -872, -1168), 1,
    CAM_TARGET_HOLD(1),
    CAM_TARGET_HOLD(4),
    CAM_TARGET_MOVE_TO, CAM_XYZ(0, -658, 1540), 1,
    CAM_TARGET_HOLD(1),
    CAM_TARGET_HOLD(4),
    CAM_TARGET_MOVE_TO, CAM_XYZ(0, -464, 224), 1,
    CAM_TARGET_HOLD(1),
    CAM_TARGET_MOVE_TO, CAM_XYZ(0, -464, 224), 20,
    CAM_TARGET_HOLD(20),
    CAM_TARGET_MOVE_TO, CAM_XYZ(32, -931, -1264), 1,
    CAM_TARGET_HOLD(1),
    CAM_TARGET_HOLD(3),
    CAM_TARGET_MOVE_TO, CAM_XYZ(0, -756, 2084), 1,
    CAM_TARGET_HOLD(1),
    CAM_TARGET_HOLD(3),
    CAM_TARGET_MOVE_TO, CAM_XYZ(32, -946, -1360), 1,
    CAM_TARGET_HOLD(1),
    CAM_TARGET_HOLD(3),
    CAM_TARGET_EASED,
    CAM_TARGET_MOVE_TO_PLACEMENT, 30,
    CAM_TARGET_HOLD(30),
    CAM_TARGET_END,
};
static u8 s_OpeningCamera89[16] = {OPENING_POS(0, -2603, 25000, 60)};
static u8 s_OpeningTarget89[16] = {OPENING_TARGET(0, -2010, -1278, 60)};
static u8 s_OpeningCamera90[12] = {
    CAM_POS_SET_CURRENT,
    CAM_POS_SELECT_PLACEMENT, 0,
    CAM_POS_MOVE_TO_PLACEMENT, 45,
    CAM_POS_HOLD(45),
    CAM_POS_END,
};
static u8 s_OpeningTarget90[12] = {
    CAM_TARGET_SET_CURRENT,
    CAM_TARGET_SELECT_PLACEMENT, 0,
    CAM_TARGET_MOVE_TO_PLACEMENT, 45,
    CAM_TARGET_HOLD(45),
    CAM_TARGET_END,
};
static u8 s_OpeningCamera91[12] = {
    CAM_POS_SET_CURRENT,
    CAM_POS_SELECT_PLACEMENT, 1,
    CAM_POS_MOVE_TO_PLACEMENT, 45,
    CAM_POS_HOLD(45),
    CAM_POS_END,
};
static u8 s_OpeningTarget91[12] = {
    CAM_TARGET_SET_CURRENT,
    CAM_TARGET_SELECT_PLACEMENT, 1,
    CAM_TARGET_MOVE_TO_PLACEMENT, 45,
    CAM_TARGET_HOLD(45),
    CAM_TARGET_END,
};
static u8 s_OpeningCamera92[12] = {
    CAM_POS_SET_CURRENT,
    CAM_POS_SELECT_PLACEMENT, 2,
    CAM_POS_MOVE_TO_PLACEMENT, 45,
    CAM_POS_HOLD(45),
    CAM_POS_END,
};
static u8 s_OpeningTarget92[12] = {
    CAM_TARGET_SET_CURRENT,
    CAM_TARGET_SELECT_PLACEMENT, 2,
    CAM_TARGET_MOVE_TO_PLACEMENT, 45,
    CAM_TARGET_HOLD(45),
    CAM_TARGET_END,
};
static u8 s_OpeningCamera93[12] = {
    CAM_POS_SET_CURRENT,
    CAM_POS_SELECT_PLACEMENT, 3,
    CAM_POS_MOVE_TO_PLACEMENT, 45,
    CAM_POS_HOLD(45),
    CAM_POS_END,
};
static u8 s_OpeningTarget93[12] = {
    CAM_TARGET_SET_CURRENT,
    CAM_TARGET_SELECT_PLACEMENT, 3,
    CAM_TARGET_MOVE_TO_PLACEMENT, 45,
    CAM_TARGET_HOLD(45),
    CAM_TARGET_END,
};
static u8 s_OpeningCamera94[16] = {OPENING_POS(-30000, -400, 16000, 60)};
static u8 s_OpeningTarget94[16] = {OPENING_TARGET(0, 6500, 2000, 60)};
static u8 s_OpeningCamera95[16] = {OPENING_POS(26144, -6640, -900, 60)};
static u8 s_OpeningTarget95[16] = {OPENING_TARGET(-5000, -3000, 400, 60)};
static u8 s_OpeningCamera96[16] = {OPENING_POS(-4000, -32000, 32000, 60)};
static u8 s_OpeningTarget96[16] = {OPENING_TARGET(0, 0, 4000, 60)};
static u8 s_OpeningCamera97[16] = {OPENING_POS(-4000, -24000, -32000, 60)};
static u8 s_OpeningTarget97[16] = {OPENING_TARGET(0, -8000, 0, 60)};
static u8 s_OpeningCamera98[16] = {OPENING_POS(-14000, -30000, 9000, 60)};
static u8 s_OpeningTarget98[16] = {OPENING_TARGET(0, 2000, 0, 60)};
static u8 s_OpeningCamera99[16] = {OPENING_POS(-2000, -32000, -12000, 60)};
static u8 s_OpeningTarget99[16] = {OPENING_TARGET(-1000, -3000, -3000, 60)};
static u8 s_OpeningCamera100[16] = {OPENING_POS(0, -15000, 30000, 60)};
static u8 s_OpeningTarget100[16] = {OPENING_TARGET(0, -5000, 10000, 60)};
static u8 s_OpeningCamera101[16] = {OPENING_POS(3756, -1288, 25465, 60)};
static u8 s_OpeningTarget101[16] = {OPENING_TARGET(0, -1200, 140, 60)};
static u8 s_OpeningCamera102[16] = {OPENING_POS(8508, -4167, 7795, 60)};
static u8 s_OpeningTarget102[16] = {OPENING_TARGET(0, -1089, 813, 60)};
u8* g_BattleOpeningCameraScripts[103] = {
    s_OpeningCamera0,   s_OpeningCamera1,  s_OpeningCamera2,  s_OpeningCamera3,  s_OpeningCamera4,   s_OpeningCamera5,
    s_OpeningCamera6,   s_OpeningCamera7,  s_OpeningCamera8,  s_OpeningCamera9,  s_OpeningCamera10,  s_OpeningCamera11,
    s_OpeningCamera12,  s_OpeningCamera13, s_OpeningCamera14, s_OpeningCamera15, s_OpeningCamera16,  s_OpeningCamera17,
    s_OpeningCamera18,  s_OpeningCamera19, s_OpeningCamera20, s_OpeningCamera21, s_OpeningCamera22,  s_OpeningCamera23,
    s_OpeningCamera24,  s_OpeningCamera25, s_OpeningCamera26, s_OpeningCamera27, s_OpeningCamera28,  s_OpeningCamera29,
    s_OpeningCamera30,  s_OpeningCamera31, s_OpeningCamera32, s_OpeningCamera33, s_OpeningCamera34,  s_OpeningCamera35,
    s_OpeningCamera36,  s_OpeningCamera37, s_OpeningCamera38, s_OpeningCamera39, s_OpeningCamera40,  s_OpeningCamera41,
    s_OpeningCamera42,  s_OpeningCamera43, s_OpeningCamera44, s_OpeningCamera45, s_OpeningCamera46,  s_OpeningCamera47,
    s_OpeningCamera48,  s_OpeningCamera49, s_OpeningCamera50, s_OpeningCamera51, s_OpeningCamera52,  s_OpeningCamera53,
    s_OpeningCamera54,  s_OpeningCamera55, s_OpeningCamera56, s_OpeningCamera57, s_OpeningCamera58,  s_OpeningCamera59,
    s_OpeningCamera60,  s_OpeningCamera61, s_OpeningCamera62, s_OpeningCamera63, s_OpeningCamera64,  s_OpeningCamera65,
    s_OpeningCamera66,  s_OpeningCamera67, s_OpeningCamera68, s_OpeningCamera69, s_OpeningCamera70,  s_OpeningCamera71,
    s_OpeningCamera72,  s_OpeningCamera73, s_OpeningCamera74, s_OpeningCamera75, s_OpeningCamera76,  s_OpeningCamera77,
    s_OpeningCamera78,  s_OpeningCamera79, s_OpeningCamera80, s_OpeningCamera81, s_OpeningCamera82,  s_OpeningCamera83,
    s_OpeningCamera84,  s_OpeningCamera85, s_OpeningCamera86, s_OpeningCamera87, s_OpeningCamera88,  s_OpeningCamera89,
    s_OpeningCamera90,  s_OpeningCamera91, s_OpeningCamera92, s_OpeningCamera93, s_OpeningCamera94,  s_OpeningCamera95,
    s_OpeningCamera96,  s_OpeningCamera97, s_OpeningCamera98, s_OpeningCamera99, s_OpeningCamera100, s_OpeningCamera101,
    s_OpeningCamera102,
};
u8* g_BattleOpeningTargetScripts[103] = {
    s_OpeningTarget0,   s_OpeningTarget1,  s_OpeningTarget2,  s_OpeningTarget3,  s_OpeningTarget4,   s_OpeningTarget5,
    s_OpeningTarget6,   s_OpeningTarget7,  s_OpeningTarget8,  s_OpeningTarget9,  s_OpeningTarget10,  s_OpeningTarget11,
    s_OpeningTarget12,  s_OpeningTarget13, s_OpeningTarget14, s_OpeningTarget15, s_OpeningTarget16,  s_OpeningTarget17,
    s_OpeningTarget18,  s_OpeningTarget19, s_OpeningTarget20, s_OpeningTarget21, s_OpeningTarget22,  s_OpeningTarget23,
    s_OpeningTarget24,  s_OpeningTarget25, s_OpeningTarget26, s_OpeningTarget27, s_OpeningTarget28,  s_OpeningTarget29,
    s_OpeningTarget30,  s_OpeningTarget31, s_OpeningTarget32, s_OpeningTarget33, s_OpeningTarget34,  s_OpeningTarget35,
    s_OpeningTarget36,  s_OpeningTarget37, s_OpeningTarget38, s_OpeningTarget39, s_OpeningTarget40,  s_OpeningTarget41,
    s_OpeningTarget42,  s_OpeningTarget43, s_OpeningTarget44, s_OpeningTarget45, s_OpeningTarget46,  s_OpeningTarget47,
    s_OpeningTarget48,  s_OpeningTarget49, s_OpeningTarget50, s_OpeningTarget51, s_OpeningTarget52,  s_OpeningTarget53,
    s_OpeningTarget54,  s_OpeningTarget55, s_OpeningTarget56, s_OpeningTarget57, s_OpeningTarget58,  s_OpeningTarget59,
    s_OpeningTarget60,  s_OpeningTarget61, s_OpeningTarget62, s_OpeningTarget63, s_OpeningTarget64,  s_OpeningTarget65,
    s_OpeningTarget66,  s_OpeningTarget67, s_OpeningTarget68, s_OpeningTarget69, s_OpeningTarget70,  s_OpeningTarget71,
    s_OpeningTarget72,  s_OpeningTarget73, s_OpeningTarget74, s_OpeningTarget75, s_OpeningTarget76,  s_OpeningTarget77,
    s_OpeningTarget78,  s_OpeningTarget79, s_OpeningTarget80, s_OpeningTarget81, s_OpeningTarget82,  s_OpeningTarget83,
    s_OpeningTarget84,  s_OpeningTarget85, s_OpeningTarget86, s_OpeningTarget87, s_OpeningTarget88,  s_OpeningTarget89,
    s_OpeningTarget90,  s_OpeningTarget91, s_OpeningTarget92, s_OpeningTarget93, s_OpeningTarget94,  s_OpeningTarget95,
    s_OpeningTarget96,  s_OpeningTarget97, s_OpeningTarget98, s_OpeningTarget99, s_OpeningTarget100, s_OpeningTarget101,
    s_OpeningTarget102,
};

#undef OPENING_POS
#undef OPENING_TARGET
