//! PSYQ=3.3 CC1=2.6.3
#include "heart2.h"

#ifndef GROUND_SCALE
#define GROUND_SCALE g_MagicGroundScale
#define PILLAR_SCALE g_MagicPillarScale
#define SPARKLE_ANGLE(frame) ((frame) << 6)
#endif

MATRIX g_MagicGroundMatrix;
extern SpriteRenderDesc g_MagicGround;
extern SpriteRenderDesc g_MagicGroundGlow;
extern RECT g_MagicPaletteRect;
extern BattleSpriteDesc g_MagicSparkle;
extern SVECTOR g_MagicPillarRotation;
extern VECTOR g_MagicPillarSize;
extern ModelRenderDesc g_MagicPillar;

// A dark picture on the ground and a glow over it, whose colours go round.
void MagicDrawGround(void) {
    MagicHeartEffect* effect = CURRENT_EFFECT;
    MATRIX view;
    s32 frame = effect->frame;
    s32 scale;

    if (frame < GROUND_GROW_FRAMES) {
        scale = frame * GROUND_SCALE / GROUND_GROW_FRAMES;
    } else {
        frame -= GROUND_GROW_FRAMES;
        if (frame < GROUND_HOLD_FRAMES) {
            scale = GROUND_SCALE;
        } else {
            frame -= GROUND_HOLD_FRAMES;
            if (frame < GROUND_SHRINK_FRAMES) {
                scale = -GROUND_SCALE * frame / GROUND_SHRINK_FRAMES + GROUND_SCALE;
            } else {
                effect->startFrame = EFFECT_DONE;
                return;
            }
        }
    }
    g_MagicGroundMatrix.m[0][0] = g_MagicGroundMatrix.m[2][1] = scale;
    g_MagicGroundMatrix.m[1][2] = -scale;
    g_MagicGroundMatrix.t[0] = effect->pos.vx;
    g_MagicGroundMatrix.t[1] = 0;
    g_MagicGroundMatrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &g_MagicGroundMatrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicGroundGlow, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicGround, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    BattleEnqueueLoadImage(&g_MagicPaletteRect, (u32*)g_MagicPalettes[effect->frame % 15]);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Moves in an arc to the ground in the middle.
void MagicDrawSparkle(void) {
    MagicHeartEffect* effect = CURRENT_EFFECT;
    SVECTOR pos;
    s32 frame = effect->frame;

    if (frame < 2) {
        g_MagicSparkle.r = g_MagicSparkle.g = g_MagicSparkle.b = frame << 6;
    } else {
        frame -= 2;
        if (frame < SPARKLE_FRAMES - 2) {
            g_MagicSparkle.r = g_MagicSparkle.g = g_MagicSparkle.b = 128;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    pos.vx = effect->pos.vx;
    pos.vy = effect->pos.vy - ((rsin(SPARKLE_ANGLE(effect->frame)) * 1000) >> 12);
    pos.vz = effect->pos.vz;
    BattleSetBillboardMatrix(&pos, effect->scale, 0);
    g_MagicPrimBuffer = BattleEffectSpriteAdd(&g_MagicSparkle, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
    }
}

void MagicDrawPillar(void) {
    MagicHeartEffect* effect = CURRENT_EFFECT;
    MATRIX matrix;
    MATRIX view;
    s32 frame = effect->frame;

    if (frame < PILLAR_GROW_FRAMES) {
        g_MagicPillar.color = 128;
        g_MagicPillarSize.vx = g_MagicPillarSize.vz = frame * PILLAR_SCALE / PILLAR_GROW_FRAMES;
    } else {
        frame -= PILLAR_GROW_FRAMES;
        if (frame < PILLAR_HOLD_FRAMES) {
            g_MagicPillarSize.vx = g_MagicPillarSize.vz = PILLAR_SCALE;
            g_MagicPillar.color = 128;
        } else {
            frame -= PILLAR_HOLD_FRAMES;
            if (frame < PILLAR_FADE_FRAMES) {
                g_MagicPillarSize.vx = g_MagicPillarSize.vz = PILLAR_SCALE;
                g_MagicPillar.color = -(frame << 7) / PILLAR_FADE_FRAMES + 128;
            } else {
                effect->startFrame = EFFECT_DONE;
                return;
            }
        }
    }
    g_MagicPillarRotation.vy = effect->frame * 32;
    RotMatrixYXZ(&g_MagicPillarRotation, &matrix);
    ScaleMatrix(&matrix, &g_MagicPillarSize);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = 0;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicPillar, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}
