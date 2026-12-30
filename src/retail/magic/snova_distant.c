//! PSYQ=3.6 CC1=2.6.3
#include "snova.h"
#include <inline_o.h>

extern SuperNovaObject g_BattleEffectSlots[];
extern SVECTOR g_SuperNovaDistantRotation;
extern s16 g_SuperNovaDistantV[];
extern s16 g_SuperNovaDistantSize[];

void MagicDrawSuperNovaDistant(void) {
    SuperNovaObject* effect = CURRENT_EFFECT;
    MATRIX view; // Unused matrix preceding the local transform.
    MATRIX local;
    s32 p;
    s32 flag;
    s32 depth;
    POLY_FT4* sprite;
    u16 tpage = GetTPage(0, 1, 704, 256);
    u16 clut = GetClut(128, 510);

    RotMatrix(&g_SuperNovaDistantRotation, &local);
    MulMatrix0(&g_BattleWorldView.m, &local, &local);
    local.t[0] = local.t[1] = local.t[2] = 0;
    SetRotMatrix(&local);
    SetTransMatrix(&local);
    sprite = g_BattlePrim;
    gte_ldv0(&effect->pos);
    gte_rtps();
    gte_stsxy(&sprite->x0);
    gte_stdp(&p);
    gte_stflg(&flag);
    gte_stszotz(&depth);
    if (depth > 0 && !(flag & GTE_CLIP_FLAGS)) {
        PRIM_WORD(sprite->r0) = FT4_GREY_TRANS;
        setlen(sprite, 9);
        sprite->clut = clut + (effect->variant << 6);
        sprite->tpage = tpage;
        sprite->u0 = sprite->u2 = 0;
        sprite->u1 = sprite->u3 = g_SuperNovaDistantSize[effect->variant];
        sprite->v0 = sprite->v1 = g_SuperNovaDistantV[effect->variant];
        sprite->v2 = sprite->v3 = g_SuperNovaDistantV[effect->variant] + g_SuperNovaDistantSize[effect->variant];
        sprite->x2 = sprite->x0;
        sprite->x1 = sprite->x3 = sprite->x0 + g_SuperNovaDistantSize[effect->variant];
        sprite->y1 = sprite->y0;
        sprite->y2 = sprite->y3 = sprite->y0 + g_SuperNovaDistantSize[effect->variant];
        addPrim(&g_CurrentDb->otStage[depth >> 13], sprite);
        g_BattlePrim = sprite + 1;
    }
    if (!g_BattlePaused) {
        effect->frame++;
        if (!g_SuperNovaSkyActive) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
