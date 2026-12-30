//! PSYQ=3.3 CC1=2.6.3
#include "tsurara.h"

extern VECTOR g_MagicIcicleScale;
extern ModelRenderDesc g_MagicIcicle;
extern s32* g_MagicIcicleModels[3];
extern MATRIX g_MagicBurstMatrix;
ModelRenderDesc g_MagicBurst;

#define TSURARA_FRAMES 45
#define ICICLE_COUNT 5
#define ICICLE_FRAMES 25
#define BURST_FRAMES 15

// An icicle that drops, stops in the ground and keels over.
void MagicDrawIcicle(void) {
    MagicTsuraraEffect* effect = CURRENT_EFFECT;
    MATRIX matrix;
    MATRIX view; // unused: the view replaces the matrix in place
    SVECTOR rotation;

    rotation.vx = effect->pitch;
    rotation.vy = effect->yaw;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    ScaleMatrix(&matrix, &g_MagicIcicleScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    g_MagicIcicle.model = g_MagicIcicleModels[effect->picture];
    g_MagicIcicle.color = effect->frame <= ICICLE_FRAMES - 9 ? 0x80 : (ICICLE_FRAMES - effect->frame) << 4;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicIcicle, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->pos.vy < 100) {
            effect->velocity.vy += 50;
            effect->pos.vy += effect->velocity.vy;
        } else {
            effect->pitch += 64;
        }
        if (++effect->frame == ICICLE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The burst on the ground spreads and fades.
void MagicDrawBurst(void) {
    MagicTsuraraEffect* effect = CURRENT_EFFECT;
    MATRIX matrix;

    g_MagicBurstMatrix.m[0][0] = g_MagicBurstMatrix.m[1][1] = g_MagicBurstMatrix.m[2][2] = effect->frame * 2000;
    g_MagicBurstMatrix.t[0] = effect->pos.vx;
    g_MagicBurstMatrix.t[1] = effect->pos.vy;
    g_MagicBurstMatrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &g_MagicBurstMatrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    g_MagicBurst.color = effect->frame * (0x1000 / BURST_FRAMES);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBurst, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == BURST_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A ring of icicles falls around the target; in its middle a burst spreads, and mist and snowflakes fly up.
void MagicUpdateTsurara(void) {
    MagicTsuraraEffect* effect = CURRENT_EFFECT;
    MagicTsuraraEffect* child;
    MATRIX unused[2]; // the original reserves this space
    s16 angle;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        angle = rand() % 4096;
        for (i = 0; i < ICICLE_COUNT; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawIcicle)];
            child->pos.vx = effect->velocity.vx + ((rcos(angle) * 500) >> 12);
            child->pos.vz = effect->velocity.vz + ((rsin(angle) * 500) >> 12);
            child->pos.vy = -3000 - rand() % 2000;
            child->velocity.vy = 100;
            child->yaw = angle;
            child->pitch = 0;
            child->picture = rand() % 3;
            angle += rand() % 200 + 720;
        }
    }
    if (effect->frame == 10) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)];
        child->pos.vx = effect->velocity.vx;
        child->pos.vz = effect->velocity.vz;
        child->pos.vy = 0;
    }
    if (effect->frame >= 10 && effect->frame < 14) {
        for (i = 0; i < 2; i++) {
            angle = rand() % 4096;
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDrift)];
            child->velocity.vx = (rcos(angle) * 100) >> 12;
            child->velocity.vz = (rsin(angle) * 100) >> 12;
            child->velocity.vy = -rand() % 100;
            child->pos.vx = effect->velocity.vx + child->velocity.vx * 4;
            child->pos.vz = effect->velocity.vz + child->velocity.vz * 4;
            child->pos.vy = 0;
        }
        for (i = 0; i < 2; i++) {
            angle = rand() % 4096;
            child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawFlake)];
            child->velocity.vx = (rcos(angle) * 100) >> 12;
            child->velocity.vz = (rsin(angle) * 100) >> 12;
            child->velocity.vy = -300 - rand() % 200;
            child->pos.vx = effect->velocity.vx + child->velocity.vx * 4;
            child->pos.vz = effect->velocity.vz + child->velocity.vz * 4;
            child->pos.vy = 0;
            child->picture = i;
        }
    }
    if (effect->frame == 30) {
        BattleQueueTargetImpact(effect->target);
    }
    if (++effect->frame == TSURARA_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicSpawnTsurara(s32 target, s32 caster) {
    MagicTsuraraEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateTsurara)];

    BattleGetPartPosition(caster, FIRST_BONE(caster), &effect->pos); // nothing reads it
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->velocity);
    effect->target = target;
}

void MagicStart(s32 targets, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 4, MagicSpawnTsurara);
    BattlePlaySoundAtActor(0x16E, caster, AKAO_PAN_CENTER);
    g_BattleStageTint.color.r = g_BattleStageTint.color.g = 0;
    g_BattleStageTint.color.b = 0x40;
    BattleStartStageFade(0x1000, 10);
}
