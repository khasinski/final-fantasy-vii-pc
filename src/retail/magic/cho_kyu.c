//! PSYQ=3.3 CC1=2.6.3
#include "cho_kyu.h"
#include "hit_draw.h"

#define FIRE_FRAME 20
#define HIT_FRAME 40
#define BRIGHTEN_FRAME 54
#define ATTACK_FRAMES 70

#define SHOT_FRAMES 20
#define SHOT_FADE_FRAME 13
#define SPARK_FRAMES 10

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of a spark: its place seen from the ball, in the axes of g_MagicBurstBasis
    s16 pad14;
    s16 kind; // of debris: the picture, of a shard: the model
    s16 pad18[3];
    s16 caster;
} HOST_SLOT MagicShotEffect;

extern MagicShotEffect g_BattleEffectSlots[];
extern MagicShotEffect g_BattleDetachedSlots[];

// The shot flies to the targets. It throws up debris while it is above the ground.
void MagicDrawShot(void) {
    MATRIX matrix;
    MATRIX view;
    SVECTOR offset;
    s32 flag;
    MagicShotEffect* effect = CURRENT_EFFECT;
    MagicShotEffect* child;

    RotMatrixYXZ(&g_MagicShotRotation, &matrix);
    MulMatrix0(&g_MagicBurstBasis, &matrix, &matrix);
    ScaleMatrix(&matrix, &g_MagicShotScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicShot.color = g_MagicShotLevel << 4;
    g_MagicShot.model = g_MagicShotModel1;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicShot, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicShot.model = g_MagicShotModel2;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicShot, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicShot.model = g_MagicShotModel3;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicShot, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    BattleSetBillboardMatrix(&effect->pos, 0x4000, 0);
    g_MagicShotGlow.color.r = g_MagicShotGlow.color.g = g_MagicShotGlow.color.b = g_MagicShotLevel * 20;
    g_MagicShotGlow.frameIndex = effect->frame % 2;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicShotGlow, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        g_MagicBurstBasis.t[0] = effect->pos.vx;
        g_MagicBurstBasis.t[1] = effect->pos.vy;
        g_MagicBurstBasis.t[2] = effect->pos.vz;
        SetRotMatrix(&g_MagicBurstBasis);
        SetTransMatrix(&g_MagicBurstBasis);
        g_MagicShotAngle = rand() % 4096;
        offset.vx = rcos(g_MagicShotAngle) * 1200 >> 12;
        offset.vy = rsin(g_MagicShotAngle) * 1200 >> 12;
        offset.vz = 0;
        RotTransSV(&offset, &offset, &flag);
        BattleSpawnKeyframeEffectAt(&offset, 0x44, 0);
        if (!(effect->frame & 1)) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawHalo)];
            child->pos.vx = effect->pos.vx;
            child->pos.vy = effect->pos.vy;
            child->pos.vz = effect->pos.vz;
        }
        if (effect->pos.vy < 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDebris)];
            child->pos.vx = effect->pos.vx;
            child->pos.vz = effect->pos.vz;
            child->pos.vy = 0;
            g_MagicShotAngle = rand() % 4096;
            child->velocity.vx = rcos(g_MagicShotAngle) * 120 >> 12;
            child->velocity.vz = rsin(g_MagicShotAngle) * 120 >> 12;
            child->velocity.vy = -rand() % 300 - 50;
            child->kind = rand() % 7;
            if (effect->frame % 3 == 0) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawShard)];
                child->pos.vx = effect->pos.vx + rand() % 4000 - 2000;
                child->pos.vz = effect->pos.vz + rand() % 4000 - 2000;
                child->pos.vy = 0;
                child->kind = rand() % 4;
            }
        }
        if (effect->frame >= SHOT_FADE_FRAME) {
            g_MagicShotLevel--;
        }
        if (++effect->frame == SHOT_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Closes in on the ball while the energy gathers.
void MagicDrawSpark(void) {
    SVECTOR pos;
    s32 flag;
    MagicShotEffect* effect = CURRENT_EFFECT;

    g_MagicBurstBasis.t[0] = effect->pos.vx;
    g_MagicBurstBasis.t[1] = effect->pos.vy;
    g_MagicBurstBasis.t[2] = effect->pos.vz;
    SetRotMatrix(&g_MagicBurstBasis);
    SetTransMatrix(&g_MagicBurstBasis);
    RotTransSV(&effect->velocity, &pos, &flag);
    BattleSetBillboardMatrix(&pos, 0x2000, 0);
    g_MagicSpark.frameIndex = effect->frame % 2;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSpark, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->velocity.vx += -effect->velocity.vx / 4;
        effect->velocity.vy += -effect->velocity.vy / 4;
        effect->velocity.vz -= 200;
        if (++effect->frame == SPARK_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Gathers the energy, fires, and hits the targets. The camera shakes from the shot until the end.
void MagicUpdateHado(void) {
    MagicShotEffect* effect = CURRENT_EFFECT;
    MagicShotEffect* child;
    SVECTOR offset;
    SVECTOR rotation;
    MATRIX matrix;
    s32 flag;
    s16 angle;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBall)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPulse)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        BattlePlaySoundAtActor(0x18B, effect->caster, AKAO_PAN_CENTER);
    }
    if (effect->frame < 16) {
        for (i = 0; i < 4; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSpark)];
            child->pos.vx = effect->pos.vx;
            child->pos.vy = effect->pos.vy;
            child->pos.vz = effect->pos.vz;
            angle = rand() % 4096;
            child->velocity.vx = rcos(angle) * 2000 >> 12;
            child->velocity.vy = rsin(angle) * 2000 >> 12;
            child->velocity.vz = 2000;
        }
    }
    if (effect->frame == FIRE_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPlume)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawShot)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        child->velocity.vx = effect->velocity.vx;
        child->velocity.vy = effect->velocity.vy;
        child->velocity.vz = effect->velocity.vz;
        BattlePlaySoundAtActor(0x176, effect->caster, AKAO_PAN_CENTER);
    }
    if (effect->frame == FIRE_FRAME) {
        BattleEffectRegister(MagicDrawFlare);
    }
    if (effect->frame == BRIGHTEN_FRAME) {
        BattleStartStageFade(0, 16);
    }
    if (effect->frame >= HIT_FRAME - 3 && effect->frame < HIT_FRAME + 4) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawDrift)];
                BattleGetPartPosition(i, FIRST_BONE(i), &child->pos);
                offset.vy = 100;
                offset.vx = offset.vz = 0;
                rotation.vx = rand() % 4096;
                rotation.vz = rand() % 4096;
                rotation.vy = 0;
                RotMatrixYXZ(&rotation, &matrix);
                matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                SetRotMatrix(&matrix);
                SetTransMatrix(&matrix);
                RotTransSV(&offset, &child->velocity, &flag);
            }
        }
    }
    if (effect->frame == HIT_FRAME) {
        HIT_TARGETS();
        BattlePlaySoundAtActor(SFX_BLAST, -1, AKAO_PAN_CENTER);
    }
    if (effect->frame >= FIRE_FRAME + 1) {
        g_BattleCameraTarget.vy += 16 - effect->frame % 2 * 32;
    }
    if (++effect->frame == ATTACK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}
