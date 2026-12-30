//! PSYQ=3.3 CC1=2.6.3
#include "hari1000.h"
#include "targets.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the attack: where the target is
    s16 scale;
    s16 depth;
    s16 yaw;     // of a needle
    s16 angle;   // or the pitch of a needle
    s16 picture; // or the target of the attack
    s16 pad1E;
} HOST_SLOT MagicNeedleEffect;

extern MagicNeedleEffect g_BattleEffectSlots[];

#define NEEDLE_COUNT 30
#define FLIGHT_FRAMES 8
#define NEEDLE_FRAMES 26
#define PUFF_START 9
#define PUFF_END 12
#define ATTACK_FRAMES 40
#define NEEDLE_FADE 18 // the frame in which a needle begins to fade

void MagicDrawPuff(void) {
    MagicNeedleEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, effect->scale, effect->depth);
    g_MagicPuff.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicPuff, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame >= g_MagicPuffFrameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Like a billboard, but turned about the axis of the view.
void MagicSetTurnedMatrix(SVECTOR* pos, s16 scale, s16 angle) {
    MATRIX turn;
    MATRIX matrix = {0};
    VECTOR direction; // computed by VectorNormal below, then unused
    s32 flag;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(pos, (VECTOR*)matrix.t, &flag);
    VectorNormal((VECTOR*)matrix.t, &direction);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = scale;
    g_MagicTurn.vz = angle;
    RotMatrixYXZ(&g_MagicTurn, &turn);
    MulMatrix(&matrix, &turn);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
}

// A piece of debris that tumbles and falls. The attack starts none.
void MagicDrawDebris(void) {
    MagicNeedleEffect* effect = CURRENT_EFFECT;

    MagicSetTurnedMatrix(&effect->pos, effect->scale, effect->angle);
    g_MagicDebris.frameIndex = effect->picture;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicDebris, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->angle += 0x80;
        effect->velocity.vy += 32;
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (++effect->frame >= g_MagicDebrisFrameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Flies to the target, bounces off it, tumbles and fades.
void MagicDrawNeedle(void) {
    MATRIX matrix;
    MATRIX view;
    ModelRenderDesc desc = {g_MagicNeedleModel, 0, 0, 0x80, BLEND_ADD, 0};
    SVECTOR rotation;
    MagicNeedleEffect* effect = CURRENT_EFFECT;
    s16 angle;
    s16 speed;

    rotation.vx = effect->angle;
    rotation.vy = effect->yaw;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    ScaleMatrix(&matrix, &g_MagicNeedleScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    if (effect->frame >= NEEDLE_FADE) {
        desc.color = (NEEDLE_FRAMES - effect->frame) << 4;
        desc.flags = MODEL_SEMI_TRANS;
    }
    g_MagicPrimBuffer = BattleModelAddPrims(&desc, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame == FLIGHT_FRAMES) {
            // Original bug: MagicRandomOffset overwrites this velocity.
            angle = rand() & 0xFFF;
            speed = rand() % 16;
            effect->velocity.vx = (rcos(angle) * speed) >> 8;
            effect->velocity.vz = (rsin(angle) * speed) >> 8;
            MagicRandomOffset(-0x100, 50, &effect->velocity);
            effect->angle = rand() % 0x1000;
            effect->yaw = rand() % 0x1000;
        }
        if (effect->frame > FLIGHT_FRAMES) {
            effect->angle += 0x80;
            effect->velocity.vy += 32;
        }
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (++effect->frame == NEEDLE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Thirty needles leave the caster at once, in a swarm that is long in the middle and thin at its edge.
void MagicUpdatePath(void) {
    MagicNeedleEffect* effect = CURRENT_EFFECT;
    MagicNeedleEffect* child;
    SVECTOR rotation;
    SVECTOR offset;
    SVECTOR step;
    MATRIX matrix;
    s32 flag;
    s16 angle;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        rotation.vy = ratan2(effect->velocity.vx - effect->pos.vx, effect->velocity.vz - effect->pos.vz);
        rotation.vx = rotation.vz = 0;
        RotMatrixYXZ(&rotation, &matrix);
        matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        step.vx = (effect->velocity.vx - effect->pos.vx) / FLIGHT_FRAMES;
        step.vy = (effect->velocity.vy - effect->pos.vy) / FLIGHT_FRAMES;
        step.vz = (effect->velocity.vz - effect->pos.vz) / FLIGHT_FRAMES;
        for (i = 0; i < NEEDLE_COUNT; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawNeedle)];
            angle = rand() & 0xFFF;
            offset.vx = (rcos(angle) * i / NEEDLE_COUNT * 320) >> 12;
            offset.vy = (rsin(angle) * i / NEEDLE_COUNT * 320) >> 12;
            offset.vz = rand() % (rcos(i * 0x400 / NEEDLE_COUNT) / 6);
            offset.vz = (rand() & 1) ? offset.vz : -offset.vz;
            RotTransSV(&offset, &offset, &flag);
            child->pos.vx = effect->pos.vx + offset.vx;
            child->pos.vy = effect->pos.vy + offset.vy;
            child->pos.vz = effect->pos.vz + offset.vz;
            child->velocity.vx = step.vx;
            child->velocity.vy = step.vy;
            child->velocity.vz = step.vz;
            child->yaw = rotation.vy;
            child->angle = -0x400;
        }
    }
    if (effect->frame == FLIGHT_FRAMES) {
        BattleQueueTargetImpact(effect->picture);
    }
    if (effect->frame >= PUFF_START && effect->frame < PUFF_END) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuff)];
        // Original bug: g_BattleHitActor instead of the target, wrong if several units are hit
        BattleGetPartPosition(effect->picture, FIRST_BONE(g_BattleHitActor), &child->pos);
        child->pos.vx += rand() % 1000 - 500;
        child->pos.vy += rand() % 1000 - 500;
        child->pos.vz += rand() % 1000 - 500;
        child->scale = 0x3000;
        child->depth = -g_BattleModels[g_BattleHitActor].collisionRadius;
    }
    if (++effect->frame == ATTACK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicSpawnPath(s32 target, s32 caster) {
    MagicNeedleEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdatePath)];

    BattleGetPartPosition(caster, FIRST_BONE(caster), &effect->pos);
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->velocity);
    effect->picture = target;
}

void MagicStart(s32 targets, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicDebrisTexture, 0, 0, 0);
    BattleSetLoadTimToVram(g_MagicNeedleTexture, 0, 0, 0);
    BattleSetLoadTimToVram(g_MagicPuffTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 4, MagicSpawnPath);
    BattlePlaySoundAtActor(0x63, caster, AKAO_PAN_CENTER);
}
