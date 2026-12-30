//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "sections_data.h"
#include "tile.h"

SnowPos g_SnowWarningSignPosA, g_SnowWarningSignPosB;
SnowPos g_SnowBalloonPosA, g_SnowBalloonPosB, g_SnowBalloonPosC, g_SnowBalloonPosD;
SnowPos g_SnowFigurePosA, g_SnowFigurePosB;
SnowPos g_SnowRowTreePos;

static inline void SnowSpawnRowTree(s16 section, s32 angle, SnowPos* pos) {
    g_SnowRowTree.model = SNOW_MODEL_ROW_TREE;
    SnowPlaceInit(&g_SnowRowTree, angle, pos);
    SnowSpawnProp(section, &g_SnowRowTree);
}

void SnowSection8(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, 0x800, &g_SnowPos8[0], SNOW_BALLOON_1_POINT);
    }
}

void SnowSection16(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, 0xB42, &g_SnowPos16[0], SNOW_BALLOON_1_POINT);
    }
}

void SnowSection20(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, 0xB73, &g_SnowPos20[0], SNOW_BALLOON_1_POINT);
    }
}

void SnowSection26(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, 0x772, &g_SnowPos26[0], SNOW_BALLOON_1_POINT);
    }
}

void SnowSection31(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnLoose(section, SNOW_MODEL_FIGURE, 0x43A, &g_SnowPos31[0]);
        SnowSpawnLoose(section, SNOW_MODEL_FIGURE, 0x43A, &g_SnowPos31[1]);
    }
}

void SnowSection32(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, 0x41C, &g_SnowPos32[0], SNOW_BALLOON_1_POINT);
    }
}

void SnowSection40(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, 0x41D, &g_SnowPos40[0], SNOW_BALLOON_1_POINT);
        SnowSpawnLoose(section, SNOW_MODEL_FIGURE, 0x41D, &g_SnowPos40[1]);
        SnowSpawnLoose(section, SNOW_MODEL_FIGURE, 0x41D, &g_SnowPos40[2]);
    }
}

void SnowSection48(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnLoose(section, SNOW_MODEL_FIGURE, 0x48D, &g_SnowPos48[0]);
        SnowSpawnLoose(section, SNOW_MODEL_FIGURE, 0x48D, &g_SnowPos48[1]);
        SnowSpawnBalloon(section, 0x48D, &g_SnowPos48[2], SNOW_BALLOON_1_POINT);
    }
}

void SnowSection56(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, 0x8C4, &g_SnowPos56[0], SNOW_BALLOON_1_POINT);
    }
}

void SnowSection58(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, 0xC00, &g_SnowPos58[0], SNOW_BALLOON_1_POINT);
    }
}

void SnowSection66(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, 0x858, &g_SnowPos66[0], SNOW_BALLOON_1_POINT);
    }
}

void SnowSection73(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnLoose(section, SNOW_MODEL_FIGURE + 1, 0xE3A, &g_SnowPos73[0]);
    }
}

void SnowSection74(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnLoose(section, SNOW_MODEL_FIGURE + 1, 0xD1C, &g_SnowPos74[0]);
    }
}

void SnowSection75(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnLoose(section, SNOW_MODEL_FIGURE + 1, 0xC00, &g_SnowPos75[0]);
    }
}

void SnowSection76(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnLoose(section, SNOW_MODEL_FIGURE + 1, 0xAE5, &g_SnowPos76[0]);
    }
}

void SnowSection79(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, 0x83A, &g_SnowPos79[0], SNOW_BALLOON_1_POINT);
    }
}

void SnowSection85(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, 0xEE5, &g_SnowPos85[0], SNOW_BALLOON_1_POINT);
    }
}

void SnowSection132(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, 0xA00, &g_SnowPos132[0], SNOW_BALLOON_1_POINT);
        SnowSpawnBalloon(section, 0xA00, &g_SnowPos132[1], SNOW_BALLOON_3_POINTS);
    }
}

void SnowSection133(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, 0xA00, &g_SnowPos133[0], SNOW_BALLOON_5_POINTS);
    }
}

void SnowSection138(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, 0xA00, &g_SnowPos138[0], SNOW_BALLOON_1_POINT);
    }
}

void SnowSection146(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, 0xA00, &g_SnowPos146[0], SNOW_BALLOON_1_POINT);
    }
}

void SnowSection148(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, 0xA00, &g_SnowPos148[0], SNOW_BALLOON_3_POINTS);
    }
}

