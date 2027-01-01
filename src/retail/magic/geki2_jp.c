//! PSYQ=3.3 CC1=2.6.3
#include "geki2.h"

// The first Japanese release draws the quake with other models than the later versions.
extern SpriteRenderDesc g_MagicDomeGlow;
extern SpriteRenderDesc g_MagicImpactExact;
extern s32 g_MagicImpactExactFrameCount;
extern VECTOR g_MagicFocusScale;
extern ModelRenderDesc g_MagicFocus;
extern VECTOR g_MagicRockScale;
extern ModelRenderDesc g_MagicRock;
extern s32* g_MagicRockModels[4];

// Two layers of the same dome, one picture apart, and a glow.
void MagicDrawDome(void) {
    MATRIX matrix;
    MATRIX view;
    SVECTOR rotation;
    MagicQuakeEffect* effect = CURRENT_EFFECT;

    rotation.vy = rotation.vx = rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    g_MagicDomeScale.vx = g_MagicDomeScale.vy = g_MagicDomeScale.vz = effect->frame * 0x280;
    ScaleMatrix(&matrix, &g_MagicDomeScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicDome.model = g_MagicDomeModels[effect->frame % 4];
    g_MagicDome.flags = MODEL_NO_CULL | MODEL_SEMI_TRANS;
    g_MagicDome.color = 0x80 - effect->frame * 8;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicDome, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicDome.model = g_MagicDomeModels[(effect->frame + 1) % 4];
    g_MagicDome.color = 0x40 - effect->frame * 4;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicDome, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    BattleSetBillboardMatrix(&effect->pos, 0x2000, 0);
    g_MagicDomeGlow.color.r = g_MagicDomeGlow.color.g = g_MagicDomeGlow.color.b = 0x40 - effect->frame * 4;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicDomeGlow, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == 15) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Plays an animation once.
#define DRAW_ONCE(sprite, frameCount)                                                                                  \
    MagicQuakeEffect* effect = CURRENT_EFFECT;                                                                         \
                                                                                                                       \
    BattleSetBillboardMatrix(&effect->pos, 0x2000, 0);                                                                 \
    sprite.frameIndex = effect->frame;                                                                                 \
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&sprite, g_CurrentDb->ot, 12, g_MagicPrimBuffer);                                \
    if (!g_BattlePaused) {                                                                                             \
        if (++effect->frame == frameCount) {                                                                           \
            effect->startFrame = EFFECT_DONE;                                                                          \
        }                                                                                                              \
    }

void MagicDrawDust(void) { DRAW_ONCE(g_MagicDust, g_MagicDustFrameCount) }

void MagicDrawImpactExact(void) { DRAW_ONCE(g_MagicImpactExact, g_MagicImpactExactFrameCount) }

void MagicDrawRing(void) {
    SVECTOR rotation;
    MATRIX view;
    MATRIX matrix;
    MagicQuakeEffect* effect = CURRENT_EFFECT;

    rotation.vx = rotation.vy = rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    g_MagicRingScale.vx = g_MagicRingScale.vz = effect->frame * 0x600;
    ScaleMatrix(&matrix, &g_MagicRingScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicRing.color = 0x80 - effect->frame * 8;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicRing, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == 15) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Rings that spread above the middle of the field before the blow.
void MagicDrawFocus(void) {
    SVECTOR rotation;
    MATRIX view;
    MATRIX matrix;
    MagicQuakeEffect* effect = CURRENT_EFFECT;

    rotation.vx = rotation.vy = rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    g_MagicFocusScale.vx = g_MagicFocusScale.vz = effect->frame * 0xC80;
    ScaleMatrix(&matrix, &g_MagicFocusScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicFocus.color = effect->frame * 0x199;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicFocus, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == 10) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

#include "geki2_crack.c"

// A rock that turns while it rises.
void MagicDrawRock(void) {
    MATRIX matrix;
    MATRIX view;
    SVECTOR rotation;
    MagicQuakeEffect* effect = CURRENT_EFFECT;

    rotation.vx = rotation.vy = 0;
    rotation.vz = effect->angle;
    RotMatrix(&rotation, &matrix);
    g_MagicRockScale.vx = g_MagicRockScale.vy = g_MagicRockScale.vz = 0x1000;
    ScaleMatrix(&matrix, &g_MagicRockScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicRock.color = 0x80 - effect->frame * 8;
    g_MagicRock.model = g_MagicRockModels[effect->kind];
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicRock, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vy -= 100;
        effect->angle += 0x100;
        if (++effect->frame == 15) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Flies up and fades. It has a slot of the other list.
void MagicDrawStone(void) {
    MagicQuakeEffect* effect = CURRENT_DETACHED;

    BattleSetBillboardMatrix(&effect->pos, 0x2000, 0);
    g_MagicStone.frameIndex = effect->kind;
    g_MagicStone.color.r = g_MagicStone.color.g = g_MagicStone.color.b = 0x80 - effect->frame * 8;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicStone, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->pos.vy -= 300;
        if (++effect->frame == 15) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
