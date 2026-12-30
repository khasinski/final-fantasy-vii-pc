//! PSYQ=3.3 CC1=2.6.3
// Animations, descriptors and settings of the effect reiki.
#define PALETTE_ROW 483
#include "../magic/effect_data.h"
#include "../magic/debris_anim.h"

extern s32 g_ReikiOrbModel[];
extern s32 g_ReikiOrbModel2[];
extern s32 g_ReikiOrbModel3[];
extern s32 g_ReikiOrbModel4[];
extern s32 g_ReikiOrbModel5[];
extern s32 g_ReikiOrbModel6[];
extern s32 g_ReikiOrbModel7[];
extern s32 g_ReikiOrbModel8[];
extern s32 g_ReikiOrbModel9[];
extern s32 g_ReikiOrbModel10[];
extern s32 g_ReikiRockModel[];
extern s32 g_ReikiRockModel2[];
extern s32 g_ReikiRockModel3[];
extern s32 g_ReikiRockModel4[];
extern s32 g_ReikiWaveModel[];

// Pieces of stone. heat_wave.c takes one of the first 16, never the last four.
static SPRITE_ANIM(20) s_StoneAnim = DEBRIS_ANIM(0, 4, 0, PAGE(1, 960, 0), PALETTE(1));

// g_MagicImpactFrameCount is its number of frames.
static SPRITE_ANIM(8) s_ImpactAnim = {
#include "../magic/anim_impact_8.h"
};

static SPRITE_ANIM(1) s_OrbGlowAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_CELL(64, SPRITE_TRANS, 0, 2, PAGE(1, 960, 0), PALETTE(2)),
    },
};

static SPRITE_ANIM_OF(1, 4) s_WaveShadowAnim = {
    SPRITE_ANIM_MARK, 1, {
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -120, -120, 0, 0, PAGE(2, 960, 0), PALETTE(0), 120, 120, 120, 120),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS, 0, -120, 0, 0, PAGE(2, 960, 0), PALETTE(0), 120, 120, 120, 120),
            SPRITE_QUAD(SPRITE_FLIP_V | SPRITE_TRANS, -120, 0, 0, 0, PAGE(2, 960, 0), PALETTE(0), 120, 120, 120, 120),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 0, 0, 0, 0, PAGE(2, 960, 0), PALETTE(0), 120,
                120, 120, 120),
        }},
    },
};

s16 g_MagicFlareLevel = 0;
ModelRenderDesc g_MagicOrb = {0, 0, 0, 0, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicOrbModels[10] = {
    g_ReikiOrbModel, g_ReikiOrbModel2, g_ReikiOrbModel3, g_ReikiOrbModel4, g_ReikiOrbModel5, g_ReikiOrbModel6,
    g_ReikiOrbModel7, g_ReikiOrbModel8, g_ReikiOrbModel9, g_ReikiOrbModel10,
};
SpriteRenderDesc g_MagicOrbGlow = {(SpriteAnim*)&s_OrbGlowAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
s16 g_MagicOrbLevel = 16;
SpriteRenderDesc g_MagicImpact = {(SpriteAnim*)&s_ImpactAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
ModelRenderDesc g_MagicRock = {0, 0, 0, 0, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicRockModels[4] = {g_ReikiRockModel, g_ReikiRockModel2, g_ReikiRockModel3, g_ReikiRockModel4};
SpriteRenderDesc g_MagicStone = {(SpriteAnim*)&s_StoneAnim, {128, 128, 128, SPRITE_POLY}};
ModelRenderDesc g_MagicWave = {g_ReikiWaveModel, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 128, TPAGE(0, 1, 0, 0), 0};
SpriteRenderDesc g_MagicWaveShadow = {(SpriteAnim*)&s_WaveShadowAnim, {128, 128, 128, SPRITE_POLY}};
