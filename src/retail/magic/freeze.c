//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "freeze.h"

// Flakes sink around the target and rush together. In a flash ice closes it in, a pillar grows from the ground among
// cold puffs, a wave of cold runs out, and at the end rings leave it.

// Frames of the attack
#define DARK_FRAMES 4
#define FLAKES_FRAME DARK_FRAMES
#define ICE_FRAME 34
#define PUFFS_FRAME 39
#define PILLAR_FRAME 44
#define WAVES_FRAME 54
#define HIT_FRAME 79
#define ATTACK_FRAMES 94

// Of the flakes
#define SPAWN_FRAMES 20
#define FLAKES_PER_FRAME 3
#define FLAKE_APPEAR_FRAMES 5
#define SINK_FRAMES 25 // counted from the first flakes, so that all rush at the same time
#define RUSH_FRAMES 5

// The ice and the pillar: they appear, stay and fade.
#define APPEAR_FRAMES 5
#define ICE_FRAMES 40
#define PILLAR_FRAMES 30
#define FADE_FRAMES 15
#define PILLAR_SCALE 0x350
#define ICE_HEIGHT 1400

#define FLARE_FRAMES 4 // to grow, and again to fade
#define FLARE_SCALE 0x1500

#define WAVE_FRAMES 10
#define WAVE_FADE_FRAMES 5
#define RING_FRAMES 3
#define RING_FADE_FRAMES 10
#define RINGS_FRAMES 9
#define PUFFS_FRAMES 40
#define PUFFS_PER_FRAME 3 // of each kind

typedef struct {
    s16 startFrame; // of a flake: when it was made
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 scale;
    s16 growth;
    s16 pad18[4];
} HOST_SLOT MagicFreezeEffect;

typedef struct {
    MATRIX matrix;
    SVECTOR vector; // the angles, then the distance
    VECTOR pos;
    s32 flag;
} MagicFlakeWork;

// Scratchpad work area
#define FLAKE_WORK ((MagicFlakeWork*)PSX_SCRATCHPAD(0x000))

extern MagicFreezeEffect g_BattleEffectSlots[];

