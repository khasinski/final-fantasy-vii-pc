//! PSYQ=3.3 CC1=2.6.3
#include "to_seki.h"

SpriteRenderDesc g_MagicDust;
s32 g_MagicDustFrames; // frameCount in the animation of g_MagicDust
extern ModelRenderDesc g_MagicStone;
extern VECTOR g_MagicStoneScale;
SVECTOR g_MagicStoneAngles;
SVECTOR g_MagicShardAngles;

void MagicDrawDust(void) {
    MagicStoneEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x2000, 0);
    g_MagicDust.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicDust, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->velocity.vx = effect->velocity.vx * 0xC0 / 0x100;
        effect->velocity.vy = effect->velocity.vy * 0xC0 / 0x100;
        effect->velocity.vz = effect->velocity.vz * 0xC0 / 0x100;
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->frame++;
        if (effect->frame == g_MagicDustFrames) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The stone flies to the target in an arc and breaks.
void MagicDrawStone(void) {
    MATRIX world;
    MATRIX spin;
    MATRIX view;
    MagicStoneEffect* effect = CURRENT_EFFECT;
    s16 frame;

    if (effect->frame < FLIGHT_FRAMES) {
        g_MagicStoneAngles.vx = -effect->frame * 0x80;
        RotMatrixYXZ(&g_MagicStoneAngles, &world);
        ScaleMatrix(&world, &g_MagicStoneScale);
        world.t[0] = effect->pos.vx;
        world.t[1] = effect->pos.vy - (rsin(effect->frame * (0x800 / FLIGHT_FRAMES)) * 2000 >> 12);
        world.t[2] = effect->pos.vz;
        CompMatrix(&g_BattleWorldView.m, &world, &view);
        SetRotMatrix(&view);
        SetTransMatrix(&view);
        g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicStone, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    } else {
        frame = effect->frame - FLIGHT_FRAMES;
        g_MagicStone.flags = MODEL_SEMI_TRANS;
        g_MagicStone.color = 0x80 - frame * 0x10;
        RotMatrixYXZ(&g_MagicStoneAngles, &world);
        ScaleMatrix(&world, &g_MagicStoneScale);
        world.t[0] = effect->pos.vx;
        world.t[1] = effect->pos.vy;
        world.t[2] = effect->pos.vz;
        CompMatrix(&g_BattleWorldView.m, &world, &view);
        g_MagicShardAngles.vx = frame * 0x100;
        RotMatrixYXZ(&g_MagicShardAngles, &spin);
        g_MagicPrimBuffer = MagicAddScatteredPrims(&g_MagicStone, (ScatterBucket*)g_CurrentDb->ot, 12,
                                                   g_MagicPrimBuffer, g_MagicShardOffsets, &view, &spin);
    }
    if (!g_BattlePaused) {
        if (effect->frame < FLIGHT_FRAMES) {
            effect->pos.vx += effect->velocity.vx;
            effect->pos.vy += effect->velocity.vy;
            effect->pos.vz += effect->velocity.vz;
        } else {
            MagicMoveShards();
        }
        effect->frame++;
        if (effect->frame == STONE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdatePath(void) {
    SVECTOR forward;
    SVECTOR angles;
    MATRIX rotation;
    MagicStoneEffect* effect = CURRENT_EFFECT;
    MagicStoneEffect* child;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawStone)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        child->velocity.vx = (effect->velocity.vx - effect->pos.vx) / FLIGHT_FRAMES;
        child->velocity.vy = (effect->velocity.vy - effect->pos.vy) / FLIGHT_FRAMES;
        child->velocity.vz = (effect->velocity.vz - effect->pos.vz) / FLIGHT_FRAMES;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDust)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        child->velocity.vx = 0;
        child->velocity.vy = -80;
        child->velocity.vz = 0;
    }
    if (effect->frame == FLIGHT_FRAMES) {
        for (i = 0; i < 10; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDust)];
            child->pos.vx = effect->velocity.vx;
            child->pos.vy = effect->velocity.vy;
            child->pos.vz = effect->velocity.vz;
            forward.vx = 0;
            forward.vy = 0;
            forward.vz = 400;
            angles.vx = rand();
            angles.vy = rand();
            angles.vz = 0;
            RotMatrixYXZ(&angles, &rotation);
            ApplyMatrixSV(&rotation, &forward, &child->velocity);
        }
        BattleQueueTargetImpact(effect->target);
        BattlePlaySoundAtActor(0x14, effect->target, 0);
    }
    effect->frame++;
    if (effect->frame == PATH_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicAttachTarget(s32 target, s32 caster) {
    MagicStoneEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdatePath)];

    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[15], &effect->pos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[PART_HEAD], &effect->velocity);
    effect->caster = caster;
    effect->target = target;
}

void MagicStart(s32 targets, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 4, MagicAttachTarget);
    BattlePlaySoundAtActor(0x163, caster, 0);
    MagicInitShards();
}
