//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "fall.h"
#include "sections_data.h"
#include "tile.h"

// A function, because the original keeps this address in a register instead of using the variable directly.
static inline SnowScriptState* SnowRiderState(void) { return &g_SnowRider.state; }

// Like SnowCheckFall, but every column of the course has its own greatest height, the most in the middle.
static inline void SnowCheckHeight(s32 section, s32 start) {
    SnowScriptState* state;
    s32 step;

    if (section == g_SnowCurSec) {
        step = g_SnowPolyIdx - start >> 1;
        if (step >= 0) {
            state = SnowRiderState();
            if (state->bytes[0] != SNOW_STATE_FALL &&
                (g_SnowRider.ground - g_SnowRider.position.vy) >> 12 > g_SnowMaxHeights[step]) {
                SnowThrowDown();
            }
        }
    }
}

void SnowSection15(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnLog(section, SNOW_MODEL_BRANCH, 0xADC, &g_SnowPos15[0]);
    }
}

void SnowSection50(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnFigure(section, SNOW_MODEL_FIGURE, 0x726, &g_SnowPos50[0]);
    }
}

void SnowSection61(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnLog(section, SNOW_MODEL_BRANCH, 0xF1E, &g_SnowPos61[0]);
    }
}

void SnowSection62(s32 section, s32 enter) {}

void SnowSection63(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnLog(section, SNOW_MODEL_LOG, 0xB90, &g_SnowPos63[0]);
    }
}

void SnowSection91(s32 section, s32 enter) {}

void SnowSection115(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnFigure(section, SNOW_MODEL_FIGURE, 0xE00, &g_SnowPos115[0]);
    }
}

void SnowSection230(s32 section, s32 enter) {}

void SnowSection231(s32 section, s32 enter) {}

void SnowSection233(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnTreeRow(section);
    }
}

void SnowSection277(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnFigure(section, SNOW_MODEL_FIGURE + 2, 0xF55, &g_SnowPos277[0]);
    }
}

void SnowSection317(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPillar(section, 0x238, &g_SnowPos317[0]);
    }
}

void SnowSection318(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBoulder(section, 0, &g_SnowPos318[1]);
        SnowSpawnPillar(section, 0x238, &g_SnowPos318[0]);
    }
}

void SnowSection319(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPillar(section, 0x238, &g_SnowPos319[0]);
        SnowSpawnBoulder(section, 1, &g_SnowPos319[1]);
    }
}

void SnowSection320(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPillar(section, 0x238, &g_SnowPos320[0]);
        SnowSpawnBoulder(section, 0, &g_SnowPos320[1]);
    }
}

void SnowSection321(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPillar(section, 0x238, &g_SnowPos321[0]);
        SnowSpawnBoulder(section, 1, &g_SnowPos321[1]);
    }
}

void SnowSection322(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPillar(section, 0x238, &g_SnowPos322[0]);
        SnowSpawnBoulder(section, 0, &g_SnowPos322[1]);
    }
}

void SnowSection323(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPillar(section, 0x238, &g_SnowPos323[0]);
        SnowSpawnBoulder(section, 1, &g_SnowPos323[1]);
    }
}

void SnowSection324(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBoulder(section, 0, &g_SnowPos324[0]);
    }
}

void SnowSection325(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPillar(section, 0x238, &g_SnowPos325[0]);
    }
}

void SnowSection330(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBoulder(section, 2, &g_SnowPos330[0]);
    }
}

void SnowSection332(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBoulder(section, 3, &g_SnowPos332[0]);
        SnowSpawnBoulder(section, 0, &g_SnowPos332[1]);
    }
}

void SnowSection333(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPillar(section, 0x238, &g_SnowPos333[0]);
    }
}

void SnowSection334(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBoulder(section, 1, &g_SnowPos334[1]);
        SnowSpawnPillar(section, 0x238, &g_SnowPos334[0]);
    }
}

