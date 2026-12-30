//! PSYQ=3.6 CC1=2.6.3
#include "snova.h"
#include <libc.h>

// The opening reuses one star field at four quarter turns. The low nibble
// selects the 16-pixel texture, the high nibble selects one of three palettes.
void MagicSeedSuperNovaSky(void) {
    MATRIX matrix;
    SVECTOR angles;
    SVECTOR radius;
    s16 i;

    for (i = 0; i < SKY_STARS; i++) {
        radius.vx = 0;
        radius.vy = 0;
        radius.vz = rand() % 20000 + 10000;
        angles.vx = rand() % 4096;
        angles.vy = rand() % 4096;
        angles.vz = 0;
        RotMatrix(&angles, &matrix);
        ApplyMatrixSV(&matrix, &radius, &g_SuperNovaSky[i]);
        g_SuperNovaStarStyle[i] = rand() % 5 + (rand() % 3) * 16;
    }
}
