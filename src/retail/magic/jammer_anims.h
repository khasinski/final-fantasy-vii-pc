// The rings and glints of jammer and jammer2
#ifndef RETAIL_MAGIC_JAMMER_ANIMS_H
#define RETAIL_MAGIC_JAMMER_ANIMS_H

#include "effect_data.h"

static SPRITE_ANIM(1) s_RingAnim0 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -32, -64, 0, 0, PAGE(1, 768, 0), PALETTE(0), 64, 64, 128, 128),
    },
};

static SPRITE_ANIM(1) s_RingAnim1 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -16, -24, 64, 0, PAGE(1, 768, 0), PALETTE(1), 32, 32, 48, 48),
    },
};

static SPRITE_ANIM(1) s_RingAnim2 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -56, -32, 0, 128, PAGE(1, 768, 0), PALETTE(2), 112, 112, 64, 64),
    },
};

static SPRITE_ANIM(1) s_RingAnim3 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -40, -16, 96, 8, PAGE(1, 768, 0), PALETTE(3), 80, 80, 32, 32),
    },
};

static SPRITE_ANIM(1) s_RingAnim4 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -16, -32, 176, 0, PAGE(1, 768, 0), PALETTE(4), 32, 32, 64, 64),
    },
};

static SPRITE_ANIM(1) s_RingAnim5 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -24, -40, 64, 48, PAGE(1, 768, 0), PALETTE(5), 48, 48, 80, 80),
    },
};

static SPRITE_ANIM(1) s_RingAnim6 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -16, -24, 208, 8, PAGE(1, 768, 0), PALETTE(6), 32, 32, 48, 48),
    },
};

static SPRITE_ANIM(6) s_GlintAnim0 = {
    SPRITE_ANIM_MARK, 6, {
        SPRITE_ROW_64(0, 0, PAGE(1, 832, 0), PALETTE(14)),
        SPRITE_CELL(64, 0, 0, 1, PAGE(1, 832, 0), PALETTE(14)),
        SPRITE_CELL(64, 0, 1, 1, PAGE(1, 832, 0), PALETTE(14)),
    },
};

static SPRITE_ANIM(6) s_GlintAnim1 = {
    SPRITE_ANIM_MARK, 6, {
        SPRITE_ROW_64(SPRITE_PALETTE(1), 0, PAGE(1, 832, 0), PALETTE(15)),
        SPRITE_CELL(64, SPRITE_PALETTE(1), 0, 1, PAGE(1, 832, 0), PALETTE(15)),
        SPRITE_CELL(64, SPRITE_PALETTE(1), 1, 1, PAGE(1, 832, 0), PALETTE(15)),
    },
};

static SPRITE_ANIM(6) s_GlintAnim2 = {
    SPRITE_ANIM_MARK, 6, {
        SPRITE_ROW_64(SPRITE_PALETTE(2), 0, PAGE(1, 832, 0), PALETTE(16)),
        SPRITE_CELL(64, SPRITE_PALETTE(2), 0, 1, PAGE(1, 832, 0), PALETTE(16)),
        SPRITE_CELL(64, SPRITE_PALETTE(2), 1, 1, PAGE(1, 832, 0), PALETTE(16)),
    },
};

#endif
