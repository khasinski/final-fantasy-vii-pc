//! PSYQ=3.6 CC1=2.6.3
#include "sting.h"
#include "view.h"
#include "render_target.h"

#define SHAPE_FRAMES 4
#define RIDGE_DISTANCE 1000 // of each piece of ground from the middle

SpriteAnim g_MagicDustFrames;

void MagicAddDustSprite(SVECTOR* pos, s32 frame, s16 scale) {
    MagicSetSpriteMatrix(pos, scale, -1000);
    g_MagicDust.frameIndex = frame;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicDust, g_CurrentDb->ot, 12, g_BattlePrim);
}

void MagicDrawDust(void) {
    MagicStingEffect* effect = CURRENT_EFFECT;

    MagicAddDustSprite(&effect->pos, effect->frame, effect->scale);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame >= (u8)g_MagicDustFrames.frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The ground as the texture of the ridges
void MagicDrawPicture(void) {
    MATRIX matrix;

    CompMatrix(&g_MagicPictureView, &g_MagicPicturePlace, &matrix);
    MagicRenderStageToRect(&matrix, &g_MagicPictureRect);
}

// Dust comes up where the ground is rising, on both sides in turn.
void MagicAddRidgeDust(void) {
    SVECTOR* vertices = MODEL_VERTICES(g_MagicRidgeModel);
    MATRIX matrix;
    VECTOR pos;
    s32 flag;
    MagicStingEffect* dust;
    s32 first;
    s32 vertex;
    s32 i;

    RotMatrix(&g_MagicRidgeDustAngles, &matrix);
    ScaleMatrix(&matrix, &g_MagicRidgeDustScale);
    matrix.t[0] = RIDGE_DISTANCE;
    matrix.t[1] = 0;
    matrix.t[2] = 0;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    g_MagicRidgeDustRest += 3 * ONE_PIECE;
    while (g_MagicRidgeDustRest >= ONE_PIECE) {
        first = rand() % RIDGE_VERTICES;
        for (i = 0; i < RIDGE_VERTICES; i++) {
            vertex = first + i;
            vertex %= RIDGE_VERTICES;
            if (g_MagicRidgeDeltas[vertex].vy > 0) {
                dust = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDust)];
                RotTrans(&vertices[vertex], &pos, &flag);
                dust->pos.vx = pos.vx;
                dust->pos.vy = pos.vy;
                dust->pos.vz = pos.vz;
                if (g_MagicRidgeSide != 0) {
                    dust->pos.vx = -dust->pos.vx;
                }
                g_MagicRidgeSide ^= 1;
                dust->scale = rand() % 2048 + 6144;
                break;
            }
        }
        g_MagicRidgeDustRest -= ONE_PIECE;
    }
}

// Two pieces of the ground, one the mirror image of the other, on which a ridge grows: something moves below. At first
// g_MagicRidge.color replaces their shading with the plain colour of the ground.
void MagicDrawRidges(void) {
    MagicStingEffect* effect = CURRENT_EFFECT;
    MATRIX matrix;
    s32 frame;
    s32 amount;
    s32 step;

    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame < (RIDGE_SHAPES - 1) * SHAPE_FRAMES) {
            amount = frame * 0x1000 / ((RIDGE_SHAPES - 1) * SHAPE_FRAMES);
            step = frame % SHAPE_FRAMES;
            if (step == 0) {
                MagicGetVertexDeltas(g_MagicRidgeModel, g_MagicRidgeShapes[frame / SHAPE_FRAMES], g_MagicRidgeDeltas);
            }
            MagicMorphVertices(g_MagicRidgeModel, g_MagicRidgeShapes[frame / SHAPE_FRAMES], g_MagicRidgeDeltas,
                               ((step + 1) << 12) / SHAPE_FRAMES);
            g_MagicRidge.color = 0x1000 - amount;
            MagicAddRidgeDust();
        } else if ((frame -= (RIDGE_SHAPES - 1) * SHAPE_FRAMES) < 45) {
            g_MagicRidge.color = 0;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
        effect->frame++;
    }
    SetFarColor(0x80, 0x80, 0x80);
    g_MagicRidgeAngles.vy = 0x80;
    RotMatrixYXZ(&g_MagicRidgeAngles, &matrix);
    ScaleMatrix(&matrix, &g_MagicRidgeScale);
    matrix.t[0] = -RIDGE_DISTANCE;
    matrix.t[1] = 0;
    matrix.t[2] = 0;
    CompMatrix(&g_MagicView, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    g_MagicRidge.flags |= MODEL_MIRROR_X;
    g_BattlePrim = BattleModelAddPrims(&g_MagicRidge, g_CurrentDb->ot, 12, g_BattlePrim);
    g_MagicRidgeAngles.vy = -0x80;
    RotMatrixYXZ(&g_MagicRidgeAngles, &matrix);
    ScaleMatrix(&matrix, &g_MagicRidgeScale);
    matrix.t[0] = RIDGE_DISTANCE;
    matrix.t[1] = 0;
    matrix.t[2] = 0;
    CompMatrix(&g_MagicView, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    g_MagicRidge.flags &= ~MODEL_MIRROR_X;
    g_BattlePrim = MagicAddMirroredPrims(&g_MagicRidge, g_CurrentDb->ot, 12, g_BattlePrim);
}
