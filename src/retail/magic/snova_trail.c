//! PSYQ=3.6 CC1=2.6.3
#include "snova.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 pad14[6];
} HOST_SLOT SuperNovaTrail;

extern SuperNovaTrail g_BattleEffectSlots[];
extern SVECTOR g_SuperNovaTrailOrigin;
extern SVECTOR g_SuperNovaTrailRotation;
extern VECTOR g_SuperNovaTrailScale;
extern SpriteRenderDesc g_SuperNovaTrail;
extern SpriteAnim* g_SuperNovaTrailFrames;
extern s32 g_SuperNovaTrailStyles[];

void MagicDrawSuperNovaTrail(void) {
    SuperNovaTrail* effect = CURRENT_EFFECT;
    SVECTOR origin;
    MATRIX view;
    s32 flag;
    s16 i;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTransSV(&g_SuperNovaTrailOrigin, &origin, &flag);
    for (i = 1; i <= 6; i++) {
        RotMatrix(&g_SuperNovaTrailRotation, &view);
        ScaleMatrix(&view, &g_SuperNovaTrailScale);
        view.t[0] = origin.vx + effect->pos.vx * i / 6;
        view.t[1] = origin.vy + effect->pos.vy * i / 6;
        view.t[2] = origin.vz + effect->pos.vz * i / 6;
        SetRotMatrix(&view);
        SetTransMatrix(&view);
        g_SuperNovaTrail.frames = g_SuperNovaTrailFrames;
        g_SuperNovaTrail.frameIndex = (g_SuperNovaTrailStyles[i] - 1) | 0x8000;
        g_SuperNovaTrail.clutBias = (g_SuperNovaTrailStyles[i] - 1) << 6;
        g_SuperNovaTrail.color.r = g_SuperNovaTrail.color.g = g_SuperNovaTrail.color.b =
            (u32)rcos(effect->frame * 34) >> 5;
        g_BattlePrim = BattleSpriteAnimAdd(&g_SuperNovaTrail, &g_CurrentDb->otFront[1], 3, g_BattlePrim);
    }
    if (!g_BattlePaused) {
        effect->velocity.vx -= effect->velocity.vx / 6;
        effect->velocity.vy -= effect->velocity.vy / 6;
        effect->velocity.vz -= effect->velocity.vz / 6;
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (++effect->frame == 30) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
