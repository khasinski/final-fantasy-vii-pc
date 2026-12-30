//! PSYQ=3.3 CC1=2.6.3

// The smaller clouds of dust where a pillar comes out of the ground.
#define PUFF_UPDATE MagicUpdatePillarPuffs
#define PUFF_SPRITE g_MagicPillarPuffSprite
#define PUFF_MATRIX g_MagicPillarPuffMat
#define PUFF_GROWTH (-8)
#define PUFF_END 36
#define PUFF_SPAWN_END 20
#define PUFF_MAX 5
#define PUFF_RADIUS (rand() % 90 + 180)
#define PUFF_HEIGHT 30
#define PUFF_SPEED (rand() % 55 + 110)
#define PUFF_SCALE (rand() % 0xB80 + 0x580)
#include "hades_puffs.c"