void SnowSection156(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, 0xA00, &g_SnowPos156[0], SNOW_BALLOON_1_POINT);
    }
}

void SnowSection161(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnWarningSign(section, 0xA00, &g_SnowPos161[0]);
        SnowSpawnWarningSign(section, 0xA00, &g_SnowPos161[1]);
    }
}

// The rider hits the arch of snow when jumping at the wrong height.
void SnowSection163(s32 section, s32 enter) {
    s32 height;

    if (enter) {
        SnowSpawnBalloon(section, 0xA00, &g_SnowPos163[0], SNOW_BALLOON_5_POINTS);
    }
    if (section == g_SnowCurSec && g_SnowPolyIdx >= 2 * SNOW_ROW_POLYS && g_SnowPolyIdx < 4 * SNOW_ROW_POLYS &&
        g_SnowRider.state.bytes[0] != SNOW_STATE_CRASH && g_SnowRider.state.bytes[0] != SNOW_STATE_CRASH_BACK) {
        height = (g_SnowRider.ground - g_SnowRider.position.vy) >> 12;
        if (height >= 80) {
            if (height < 448) {
                g_SnowRider.state.value = SNOW_STATE_CRASH_BACK;
                SnowPlaySfx(2, SNOW_SFX_PROP_HIT, 0);
            } else if (height < 456) {
                g_SnowRider.state.value = SNOW_STATE_CRASH;
                SnowPlaySfx(2, SNOW_SFX_PROP_HIT, 0);
            }
        }
    }
}

void SnowSection173(s32 section, s32 enter) {
    SnowPoint* origin;

    if (enter) {
        origin = &g_SnowSectionOrigins[section];
        g_SnowWarningSignPosA.x = (origin->x - 0x25A) << 12;
        g_SnowWarningSignPosA.y = (origin->y + 2) << 12;
        g_SnowWarningSignPosA.z = (origin->z - 0x1BA) << 12;
        SnowSpawnWarningSign(section, 0xA00, &g_SnowWarningSignPosA);
    }
}

void SnowSection177(s32 section, s32 enter) {
    SnowPoint* origin;

    if (enter) {
        origin = &g_SnowSectionOrigins[section];
        g_SnowWarningSignPosB.x = (origin->x + 0x6C1) << 12;
        g_SnowWarningSignPosB.y = (origin->y + 2) << 12;
        g_SnowWarningSignPosB.z = (origin->z - 0xADB) << 12;
        SnowSpawnWarningSign(section, 0xA00, &g_SnowWarningSignPosB);
    }
}

void SnowSection174(s32 section, s32 enter) {
    SnowPoint* origin;

    if (enter) {
        origin = &g_SnowSectionOrigins[section];
        g_SnowBalloonPosA.x = (origin->x + 0xF) << 12;
        g_SnowBalloonPosA.y = (origin->y - 0x13D) << 12;
        g_SnowBalloonPosA.z = (origin->z - 0x2C8) << 12;
        SnowSpawnBalloon(section, 0xA00, &g_SnowBalloonPosA, SNOW_BALLOON_1_POINT);
    }
}

void SnowSection178(s32 section, s32 enter) {
    SnowPoint* origin;

    if (enter) {
        origin = &g_SnowSectionOrigins[section];
        g_SnowBalloonPosB.x = (origin->x + 0x5B7) << 12;
        g_SnowBalloonPosB.y = (origin->y - 0x13D) << 12;
        g_SnowBalloonPosB.z = (origin->z - 0x870) << 12;
        SnowSpawnBalloon(section, 0xA00, &g_SnowBalloonPosB, SNOW_BALLOON_1_POINT);
    }
}

void SnowSection206(s32 section, s32 enter) {
    SnowPoint* origin;

    if (enter) {
        origin = &g_SnowSectionOrigins[section];
        g_SnowBalloonPosC.x = (origin->x - 0xA1) << 12;
        g_SnowBalloonPosC.y = (origin->y - 0x17A) << 12;
        g_SnowBalloonPosC.z = (origin->z - 0x377) << 12;
        SnowSpawnBalloon(section, 0xA00, &g_SnowBalloonPosC, SNOW_BALLOON_3_POINTS);
    }
}

void SnowSection210(s32 section, s32 enter) {
    SnowPoint* origin;

    if (enter) {
        origin = &g_SnowSectionOrigins[section];
        g_SnowBalloonPosD.x = (origin->x + 0x507) << 12;
        g_SnowBalloonPosD.y = (origin->y - 0x17A) << 12;
        g_SnowBalloonPosD.z = (origin->z - 0x91F) << 12;
        SnowSpawnBalloon(section, 0xA00, &g_SnowBalloonPosD, SNOW_BALLOON_3_POINTS);
    }
}

