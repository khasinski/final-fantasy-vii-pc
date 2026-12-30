//! PSYQ=3.3 CC1=2.6.3

#include "cross.h"
#include "hit_draw.h"

// Near the end new flashes come every this many frames.
#ifndef CROSS_FLASH_INTERVAL
#define CROSS_FLASH_INTERVAL 2
#endif

#define FALL_HEIGHT 4000
#define FALL_FRAMES 30
#define HIT_FRAME 70
#define CROSS_FRAMES 80

// Moves a place by up to the given distance on each axis.
#define SCATTER(pos, range)                                                                                            \
    (pos).vx += rand() % ((range) * 2) - (range);                                                                      \
    (pos).vy += rand() % ((range) * 2) - (range);                                                                      \
    (pos).vz += rand() % ((range) * 2) - (range)

ModelRenderDesc g_MagicBurst;
VECTOR g_MagicBurstScale;
extern s32 g_MagicBurstModel[];
extern s32 g_MagicBurstGlowModel[];
extern SpriteRenderDesc g_MagicFallingLight;
extern ModelRenderDesc g_MagicStar;
SVECTOR g_MagicTargetCenter;
s16 g_MagicTargets;

// Where a star hits the ground: two models that grow and fade for twenty frames.
void MagicDrawBurst(void) {
    MagicCrossEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX view;
    MATRIX world;

    rotation.vx = 0;
    rotation.vy = effect->frame << 8;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &world);
    g_MagicBurstScale.vx = g_MagicBurstScale.vy = g_MagicBurstScale.vz = effect->frame * 512 + 0x1000;
    ScaleMatrix(&world, &g_MagicBurstScale);
    world.t[0] = effect->pos.vx;
    world.t[1] = effect->pos.vy;
    world.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicBurst.color = 128 - effect->frame * 6;
    g_MagicBurst.flags = MODEL_NO_CULL | MODEL_SEMI_TRANS;
    g_MagicBurst.model = g_MagicBurstModel;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBurst, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicBurst.model = g_MagicBurstGlowModel;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBurst, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == 20) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A light that spirals down and flickers in size.
void MagicDrawFallingLight(void) {
    MagicCrossEffect* effect = CURRENT_EFFECT;
    SVECTOR pos;
    s16 level;
    s16 scale;

    level = 8;
    if (effect->frame >= FALL_FRAMES - 8) {
        level = FALL_FRAMES - effect->frame;
    }
    pos.vx = (rsin(effect->angle) * effect->radius) >> 12;
    pos.vz = (rcos(effect->angle) * effect->radius) >> 12;
    pos.vx += effect->pos.vx;
    pos.vz += effect->pos.vz;
    pos.vy = effect->pos.vy;
    scale = ((rsin(effect->frame * 0x300) << 11) >> 12) + 0x1000;
    BattleSetBillboardMatrix(&pos, scale, 0);
    g_MagicFallingLight.color.r = g_MagicFallingLight.color.g = g_MagicFallingLight.color.b = level * 16;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicFallingLight, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->pos.vy += FALL_HEIGHT / FALL_FRAMES;
        effect->angle += 64 - effect->kind * 128;
        if (++effect->frame == FALL_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A spiky 3D star on the same path, tumbling.
void MagicDrawStar(void) {
    MagicCrossEffect* effect = CURRENT_EFFECT;
    MagicCrossEffect* burst;
    VECTOR scale;
    MATRIX view;
    MATRIX world;
    SVECTOR pos;
    SVECTOR rotation;

    pos.vx = (rsin(effect->angle) * effect->radius) >> 12;
    pos.vz = (rcos(effect->angle) * effect->radius) >> 12;
    pos.vx += effect->pos.vx;
    pos.vz += effect->pos.vz;
    pos.vy = effect->pos.vy;
    rotation.vx = effect->frame << 8;
    rotation.vy = effect->frame << 9;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &world);
    scale.vx = scale.vy = scale.vz = 0x1000;
    ScaleMatrix(&world, &scale);
    world.t[0] = pos.vx;
    world.t[1] = pos.vy;
    world.t[2] = pos.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicStar, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vy += FALL_HEIGHT / FALL_FRAMES;
        effect->angle += 64 - effect->kind * 128;
        if (++effect->frame == FALL_FRAMES) {
            burst = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)];
            burst->pos.vx = pos.vx;
            burst->pos.vy = pos.vy;
            burst->pos.vz = pos.vz;
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Lights and spiky stars rain down around the middle of the targets while small flashes surround each of them. Larger
// ones come with the hit.
void MagicUpdateCross(void) {
    MagicCrossEffect* effect = CURRENT_EFFECT;
    MagicCrossEffect* child;
    SVECTOR unused; // the original reserves this space
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame >= 0 && effect->frame < 30) {
        for (i = 0; i < 2; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFallingLight)];
            child->pos.vx = g_MagicTargetCenter.vx;
            child->pos.vy = -FALL_HEIGHT;
            child->pos.vz = g_MagicTargetCenter.vz;
            child->angle = rand() % 0x1000;
            child->radius = rand() % 4000;
            child->kind = i;
        }
    }
    if (effect->frame >= 15 && effect->frame < 30 && effect->frame % 2 == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawStar)];
        child->pos.vx = g_MagicTargetCenter.vx;
        child->pos.vy = -FALL_HEIGHT;
        child->pos.vz = g_MagicTargetCenter.vz;
        child->angle = rand() % 0x1000;
        child->radius = rand() % 4000;
        child->kind = rand() & 1;
    }
    if (effect->frame >= 21 && effect->frame < 60) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawSequence)];
                BattleGetPartPosition(i, FIRST_BONE(i), &child->pos);
                SCATTER(child->pos, 500);
                child->kind = 0;
            }
        }
    }
    if (effect->frame == HIT_FRAME) {
        HIT_TARGETS();
        BattlePlaySoundAtActor(SFX_BLAST, -1, AKAO_PAN_CENTER);
    }
    if (effect->frame >= 67 && effect->frame < 74 && effect->frame % CROSS_FLASH_INTERVAL == 0) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawSequence)];
                BattleGetPartPosition(i, FIRST_BONE(i), &child->pos);
                SCATTER(child->pos, 700);
                child->kind = 5;
                child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawSequence)];
                BattleGetPartPosition(i, FIRST_BONE(i), &child->pos);
                SCATTER(child->pos, 300);
                child->kind = rand() % 4 + 1;
            }
        }
    }
    if (++effect->frame == CROSS_FRAMES) {
        BattleStartStageFade(0, 20);
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicStart(s32 targetMask, s32 caster) {
    MagicCrossEffect* effect;

    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    g_MagicTargets = targetMask;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateCross)];
    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_ATTACK], &effect->pos);
    BattleEntityGetCenter(targetMask, &g_MagicTargetCenter);
    BattlePlaySoundAtActor(0x123, caster, AKAO_PAN_CENTER);
    g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
    BattleStartStageFade(0x1000, 20);
    BattleEffectRegister(MagicFlipPage);
}
