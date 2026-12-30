//! PSYQ=3.3 CC1=2.6.3
#include "grenade.h"
#include "effect_prims.h"

#define SPLINTER_WORK ((PieceWork*)PSX_SCRATCHPAD(0x000))
#define SMOKE_POS ((SVECTOR*)PSX_SCRATCHPAD(0x000))
#define DOME_FRAMES 20
#define SPLINTER_FRAMES 10
#define SPLINTER_FADE_FRAMES 5
#define SPLINTERS_PER_FRAME 7
#define SPLINTERS_FRAMES 6
#define SMOKE_PER_FRAME 4
#define SMOKE_FRAMES 15
#define SHOCKWAVE_FRAMES 10

// Frames of the attack
#define BANG_FRAME 40
#define FIRE_FRAME 43
#define HIT_FRAME 65

void MagicDrawDome(void) {
    MagicGrenadeEffect* effect = CURRENT_EFFECT;
    MATRIX* matrix = SCRATCH_MATRIX;
    VECTOR* scale = SCRATCH_SCALE;
    s32 frame;

    frame = effect->frame;
    if (frame < DOME_FRAMES / 2) {
        g_MagicFire.color = g_MagicFireShade.color = g_MagicGroundGlow.color = 0;
    } else if ((frame -= DOME_FRAMES / 2) < DOME_FRAMES / 2) {
        g_MagicFire.color = g_MagicFireShade.color = g_MagicGroundGlow.color = (frame << 12) / (DOME_FRAMES / 2);
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    RotMatrix(&effect->velocity, matrix);
    matrix->t[0] = effect->pos.vx;
    matrix->t[1] = effect->pos.vy;
    matrix->t[2] = effect->pos.vz;
    g_MagicDomeScale = scale->vx = scale->vy = scale->vz = (effect->frame << 9) / DOME_FRAMES;
    ScaleMatrix(matrix, scale);
    CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicFire, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicFireShade, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    ScaleMatrix(matrix, &g_MagicGroundGlowScale);
    SetRotMatrix(matrix);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicGroundGlow, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        effect->velocity.vy -= 0x40;
    }
}

