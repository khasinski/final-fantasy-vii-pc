//! PSYQ=3.3 CC1=2.6.3
#include "blaster.h"

#define RING_FRAMES 20
#define CORE_FRAMES 30
#define CORE_SHRINK_FRAME 23
#define SMOKE_FRAMES 10

// A spark or a cloud of the explosion
void MagicDrawPuff(void) {
    MagicBlastEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, effect->kind == PUFF_SPARK ? 0x4000 : 0x5000, 0);
    g_MagicPuff.frameIndex = effect->frame;
    g_MagicPuff.frames = g_MagicPuffFrames[effect->kind];
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicPuff, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->kind == PUFF_SPARK) {
            effect->pos.vx += effect->velocity.vx;
            effect->pos.vz += effect->velocity.vz;
            effect->pos.vy -= 100;
        }
        if (++effect->frame >= g_MagicPuffFrames[effect->kind]->frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A flat ring that closes in on the core while the energy gathers.
void MagicDrawRing(void) {
    MATRIX view;
    MATRIX matrix;
    MagicBlastEffect* effect = CURRENT_EFFECT;

    RotMatrixYXZ(&g_MagicRingRotation, &matrix);
    g_MagicRingScale.vx = g_MagicRingScale.vy = g_MagicRingScale.vz = 0x4000 - effect->frame * 800;
    ScaleMatrix(&matrix, &g_MagicRingScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicRing.color = effect->frame * 6;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicRing, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == RING_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A ball inside a turning shell, and a light on top.
void MagicDrawCore(void) {
    MATRIX view;
    MATRIX matrix;
    SVECTOR rotation;
    MagicBlastEffect* effect = CURRENT_EFFECT;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    g_MagicCoreScale.vx = g_MagicCoreScale.vy = g_MagicCoreScale.vz = effect->scale;
    ScaleMatrix(&matrix, &g_MagicCoreScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicCore.color = 0x1000 - g_MagicCoreLevel * 512;
    g_MagicCore.model = g_MagicCoreModel;
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicCore, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    rotation.vx = effect->frame << 8;
    rotation.vy = effect->frame << 9;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    g_MagicCoreScale.vx = g_MagicCoreScale.vy = g_MagicCoreScale.vz = effect->scale;
    ScaleMatrix(&matrix, &g_MagicCoreScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicCore.model = g_MagicCoreGlowModel;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicCore, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    BattleSetBillboardMatrix(&effect->pos, 0x2000, 0);
    g_MagicCoreLight.color.r = g_MagicCoreLight.color.g = g_MagicCoreLight.color.b = g_MagicCoreLevel * 16;
    g_MagicCoreLight.frameIndex = effect->frame % 2;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicCoreLight, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame < 9) {
            g_MagicCoreLevel++;
        }
        if (effect->frame >= CORE_SHRINK_FRAME) {
            g_MagicCoreLevel--;
            effect->scale -= 1300;
        } else {
            effect->scale += 500;
        }
        if (++effect->frame == CORE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Two frames of light when the blast goes off: a cross, then the whole screen.
void MagicDrawHit(void) {
    MagicBlastEffect* effect = CURRENT_EFFECT;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 2) {
        BattleSetBillboardMatrix(&effect->pos, 0x2000, 0);
        SetFarColor(0, 0, 0);
        g_MagicHit.model = g_MagicHitModel;
        g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicHit, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
        // the original draws the same model again
        g_MagicHit.model = g_MagicHitModel;
        g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicHit, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    }
    if (effect->frame == 3) {
        g_BattlePrim = BattleAddScreenFlash(128, 128, 128);
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

// A ring of smoke that the head of the beam leaves behind. Shrinks and fades.
void MagicDrawSmoke(void) {
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    MagicBlastEffect* effect = CURRENT_EFFECT;

    if (effect->frame >= 2) {
        RotMatrixYXZ(&g_MagicSmokeRotation, &matrix);
        MulMatrix0(&g_MagicBurstBasis, &matrix, &matrix);
        scale.vx = scale.vy = scale.vz = 0x2000 - effect->frame * 800;
        ScaleMatrix(&matrix, &scale);
        matrix.t[0] = effect->pos.vx;
        matrix.t[1] = effect->pos.vy;
        matrix.t[2] = effect->pos.vz;
        CompMatrix(&g_BattleWorldView.m, &matrix, &view);
        SetRotMatrix(&view);
        SetTransMatrix(&view);
        SetFarColor(0, 0, 0);
        g_MagicSmoke.color = effect->frame * 400;
        g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicSmoke, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    }
    if (!g_BattlePaused) {
        if (++effect->frame == SMOKE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
