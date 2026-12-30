//! PSYQ=3.3 CC1=2.6.3
#include "pink.h"

extern SpriteRenderDesc g_MagicDropSprite;
extern SpriteAnim* g_MagicDropFrames[2];
extern ModelRenderDesc g_MagicDisc;
extern SVECTOR g_MagicDiscRotation;

// Leaps out of the ground, falls back and fades.
void MagicDrawDrop(void) {
    MagicDrop* effect = &g_MagicDrops[g_MagicDropIndex];

    BattleSetBillboardMatrix(&effect->pos, (s16)(effect->kind * 0x800 + 0x800), 0);
    g_MagicDropSprite.frames = g_MagicDropFrames[effect->kind];
    g_MagicDropSprite.color.r = g_MagicDropSprite.color.g = g_MagicDropSprite.color.b =
        effect->frame >= DROP_FRAMES - DROP_FADE_FRAMES ? (DROP_FRAMES - effect->frame) << 4 : 128;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicDropSprite, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vy += 10;
        if (++effect->frame == DROP_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Always faces the camera. Widens at the target and fades while drops leap out of the ground under it.
void MagicDrawDisc(void) {
    MATRIX matrix;
    MATRIX turn;
    s32 flag;
    s16 i;
    MagicBeamEffect* effect = CURRENT_EFFECT;
    MagicDrop* child;
    s16 angle;

    for (i = 0; i < 3; i++) {
        matrix.m[2][i] = 0;
        matrix.m[1][i] = 0;
        matrix.m[0][i] = 0;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->pos, (VECTOR*)matrix.t, &flag);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = effect->frame * 240 + 0x800;
    RotMatrixYXZ(&g_MagicDiscRotation, &turn);
    MulMatrix(&matrix, &turn);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    g_MagicDisc.color = effect->frame * 100;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicDisc, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame < DISC_DROP_FRAMES) {
            child = &g_MagicDrops[MagicAddDrop()];
            child->pos.vx = effect->pos.vx;
            child->pos.vy = -rand() % 100;
            child->pos.vz = effect->pos.vz;
            angle = rand() % 4096;
            child->velocity.vx = (rsin(angle) * 60) >> 12;
            child->velocity.vz = (rcos(angle) * 60) >> 12;
            child->velocity.vy = -150 - rand() % 50;
            child->kind = rand() % 2;
        }
        if (++effect->frame == DISC_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
