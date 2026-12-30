//! PSYQ=3.6 CC1=2.6.3
#include "snova.h"
#include <libc.h>

#define STAR_COUNT 256
#define STAR_LIFE 20
#define STAR_FRAMES 70

extern EffectSlot g_BattleEffectSlots[];
extern SuperNovaStar* g_SuperNovaWork;
extern MATRIX g_SuperNovaStarMatrix;

void MagicSpawnSuperNovaStar(void) {
    s16 i;
    for (i = 0; i < STAR_COUNT; i++) {
        if (!g_SuperNovaWork[i].active) {
            rand(); // The first draw is discarded.
            g_SuperNovaWork[i].active = 1;
            g_SuperNovaWork[i].frame = 0;
            g_SuperNovaWork[i].pos.vx = rand() % 3000 - 1500;
            g_SuperNovaWork[i].pos.vy = rand() % 3000 - 1500;
            g_SuperNovaWork[i].pos.vz = 12000;
            break;
        }
    }
}

void MagicDrawSuperNovaStars(void) {
    EffectSlot* effect = CURRENT_EFFECT;
    SuperNovaStar* star;
    TILE_1* tile;
    s32 ox;
    s32 oy;
    s32 p;
    s32 flag;
    s32 depth;
    s16 i;
    s16 fade = effect->frame - 60;
    s16 level = 128;

    if (fade >= 0) {
        level = rcos(fade * 102) >> 5;
    }
    ReadGeomOffset(&ox, &oy);
    SetGeomOffset(160, 90);
    SetRotMatrix(&g_SuperNovaStarMatrix);
    SetTransMatrix(&g_SuperNovaStarMatrix);
    for (i = 0; i < STAR_COUNT; i++) {
        star = &g_SuperNovaWork[i];
        if (star->active == 1) {
            tile = g_MagicPrimBuffer;
            depth = RotTransPers(&star->pos, (s32*)&tile->x0, &p, &flag);
            if (depth > 0) {
                SetTile1(tile);
                SetSemiTrans(tile, 1);
                tile->r0 = tile->g0 = tile->b0 = level;
                AddPrim(&g_CurrentDb->ot[depth >> 2], tile);
                g_MagicPrimBuffer = tile + 1;
            }
        }
    }
    SetGeomOffset(ox, oy);
    if (!g_BattlePaused) {
        for (i = 0; i < 8; i++) {
            MagicSpawnSuperNovaStar();
        }
        for (i = 0; i < STAR_COUNT; i++) {
            star = &g_SuperNovaWork[i];
            if (star->active) {
                star->pos.vz -= 600;
                if (++star->frame == STAR_LIFE) {
                    star->active = 0;
                }
            }
        }
        if (++effect->frame == STAR_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
