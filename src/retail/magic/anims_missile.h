// The first five animations of napalm and rocket. PALETTE_ROW is 481 in both.

static SPRITE_ANIM(3) s_FlameAnim = {
    SPRITE_ANIM_MARK, 3, {
        SPRITE_CELL(32, SPRITE_TRANS, 7, 0, PAGE(1, 896, 0), PALETTE(0)),
        SPRITE_CELL(32, SPRITE_TRANS, 7, 1, PAGE(1, 896, 0), PALETTE(0)),
        SPRITE_CELL(32, SPRITE_TRANS, 7, 2, PAGE(1, 896, 0), PALETTE(0)),
    },
};

static SPRITE_ANIM(16) s_PuffAnim0 = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 960, 0), PALETTE(3)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 960, 0), PALETTE(3)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 960, 0), PALETTE(3)),
        SPRITE_ROW_64(SPRITE_TRANS, 3, PAGE(1, 960, 0), PALETTE(3)),
    },
};

static SPRITE_ANIM(16) s_PuffAnim1 = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_HALF_ROW_32(SPRITE_TRANS, 0, 0, PAGE(1, 896, 0), PALETTE(5)),
        SPRITE_HALF_ROW_32(SPRITE_TRANS, 0, 1, PAGE(1, 896, 0), PALETTE(5)),
        SPRITE_HALF_ROW_32(SPRITE_TRANS, 0, 2, PAGE(1, 896, 0), PALETTE(5)),
        SPRITE_HALF_ROW_32(SPRITE_TRANS, 0, 3, PAGE(1, 896, 0), PALETTE(5)),
    },
};

// g_MagicDustFrames is its number of frames.
static SPRITE_ANIM(8) s_DustAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 896, 0), PALETTE(4)),
        SPRITE_ROW_64(SPRITE_TRANS, 3, PAGE(1, 896, 0), PALETTE(4)),
    },
};

static SPRITE_ANIM(6) s_TailAnim = {
    SPRITE_ANIM_MARK, 6, {
        SPRITE_HALF_ROW_32(SPRITE_TRANS, 0, 7, PAGE(1, 832, 0), PALETTE(7)),
        SPRITE_CELL(32, SPRITE_TRANS, 4, 7, PAGE(1, 832, 0), PALETTE(7)),
        SPRITE_CELL(32, SPRITE_TRANS, 5, 7, PAGE(1, 832, 0), PALETTE(7)),
    },
};
