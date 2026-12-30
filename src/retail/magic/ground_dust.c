//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "effect_prims.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 pad0C[3];
    s16 picture; // where it is in the texture, u
    s16 size;
    s16 speed; // negative: upwards
    s16 brake; // is added to the speed in each frame
    s16 pad1A[3];
} HOST_SLOT MagicDustEffect;

extern MagicDustEffect g_BattleEffectSlots[];
BattleSpriteDesc g_MagicDust;
extern MATRIX g_MagicDustMatrix;

// Dust that shoots up from the ground, slows down and fades in its last frames.
void MagicDrawDust(void) {
    MagicDustEffect* effect = CURRENT_EFFECT;

    g_MagicDust.u = effect->picture;
    g_MagicDustMatrix.m[0][0] = effect->size;
    g_MagicDustMatrix.m[1][1] = effect->size;
    BattleSetMatrixPosition(&effect->pos, -(effect->size >> 4), &g_MagicDustMatrix);
    SetRotMatrix(&g_MagicDustMatrix);
    SetTransMatrix(&g_MagicDustMatrix);
    // Before that it has the colour which the last dust left, a mistake of the original.
    if (effect->frame >= 4) {
        PRIM_WORD(g_MagicDust.r) = FT4_GREY_TRANS - (effect->frame - 4) * 0x202020;
    }
    g_MagicPrimBuffer = BattleEffectSpriteAdd(&g_MagicDust, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vy += effect->speed;
        effect->speed += effect->brake;
        if (++effect->frame >= 8) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
