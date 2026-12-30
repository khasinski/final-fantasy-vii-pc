//! PSYQ=3.3 CC1=2.6.3
#include "dispatch.h"
#include "flare_spell.h"

// Frames of the attack, after the common ones
#define HIT_FRAME 58
#define FADE_FRAME 64
#define ATTACK_FRAMES 70

void MagicStartExplosion(void) {
    MagicFlareEffect* effect;
    MagicFlareEffect* glow;
    MagicFlareEffect* child;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame == EXPLOSION_FRAME) {
        glow = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlareGlow)];
        glow->pos = effect->pos;
        glow->pos.vy = 0;
        glow->size = 0;
        glow->growth = (effect->size << 12) / 6912;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlareRing)];
        child->pos = glow->pos;
        child->angle = 0;
        child->phase = 0;
        child->spin = -0x80;
        child->size = 0;
        child->growth = (effect->size << 12) / 17200;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlareOuterRing)];
        child->pos = glow->pos;
        child->angle = 0;
        child->phase = 0;
        child->spin = -0x40;
        child->size = 0;
        child->growth = (effect->size << 12) / 23600;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlareSphere)];
        child->pos = glow->pos;
        child->pos.vy = -(effect->size >> 1);
        child->angle = 0;
        child->phase = 0;
        child->spin = -0x80;
        child->size = 0;
        child->growth = (effect->size << 12) / 18000;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlareSphere)];
        child->pos = glow->pos;
        child->pos.vy = -(effect->size >> 1);
        child->angle = 0;
        child->phase = 0x200;
        child->spin = -0x40;
        child->size = 0;
        child->growth = (effect->size << 12) / 19200;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlareBurst)];
        child->pos = glow->pos;
        child->pos.vy = -(effect->size >> 1);
        child->frameIndex = 0;
        child->spin = effect->size >> 3;
        child->size = 0;
        child->growth = (effect->size << 12) / 9216;
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicUpdateFlare(void) {
    MagicFlareEffect* effect;
    MagicFlareEffect* glint;
    MagicFlareSpark* spark;
    SVECTOR rotation;
    SVECTOR offset;
    MATRIX matrix;
    s32 radius; // later the index of a spark: with a variable of its own the code differs
    s32 i;
    s16 level;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    // Sparks fly from all sides into the target...
    if (effect->frameIndex < FLARE_SPARK_COUNT) {
        spark = (MagicFlareSpark*)&g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlareSpark)];
        AIM_SPARK(g_MagicSparkPitch[effect->frameIndex], g_MagicSparkYaw[effect->frameIndex]);
        spark->pos = offset;
        spark->velocity.vx = (effect->pos.vx - offset.vx) / GATHER_FRAMES;
        spark->velocity.vy = (effect->pos.vy - offset.vy) / GATHER_FRAMES;
        spark->velocity.vz = (effect->pos.vz - offset.vz) / GATHER_FRAMES;
        spark->depthBias = -(effect->size >> 2);
        spark->outward = 0;
        effect->frameIndex++;
    }
    if (effect->frame >= GLINTS_START && effect->frame < GLINTS_END) {
        s32 diameter = 2600;

        radius = 1300;
        for (i = 0; i < 2; i++) {
            glint = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlareGlint)];
            glint->pos.vx = effect->pos.vx + rand() % diameter - radius;
            glint->pos.vy = effect->pos.vy + rand() % diameter - radius;
            glint->pos.vz = effect->pos.vz + rand() % diameter - radius;
        }
    }
    // ...and fly apart in the explosion.
    if (effect->frameIndex < FLARE_SPARK_COUNT + FLARE_BURST_COUNT && effect->frame >= THROW_FRAME) {
        for (i = 0; i < 4; i++) {
            radius = effect->frameIndex - FLARE_SPARK_COUNT;
            spark = (MagicFlareSpark*)&g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlareSpark)];
            AIM_SPARK(g_MagicSparkPitch[radius], g_MagicSparkYaw[radius]);
            THROW_SPARK();
            effect->frameIndex++;
        }
    }
    if (effect->frame == SOUND_FRAME) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x175);
    } else if (effect->frame == BANG_FRAME) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x176);
    }
    if (effect->frame < 10) {
        g_BattleStageTint.color.r = 32;
        g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
        level = effect->frame * 358;
    } else {
        level = 0xE00;
        if (effect->frame >= FADE_FRAME) {
            level = 0xE00 - (effect->frame - FADE_FRAME) * 597;
            if (level < 0) {
                level = 0;
            }
        }
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(g_MagicTarget);
    }
    if (effect->frame >= ATTACK_FRAMES) {
        level = 0;
        g_BattleStageTint.color.r = 0;
        effect->startFrame = EFFECT_DONE;
    }
    g_BattleStageTint.level = level;
    effect->frame++;
}

void MagicBeginAnimation(void) {
    MagicFlareEffect* effect;
    MagicFlareEffect* explosion;

    effect = CURRENT_EFFECT;
    effect->startFrame = EFFECT_DONE;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateFlare)];
    BattleGetPartPosition(g_MagicTarget, FIRST_BONE(g_MagicTarget), &effect->pos);
    effect->frameIndex = 0;
    effect->size = g_BattleModels[g_MagicTarget].collisionRadius + 0x200;
    if (effect->size > MAX_UNIT_RADIUS) {
        effect->size = MAX_UNIT_RADIUS;
    }
    effect->pos.vy = -effect->size;
    explosion = &g_BattleEffectSlots[BattleEffectRegister(MagicStartExplosion)];
    explosion->pos = effect->pos;
    explosion->size = effect->size << 1;
}

void MagicStart(s32 targets, s32 unusedCaster) {
    s32 count;
    s32 i;

    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    COUNT_TARGETS(i, count, (targets >> i) & 1, g_MagicTarget);
    BattleEffectRegister(MagicBeginAnimation);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), 0x174);
}
