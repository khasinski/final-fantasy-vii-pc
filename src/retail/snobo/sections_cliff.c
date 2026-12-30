//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "sections_data.h"

void SnowSection415(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCrystal(section, SNOW_MODEL_CRYSTAL_1, 0xD1C, &g_SnowPos415[0]);
    }
    SnowCheckFall(section);
}

void SnowSection416(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCrystal(section, SNOW_MODEL_CRYSTAL_2, 0xD1C, &g_SnowPos416[0]);
        SnowSpawnCrystal(section, SNOW_MODEL_CRYSTAL_3, 0xD1C, &g_SnowPos416[1]);
    }
    SnowCheckFall(section);
}

void SnowSection417(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCrystal(section, SNOW_MODEL_CRYSTAL_1, 0xD1C, &g_SnowPos417[0]);
        SnowSpawnSmallCrystal(section, SNOW_MODEL_CRYSTAL_1 + 1, 0xD1C, &g_SnowPos417[1]);
        SnowSpawnSmallCrystal(section, SNOW_MODEL_CRYSTAL_2 + 1, 0x151C, &g_SnowPos417[2]);
    }
    SnowCheckFall(section);
}

void SnowSection424(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCrystal(section, SNOW_MODEL_CRYSTAL_2, 0x51C, &g_SnowPos424[0]);
        SnowSpawnCrystal(section, SNOW_MODEL_CRYSTAL_3, 0x51C, &g_SnowPos424[1]);
    }
    SnowCheckFall(section);
}

void SnowSection425(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCrystal(section, SNOW_MODEL_CRYSTAL_1, 0x51C, &g_SnowPos425[0]);
    }
    SnowCheckFall(section);
}

void SnowSection426(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCrystal(section, SNOW_MODEL_CRYSTAL_2, 0x51C, &g_SnowPos426[0]);
        SnowSpawnCrystal(section, SNOW_MODEL_CRYSTAL_3, 0x51C, &g_SnowPos426[1]);
    }
    SnowCheckFall(section);
}

void SnowSection427(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCrystal(section, SNOW_MODEL_CRYSTAL_1, 0x51C, &g_SnowPos427[0]);
        SnowSpawnSmallCrystal(section, SNOW_MODEL_CRYSTAL_3 + 1, 0x51C, &g_SnowPos427[1]);
        SnowSpawnSmallCrystal(section, SNOW_MODEL_CRYSTAL_1 + 1, 0xD1C, &g_SnowPos427[2]);
    }
    SnowCheckFall(section);
}

void SnowSection428(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCrystal(section, SNOW_MODEL_CRYSTAL_2, 0x51C, &g_SnowPos428[0]);
        SnowSpawnCrystal(section, SNOW_MODEL_CRYSTAL_3, 0x51C, &g_SnowPos428[1]);
    }
    SnowCheckFall(section);
}

void SnowSection429(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCrystal(section, SNOW_MODEL_CRYSTAL_1, 0x51C, &g_SnowPos429[0]);
        SnowSpawnSmallCrystal(section, SNOW_MODEL_CRYSTAL_2 + 1, 0x51C, &g_SnowPos429[1]);
        SnowSpawnSmallCrystal(section, SNOW_MODEL_CRYSTAL_3 + 1, 0xD1C, &g_SnowPos429[2]);
    }
    SnowCheckFall(section);
}

void SnowSection430(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCrystal(section, SNOW_MODEL_CRYSTAL_2, 0x51C, &g_SnowPos430[0]);
        SnowSpawnCrystal(section, SNOW_MODEL_CRYSTAL_3, 0x51C, &g_SnowPos430[1]);
    }
    SnowCheckFall(section);
}

void SnowSection431(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCrystal(section, SNOW_MODEL_CRYSTAL_1, 0x51C, &g_SnowPos431[0]);
        SnowSpawnSmallCrystal(section, SNOW_MODEL_CRYSTAL_2 + 1, 0x51C, &g_SnowPos431[1]);
        SnowSpawnSmallCrystal(section, SNOW_MODEL_CRYSTAL_3 + 1, 0xD1C, &g_SnowPos431[2]);
    }
    SnowCheckFall(section);
}

void SnowSection432(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCrystal(section, SNOW_MODEL_CRYSTAL_2, 0x51C, &g_SnowPos432[0]);
        SnowSpawnCrystal(section, SNOW_MODEL_CRYSTAL_3, 0x51C, &g_SnowPos432[1]);
        SnowSpawnSmallCrystal(section, SNOW_MODEL_CRYSTAL_1 + 1, 0x51C, &g_SnowPos432[2]);
        SnowSpawnSmallCrystal(section, SNOW_MODEL_CRYSTAL_2 + 1, 0xD1C, &g_SnowPos432[3]);
    }
    SnowCheckFall(section);
}

void SnowSection439(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCrystal(section, SNOW_MODEL_CRYSTAL_1, 0xD1C, &g_SnowPos439[0]);
    }
    SnowCheckFall(section);
}

void SnowSection440(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCrystal(section, SNOW_MODEL_CRYSTAL_2, 0xD1C, &g_SnowPos440[0]);
        SnowSpawnCrystal(section, SNOW_MODEL_CRYSTAL_3, 0xD1C, &g_SnowPos440[1]);
    }
    SnowCheckFall(section);
}

void SnowSection441(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCrystal(section, SNOW_MODEL_CRYSTAL_1, 0xD1C, &g_SnowPos441[0]);
        SnowSpawnSmallCrystal(section, SNOW_MODEL_CRYSTAL_3 + 1, 0x151C, &g_SnowPos441[1]);
        SnowSpawnSmallCrystal(section, SNOW_MODEL_CRYSTAL_2 + 1, 0x151C, &g_SnowPos441[2]);
        SnowSpawnSmallCrystal(section, SNOW_MODEL_CRYSTAL_2 + 1, 0xD1C, &g_SnowPos441[3]);
        SnowSpawnSmallCrystal(section, SNOW_MODEL_CRYSTAL_3 + 1, 0xD1C, &g_SnowPos441[4]);
    }
    SnowCheckFall(section);
}

