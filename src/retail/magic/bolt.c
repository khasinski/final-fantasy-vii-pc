//! PSYQ=3.3 CC1=2.6.3

// One thunderbolt on every target.
#include "bolt.h"

extern MATRIX g_MagicBoltMatrix;

// The bolt is seen for nine frames. It gets darker from the third on.
void MagicDrawBolt(void) {
    SpriteRenderDesc bolt = {&g_MagicBoltAnim, {0x80, 0x80, 0x80, PRIM_POLY_FT4 | PRIM_TRANS}};
    MagicBoltEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;

    if (frame < 0) {
        g_MagicBoltMatrix.m[0][0] = 0x100;
    } else if (frame < 1) {
        g_MagicBoltMatrix.m[0][0] = 0x2500;
    } else {
        frame--;
        if (frame < 8) {
            g_MagicBoltMatrix.m[0][0] = 0x2500;
            bolt.color.r = bolt.color.g = bolt.color.b = 128 - frame * 16;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    BattleSetMatrixPosition(&effect->pos, effect->depthBias, &g_MagicBoltMatrix);
    SetRotMatrix(&g_MagicBoltMatrix);
    SetTransMatrix(&g_MagicBoltMatrix);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&bolt, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

#include "bolt_rock.c"
#include "bolt_spark.c"
#include "bolt_sphere.c"
#include "bolt_ground.c"

// Darken the stage, strike the target with a bolt in a growing sphere and throw rocks, sparkles and sparks around it.
void MagicUpdateBolt(void) {
    MagicBoltEffect* effect = CURRENT_EFFECT;
    MagicBoltEffect* child;
    MagicRockEffect* rock;
    SVECTOR pos;
    s32 frame;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        BattleStartStageFade(0x800, 4);
        g_BattleStageTint.color.r = 0;
        g_BattleStageTint.color.g = 0;
        g_BattleStageTint.color.b = 0;
    }
    frame = effect->frame - 4;
    if (frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBolt)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = 0;
        child->pos.vz = effect->pos.vz;
        child->depthBias = -g_BattleModels[effect->target].collisionRadius;
    }
    if (frame == 4) {
        BattleQueueTargetImpact(effect->target);
    }
    if (frame == 2) {
        for (i = 0; i < 10; i++) {
            rock = (MagicRockEffect*)&g_BattleEffectSlots[BattleEffectRegister(MagicDrawRock)];
            rock->pos.vx = effect->pos.vx;
            rock->pos.vy = 0;
            rock->pos.vz = effect->pos.vz;
            rock->velocity.vx = rand() % 200 - 100;
            rock->velocity.vy = -(rand() % 200 + 200);
            rock->velocity.vz = rand() % 200 - 100;
            rock->spin[0] = rand() % 40 - 20;
            rock->spin[1] = rand() % 20 - 10;
            rock->spin[2] = rand() % 10 - 5;
            rock->scale = rand() % 0x1E00 + 0x200;
            rock->bounces = 0;
        }
    }
    if (frame >= 0 && frame < 16) {
        for (i = 0; i < 3; i++) {
            pos.vx = effect->pos.vx + rand() % 1600 - 800;
            pos.vy = 0;
            pos.vz = effect->pos.vz + rand() % 1600 - 800;
            BattleSpawnSparkleEffect(&pos, 0x3000, 0x3000);
        }
    }
    if (frame >= 1 && frame < 16) {
        for (i = 0; i < 1; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBoltSpark)];
            child->pos.vx = effect->pos.vx + rand() % 2000 - 1000;
            child->pos.vy = effect->pos.vy + rand() % 2000 - 1000;
            child->pos.vz = effect->pos.vz + rand() % 2000 - 1000;
        }
    }
    if (frame == 2) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBoltSphere)];
        child->pos = effect->pos;
        child->rotation.vx = child->rotation.vy = child->rotation.vz = 0;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBoltGround)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = 0;
        child->pos.vz = effect->pos.vz;
    }
    if (frame == 30) {
        BattleStartStageFade(0, 4);
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicAttachTarget(s32 target, s32 caster) {
    MagicBoltEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateBolt)];

    effect->target = target;
    effect->caster = caster;
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->pos);
}

void MagicFlipPage(void) {
    MagicBoltEffect* effect = CURRENT_EFFECT;

    g_MagicPrimBuffer = g_MagicPages[effect->frame];
    if (g_BattleEffectCount < 2) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame ^= 1;
}

void MagicStart(s32 targetMask, s32 caster) {
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicFlipPage);
    MagicAnimationRegister(targetMask, caster, 0, MagicAttachTarget);
    BattleAkaoCommand(AKAO_PLAY_SOUND, AKAO_PAN_CENTER, 0x46);
}
