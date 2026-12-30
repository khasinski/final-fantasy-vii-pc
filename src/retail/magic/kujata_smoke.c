//! PSYQ=3.3 CC1=2.6.3
#include "kujata.h"

void MagicResetSmoke(void) {
    s32 i;

    for (i = 0; i < KUJATA_SMOKE_COUNT; i++) {
        g_MagicSmoke[i].active = 0;
    }
}

KujataSmoke* MagicSpawnSmoke(SVECTOR* pos) {
    KujataSmoke* smoke = &g_MagicSmoke[g_MagicSmokeNext];

    g_MagicSmokeNext++;
    g_MagicSmokeNext %= KUJATA_SMOKE_COUNT;
    smoke->active = 1;
    smoke->frame = 0;
    smoke->pos = *pos;
    return smoke;
}

// Draws all puffs of smoke and ends when none is left.
void MagicDrawSmoke(void) {
    KujataEffect* slot = CURRENT_EFFECT;
    KujataSmoke* smoke;
    s32 i;
    s32 count;

    g_MagicSmokeWork->mat.m[0][0] = g_MagicSmokeWork->mat.m[1][1] = g_MagicSmokeWork->mat.m[2][2] = 0x2800;
    g_MagicSmokeWork->mat.m[0][1] = g_MagicSmokeWork->mat.m[0][2] = g_MagicSmokeWork->mat.m[1][0] =
        g_MagicSmokeWork->mat.m[1][2] = g_MagicSmokeWork->mat.m[2][0] = g_MagicSmokeWork->mat.m[2][1] = 0;
    PRIM_WORD(g_MagicSmokeWork->sprite.color) = FT4_GREY_TRANS;
    g_MagicSmokeWork->sprite.frameIndex = 0;

    count = 0;
    for (smoke = g_MagicSmoke, i = 0; i < KUJATA_SMOKE_COUNT; smoke++, i++) {
        if (smoke->active) {
            SetRotMatrix(&g_MagicView);
            SetTransMatrix(&g_MagicView);
            RotTrans(&smoke->pos, (VECTOR*)g_MagicSmokeWork->mat.t, &g_MagicSmokeWork->flag);
            SetRotMatrix(&g_MagicSmokeWork->mat);
            SetTransMatrix(&g_MagicSmokeWork->mat);
            g_MagicSmokeWork->sprite.frames = g_MagicSmokeFrames[smoke->frame];
            g_BattlePrim = BattleSpriteAnimAdd(&g_MagicSmokeWork->sprite, g_CurrentDb->ot, 12, g_BattlePrim);
            if (!g_BattlePaused) {
                smoke->frame++;
                if (smoke->frame >= KUJATA_SMOKE_FRAMES) {
                    smoke->active = 0;
                }
                smoke->pos.vy -= 50;
            }
            count++;
        }
    }
    if (count == 0) {
        slot->state = EFFECT_DONE;
    }
}