void SnowSection442(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCrystal(section, SNOW_MODEL_CRYSTAL_2, 0xD1C, &g_SnowPos442[0]);
        SnowSpawnCrystal(section, SNOW_MODEL_CRYSTAL_3, 0xD1C, &g_SnowPos442[1]);
    }
    SnowCheckFall(section);
}

void SnowSection465(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnRock(section, SNOW_MODEL_ROCK_2, 0xE00, &g_SnowPos465[0]);
        SnowSpawnRock(section, SNOW_MODEL_ROCK_1, 0xE00, &g_SnowPos465[1]);
    }
}

void SnowSection467(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnRock(section, SNOW_MODEL_ROCK_1, 0xE00, &g_SnowPos467[0]);
        SnowSpawnRock(section, SNOW_MODEL_ROCK_2, 0xE00, &g_SnowPos467[1]);
    }
}

void SnowSection469(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnRock(section, SNOW_MODEL_ROCK_1, 0xE00, &g_SnowPos469[0]);
        SnowSpawnRock(section, SNOW_MODEL_ROCK_2, 0xE00, &g_SnowPos469[1]);
    }
}

void SnowSection473(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnRock(section, SNOW_MODEL_ROCK_1, 0xE00, &g_SnowPos473[0]);
        SnowSpawnRock(section, SNOW_MODEL_ROCK_1, 0xE00, &g_SnowPos473[1]);
    }
}

void SnowSection474(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnRock(section, SNOW_MODEL_ROCK_1, 0xE00, &g_SnowPos474[0]);
        SnowSpawnRock(section, SNOW_MODEL_ROCK_2, 0xE00, &g_SnowPos474[1]);
    }
}

void SnowSection475(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnRock(section, SNOW_MODEL_ROCK_2, 0xE00, &g_SnowPos475[0]);
        SnowSpawnRock(section, SNOW_MODEL_ROCK_2, 0xE00, &g_SnowPos475[1]);
    }
}

void SnowSection479(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnRock(section, SNOW_MODEL_ROCK_1, 0xE00, &g_SnowPos479[0]);
        SnowSpawnRock(section, SNOW_MODEL_ROCK_2, 0xE00, &g_SnowPos479[1]);
    }
}

void SnowSection480(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnRock(section, SNOW_MODEL_ROCK_1, 0xE00, &g_SnowPos480[0]);
        SnowSpawnRock(section, SNOW_MODEL_ROCK_2, 0xE00, &g_SnowPos480[1]);
    }
}

void SnowSection485(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnSnowball(section, 0x600, SNOW_BALL_FAST, &g_SnowPos485[0]);
        SnowSpawnRock(section, SNOW_MODEL_ROCK_2, 0xE00, &g_SnowPos485[1]);
        SnowSpawnRock(section, SNOW_MODEL_ROCK_1, 0xE00, &g_SnowPos485[2]);
    }
}

void SnowSection489(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnRock(section, SNOW_MODEL_ROCK_2, 0xE00, &g_SnowPos489[0]);
        SnowSpawnRock(section, SNOW_MODEL_ROCK_1, 0xE00, &g_SnowPos489[1]);
    }
}

void SnowSection490(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnRock(section, SNOW_MODEL_ROCK_1, 0xE00, &g_SnowPos490[0]);
        SnowSpawnRock(section, SNOW_MODEL_ROCK_2, 0xE00, &g_SnowPos490[1]);
    }
}

void SnowSection501(s32 section, s32 enter) {
    if (enter && g_SnowTotalScore > 80) {
        SnowSpawnBalloon(section, 0x785, &g_SnowPos501[0], SNOW_BALLOON_TIME_TRIAL);
    }
}

void SnowSection557(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnJumper(section, SNOW_MODEL_FIGURE + 2, 0x12AB, &g_SnowPos557[0]);
        SnowSpawnJumper(section, SNOW_MODEL_FIGURE + 2, 0x12AB, &g_SnowPos557[1]);
        SnowSpawnJumper(section, SNOW_MODEL_FIGURE + 2, 0x12AB, &g_SnowPos557[2]);
    }
}

void SnowSection558(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnJumper(section, SNOW_MODEL_FIGURE + 2, 0x12AB, &g_SnowPos558[0]);
        SnowSpawnJumper(section, SNOW_MODEL_FIGURE + 2, 0x12AB, &g_SnowPos558[1]);
    }
}

void SnowSection559(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnJumper(section, SNOW_MODEL_FIGURE + 2, 0x12AB, &g_SnowPos559[0]);
        SnowSpawnJumper(section, SNOW_MODEL_FIGURE + 2, 0x12AB, &g_SnowPos559[1]);
        SnowSpawnJumper(section, SNOW_MODEL_FIGURE + 2, 0x12AB, &g_SnowPos559[2]);
    }
}

void SnowSection560(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnJumper(section, SNOW_MODEL_FIGURE + 2, 0x12AB, &g_SnowPos560[0]);
        SnowSpawnJumper(section, SNOW_MODEL_FIGURE + 2, 0x12AB, &g_SnowPos560[1]);
    }
}

void SnowSection561(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnFigure(section, SNOW_MODEL_FIGURE + 2, 0x2AB, &g_SnowPos561[0]);
        SnowSpawnFigure(section, SNOW_MODEL_FIGURE + 2, 0x2AB, &g_SnowPos561[1]);
    }
}
