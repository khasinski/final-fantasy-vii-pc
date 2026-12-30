//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect kien, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/kien.h"
#include "../magic/slash_anims.h"

extern s32 g_KienBladeModel[];

static SPRITE_ANIM(6) s_SequenceAnim5 = {
    SPRITE_ANIM_MARK, 6, {
        SPRITE_PLAIN_ROW_64(SPRITE_FLIP_U | SPRITE_TRANS, 0, PAGE(1, 832, 0), PALETTE(0)),
        SPRITE_PLAIN_CELL(64, SPRITE_FLIP_U | SPRITE_TRANS, 0, 1, PAGE(1, 832, 0), PALETTE(0)),
        SPRITE_PLAIN_CELL(64, SPRITE_FLIP_U | SPRITE_TRANS, 1, 1, PAGE(1, 832, 0), PALETTE(0)),
    },
};

// g_MagicBurstFrameCount is its number of frames.
static SPRITE_ANIM(8) s_BurstAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_PLAIN_ROW_64(SPRITE_TRANS, 2, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_PLAIN_ROW_64(SPRITE_TRANS, 3, PAGE(1, 832, 0), PALETTE(1)),
    },
};

MATRIX g_MagicBurstMatrix = {0};
SpriteRenderDesc g_MagicBurst = {(SpriteAnim*)&s_BurstAnim, {96, 96, 96, SPRITE_POLY}};
SpriteAnim* g_MagicAnimations[SLASH_KINDS] = {
    (SpriteAnim*)&s_SequenceAnim0,
    (SpriteAnim*)&s_SequenceAnim1,
    (SpriteAnim*)&s_SequenceAnim2,
    (SpriteAnim*)&s_SequenceAnim3,
    (SpriteAnim*)&s_SequenceAnim4,
    (SpriteAnim*)&s_SequenceAnim5,
};
SpriteRenderDesc g_MagicSequence = {(SpriteAnim*)&s_SequenceAnim1, {128, 128, 128, SPRITE_POLY}};
s16 g_MagicBladeLevel = 0;
ModelRenderDesc g_MagicBlade = {g_KienBladeModel, 0, 0, 0, TPAGE(0, 1, 0, 0), 0};
