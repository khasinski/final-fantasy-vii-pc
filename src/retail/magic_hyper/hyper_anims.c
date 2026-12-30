//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect hyper.
#include "../magic/effect_data.h"
#include "../magic/hyper.h"

SVECTOR g_MagicInnerFrom[VERTEX_COUNT] = {
#include "../magic/hyper_shell_from.h"
};
SVECTOR g_MagicInnerTo[VERTEX_COUNT] = {
#include "../magic/hyper_shell_to.h"
};
SVECTOR g_MagicOuterFrom[VERTEX_COUNT] = {
#include "../magic/hyper_shell_from.h"
};
SVECTOR g_MagicOuterTo[VERTEX_COUNT] = {
#include "../magic/hyper_shell_to.h"
};

// g_MagicPuffFrames is its number of frames.
SPRITE_ANIM(8) g_HyperPuffAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 768, 0), PALETTE(0)),
    },
};

// g_MagicBattleImpactFrameCount is its number of frames.
SPRITE_ANIM(6) g_HyperBattleImpactAnim = {
    SPRITE_ANIM_MARK, 6, {
        SPRITE_CELL(64, SPRITE_TRANS, 0, 0, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_CELL(64, SPRITE_TRANS, 1, 0, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_CELL(64, SPRITE_TRANS, 0, 1, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_CELL(64, SPRITE_TRANS, 1, 1, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_CELL(64, SPRITE_TRANS, 2, 0, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_CELL(64, SPRITE_TRANS, 3, 0, PAGE(1, 832, 0), PALETTE(1)),
    },
};

// not used
SPRITE_ANIM(2) g_HyperUnusedAnim = {
    SPRITE_ANIM_MARK, 2, {
        SPRITE_CELL(64, SPRITE_TRANS, 0, 2, PAGE(1, 768, 0), PALETTE(3)),
        SPRITE_CELL(64, SPRITE_TRANS, 1, 2, PAGE(1, 768, 0), PALETTE(3)),
    },
};
