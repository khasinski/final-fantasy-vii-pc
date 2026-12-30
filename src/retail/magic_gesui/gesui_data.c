//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect gesui, after its pictures. otsunami has the same.
#include "../magic/effect_data.h"

static SPRITE_ANIM(12) s_SequenceAnim0 = {
    SPRITE_ANIM_MARK, 12, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 832, 0), PALETTE(1)),
    },
};

static SPRITE_ANIM(8) s_SequenceAnim1 = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_LOW_ROW_32(SPRITE_TRANS, 64, PAGE(1, 768, 256), getClut(112, 502)),
    },
};

s16 g_MagicWaveDirection = 1;
SpriteRenderDesc g_MagicSequence = {0, {128, 128, 128, SPRITE_POLY}};
SpriteAnim* g_MagicAnimations[] = {(SpriteAnim*)&s_SequenceAnim0, (SpriteAnim*)&s_SequenceAnim1};
s16 g_MagicWaveLevel = 0;
s16 g_MagicWaveSpeed = 400;