void SnowSection335(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPillar(section, 0x238, &g_SnowPos335[1]);
        SnowSpawnBoulder(section, 0, &g_SnowPos335[0]);
    }
}

void SnowSection336(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBoulder(section, 2, &g_SnowPos336[0]);
        SnowSpawnBoulder(section, 1, &g_SnowPos336[1]);
    }
}

void SnowSection337(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPillar(section, 0x238, &g_SnowPos337[0]);
    }
}

void SnowSection371(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIgloo(section, 0x98E, &g_SnowPos371[0]);
    }
}

void SnowSection373(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIgloo(section, 0x98E, &g_SnowPos373[0]);
    }
}

void SnowSection375(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIgloo(section, 0x98E, &g_SnowPos375[0]);
    }
}

void SnowSection377(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIgloo(section, 0x98E, &g_SnowPos377[0]);
    }
}

void SnowSection379(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIgloo(section, 0x98E, &g_SnowPos379[0]);
    }
}

void SnowSection381(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIgloo(section, 0x98E, &g_SnowPos381[0]);
    }
}

void SnowSection385(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIgloo(section, 0x98E, &g_SnowPos385[0]);
    }
}

void SnowSection387(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIgloo(section, 0x98E, &g_SnowPos387[0]);
    }
}

void SnowSection389(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIgloo(section, 0x98E, &g_SnowPos389[0]);
    }
}

void SnowSection391(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIgloo(section, 0x98E, &g_SnowPos391[0]);
    }
}

void SnowSection468(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnSnowball(section, 0x600, 0, &g_SnowPos468[0]);
        SnowSpawnSnowball(section, 0x600, SNOW_BALL_FROM_RIGHT, &g_SnowPos468[1]);
    }
}

void SnowSection470(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnSnowball(section, 0x600, 0, &g_SnowPos470[0]);
        SnowSpawnSnowball(section, 0x600, SNOW_BALL_FROM_RIGHT, &g_SnowPos470[1]);
    }
}

void SnowSection477(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnSnowball(section, 0x600, SNOW_BALL_FROM_RIGHT | SNOW_BALL_FAST, &g_SnowPos477[0]);
    }
}

void SnowSection478(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnSnowball(section, 0x600, SNOW_BALL_FAST, &g_SnowPos478[0]);
    }
}

void SnowSection483(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnSnowball(section, 0x600, SNOW_BALL_FROM_RIGHT, &g_SnowPos483[0]);
        SnowSpawnSnowball(section, 0x600, 0, &g_SnowPos483[1]);
    }
}

void SnowSection484(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnSnowball(section, 0x600, SNOW_BALL_FROM_RIGHT | SNOW_BALL_FAST, &g_SnowPos484[0]);
    }
}

void SnowSection486(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnSnowball(section, 0x600, SNOW_BALL_FROM_RIGHT | SNOW_BALL_FAST, &g_SnowPos486[0]);
    }
}

void SnowSection487(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnSnowball(section, 0x600, SNOW_BALL_FAST, &g_SnowPos487[0]);
    }
}

void SnowSection488(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnSnowball(section, 0x600, SNOW_BALL_FROM_RIGHT, &g_SnowPos488[0]);
    }
}

void SnowSection491(s32 section, s32 enter) { SnowCheckHeight(section, SNOW_TILE_POLYS - SNOW_ROW_POLYS); }

void SnowSection492(s32 section, s32 enter) { SnowCheckHeight(section, SNOW_TILE_POLYS - 2 * SNOW_ROW_POLYS); }

void SnowSection518(s32 section, s32 enter) {
    if (enter) {
        SnowPlaySfx(4, 0xCD, 0);
    }
}

void SnowSection519(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, 0, 0, &g_SnowPos519[0]);
        SnowSpawnIcicle(section, 0xA00, SNOW_ICICLE_FIXED, &g_SnowPos519[1]);
        SnowSpawnIcicle(section, 0x400, SNOW_ICICLE_LARGE | SNOW_ICICLE_FIXED, &g_SnowPos519[2]);
    }
}

