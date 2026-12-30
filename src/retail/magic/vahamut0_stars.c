//! PSYQ=3.3 CC1=2.6.3
#include "vahamut0.h"

#define ADD_STAR_TILE(tile, depth) (g_BattlePrim = MagicAddSpriteTile(tile, &g_CurrentDb->ot[depth], g_BattlePrim))
#define WRAP(value, range) (((value) % (range) + (range)) % (range))

// Scrolls the starry sky with the direction of the camera: six tiles of stars that repeat
// every 256 pixels and three nebulae that come back after 768.
void MagicDrawStars(void) {
    Vahamut0Effect* effect = CURRENT_EFFECT;
    s32 scrollX;
    s32 scrollY;
    s32 x;
    s32 y;
    s32 i;

    g_MagicStarWork->pitch.m[0][0] = 0x1000;
    g_MagicStarWork->pitch.m[0][1] = 0;
    g_MagicStarWork->pitch.m[0][2] = 0;
    g_MagicStarWork->pitch.m[1][0] = 0;
    g_MagicStarWork->pitch.m[1][1] = g_MagicView.m[1][1];
    g_MagicStarWork->pitch.m[1][2] = -g_MagicView.m[1][2];
    g_MagicStarWork->pitch.m[2][0] = 0;
    g_MagicStarWork->pitch.m[2][1] = g_MagicView.m[1][2];
    g_MagicStarWork->pitch.m[2][2] = g_MagicView.m[1][1];
    MulMatrix2(&g_MagicView, &g_MagicStarWork->pitch);
    scrollX = (ratan2(g_MagicStarWork->pitch.m[2][2], g_MagicStarWork->pitch.m[0][2]) << 11) >> 12;

    g_MagicStarWork->heading.vx = g_MagicView.m[0][2];
    g_MagicStarWork->heading.vy = 0;
    g_MagicStarWork->heading.vz = g_MagicView.m[2][2];
    g_MagicHeadingLength = VectorNormal(&g_MagicStarWork->heading, &g_MagicStarWork->heading);
    scrollY = (ratan2(g_MagicView.m[1][2], SquareRoot0(g_MagicHeadingLength)) << 11) >> 12;

    x = scrollX & 0xFF;
    y = scrollY & 0xFF;
    g_MagicStarTile.x = -x;
    g_MagicStarTile.y = -y;
    ADD_STAR_TILE(&g_MagicStarTile, 0xFFE);
    g_MagicStarTile.x += 256;
    ADD_STAR_TILE(&g_MagicStarTile, 0xFFE);
    g_MagicStarTile.x += 256;
    ADD_STAR_TILE(&g_MagicStarTile, 0xFFE);
    g_MagicStarTile.y += 256;
    ADD_STAR_TILE(&g_MagicStarTile, 0xFFE);
    g_MagicStarTile.x -= 256;
    ADD_STAR_TILE(&g_MagicStarTile, 0xFFE);
    g_MagicStarTile.x -= 256;
    ADD_STAR_TILE(&g_MagicStarTile, 0xFFE);

    for (i = 0; i < 3; i++) {
        x = g_MagicNebulaPos[i].vx - scrollX;
        y = g_MagicNebulaPos[i].vy - scrollY;
        x = WRAP(x, 768) - 128;
        y = WRAP(y, 768) - 128;
        g_MagicNebulaTiles[i].x = x;
        g_MagicNebulaTiles[i].y = y;
        ADD_STAR_TILE(&g_MagicNebulaTiles[i], 0xFFD);
    }

    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame >= SPACE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
