//! PSYQ=3.3 CC1=2.6.3
#include "tail.h"
#include "play_sound.h"

// How far from the target the three funnels stand
#ifdef RETAIL_JP
#define FUNNEL_DISTANCE 600
#else
#define FUNNEL_DISTANCE radius
#endif

#ifndef RETAIL_JP
extern SVECTOR g_MagicFunnelAngles;
#endif

// From the middle of the targets. The sweep covers twice as much, but the last beam is a step short of its end.
#define SWEEP_START 0x1000

#include "thunder2_spike.c"

// The beam from the caster to the point it sweeps.
void MagicDrawBeam(void) {
    MATRIX direction;
    MATRIX world;
    MATRIX view;
    SVECTOR offset;
    s16 distance;
    MagicTailEffect* effect = CURRENT_EFFECT;

    RotMatrixYXZ(&g_MagicBeamAngles, &world);
    offset.vx = effect->velocity.vx - g_MagicOrigin.vx;
    offset.vy = effect->velocity.vy - g_MagicOrigin.vy;
    offset.vz = effect->velocity.vz - g_MagicOrigin.vz;
    distance = SquareRoot0(offset.vx * offset.vx + offset.vy * offset.vy + offset.vz * offset.vz);
    BattleMatrixFromDirection(&offset, &direction);
    MulMatrix0(&direction, &world, &world);
    g_MagicBeamScale.vy = (distance << 12) / BEAM_LENGTH;
    ScaleMatrix(&world, &g_MagicBeamScale);
    world.t[0] = g_MagicOrigin.vx;
    world.t[1] = g_MagicOrigin.vy;
    world.t[2] = g_MagicOrigin.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicBeam.color = effect->frame * 0x1000 / BEAM_FRAMES;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBeam, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame == BEAM_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// An upright funnel on the ground that widens and fades.
void MagicDrawFunnel(void) {
#ifdef RETAIL_JP
    SVECTOR angles;
#endif
    MATRIX view;
    MATRIX world;
    MagicTailEffect* effect = CURRENT_EFFECT;

#ifdef RETAIL_JP
    angles.vx = 0;
    angles.vy = effect->frame << 6;
    angles.vz = 0;
    RotMatrixYXZ(&angles, &world);
    g_MagicFunnelScale.vx = g_MagicFunnelScale.vz = (effect->frame << 8) + 0x3000;
    g_MagicFunnelScale.vy = (effect->frame << 8) + 0x2000;
#else
    RotMatrixYXZ(&g_MagicFunnelAngles, &world);
    g_MagicFunnelScale.vx = g_MagicFunnelScale.vz = ((rsin(effect->frame * 34) * 0x2000) >> 12) + 0x2000;
#endif
    ScaleMatrix(&world, &g_MagicFunnelScale);
    world.t[0] = effect->pos.vx;
    world.t[1] = effect->pos.vy;
    world.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
#ifdef RETAIL_JP
    g_MagicFunnel.color = 0x80 - effect->frame * 4;
#else
    g_MagicFunnel.color = (rcos(effect->frame * 34) * 0x80) >> 12;
#endif
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicFunnel, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame == FUNNEL_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Spikes, funnels, dust and explosions where the beam has met a target.
void MagicUpdateHit(void) {
    MATRIX rotation;
    SVECTOR angles;
    SVECTOR velocity;
#ifdef RETAIL_JP
    s32 flag;
#endif
    MagicTailEffect* child;
    s16 angle;
#ifndef RETAIL_JP
    s16 radius;
#endif
    s16 i;
    MagicTailEffect* effect = CURRENT_EFFECT;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        for (i = 0; i < SPIKE_COUNT; i++) {
            child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawSpike)];
            child->pos.vx = effect->velocity.vx;
            child->pos.vy = 0;
            child->pos.vz = effect->velocity.vz;
            child->roll = angle = -rand() % 0x400;
            velocity.vx = (rcos(angle) * 160) >> 12;
            velocity.vy = (rsin(angle) * 160) >> 12;
            velocity.vz = 0;
            angles.vx = angles.vz = 0;
            child->type = angles.vy = i * 0x1000 / 16;
            RotMatrixYXZ(&angles, &rotation);
#ifdef RETAIL_JP
            rotation.t[0] = rotation.t[1] = rotation.t[2] = 0;
            SetRotMatrix(&rotation);
            SetTransMatrix(&rotation);
            RotTransSV(&velocity, &child->velocity, &flag);
#else
            ApplyMatrixSV(&rotation, &velocity, &child->velocity);
#endif
        }
    }
    if (effect->frame < 12 && !(effect->frame % 4)) {
        i = effect->frame >> 2;
#ifndef RETAIL_JP
        radius = g_BattleModels[effect->target].collisionRadius;
#endif
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFunnel)];
        child->pos.vx = effect->velocity.vx + ((rsin(i * (0x1000 / 3)) * FUNNEL_DISTANCE) >> 12);
        child->pos.vy = 0;
        child->pos.vz = effect->velocity.vz + ((rcos(i * (0x1000 / 3)) * FUNNEL_DISTANCE) >> 12);
    }
    if (effect->frame < 6) {
        for (i = 0; i < 2; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDust)];
            child->pos.vx = effect->velocity.vx + rand() % 1600 - 800;
            child->pos.vy = -rand() % 500;
            child->pos.vz = effect->velocity.vz + rand() % 1600 - 800;
        }
    }
    if (effect->frame >= 19 && effect->frame < 30) {
        child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawSequence)];
        child->pos.vx = effect->velocity.vx + rand() % 1200 - 600;
        child->pos.vy = effect->velocity.vy + -rand() % 500 - 200;
        child->pos.vz = effect->velocity.vz + rand() % 1200 - 600;
        child->type = rand() % 2 + 2;
        child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawSequence)];
        child->pos.vx = effect->velocity.vx + rand() % 1200 - 600;
        child->pos.vy = effect->velocity.vy + -rand() % 500 - 200;
        child->pos.vz = effect->velocity.vz + rand() % 1200 - 600;
        child->type = rand() % 2;
    }
    if (effect->frame == 20) {
        BattleQueueTargetImpact(effect->target);
    }
    effect->frame++;
    if (effect->frame == HIT_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

// Moves the end of the beam along the X axis. Each target is hit when the beam comes near it.
void MagicUpdateSweep(void) {
    SVECTOR pos;
    MagicTailEffect* child;
    s16 angle;
    s16 i;
    s32 distance;
    AkaoCmd* command; // needed by the compiler
    MagicTailEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&g_MagicOrigin, 0x3000, 0);
    g_MagicMuzzle.frameIndex = effect->frame % g_MagicMuzzleFrames;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicMuzzle, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    BattleSetBillboardMatrix(&g_MagicOrigin, 0x1000, 0);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicMuzzleGlow, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBeam)];
        child->velocity.vx = effect->pos.vx;
        child->velocity.vz = effect->pos.vz;
        child->velocity.vy = 0;
        child->type = effect->frame % 2 + 3; // never read by MagicDrawBeam
        effect->pos.vx += effect->velocity.vx;
        if (!(effect->frame & 1)) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDebris)];
            child->pos.vx = effect->pos.vx;
            child->pos.vz = effect->pos.vz;
            child->pos.vy = 0;
            angle = rand() % 0x1000;
            child->velocity.vx = (rcos(angle) * 100) >> 12;
            child->velocity.vz = (rsin(angle) * 100) >> 12;
            child->velocity.vy = -rand() % 200 - 100;
            child->type = rand() % 16 + 4;
        }
        child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawSequence)];
        child->pos.vx = effect->pos.vx + rand() % 200 - 100;
        child->pos.vz = effect->pos.vz + rand() % 200 - 100;
        child->pos.vy = 0;
        child->type = 5;
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                BattleGetPartPosition(i, FIRST_BONE(i), &pos);
                distance = pos.vx - effect->pos.vx;
                if (distance < 0) {
                    distance = -distance;
                }
                if (distance < 600) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateHit)];
                    BattleGetPartPosition(i, FIRST_BONE(i), &child->velocity);
                    child->target = i;
                    command = &g_AkaoCmd;
                    command->opcode = AKAO_PLAY_SLOT1;
                    command->params[0] = AKAO_PAN_CENTER;
                    command->params[1] = 0x176;
                    g_MagicTargets ^= 1 << i;
                    AkaoExec();
                }
            }
        }
        effect->frame++;
        if (effect->frame == SWEEP_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdateAttack(void) {
    MATRIX rotation;  // unused, like the two below: for children that fly off in all directions
    SVECTOR angles;   // the original reserves this space
    SVECTOR velocity; // the original reserves this space
    MagicTailEffect* effect = CURRENT_EFFECT;
    MagicTailEffect* sweep;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        sweep = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSweep)];
        sweep->pos.vx = effect->pos.vx + SWEEP_START;
        sweep->pos.vy = 0;
        sweep->pos.vz = effect->pos.vz;
        sweep->velocity.vx = -(2 * SWEEP_START / SWEEP_FRAMES);
        sweep->velocity.vy = sweep->velocity.vz = 0;
        PLAY_SOUND(AKAO_PLAY_SLOT2, AKAO_PAN_CENTER, 0x173);
        g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
        BattleStartStageFade(0xC00, 10);
    }
    effect->frame++;
    if (effect->frame == UPDATE_FRAMES) {
        effect->startFrame = EFFECT_DONE;
        BattleStartStageFade(0, 10);
    }
}

void MagicStart(s32 targets, s32 caster) {
    MagicTailEffect* effect;

    BattleEffectRegister(MagicFlipPage);
    g_MagicTargets = targets;
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)];
    effect->caster = caster; // never read
    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[15], &g_MagicOrigin);
    BattleEntityGetCenter(targets, &effect->pos);
}