void SnowSection520(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, 0x800, 0, &g_SnowPos520[0]);
        SnowSpawnIcicle(section, 0x300, SNOW_ICICLE_FIXED, &g_SnowPos520[1]);
    }
}

void SnowSection525(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, 0xC00, SNOW_ICICLE_FIXED, &g_SnowPos525[0]);
        SnowSpawnIcicle(section, 0, SNOW_ICICLE_LARGE, &g_SnowPos525[1]);
        SnowSpawnIcicle(section, 0x700, SNOW_ICICLE_FIXED, &g_SnowPos525[2]);
    }
}

void SnowSection526(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, 0x600, SNOW_ICICLE_FIXED, &g_SnowPos526[0]);
        SnowSpawnIcicle(section, 0xC00, SNOW_ICICLE_FIXED, &g_SnowPos526[1]);
    }
}

void SnowSection527(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, 0x600, SNOW_ICICLE_FIXED, &g_SnowPos527[0]);
        SnowSpawnIcicle(section, 0xC00, SNOW_ICICLE_FIXED, &g_SnowPos527[1]);
    }
}

void SnowSection528(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, 0xE00, 0, &g_SnowPos528[0]);
        SnowSpawnIcicle(section, 0x700, 0, &g_SnowPos528[1]);
        // A mistake of the original: this place begins in the middle of the second one, and the fourth is never used.
        SnowSpawnIcicle(section, 0x100, 0, (SnowIciclePos*)&g_SnowPos528[1].pos.z);
        SnowSpawnIcicle(section, 0x300, 0, &g_SnowPos528[2]);
    }
}

void SnowSection529(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, 0, SNOW_ICICLE_FIXED, &g_SnowPos529[0]);
        SnowSpawnIcicle(section, 0x800, SNOW_ICICLE_FIXED, &g_SnowPos529[1]);
        SnowSpawnIcicle(section, 0x400, SNOW_ICICLE_LARGE | SNOW_ICICLE_FIXED, &g_SnowPos529[2]);
    }
}

void SnowSection530(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, 0, 0, &g_SnowPos530[0]);
        SnowSpawnIcicle(section, 0x100, SNOW_ICICLE_FIXED, &g_SnowPos530[1]);
    }
}

void SnowSection531(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, 0, 0, &g_SnowPos531[0]);
        SnowSpawnIcicle(section, 0x500, SNOW_ICICLE_FIXED, &g_SnowPos531[1]);
    }
}

void SnowSection532(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, 0, 0, &g_SnowPos532[0]);
        SnowSpawnIcicle(section, 0, SNOW_ICICLE_LARGE | SNOW_ICICLE_FIXED, &g_SnowPos532[1]);
    }
}

void SnowSection533(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, 0, SNOW_ICICLE_FIXED, &g_SnowPos533[0]);
        SnowSpawnIcicle(section, 0xC00, 0, &g_SnowPos533[1]);
    }
}

void SnowSection534(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, 0x300, SNOW_ICICLE_FIXED, &g_SnowPos534[0]);
        SnowSpawnIcicle(section, 0xF00, SNOW_ICICLE_LARGE | SNOW_ICICLE_FIXED, &g_SnowPos534[1]);
    }
}

void SnowSection535(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, 0, 0, &g_SnowPos535[0]);
        SnowSpawnIcicle(section, 0x400, 0, &g_SnowPos535[1]);
        SnowSpawnIcicle(section, 0x800, SNOW_ICICLE_FIXED, &g_SnowPos535[2]);
        SnowSpawnIcicle(section, 0xC00, SNOW_ICICLE_FIXED, &g_SnowPos535[3]);
    }
}

void SnowSection536(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, 0, SNOW_ICICLE_LARGE, &g_SnowPos536[0]);
        SnowSpawnIcicle(section, 0x200, SNOW_ICICLE_FIXED, &g_SnowPos536[1]);
    }
}
