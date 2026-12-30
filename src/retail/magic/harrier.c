//! PSYQ=3.3 CC1=2.6.3
#include "mgbeam.h"

#define STREAM_COUNT 3
#define SHOOT_FRAMES 15 // also the frame of the impact
#define BURST_START 5
#define SMOKE_START 16
#define SMOKE_END 19
#define ATTACK_FRAMES 40

SpriteRenderDesc g_MagicBurst;
SpriteAnim* g_MagicBurstFrames[3];
extern s16 g_MagicBurstScales[3];
extern VECTOR g_MagicShotScale;
ModelRenderDesc g_MagicShot;
extern SVECTOR g_MagicShotRotation;
extern s32 g_MagicShotCore[];
extern s32 g_MagicShotGlow[];

s16 g_MagicBurstAngle;

// The bursts at the target: kinds 1 and 2 while the shots hit, then kind 0, which drifts away.
void MagicDrawBurst(void) {
    MagicBeamEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, g_MagicBurstScales[effect->kind], 0);
    g_MagicBurst.frames = g_MagicBurstFrames[effect->kind];
    g_MagicBurst.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBurst, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->kind == 0) {
            effect->pos.vx += effect->velocity.vx;
            effect->pos.vy += effect->velocity.vy;
            effect->pos.vz += effect->velocity.vz;
        }
        if (++effect->frame >= g_MagicBurstFrames[effect->kind]->frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawShot(void) {
    MATRIX matrix;
    MATRIX view; // unused: the view replaces the matrix in place
    MagicBeamEffect* effect = CURRENT_EFFECT;

    RotMatrix(&g_MagicShotRotation, &matrix);
    MulMatrix0(&g_MagicHeading, &matrix, &matrix);
    ScaleMatrix(&matrix, &g_MagicShotScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    g_MagicShot.model = g_MagicShotCore;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicShot, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicShot.model = g_MagicShotGlow;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicShot, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (++effect->frame == FLIGHT_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Three spinning streams of shots fly to the target, which bursts into sparks and smoke.
void MagicUpdatePath(void) {
    MagicBeamEffect* effect = CURRENT_EFFECT;
    MagicBeamEffect* child;
    SVECTOR rotation; // unused, like `matrix`: left over, MagicUpdatePath in seed.c turns its seeds by them
    SVECTOR offset;
    SVECTOR velocity;
    SVECTOR muzzle;
    MATRIX matrix;
    s32 flag;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        muzzle.vx = 0;
        muzzle.vy = 0;
        muzzle.vz = 200;
        g_MagicHeading.t[0] = effect->pos.vx;
        g_MagicHeading.t[1] = effect->pos.vy;
        g_MagicHeading.t[2] = effect->pos.vz;
        SetRotMatrix(&g_MagicHeading);
        SetTransMatrix(&g_MagicHeading);
        RotTransSV(&muzzle, &effect->pos, &flag);
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawMuzzle)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
    }
    if (effect->frame < SHOOT_FRAMES) {
        g_MagicHeading.t[0] = effect->pos.vx;
        g_MagicHeading.t[1] = effect->pos.vy;
        g_MagicHeading.t[2] = effect->pos.vz;
        SetRotMatrix(&g_MagicHeading);
        SetTransMatrix(&g_MagicHeading);
        velocity.vx = (effect->velocity.vx - effect->pos.vx) / FLIGHT_FRAMES;
        velocity.vy = (effect->velocity.vy - effect->pos.vy) / FLIGHT_FRAMES;
        velocity.vz = (effect->velocity.vz - effect->pos.vz) / FLIGHT_FRAMES;
        for (i = 0; i < STREAM_COUNT; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawShot)];
            offset.vx = rcos((effect->frame << 9) + i * (0x1000 / STREAM_COUNT)) >> 5;
            offset.vy = rsin((effect->frame << 9) + i * (0x1000 / STREAM_COUNT)) >> 5;
            offset.vz = rand() % 100 - 50;
            RotTransSV(&offset, &child->pos, &flag);
            child->velocity.vx = velocity.vx;
            child->velocity.vy = velocity.vy;
            child->velocity.vz = velocity.vz;
        }
    }
    if (effect->frame >= BURST_START && effect->frame < SHOOT_FRAMES) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)];
        // Original bug: g_BattleHitActor instead of the target, wrong if several units are hit
        BattleGetPartPosition(effect->target, FIRST_BONE(g_BattleHitActor), &child->pos);
        child->pos.vx += rand() % 800 - 400;
        child->pos.vy += rand() % 800 - 400;
        child->pos.vz += rand() % 800 - 400;
        child->kind = 1;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)];
        BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
        child->pos.vx += rand() % 800 - 400;
        child->pos.vy += rand() % 800 - 400;
        child->pos.vz += rand() % 800 - 400;
        child->kind = 2;
    }
    if (effect->frame >= SMOKE_START && effect->frame < SMOKE_END) {
        for (i = 0; i < 2; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)];
            BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
            child->pos.vx += rand() % 800 - 400;
            child->pos.vy += rand() % 800 - 400;
            child->pos.vz += rand() % 800 - 400;
            g_MagicBurstAngle = rand() % 4096;
            child->velocity.vx = rcos(g_MagicBurstAngle) * 50 >> 12;
            child->velocity.vz = rsin(g_MagicBurstAngle) * 50 >> 12;
            child->velocity.vy = -rand() % 100;
            child->kind = 0;
        }
    }
    if (effect->frame == SHOOT_FRAMES) {
        BattleQueueTargetImpact(effect->target);
    }
    if (++effect->frame == ATTACK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

#include "mgbeam_attach.c"

void MagicStart(s32 targets, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 4, MagicAttachTarget);
    BattlePlaySoundAtActor(0x65, caster, AKAO_PAN_CENTER);
}