void SnowSection175(s32 section, s32 enter) {
    SnowPoint* origin;

    if (enter) {
        origin = &g_SnowSectionOrigins[section];
        g_SnowFigurePosA.x = (origin->x + 0xD0) << 12;
        g_SnowFigurePosA.y = (origin->y - 0x133) << 12;
        g_SnowFigurePosA.z = (origin->z - 0x7AC) << 12;
        SnowSpawnBalloon(section, 0xA00, &g_SnowFigurePosA, SNOW_BALLOON_3_POINTS);
        g_SnowFigurePosA.y = (origin->y + 0x14D) << 12;
        SnowSpawnFigure(section, SNOW_MODEL_FIGURE + 1, 0xA00, &g_SnowFigurePosA);
    }
}

void SnowSection199(s32 section, s32 enter) {
    SnowPoint* origin;

    if (enter) {
        origin = &g_SnowSectionOrigins[section];
        g_SnowFigurePosB.x = (origin->x + 0xD0) << 12;
        g_SnowFigurePosB.y = (origin->y - 0x173) << 12;
        g_SnowFigurePosB.z = (origin->z - 0x7AC) << 12;
        SnowSpawnBalloon(section, 0xA00, &g_SnowFigurePosB, SNOW_BALLOON_5_POINTS);
        g_SnowFigurePosB.y = (origin->y + 0x14D) << 12;
        SnowSpawnFigure(section, SNOW_MODEL_FIGURE + 1, 0xA00, &g_SnowFigurePosB);
    }
}

void SnowSpawnTreeRow(s32 section) {
    SnowPoint* origin = &g_SnowSectionOrigins[section];
    SnowOffset* offset = g_SnowRowTreeOffsets[section & 3];
    s32 shift;
    s16 angle;
    s32 i;

    for (i = 3; i != -1; i--) {
        shift = g_SnowRowTreeShift[g_SnowRowTreeShiftIndex];
        g_SnowRowTreePos.x = (offset->x + origin->x + shift) << 12;
        g_SnowRowTreePos.y = (offset->y + origin->y) << 12;
        g_SnowRowTreePos.z = (offset->z + origin->z + shift) << 12;
        angle = i & 1 ? 0xD80 : 0xE80;
        SnowSpawnRowTree(section, angle, &g_SnowRowTreePos);
        if (++g_SnowRowTreeShiftIndex >= 4) {
            g_SnowRowTreeShiftIndex = 0;
        }
        offset++;
    }
}

void SnowSection236(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, 0x600, &g_SnowPos236[0], SNOW_BALLOON_1_POINT);
        SnowSpawnTreeRow(section);
    }
}

void SnowSection239(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, 0x600, &g_SnowPos239[0], SNOW_BALLOON_1_POINT);
        SnowSpawnTreeRow(section);
    }
}

void SnowSection243(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, 0x600, &g_SnowPos243[0], SNOW_BALLOON_1_POINT);
        SnowSpawnTreeRow(section);
    }
}

void SnowSection248(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, 0x600, &g_SnowPos248[0], SNOW_BALLOON_1_POINT);
        SnowSpawnTreeRow(section);
    }
}

void SnowSection252(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, 0x600, &g_SnowPos252[0], SNOW_BALLOON_1_POINT);
        SnowSpawnTreeRow(section);
    }
}

void SnowSection256(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, 0x600, &g_SnowPos256[0], SNOW_BALLOON_1_POINT);
        SnowSpawnTreeRow(section);
    }
}

void SnowSection265(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnJumper(section, SNOW_MODEL_FIGURE + 2, 0xA00, &g_SnowPos265[0]);
        SnowSpawnJumper(section, SNOW_MODEL_FIGURE + 2, 0xA00, &g_SnowPos265[1]);
        SnowSpawnBalloon(section, 0xA00, &g_SnowPos265[2], SNOW_BALLOON_1_POINT);
    }
}

void SnowSection269(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnJumper(section, SNOW_MODEL_FIGURE + 2, 0xDC5, &g_SnowPos269[0]);
    }
}

void SnowSection270(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnJumper(section, SNOW_MODEL_FIGURE + 2, 0xE45, &g_SnowPos270[0]);
        SnowSpawnJumper(section, SNOW_MODEL_FIGURE + 2, 0xE45, &g_SnowPos270[1]);
        SnowSpawnBalloon(section, 0xE28, &g_SnowPos270[2], SNOW_BALLOON_3_POINTS);
    }
}

