//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect kujata.
#include "../magic/effect_data.h"

// Smoke animations in original binary .data order (0, 9..15, 1..8).
SPRITE_ANIM(1) g_KujataSmokeAnim0 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -32, -32, 0, 128, PAGE(1, 768, 0), PALETTE(1), 64, 63, 64, 62),
    },
};

SPRITE_ANIM(1) g_KujataSmokeAnim9 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -32, -32, 64, 128, PAGE(1, 832, 0), PALETTE(10), 64, 63, 64, 62),
    },
};

SPRITE_ANIM(1) g_KujataSmokeAnim10 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -32, -32, 128, 128, PAGE(1, 832, 0), PALETTE(11), 64, 63, 64, 62),
    },
};

SPRITE_ANIM(1) g_KujataSmokeAnim11 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -32, -32, 192, 128, PAGE(1, 832, 0), PALETTE(12), 64, 63, 64, 62),
    },
};

SPRITE_ANIM(1) g_KujataSmokeAnim12 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -32, -32, 0, 192, PAGE(1, 832, 0), PALETTE(13), 64, 63, 64, 61),
    },
};

SPRITE_ANIM(1) g_KujataSmokeAnim13 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -32, -32, 64, 192, PAGE(1, 832, 0), PALETTE(14), 64, 63, 64, 61),
    },
};

SPRITE_ANIM(1) g_KujataSmokeAnim14 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -32, -32, 128, 192, PAGE(1, 832, 0), PALETTE(15), 64, 63, 64, 61),
    },
};

SPRITE_ANIM(1) g_KujataSmokeAnim15 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -32, -32, 192, 192, PAGE(1, 832, 0), PALETTE(16), 64, 63, 64, 61),
    },
};

SPRITE_ANIM(1) g_KujataSmokeAnim1 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -32, -32, 64, 128, PAGE(1, 768, 0), PALETTE(2), 64, 63, 64, 62),
    },
};

SPRITE_ANIM(1) g_KujataSmokeAnim2 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -32, -32, 128, 128, PAGE(1, 768, 0), PALETTE(3), 64, 63, 64, 62),
    },
};

SPRITE_ANIM(1) g_KujataSmokeAnim3 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -32, -32, 192, 128, PAGE(1, 768, 0), PALETTE(4), 64, 63, 64, 62),
    },
};

SPRITE_ANIM(1) g_KujataSmokeAnim4 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -32, -32, 0, 192, PAGE(1, 768, 0), PALETTE(5), 64, 63, 64, 61),
    },
};

SPRITE_ANIM(1) g_KujataSmokeAnim5 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -32, -32, 64, 192, PAGE(1, 768, 0), PALETTE(6), 64, 63, 64, 61),
    },
};

SPRITE_ANIM(1) g_KujataSmokeAnim6 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -32, -32, 128, 192, PAGE(1, 768, 0), PALETTE(7), 64, 63, 64, 61),
    },
};

SPRITE_ANIM(1) g_KujataSmokeAnim7 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -32, -32, 192, 192, PAGE(1, 768, 0), PALETTE(8), 64, 63, 64, 61),
    },
};

SPRITE_ANIM(1) g_KujataSmokeAnim8 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -32, -32, 0, 128, PAGE(1, 832, 0), PALETTE(9), 64, 63, 64, 62),
    },
};

SPRITE_ANIM(8) g_MagicSparkFrames = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_LOW_ROW_32(SPRITE_TRANS, 0, PAGE(1, 768, 256), getClut(112, 480)),
    },
};