void MagicDrawFlake(void) {
    MagicFreezeEffect* effect = CURRENT_EFFECT;
    s32 frame;

    if (effect->frame < FLAKE_APPEAR_FRAMES) {
        g_MagicFlake.color.r = g_MagicFlake.color.g = g_MagicFlake.color.b = (effect->frame << 7) / FLAKE_APPEAR_FRAMES;
    } else {
        g_MagicFlake.color.r = g_MagicFlake.color.g = g_MagicFlake.color.b = 128;
    }
    frame = effect->frame + effect->startFrame;
    if (frame < SINK_FRAMES) {
        if (!g_BattlePaused) {
            effect->pos.vy += (rsin((effect->frame << 12) / 40) * 70) >> 12;
        }
    } else {
        frame -= SINK_FRAMES;
        if (frame < RUSH_FRAMES) {
            if (frame == 0) {
                effect->velocity.vx = (g_MagicCenter.vx - effect->pos.vx) / RUSH_FRAMES;
                effect->velocity.vy = (g_MagicCenter.vy - effect->pos.vy) / RUSH_FRAMES;
                effect->velocity.vz = (g_MagicCenter.vz - effect->pos.vz) / RUSH_FRAMES;
            }
            if (!g_BattlePaused) {
                effect->pos.vx += effect->velocity.vx;
                effect->pos.vy += effect->velocity.vy;
                effect->pos.vz += effect->velocity.vz;
            }
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    BattleSetBillboardMatrix(&effect->pos, effect->scale, 0);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicFlake, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicSpawnFlakes(void) {
    MagicFreezeEffect* effect = CURRENT_EFFECT;
    MagicFreezeEffect* child;
    MATRIX* matrix;
    SVECTOR* vector;
    VECTOR* pos;
    s32* flag;
    s32 distance;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    matrix = &FLAKE_WORK->matrix;
    vector = &FLAKE_WORK->vector;
    pos = &FLAKE_WORK->pos;
    flag = &FLAKE_WORK->flag;
    for (i = 0; i < FLAKES_PER_FRAME; i++) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlake)];
        child->startFrame = effect->frame;
        distance = rand() % 3000 + 2000;
        vector->vx = 0;
        vector->vy = rand() & 0xFFF;
        vector->vz = 0x100 - rand() % 2560;
        RotMatrixYXZ(vector, matrix);
        matrix->t[0] = g_MagicCenter.vx;
        matrix->t[1] = g_MagicCenter.vy;
        matrix->t[2] = g_MagicCenter.vz;
        SetRotMatrix(matrix);
        SetTransMatrix(matrix);
        vector->vx = distance;
        vector->vy = 0;
        vector->vz = 0;
        RotTrans(vector, pos, flag);
        child->pos.vx = pos->vx;
        child->pos.vy = pos->vy;
        child->pos.vz = pos->vz;
        child->scale = rand() % 3328 + 0x500;
    }
    if (++effect->frame >= SPAWN_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

// Fades in, stays and fades out.
void MagicDrawIce(void) {
    MATRIX* matrix = SCRATCH_MATRIX;
    MagicFreezeEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;

    if (frame < APPEAR_FRAMES) {
        g_MagicIce.flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
        g_MagicIce.color = -(frame << 12) / APPEAR_FRAMES + 0x1000;
    } else {
        frame -= APPEAR_FRAMES;
        if (frame < ICE_FRAMES) {
            g_MagicIce.flags = MODEL_DEPTH_CUE;
            g_MagicIce.color = 0;
        } else {
            frame -= ICE_FRAMES;
            if (frame < FADE_FRAMES) {
                g_MagicIce.flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
                g_MagicIce.color = (frame << 12) / FADE_FRAMES;
            } else {
                effect->startFrame = EFFECT_DONE;
                return;
            }
        }
    }
    g_MagicIceMatrix.t[0] = effect->pos.vx;
    g_MagicIceMatrix.t[1] = effect->pos.vy;
    g_MagicIceMatrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &g_MagicIceMatrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicIce, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// A flash in front of the scene where the ice appears. It always faces the screen.
void MagicDrawFlare(void) {
    MagicFreezeEffect* effect = CURRENT_EFFECT;
    DVECTOR screen;
    s32 depth;
    s32 flag;
    s32 x;
    s32 y;
    s32 frame = effect->frame;
    s32 scale;

    if (frame < FLARE_FRAMES) {
        g_MagicFlare.color = 0;
        scale = frame * 0x440 + 0x400;
    } else {
        frame -= FLARE_FRAMES;
        if (frame < FLARE_FRAMES) {
            g_MagicFlare.color = frame << 10;
            scale = FLARE_SCALE;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTransPers(&effect->pos, (s32*)&screen, &depth, &flag);
    ReadGeomOffset(&x, &y);
    g_MagicFlareMatrix.t[0] = (screen.vx - x) << 5;
    g_MagicFlareMatrix.t[1] = (screen.vy - y) << 5;
    g_MagicFlareMatrix.t[2] = ReadGeomScreen() << 5;
    g_MagicFlareMatrix.m[0][0] = g_MagicFlareMatrix.m[1][1] = g_MagicFlareMatrix.m[2][2] = scale;
    SetRotMatrix(&g_MagicFlareMatrix);
    SetTransMatrix(&g_MagicFlareMatrix);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicFlare, &g_CurrentDb->otFront[1], 0, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicDrawWave(void) {
    MATRIX* matrix = SCRATCH_MATRIX;
    MagicFreezeEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;

    if (frame < WAVE_FRAMES) {
        g_MagicWave.color = 0;
    } else {
        frame -= WAVE_FRAMES;
        if (frame < WAVE_FADE_FRAMES) {
            g_MagicWave.color = (frame << 12) / WAVE_FADE_FRAMES;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    g_MagicWaveMatrix.m[0][0] = g_MagicWaveMatrix.m[2][2] = effect->frame * 256 + 0x100;
    g_MagicWaveMatrix.m[1][1] = effect->frame * 0x700 / (WAVE_FRAMES + WAVE_FADE_FRAMES) + 0x100;
    g_MagicWaveMatrix.t[0] = effect->pos.vx;
    g_MagicWaveMatrix.t[1] = effect->pos.vy;
    g_MagicWaveMatrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &g_MagicWaveMatrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicWave, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Called for five frames, but only the first one starts a wave.
void MagicSpawnWaves(void) {
    MagicFreezeEffect* effect = CURRENT_EFFECT;
    MagicFreezeEffect* child;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame % 5 == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawWave)];
        child->pos.vx = g_MagicCenter.vx;
        child->pos.vy = 0;
        child->pos.vz = g_MagicCenter.vz;
    }
    if (++effect->frame >= 5) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicDrawSpikes(void) {
    MATRIX* matrix = SCRATCH_MATRIX;
    MagicFreezeEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;

    if (frame < APPEAR_FRAMES) {
        g_MagicSpikes.flags = MODEL_DEPTH_CUE;
        g_MagicSpikes.color = 0;
        g_MagicPillarMatrix.m[0][0] = g_MagicPillarMatrix.m[1][1] = g_MagicPillarMatrix.m[2][2] =
            effect->frame * 144 + 0x80;
    } else {
        frame -= APPEAR_FRAMES;
        if (frame < PILLAR_FRAMES) {
            g_MagicSpikes.flags = MODEL_DEPTH_CUE;
            g_MagicSpikes.color = 0;
            g_MagicPillarMatrix.m[0][0] = g_MagicPillarMatrix.m[1][1] = g_MagicPillarMatrix.m[2][2] = PILLAR_SCALE;
        } else {
            frame -= PILLAR_FRAMES;
            if (frame < FADE_FRAMES) {
                g_MagicSpikes.flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
                g_MagicPillarMatrix.m[0][0] = g_MagicPillarMatrix.m[1][1] = g_MagicPillarMatrix.m[2][2] = PILLAR_SCALE;
                g_MagicSpikes.color = (frame << 12) / FADE_FRAMES;
            } else {
                effect->startFrame = EFFECT_DONE;
                return;
            }
        }
    }
    g_MagicPillarMatrix.t[0] = effect->pos.vx;
    g_MagicPillarMatrix.t[1] = effect->pos.vy;
    g_MagicPillarMatrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &g_MagicPillarMatrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicSpikes, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicDrawRing(void) {
    MATRIX* matrix = SCRATCH_MATRIX;
    MagicFreezeEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;

    if (frame < RING_FRAMES) {
        g_MagicRing.color = 0;
    } else {
        frame -= RING_FRAMES;
        if (frame < RING_FADE_FRAMES) {
            g_MagicRing.color = (frame << 12) / RING_FADE_FRAMES;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    g_MagicRingMatrix.m[0][0] = g_MagicRingMatrix.m[2][2] = effect->scale;
    g_MagicRingMatrix.t[0] = effect->pos.vx;
    g_MagicRingMatrix.t[1] = effect->pos.vy;
    g_MagicRingMatrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &g_MagicRingMatrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicRing, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->scale += effect->growth;
        effect->growth = (effect->growth * 149) >> 8;
        effect->frame++;
    }
}

void MagicSpawnRings(void) {
    MagicFreezeEffect* effect = CURRENT_EFFECT;
    MagicFreezeEffect* child;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame % 3 == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRing)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = -(rand() % 2180 + 320);
        child->pos.vz = effect->pos.vz;
        child->scale = rand() % 768 + 0x400;
        child->growth = rand() % 256 + 0x300;
    }
    if (++effect->frame >= RINGS_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicDrawPuff(void) {
    MagicFreezeEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, effect->scale, 0);
    g_MagicPuff.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicPuff, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (effect->frame >= (u8)g_MagicPuffFrames.frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Some sink along the ice, others spread on the ground.
void MagicSpawnPuffs(void) {
    MagicFreezeEffect* effect = CURRENT_EFFECT;
    MagicFreezeEffect* child;
    s32 angle;
    s32 distance;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    for (i = 0; i < PUFFS_PER_FRAME; i++) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuff)];
        angle = rand() & 0xFFF;
        distance = rand() % 500 + 1000;
        child->pos.vx = effect->pos.vx + ((rsin(angle) * distance) >> 12);
        child->pos.vy = -(rand() % 2500 + 500);
        child->pos.vz = effect->pos.vz + ((rcos(angle) * distance) >> 12);
        child->velocity.vx = 0;
        child->velocity.vy = 50;
        child->velocity.vz = 0;
        child->scale = rand() % 10240 + 0x1000;
    }
    for (i = 0; i < PUFFS_PER_FRAME; i++) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuff)];
        angle = rand() & 0xFFF;
        distance = rand() % 500 + 1000;
        child->pos.vx = effect->pos.vx + ((rsin(angle) * distance) >> 12);
        child->pos.vy = 0;
        child->pos.vz = effect->pos.vz + ((rcos(angle) * distance) >> 12);
        child->velocity.vx = (rsin(angle) * 130) >> 12;
        child->velocity.vy = 0;
        child->velocity.vz = (rcos(angle) * 130) >> 12;
        child->scale = rand() % 10240 + 0x1000;
    }
    if (++effect->frame >= PUFFS_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicUpdateFreeze(void) {
    MagicFreezeEffect* effect = CURRENT_EFFECT;
    MagicFreezeEffect* child;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        BattleStartStageFade(0x400, DARK_FRAMES);
        g_BattleStageTint.color.r = 0;
        g_BattleStageTint.color.g = 0;
        g_BattleStageTint.color.b = 128;
    }
    if (effect->frame == FLAKES_FRAME) {
        BattleAkaoCommand(AKAO_PLAY_TWO_SOUNDS, BattlePositionToStereoPan(&g_MagicCenter), 0x1C4, 0x1C5);
        BattleEffectRegister(MagicSpawnFlakes);
    }
    if (effect->frame == ICE_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawIce)];
        child->pos.vx = g_MagicCenter.vx;
        child->pos.vy = -ICE_HEIGHT;
        child->pos.vz = g_MagicCenter.vz;
    }
    if (effect->frame == ICE_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlare)];
        child->pos.vx = g_MagicCenter.vx;
        child->pos.vy = -ICE_HEIGHT;
        child->pos.vz = g_MagicCenter.vz;
    }
    if (effect->frame == WAVES_FRAME) {
        BattleEffectRegister(MagicSpawnWaves);
    }
    if (effect->frame == PILLAR_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSpikes)];
        child->pos.vx = g_MagicCenter.vx;
        child->pos.vy = 0;
        child->pos.vz = g_MagicCenter.vz;
    }
    if (effect->frame == HIT_FRAME) {
        g_BattleEffectSlots[BattleEffectRegister(MagicSpawnRings)].pos = effect->pos;
    }
    if (effect->frame == PUFFS_FRAME) {
        g_BattleEffectSlots[BattleEffectRegister(MagicSpawnPuffs)].pos = effect->pos;
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(g_MagicTarget);
    }
    if (effect->frame == ATTACK_FRAMES) {
        BattleStartStageFade(0, DARK_FRAMES);
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicAttachTarget(s32 target, s32 caster) {
    MagicFreezeEffect* effect;

    g_MagicTarget = target;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateFreeze)];
    BattleGetPartPosition(target, FIRST_BONE(target), &g_MagicCenter);
    effect->pos = g_MagicCenter;
}
