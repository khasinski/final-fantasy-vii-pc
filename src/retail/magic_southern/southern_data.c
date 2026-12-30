//! PSYQ=3.3 CC1=2.6.3
// Animations and descriptors of the effect southern.
#define PALETTE_ROW 485
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 960, 0)

extern s32 g_SouthernStarModel[];

static SPRITE_ANIM(1) s_FallingLightAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_CELL(64, SPRITE_TRANS, 0, 0, TEXTURE_PAGE, PALETTE(0)),
    },
};

static SPRITE_ANIM(8) s_SequenceAnim0 = {
#include "../magic/anim_sprite_8.h"
};

static SPRITE_ANIM(12) s_SequenceAnim1 = {
#include "../magic/anim_sprite_12.h"
};

static SPRITE_ANIM(12) s_SequenceAnim2 = {
#include "../magic/anim_sprite_12_flip_u.h"
};

static SPRITE_ANIM(12) s_SequenceAnim3 = {
#include "../magic/anim_sprite_12_flip_v.h"
};

static SPRITE_ANIM(12) s_SequenceAnim4 = {
#include "../magic/anim_sprite_12_flip_uv.h"
};

static SPRITE_ANIM(16) s_SequenceAnim5 = {
#include "../magic/anim_orb_16.h"
};

SpriteRenderDesc g_MagicSequence = {0, {128, 128, 128, SPRITE_POLY}};
SpriteAnim* g_MagicAnimations[6] = {
    (SpriteAnim*)&s_SequenceAnim0,
    (SpriteAnim*)&s_SequenceAnim1,
    (SpriteAnim*)&s_SequenceAnim2,
    (SpriteAnim*)&s_SequenceAnim3,
    (SpriteAnim*)&s_SequenceAnim4,
    (SpriteAnim*)&s_SequenceAnim5,
};
ModelRenderDesc g_MagicBurst = {0, 0, 0, 0, TPAGE(0, 1, 0, 0), 0};
SpriteRenderDesc g_MagicFallingLight = {(SpriteAnim*)&s_FallingLightAnim, {96, 96, 96, SPRITE_POLY}};
ModelRenderDesc g_MagicStar = {g_SouthernStarModel, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
