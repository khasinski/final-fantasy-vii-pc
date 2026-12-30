//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect hades, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/camera_script.h"
#include "../magic/hades.h"

#define COLOR_WORD(r, g, b, code) ((code) << 24 | (b) << 16 | (g) << 8 | (r))

extern SpriteAnim g_HadesFireAnim;

MATRIX g_MagicStageMat = {0};
MATRIX g_MagicDiscMat = {0};
SVECTOR g_MagicStageRot = {0, 0, 0};
s32 g_MagicSmokeColors[HADES_SMOKE_COLORS] = {
    COLOR_WORD(112, 32, 64, SPRITE_POLY_TRANS),
    COLOR_WORD(36, 32, 64, SPRITE_POLY_TRANS),
    COLOR_WORD(16, 32, 48, SPRITE_POLY_TRANS),
    COLOR_WORD(62, 34, 80, SPRITE_POLY_TRANS),
    COLOR_WORD(64, 32, 112, SPRITE_POLY_TRANS),
    COLOR_WORD(0, 64, 64, SPRITE_POLY_TRANS),
    COLOR_WORD(64, 16, 96, SPRITE_POLY_TRANS),
    COLOR_WORD(48, 8, 18, SPRITE_POLY_TRANS),
    COLOR_WORD(62, 46, 72, SPRITE_POLY_TRANS),
    COLOR_WORD(52, 0, 100, SPRITE_POLY_TRANS),
    COLOR_WORD(101, 42, 64, SPRITE_POLY_TRANS),
    COLOR_WORD(96, 16, 48, SPRITE_POLY_TRANS),
    COLOR_WORD(64, 36, 100, SPRITE_POLY_TRANS),
    COLOR_WORD(50, 0, 100, SPRITE_POLY_TRANS),
    COLOR_WORD(102, 64, 134, SPRITE_POLY_TRANS),
    COLOR_WORD(58, 48, 112, SPRITE_POLY_TRANS),
};
HadesFlowPoint g_MagicFlowPoints[FLOW_POINT_COUNT] = {
    {{-2000, 1000, -2400}, {-8000, -1000, -9000}},
    {{2000, 1000, -2400}, {8000, -1000, -9000}},
    {{-1600, -1000, -2600}, {-6000, 500, -8000}},
    {{1600, -900, -2500}, {-6700, 700, -7600}},
    {{-800, 0, -2700}, {-3000, -900, -9000}},
    {{700, 100, -2800}, {2000, -300, -8800}},
    {{400, 1000, -3200}, {-1000, 1300, -9000}},
    {{-200, -300, -3000}, {1000, -400, -8000}},
    {{-1300, -500, -3400}, {-3400, 880, -6800}},
    {{1300, -600, -3400}, {3400, 900, -5400}},
    {{-1800, 800, -3800}, {-2000, -500, -6600}},
    {{1900, 600, -4000}, {2200, -800, -6300}},
    {{-900, -300, -3000}, {-800, 1000, -9000}},
    {{800, 300, -2900}, {400, -800, -8800}},
    {{-2400, -1000, -3900}, {-3000, 1000, -4000}},
    {{2400, -1000, -3900}, {3000, 1000, -4000}},
    {{-1400, -2000, -2200}, {-4000, -2300, -7000}},
    {{1500, -2200, -2100}, {4300, -2200, -6000}},
    {{-400, -2400, -1900}, {2000, -4000, -8000}},
    {{500, -1900, -3000}, {-3000, -2000, -9000}},
};
s32 g_MagicHitColors[HIT_COLOR_COUNT] = {
    COLOR_WORD(64, 16, 16, SPRITE_POLY_TRANS),
    COLOR_WORD(48, 16, 32, SPRITE_POLY_TRANS),
    COLOR_WORD(32, 16, 48, SPRITE_POLY_TRANS),
    COLOR_WORD(16, 16, 64, SPRITE_POLY_TRANS),
};
s16 g_MagicCameraScript[] = {
    CAM_SET_POS(CAM_TARGET, 0, 0, 0),
    CAM_SET_POS(CAM_EYE, 7000, -2000, 7000),
    CAM_HOLD(CAM_TARGET, 22),
    CAM_HOLD(CAM_EYE, 22),
    CAM_SET_POS(CAM_TARGET, 0, 0, 0),
    CAM_SET_POS(CAM_EYE, 7000, -2000, 7000),
    CAM_MOVE_TO(CAM_TARGET, 33, 0, 0, 0),
    CAM_MOVE_TO(CAM_EYE, 33, 7000, -5000, 10000),
    CAM_SET_POS(CAM_TARGET, 0, 0, 0),
    CAM_SET_POS(CAM_EYE, 0, -5000, -8000),
    CAM_MOVE_TO(CAM_TARGET, 60, 0, 0, 0),
    CAM_MOVE_TO(CAM_EYE, 60, 0, -15000, -15000),
    CAM_SET_POS(CAM_TARGET, 0, 0, 0),
    CAM_SET_POS(CAM_EYE, -3000, -2000, -15000),
    CAM_MOVE_TO(CAM_TARGET, 60, 0, 0, 0),
    CAM_MOVE_TO(CAM_EYE, 60, 3000, -2000, -15000),
    CAM_SET_POS(CAM_TARGET, 0, -5000, 0),
    CAM_SET_POS(CAM_EYE, -3000, -2000, -13000),
    CAM_MOVE_TO(CAM_TARGET, 60, 0, -1000, 0),
    CAM_MOVE_TO(CAM_EYE, 60, 0, -2000, -13000),
    CAM_SET_POS(CAM_TARGET, 0, -1000, 0),
    CAM_SET_POS(CAM_EYE, 0, -2000, -13000),
    CAM_HOLD(CAM_TARGET, 16),
    CAM_HOLD(CAM_EYE, 16),
    CAM_SET_POS(CAM_TARGET, 0, -2300, 0),
    CAM_SET_POS(CAM_EYE, 0, -2300, -1000),
    CAM_HOLD(CAM_TARGET, 24),
    CAM_HOLD(CAM_EYE, 24),
    CAM_SET_POS(CAM_TARGET, 0, -2000, 0),
    CAM_SET_POS(CAM_EYE, 4200, -5600, 4200),
    CAM_MOVE_TO(CAM_TARGET, 70, 0, -2000, 0),
    CAM_DOLLY_TO(CAM_EYE, 70, 0, -1800, -1500),
    CAM_SET_POS(CAM_TARGET, 0, -2000, 0),
    CAM_SET_POS(CAM_EYE, 0, -1800, -1500),
    CAM_MOVE_TO(CAM_TARGET, 20, 0, -2000, 0),
    CAM_MOVE_TO(CAM_EYE, 20, 0, -3000, -10000),
    CAM_SET_POS(CAM_TARGET, 0, -2000, 0),
    CAM_SET_POS(CAM_EYE, 0, -3000, -10000),
    CAM_MOVE_TO(CAM_TARGET, 12, 0, -2000, 0),
    CAM_MOVE_TO(CAM_EYE, 12, 0, -3000, -10000),
    CAM_SET_POS(CAM_TARGET, 0, 0, -5000),
    CAM_SET_POS(CAM_EYE, 5000, -6600, 3000),
    CAM_MOVE_TO(CAM_TARGET, 76, 0, 0, -5000),
    CAM_MOVE_TO(CAM_EYE, 76, 5000, -3000, 6000),
    CAM_END,
};
CVECTOR g_MagicStageFarColor = {0, 0, 0, 0};
s32 g_MagicFirePulses[FIRE_COUNT] = {0x400, 0x400, 0x400, 0x400};
s32 g_MagicFireAngles[FIRE_COUNT] = {0x400, 0x800, 0xC00, 0};
s32 g_MagicFireFrames[FIRE_COUNT] = {199, 199, 199, 199};
SpriteRenderDesc g_MagicFireSprite = {&g_HadesFireAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
MATRIX g_MagicFireMat = {0};
s32 g_MagicFireStarts[FIRE_COUNT] = {2, 8, 13, 17};
s32 g_MagicWaveAngles[WAVE_COUNT] = {0x400, 0xC00};
HadesWaveColors g_MagicWaveColors = {0, COLOR_WORD(104, 104, 168, 0), 0, 0};
s32 g_MagicWaveFrames[WAVE_COUNT] = {20, 20};
SpriteRenderDesc g_MagicMistSprite = {&g_MagicFlowFrames, {128, 128, 128, SPRITE_POLY_TRANS}};
MATRIX g_MagicMistMat = {0};
SpriteRenderDesc g_MagicPillarPuffSprite = {&g_MagicFlowFrames, {104, 104, 104, SPRITE_POLY_TRANS}};
MATRIX g_MagicPillarPuffMat = {0};
s32 g_MagicPillarWidths[PILLAR_COUNT] = {520, 520, 520, 520};
s32 g_MagicPillarHeights[PILLAR_COUNT] = {4000, 3700, 3700, 3800};
s32 g_MagicPillarAngles[PILLAR_COUNT] = {2600, 512, 3600, 1600};
s32 g_MagicPillarRiseFrames[PILLAR_COUNT] = {16, 16, 16, 16};
s32 g_MagicPillarX[PILLAR_COUNT] = {2800, -2800, 2800, -2800};
s32 g_MagicPillarZ[PILLAR_COUNT] = {2800, -2800, -2800, 2800};
s32 g_MagicPillarStarts[PILLAR_COUNT] = {2, 10, 16, 20};
s32 g_MagicPillarDepths[PILLAR_COUNT] = {4000, 3700, 3700, 3800};
s32 g_MagicChandelierFireX[FIRE_COUNT] = {0, 0, 880, -880};
s32 g_MagicChandelierFireZ[FIRE_COUNT] = {-880, 880, 0, 0};
s32 g_MagicChandelierFirePulses[FIRE_COUNT] = {0x400, 0x400, 0x400, 0x400};
SpriteRenderDesc g_MagicChandelierFireSprite = {&g_HadesFireAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
MATRIX g_MagicChandelierFireMat = {0};
s32 g_MagicRibbonColor = COLOR_WORD(104, 104, 104, 0);
s32 g_MagicRibbonFarColor = COLOR_WORD(2, 2, 48, 0);
CVECTOR g_MagicRingBaseColor = {255, 255, 255, 0};
CVECTOR g_MagicRingFadeColor = {0, 0, 64, 0};
CVECTOR g_MagicRingColor = {255, 255, 255, 0};
CVECTOR g_MagicRingFarColor = {0, 0, 64, 0};
SpriteRenderDesc g_MagicSmokeDesc = {&g_MagicFlowFrames, {104, 104, 104, SPRITE_POLY_TRANS}};
MATRIX g_MagicSmokeMat = {0};
RECT g_MagicPaletteRect = {128, 484, 16, 1}; // of the brew in the cauldron (PALETTE(1) in hades_anims.c)
SpriteRenderDesc g_MagicBlastDesc = {&g_MagicFlowFrames, {104, 104, 104, SPRITE_POLY_TRANS}};