void SnowSection301(s32 section, s32 enter) {
    if (enter && g_SnowTotalScore > 60) {
        SnowSpawnBalloon(section, 0xBE3, &g_SnowPos301[0], SNOW_BALLOON_TIME_TRIAL);
    }
}

void SnowSection316(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPillar(section, 0x238, &g_SnowPos316[0]);
        SnowSpawnPillar(section, 0x238, &g_SnowPos316[1]);
    }
}

void SnowSection326(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPillar(section, 0x238, &g_SnowPos326[0]);
        SnowSpawnPillar(section, 0x238, &g_SnowPos326[1]);
    }
}

void SnowSection327(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPillar(section, 0x238, &g_SnowPos327[0]);
        SnowSpawnPillar(section, 0x238, &g_SnowPos327[1]);
    }
}

void SnowSection329(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPillar(section, 0x238, &g_SnowPos329[0]);
        SnowSpawnPillar(section, 0x238, &g_SnowPos329[1]);
    }
}

void SnowSection331(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBoulder(section, 3, &g_SnowPos331[2]);
        SnowSpawnPillar(section, 0x238, &g_SnowPos331[0]);
        SnowSpawnPillar(section, 0x238, &g_SnowPos331[1]);
    }
}

void SnowSection338(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPillar(section, 0x238, &g_SnowPos338[0]);
        SnowSpawnPillar(section, 0x238, &g_SnowPos338[1]);
    }
}

void SnowSection340(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPillar(section, 0x238, &g_SnowPos340[0]);
        SnowSpawnPillar(section, 0x238, &g_SnowPos340[1]);
    }
}

void SnowSection342(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPillar(section, 0x238, &g_SnowPos342[0]);
        SnowSpawnBoulder(section, 3, &g_SnowPos342[1]);
        SnowSpawnBoulder(section, 2, &g_SnowPos342[2]);
    }
}

void SnowSection344(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPillar(section, 0x238, &g_SnowPos344[0]);
        SnowSpawnPillar(section, 0x238, &g_SnowPos344[1]);
    }
}

void SnowSection346(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPillar(section, 0x238, &g_SnowPos346[0]);
        SnowSpawnPillar(section, 0x238, &g_SnowPos346[1]);
    }
}

void SnowSection358(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnWalker(section, 0xA38, g_SnowPos358[0]);
    }
}

void SnowSection359(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnWalker(section, 0x1238, g_SnowPos359[0]);
    }
}

void SnowSection360(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnWalker(section, 0xA38, g_SnowPos360[0]);
    }
}

void SnowSection361(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnWalker(section, 0x1238, g_SnowPos361[0]);
    }
}

void SnowSection362(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnWalker(section, 0xA38, g_SnowPos362[0]);
    }
}

void SnowSection363(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnWalker(section, 0xA38, g_SnowPos363[0]);
        SnowSpawnWalker(section, 0x1238, g_SnowPos363[1]);
    }
}

void SnowSection374(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPatrol(section, 0xD8E, g_SnowPos374[0]);
    }
}

void SnowSection376(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPatrol(section, 0x58E, g_SnowPos376[0]);
    }
}

void SnowSection380(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPatrol(section, 0xD8E, g_SnowPos380[0]);
        SnowSpawnPatrol(section, 0xD8E, g_SnowPos380[1]);
    }
}

void SnowSection383(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIgloo(section, 0x98E, &g_SnowPos383[0]);
        SnowSpawnIgloo(section, 0x98E, &g_SnowPos383[1]);
    }
}

void SnowSection384(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPatrol(section, 0x58E, g_SnowPos384[0]);
        SnowSpawnPatrol(section, 0xD8E, g_SnowPos384[1]);
    }
}

void SnowSection393(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIgloo(section, 0x98E, &g_SnowPos393[0]);
        SnowSpawnIgloo(section, 0x98E, &g_SnowPos393[1]);
    }
}

void SnowSection394(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPatrol(section, 0xD8E, g_SnowPos394[0]);
        SnowSpawnPatrol(section, 0x58E, g_SnowPos394[1]);
    }
}

void SnowSection401(s32 section, s32 enter) {
    if (enter && g_SnowTotalScore > 80) {
        SnowSpawnBalloon(section, 0x955, &g_SnowPos401[0], SNOW_BALLOON_TIME_TRIAL);
    }
}
