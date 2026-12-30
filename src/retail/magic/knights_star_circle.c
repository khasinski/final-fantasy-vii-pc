//! PSYQ=3.3 CC1=2.6.3
#include "knights_attack.h"

#define STAR_COUNT 16
#define CIRCLE_FRAMES 16

extern SpriteRenderDesc g_MagicStar;
extern KnightOrbitWork* g_MagicStarWork;

// Sprites on a growing circle; the distance from the scene is stretched four times.
void MagicDrawStarCircle(void) {
    KnightEffect* effect = CURRENT_EFFECT;
    MATRIX* m;
    s32 radius;
    s32 i;

    radius = LERP(0, 5000, MagicEaseCamera((effect->frame << 12) / (CIRCLE_FRAMES - 1), 0x3FF));
    g_MagicStar.frameIndex = effect->frame;
    RotMatrixYXZ(&effect->rot, &g_MagicStarWork->mat);
    for (i = 0; i < STAR_COUNT; i++) {
        g_MagicStarWork->v.vx = (radius * rsin(i << 8)) >> 12;
        g_MagicStarWork->v.vy = 0;
        g_MagicStarWork->v.vz = (radius * rcos(i << 8)) >> 12;
        ApplyMatrixSV(&g_MagicStarWork->mat, &g_MagicStarWork->v, &g_MagicStarWork->v);
        m = MagicSetSpriteMatrix(&g_MagicStarWork->v, 0x2000, 0);
        // Workaround: both arms are equal, because the original reads the depth again after this store, as after a
        // test of the two depths whose arms compile to the same code; about 120 other forms do not give these bytes.
        // A volatile store is read again too, but in other registers.
        if (m->t[2] < g_MagicView.t[2]) {
            m->t[2] = LERP(g_MagicView.t[2], m->t[2], 0x4000);
        } else {
            m->t[2] = LERP(g_MagicView.t[2], m->t[2], 0x4000);
        }
        if (m->t[2] > 0 && m->t[2] < 0x8000) {
            SetTransMatrix(m);
            g_BattlePrim = BattleSpriteAnimAdd(&g_MagicStar, g_CurrentDb->ot, 12, g_BattlePrim);
        }
    }
    if (!g_BattlePaused) {
        if (++effect->frame >= CIRCLE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
