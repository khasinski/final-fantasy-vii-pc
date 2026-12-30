//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect nonoshi, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/nonoshi.h"

extern s32 g_NonoshiBlastModel[];
extern s32 g_NonoshiLetterModel0[];
extern s32 g_NonoshiLetterModel1[];
extern s32 g_NonoshiLetterModel2[];
extern s32 g_NonoshiLetterModel3[];
extern s32 g_NonoshiLetterModel4[];

// g_MagicExplosionFrames is its number of frames.
static SPRITE_ANIM(8) s_ExplosionAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 896, 0), PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 896, 0), PALETTE(0)),
    },
};

// g_MagicBattleImpactFrameCount is its number of frames.
static SparkAnim6 s_BattleImpactAnim = {
#include "../magic/anim_star_6.h"
};

s16 g_MagicLettersDone = 0;
SpriteRenderDesc g_MagicBattleImpact = {(SpriteAnim*)&s_BattleImpactAnim, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicExplosion = {(SpriteAnim*)&s_ExplosionAnim, {128, 128, 128, SPRITE_POLY}};
ModelRenderDesc g_MagicBlast = {g_NonoshiBlastModel, MODEL_SEMI_TRANS, 0, 128, PAGE(1, 0, 0), 0};
SVECTOR g_MagicBlastAngles = {0, 0, 0};
ModelRenderDesc g_MagicShards = {g_NonoshiLetterModel0, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, PAGE(1, 0, 0), 0};
VECTOR g_MagicShardsScale = {0x3000, 0x3000, 0x3000};
SVECTOR g_MagicShardsAngles = {0, 0, 0};
ModelRenderDesc g_MagicLetter = {g_NonoshiLetterModel0, MODEL_DEPTH_CUE, 0, 0, PAGE(1, 0, 0), 0};
s32* g_MagicLetterModels[LETTER_COUNT] = {
    g_NonoshiLetterModel0, g_NonoshiLetterModel1, g_NonoshiLetterModel2, g_NonoshiLetterModel3, g_NonoshiLetterModel4,
};
