//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect kama2, after its pictures and models.
#include "../magic/effect_data.h"

// g_MagicPuffFrameCount is its number of frames.
static SPRITE_ANIM(8) s_PuffAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_PLAIN_ROW_64(SPRITE_TRANS, 0, PAGE(1, 960, 0), PALETTE(6)),
        SPRITE_PLAIN_ROW_64(SPRITE_TRANS, 1, PAGE(1, 960, 0), PALETTE(6)),
    },
};

#include "../magic/slash_anims.h"

SpriteRenderDesc g_MagicSequence = {NULL, {128, 128, 128, SPRITE_POLY}};
SpriteAnim* g_MagicAnimations[5] = {
    (SpriteAnim*)&s_SequenceAnim0,
    (SpriteAnim*)&s_SequenceAnim1,
    (SpriteAnim*)&s_SequenceAnim2,
    (SpriteAnim*)&s_SequenceAnim3,
    (SpriteAnim*)&s_SequenceAnim4,
};
SpriteRenderDesc g_MagicPuff = {(SpriteAnim*)&s_PuffAnim, {64, 64, 64, SPRITE_POLY}};
VECTOR g_MagicSickleScale = {0x1000, 0x1000, 0x1000};
