//! PSYQ=3.3 CC1=2.6.3
#include "energy.h"

#ifndef HEAD_FLIGHT_FRAMES
#define HEAD_FLIGHT_FRAMES 6 // to the target; the head goes on beyond it
#define HEAD_FADE_START 3
#define HEAD_FRAMES 10
#endif

extern s16 g_MagicHeadLevel;
extern VECTOR g_MagicHeadScale;
extern ModelRenderDesc g_MagicHead;
extern SpriteRenderDesc g_MagicHeadGlow;
extern SVECTOR g_MagicHeadRotation;
SVECTOR g_MagicHeadPos;
extern s32 g_MagicHeadModel1[];
extern s32 g_MagicHeadModel2[];
extern s32 g_MagicHeadModel3[];

// The tip of the beam: three models and a glow that move along the beam's axis and fade.
void MagicDrawBeamHead(void) {
    MATRIX matrix;
    MATRIX view;
    s32 flag;
    MagicEnergyEffect* effect = CURRENT_EFFECT;

    g_MagicHeadPos.vx = 0;
    g_MagicHeadPos.vy = 0;
    g_MagicHeadPos.vz = effect->length * effect->frame / HEAD_FLIGHT_FRAMES;
    g_MagicBeamBasis.t[0] = effect->pos.vx;
    g_MagicBeamBasis.t[1] = effect->pos.vy;
    g_MagicBeamBasis.t[2] = effect->pos.vz;
    SetRotMatrix(&g_MagicBeamBasis);
    SetTransMatrix(&g_MagicBeamBasis);
    RotTransSV(&g_MagicHeadPos, &g_MagicHeadPos, &flag);
    RotMatrixYXZ(&g_MagicHeadRotation, &matrix);
    MulMatrix0(&g_MagicBeamBasis, &matrix, &matrix);
    ScaleMatrix(&matrix, &g_MagicHeadScale);
    matrix.t[0] = g_MagicHeadPos.vx;
    matrix.t[1] = g_MagicHeadPos.vy;
    matrix.t[2] = g_MagicHeadPos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicHead.color = g_MagicHeadLevel << 4;
    g_MagicHead.model = g_MagicHeadModel1;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicHead, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicHead.model = g_MagicHeadModel2;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicHead, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicHead.model = g_MagicHeadModel3;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicHead, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    BattleSetBillboardMatrix(&g_MagicHeadPos, 0x3000, 0);
    g_MagicHeadGlow.color.r = g_MagicHeadGlow.color.g = g_MagicHeadGlow.color.b = g_MagicHeadLevel * 20;
    g_MagicHeadGlow.frameIndex = effect->frame % 2;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicHeadGlow, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame >= HEAD_FADE_START) {
            g_MagicHeadLevel--;
        }
        if (++effect->frame == HEAD_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
