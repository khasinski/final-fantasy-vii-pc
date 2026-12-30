//! PSYQ=3.6 CC1=2.6.3
#include "snova.h"
#include <inline_o.h>

extern EffectSlot g_BattleEffectSlots[];

void MagicDrawSuperNovaSky(void) {
    EffectSlot* effect = CURRENT_EFFECT;
    SVECTOR angles;
    SVECTOR pos; // Unused vector before the two matrices in the original stack frame.
    MATRIX view; // Unused. MulMatrix0 writes back to local.
    MATRIX local;
    s32 p;
    s32 flag;
    s32 depth;
    s16 j;
    s16 i;
    POLY_FT4* star;
    s16 x;
    s16 y;
    s16 u;
    u16 tpage = GetTPage(0, 1, 704, 256);
    u16 clut = GetClut(128, 481);

    for (j = 0; j < 4; j++) {
        angles.vx = 0;
        angles.vy = j * 1024;
        angles.vz = 0;
        RotMatrix(&angles, &local);
        MulMatrix0(&g_BattleWorldView.m, &local, &local);
        local.t[0] = local.t[1] = local.t[2] = 0;
        SetRotMatrix(&local);
        SetTransMatrix(&local);
        for (i = 0; i < SKY_STARS; i++) {
            star = g_BattlePrim;
            gte_ldv0(&g_SuperNovaSky[i]);
            gte_rtps();
            gte_stsxy(&star->x0);
            gte_stdp(&p);
            gte_stflg(&flag);
            gte_stszotz(&depth);
            if (depth > 0 && !(flag & GTE_CLIP_FLAGS)) {
                PRIM_WORD(star->r0) = FT4_GREY_TRANS;
                setlen(star, 9);
                star->clut = clut + ((g_SuperNovaStarStyle[i] & 0xF0) << 2);
                star->tpage = tpage;
                u = (g_SuperNovaStarStyle[i] & 15) << 4;
                star->u0 = star->u2 = u;
                star->u1 = star->u3 = u + 16;
                star->v0 = star->v1 = 0;
                star->v2 = star->v3 = 16;
                x = star->x0;
                y = star->y0;
                star->x0 = star->x2 = x - 8;
                star->x1 = star->x3 = x + 8;
                star->y0 = star->y1 = y - 8;
                star->y2 = star->y3 = y + 8;
                addPrim(&g_CurrentDb->otStage[depth >> 13], star);
                g_BattlePrim = star + 1;
            }
        }
    }
    if (!g_BattlePaused) {
        effect->frame++;
        if (!g_SuperNovaSkyActive) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
