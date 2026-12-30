//! PSYQ=3.3 CC1=2.6.3

#include "drain.h"

#define CAP_FLIGHT_FRAMES 20
#define SWIRLS_END 50 // the cap fades after it
#define CAP_FADE_STEP 6
#define BALLS_START 38
#define BALLS_END 44

#define BALL_GROW_FRAMES 30
#define BALL_ARRIVE_FRAME 40
#define BALL_FRAMES 60

#define GLINTS_START 87
#define HIT_FRAME 90
#define GLINTS_END 102
#define ATTACK_FRAMES 110

#ifndef DRAIN_SOUND
#define DRAIN_SOUND SFX_ETHER
#endif

extern SpriteRenderDesc g_MagicBall;
extern SpriteAnim g_MagicBallAnimation;

extern s16 g_MagicCapColor;
extern VECTOR g_MagicCapScale;
extern ModelRenderDesc g_MagicCap;

// A ball leaves the cap for the caster and scatters into glints.
void MagicDrawBall(void) {
    MagicDrainEffect* effect = CURRENT_EFFECT;
    MagicDrainEffect* child;
    SVECTOR pos;

    pos.vx = effect->pos.vx + ((rsin(effect->angle) * effect->radius) >> 12);
    pos.vy = effect->pos.vy + ((rcos(effect->angle) * effect->radius) >> 12);
    pos.vz = effect->pos.vz;
    BattleSetBillboardMatrix(&pos, (s16)(effect->scale * 5 / effect->target), 0);
    g_MagicBall.frameIndex = effect->frame % g_MagicBallAnimation.frameCount;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBall, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame < BALL_GROW_FRAMES) {
            effect->scale += 0xC0;
        }
        if (effect->frame >= BALL_GROW_FRAMES && effect->frame < BALL_ARRIVE_FRAME) {
            effect->pos.vx += effect->velocity.vx;
            effect->pos.vy += effect->velocity.vy;
            effect->pos.vz += effect->velocity.vz;
            effect->height += 0xCC;
            effect->radius = (rsin(effect->height) * 400) >> 12;
            effect->angle += 0x200;
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawImpactExact)];
            child->pos.vx = effect->pos.vx + rand() % 800 - 400;
            child->pos.vy = effect->pos.vy + rand() % 800 - 400;
            child->pos.vz = effect->pos.vz + rand() % 800 - 400;
        }
        if (effect->frame > BALL_ARRIVE_FRAME) {
            effect->scale -= 0x100;
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDrop)];
            child->pos.vx = effect->pos.vx + rand() % 600 - 300;
            child->pos.vy = effect->pos.vy + rand() % 600 - 300;
            child->pos.vz = effect->pos.vz + rand() % 600 - 300;
            child->angle = rand() & 1;
        }
        effect->frame++;
        if (effect->frame == BALL_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The spinning shallow cone/cap. It flies to the target, draws in the light and releases three balls.
void MagicDrawCap(void) {
    MATRIX world;
    MATRIX view;
    ModelRenderDesc desc = g_MagicCap;
    SVECTOR rotation;
    MagicDrainEffect* effect = CURRENT_EFFECT;
    MagicDrainEffect* child;
    s16 i;

    rotation.vx = rotation.vz = 0;
    rotation.vy = effect->frame << 7;
    RotMatrixYXZ(&rotation, &world);
    ScaleMatrix(&world, &g_MagicCapScale);
    world.t[0] = effect->pos.vx;
    world.t[1] = effect->pos.vy;
    world.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    desc.color = g_MagicCapColor;
    desc.clut = effect->frame % 5 * 0xC0;
    g_MagicPrimBuffer = BattleModelAddPrims(&desc, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame < CAP_FLIGHT_FRAMES) {
            effect->pos.vx += effect->velocity.vx;
            effect->pos.vy += effect->velocity.vy;
            effect->pos.vz += effect->velocity.vz;
            g_MagicCapColor += CAP_FADE_STEP;
        }
        if (effect->frame >= CAP_FLIGHT_FRAMES && effect->frame < SWIRLS_END) {
            for (i = 0; i < 1; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSwirl)];
                child->pos.vx = effect->pos.vx;
                child->pos.vy = effect->pos.vy;
                child->pos.vz = effect->pos.vz;
                child->angle = rand() & 0xFFF;
                child->radius = 1000;
                child->height = 1000;
            }
        }
        if (effect->frame >= BALLS_START && effect->frame < BALLS_END && effect->frame % 2 == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBall)];
            child->pos.vx = effect->pos.vx;
            child->pos.vy = effect->pos.vy - 500;
            child->pos.vz = effect->pos.vz;
            child->velocity.vx = -effect->velocity.vx << 1;
            child->velocity.vy = -effect->velocity.vy << 1;
            child->velocity.vz = -effect->velocity.vz << 1;
            child->scale = 0x100;
            child->radius = child->height = 0;
            child->target = (effect->frame - BALLS_START) / 2 + 5;
        }
        if (effect->frame > SWIRLS_END) {
            g_MagicCapColor -= CAP_FADE_STEP;
            if (g_MagicCapColor == 0) {
                effect->startFrame = EFFECT_DONE;
            }
        }
        effect->frame++;
    }
}

// Send the cap to the target, then light up the caster and hit the target.
void MagicUpdateDrain(void) {
    MagicDrainEffect* effect = CURRENT_EFFECT;
    MagicDrainEffect* child;
    s32 y;
    s16 i;

    if (!g_BattlePaused) {
        if (effect->frame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCap)];
            child->pos.vx = effect->pos.vx;
            child->pos.vy = effect->pos.vy - 400;
            child->pos.vz = effect->pos.vz;
            child->velocity.vx = (effect->velocity.vx - child->pos.vx) / CAP_FLIGHT_FRAMES;
            y = child->pos.vy + 800;
            child->velocity.vy = (effect->velocity.vy - y) / CAP_FLIGHT_FRAMES;
            child->velocity.vz = (effect->velocity.vz - child->pos.vz) / CAP_FLIGHT_FRAMES;
        }
        if (effect->frame == HIT_FRAME) {
            BattleQueueTargetImpact(effect->target);
            BattlePlaySoundAtActor(DRAIN_SOUND, effect->caster, AKAO_PAN_CENTER);
        }
        if (effect->frame >= GLINTS_START && effect->frame < GLINTS_END) {
            for (i = 0; i < 4; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawImpact)];
                BattleGetPartPosition(effect->caster, rand() % g_BattleModels[effect->caster].numBones, &child->pos);
                child->pos.vx += rand() % 600 - 300;
                child->pos.vy += rand() % 600 - 300;
                child->pos.vz += rand() % 600 - 300;
            }
        }
        effect->frame++;
        if (effect->frame == ATTACK_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicAttachTarget(s32 target, s32 caster) {
    MagicDrainEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateDrain)];

    BattleGetPartPosition(caster, FIRST_BONE(caster), &effect->pos);
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->velocity);
    effect->target = target;
    effect->caster = caster;
}

void MagicStart(s32 targetMask, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targetMask, caster, 4, MagicAttachTarget);
    BattlePlaySoundAtActor(0x7E, caster, AKAO_PAN_CENTER);
}
