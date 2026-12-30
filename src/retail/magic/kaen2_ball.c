//! PSYQ=3.3 CC1=2.6.3
#include "kaen2.h"

#define BALLS_END 12 // a ball every fourth frame until then
#define RUBBLE_FRAME 14
#define HIT_FRAME 15
#define FLAMES_END 19
#define ATTACK_FRAMES 40

void MagicDrawBall(void) {
    MagicFlameEffect* effect = CURRENT_EFFECT;
    MagicFlameEffect* blast;
    MATRIX facing;
    MATRIX matrix;
    MATRIX view;
    SVECTOR offset; // unused: left over, MagicDrawBeam in tail_beam.c gets `direction` from it

    BattleMatrixFromDirection(&effect->velocity, &facing);
    RotMatrixYXZ(&g_MagicBallRotation, &matrix);
    MulMatrix0(&facing, &matrix, &matrix);
    ScaleMatrix(&matrix, &g_MagicBallScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicBall.model = g_MagicBallModels[effect->frame % BALL_FRAMES];
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBall, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    BattleSetBillboardMatrix(&effect->pos, 0x1000, 0);
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicGlow, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (++effect->frame == BALL_FRAMES) {
            blast = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawBlast)];
            blast->pos.vx = effect->pos.vx + rand() % 800 - 400;
            blast->pos.vy = effect->pos.vy + rand() % 800 - 400;
            blast->pos.vz = effect->pos.vz + rand() % 800 - 400;
            blast->picture = BLAST_HIT;
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Three balls, then blasts and rubble around the target.
void MagicUpdateFlames(void) {
    MagicFlameEffect* effect = CURRENT_EFFECT;
    MagicFlameEffect* child;
    SVECTOR speed;
    SVECTOR rotation;
    MATRIX matrix;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame < BALLS_END && effect->frame % 4 == 0) {
        child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawBlast)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        child->picture = BLAST_MOUTH;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBall)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        child->velocity.vx = (effect->velocity.vx - effect->pos.vx) / BALL_FRAMES;
        child->velocity.vy = (effect->velocity.vy - effect->pos.vy) / BALL_FRAMES;
        child->velocity.vz = (effect->velocity.vz - effect->pos.vz) / BALL_FRAMES;
        BattlePlaySoundAtActor(0x163, effect->caster, 0);
    }
    if (effect->frame == RUBBLE_FRAME) {
        for (i = 0; i < 8; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDebris)];
            child->pos.vx = effect->velocity.vx + rand() % 400 - 200;
            child->pos.vz = effect->velocity.vz + rand() % 400 - 200;
            child->pos.vy = 0;
            MagicRandomOffset(-250, 100, &child->velocity);
            child->picture = rand() % RUBBLE_KINDS;
        }
        BattlePlaySoundAtActor(SFX_EXPLOSION, effect->target, 0);
    }
    if (effect->frame >= BALLS_END && effect->frame < FLAMES_END) {
        for (i = 0; i < 2; i++) {
            child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawBlast)];
            child->pos.vx = effect->velocity.vx + rand() % 1200 - 600;
            child->pos.vy = effect->velocity.vy + rand() % 1200 - 600;
            child->pos.vz = effect->velocity.vz + rand() % 1200 - 600;
            rotation.vx = rand() % 1200 - 600;
            rotation.vy = 0;
            rotation.vz = rand() % 1200 - 600;
            speed.vx = 0;
            speed.vy = -160;
            speed.vz = 0;
            RotMatrixYXZ(&rotation, &matrix);
            ApplyMatrixSV(&matrix, &speed, &child->velocity);
            child->picture = BLAST_FLAME;
        }
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(effect->target);
    }
    if (++effect->frame == ATTACK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicAttachTarget(s32 target, s32 caster) {
    MagicFlameEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateFlames)];

    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_MOUTH], &effect->pos);
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->velocity);
    effect->target = target;
    effect->caster = caster;
}