// A ring with a raised edge that runs over the ground ahead of the dome.
void MagicDrawBlastWave(void) {
    MagicGrenadeEffect* effect = CURRENT_EFFECT;
    MATRIX* matrix = SCRATCH_MATRIX;
    s32 frame;

    frame = effect->frame;
    if (frame < DOME_FRAMES / 2) {
        g_MagicBlastWave.color = 0x800;
    } else if ((frame -= DOME_FRAMES / 2) < DOME_FRAMES / 2) {
        g_MagicBlastWave.color = (frame << 11) / (DOME_FRAMES / 2) + 0x800;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    g_MagicBlastWaveMatrix.m[0][0] = g_MagicBlastWaveMatrix.m[1][1] = g_MagicBlastWaveMatrix.m[2][2] =
        (effect->frame << 10) / DOME_FRAMES;
    g_MagicBlastWaveMatrix.t[0] = effect->pos.vx;
    g_MagicBlastWaveMatrix.t[1] = effect->pos.vy;
    g_MagicBlastWaveMatrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &g_MagicBlastWaveMatrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBlastWave, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicDrawSplinter(void) {
    MagicGrenadeEffect* effect = CURRENT_EFFECT;
    SVECTOR* angles = &SPLINTER_WORK->rotation;
    MATRIX* matrix = &SPLINTER_WORK->matrix;
    VECTOR* scale = &SPLINTER_WORK->scale;
    s32 frame;

    frame = effect->frame;
    if (frame < SPLINTER_FRAMES) {
        PRIM_WORD(g_MagicSplinter.color) = FT4_GREY;
    } else if ((frame -= SPLINTER_FRAMES) < SPLINTER_FADE_FRAMES) {
        g_MagicSplinter.color.cd = PRIM_POLY_FT4 | PRIM_TRANS;
        g_MagicSplinter.color.r = g_MagicSplinter.color.g = g_MagicSplinter.color.b =
            -(frame << 7) / SPLINTER_FADE_FRAMES + 0x80;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    angles->vx = effect->angleX * 16;
    angles->vy = effect->angleY * 16;
    angles->vz = effect->angleZ * 16;
    RotMatrixYXZ(angles, matrix);
    matrix->t[0] = effect->pos.vx;
    matrix->t[1] = effect->pos.vy;
    matrix->t[2] = effect->pos.vz;
    scale->vx = scale->vy = scale->vz = effect->scale;
    ScaleMatrix(matrix, scale);
    CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    g_MagicSplinter.frameIndex = effect->startFrame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSplinter, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vx = (effect->velocity.vx * 15) >> 4;
        effect->velocity.vy = ((effect->velocity.vy * 15) >> 4) + 50;
        effect->velocity.vz = (effect->velocity.vz * 15) >> 4;
        effect->angleX += effect->spinX;
        effect->angleY += effect->spinY;
        effect->angleZ += effect->spinZ;
    }
}

void MagicThrowSplinters(void) {
    MagicGrenadeEffect* effect = CURRENT_EFFECT;
    SVECTOR* angles;
    MATRIX* matrix;
    MagicGrenadeEffect* child;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    angles = &SPLINTER_WORK->rotation;
    matrix = &SPLINTER_WORK->matrix;
    for (i = 0; i < SPLINTERS_PER_FRAME; i++) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSplinter)];
        child->pos = effect->pos;
        angles->vx = 0;
        angles->vy = rand() & 0xFFF;
        angles->vz = rand() % 0x600 - 0x300;
        RotMatrixYXZ(angles, matrix);
        angles->vx = 0;
        angles->vy = -(rand() % 500 + 500);
        angles->vz = 0;
        ApplyMatrixSV(matrix, angles, &child->velocity);
        child->angleX = child->angleY = child->angleZ = 0;
        child->spinX = rand() - 0x80;
        child->spinY = rand() - 0x80;
        child->spinZ = rand() - 0x80;
        child->scale = rand() % 0x1000 + 0x1000;
        child->startFrame = rand() % 3;
    }
    if (++effect->frame >= SPLINTERS_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicDrawSmoke(void) {
    MagicGrenadeEffect* effect = CURRENT_EFFECT;

    SMOKE_POS->vx = effect->pos.vx + ((effect->velocity.vx * g_MagicDomeScale) >> 12);
    SMOKE_POS->vy = effect->pos.vy;
    SMOKE_POS->vz = effect->pos.vz + ((effect->velocity.vz * g_MagicDomeScale) >> 12);
    BattleSetBillboardMatrix(SMOKE_POS, effect->scale, 0);
    g_MagicSmoke.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSmoke, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame >= g_MagicSmokeFrames[0]) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicBlowSmoke(void) {
    MagicGrenadeEffect* effect = CURRENT_EFFECT;
    MagicGrenadeEffect* child;
    s32 angle;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    for (i = 0; i < SMOKE_PER_FRAME; i++) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSmoke)];
        child->pos = effect->pos;
        angle = rand() & 0xFFF;
        child->velocity.vx = (rsin(angle) * 18000) >> 12;
        child->velocity.vy = 0;
        child->velocity.vz = (rcos(angle) * 18000) >> 12;
        child->scale = rand() % 0x800 + 0x1000;
    }
    if (++effect->frame >= SMOKE_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

// A flat ring that spreads and fades. It starts three frames before the fire.
void MagicDrawShockwave(void) {
    MagicGrenadeEffect* effect = CURRENT_EFFECT;

    g_MagicShockwave.color = (effect->frame << 12) / SHOCKWAVE_FRAMES;
    g_MagicShockwaveMatrix.m[0][0] = g_MagicShockwaveMatrix.m[1][1] = g_MagicShockwaveMatrix.m[2][2] =
        (effect->frame << 13) / SHOCKWAVE_FRAMES;
    g_MagicShockwaveMatrix.t[0] = effect->pos.vx;
    g_MagicShockwaveMatrix.t[1] = effect->pos.vy;
    g_MagicShockwaveMatrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &g_MagicShockwaveMatrix, SCRATCH_MATRIX);
    SetRotMatrix(SCRATCH_MATRIX);
    SetTransMatrix(SCRATCH_MATRIX);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicShockwave, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame >= SHOCKWAVE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdateAttack(void) {
    MagicGrenadeEffect* effect = CURRENT_EFFECT;
    MagicGrenadeEffect* child;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == BANG_FRAME) {
        BattleScreenFlashIn(1);
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), SFX_BLAST);
    }
    if (effect->frame == BANG_FRAME + 1) {
        BattleScreenFlashOut(3);
    }
    if (effect->frame == BANG_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawShockwave)];
        child->pos = effect->pos;
    }
    if (effect->frame == FIRE_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDome)];
        child->pos = effect->pos;
        child->velocity.vx = 0;
        child->velocity.vy = 0;
        child->velocity.vz = 0;
    }
    if (effect->frame == FIRE_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBlastWave)];
        child->pos = effect->pos;
    }
    if (effect->frame == FIRE_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicThrowSplinters)];
        child->pos = effect->pos;
    }
    if (effect->frame == FIRE_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicBlowSmoke)];
        child->pos = effect->pos;
    }
    if (effect->frame == HIT_FRAME) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                BattleQueueTargetImpact(i);
                g_BattleActorStates[i].animSpeed = ANIM_SPEED_STOPPED;
            }
        }
    }
    if (effect->frame == HIT_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}
