//! PSYQ=3.3 CC1=2.6.3
#include "flare_super.h"

// Frames of the attack, after the common ones
#define HIT_FRAME 65
#define FADE_FRAME 71
#define ATTACK_FRAMES 77

void MagicStartSuperExplosion(void) {
    MagicFlareEffect* effect;
    MagicFlareEffect* disc;
    MagicFlareEffect* child;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame == EXPLOSION_FRAME) {
        disc = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlareDisc)];
        disc->pos = effect->pos;
        disc->pos.vy = 0;
        disc->size = 0;
        disc->growth = (effect->size << 12) / 6912;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlareBurst)];
        child->pos = disc->pos;
        child->pos.vy = -(effect->size >> 1);
        child->frameIndex = 0;
        child->spin = effect->size >> 3;
        child->size = 0;
        child->growth = (effect->size << 12) / 9216;
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicUpdateSuperFlare(void) {
    MagicFlareEffect* effect;
    MagicFlareEffect* glint;
    MagicFlareSpark* spark;
    SVECTOR rotation;
    SVECTOR offset;
    MATRIX matrix;
    s32 spread; // or the pitch of a spark
    s32 n;      // half the spread, the index of a spark or its yaw
    s32 i;
    s16 level;
    BattleEvent* event;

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
        spread = 2600;
        n = spread / 2;
        for (i = 0; i < 2; i++) {
            glint = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlareGlint)];
            glint->pos.vx = effect->pos.vx + rand() % spread - n;
            glint->pos.vy = effect->pos.vy + rand() % spread - n;
            glint->pos.vz = effect->pos.vz + rand() % spread - n;
        }
    }
    // ...and fly apart in the explosion.
    if (effect->frameIndex < FLARE_SPARK_COUNT + FLARE_BURST_COUNT && effect->frame >= THROW_FRAME) {
        for (i = 0; i < 4; i++) {
            n = effect->frameIndex - FLARE_SPARK_COUNT;
            spark = (MagicFlareSpark*)&g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlareSpark)];
            AIM_SPARK(g_MagicSparkPitch[n], g_MagicSparkYaw[n]);
            THROW_SPARK();
            effect->frameIndex++;
        }
        for (i = 0; i < 4; i++) {
            spark = (MagicFlareSpark*)&g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlareSpark)];
            spread = rand() % 0x1000;
            n = rand() % 0x1000;
            AIM_SPARK(spread, n);
            THROW_SPARK();
        }
    }
    if (effect->frame == SOUND_FRAME) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x175);
    } else if (effect->frame == BANG_FRAME) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x176);
    }
    if (effect->frame < 10) {
        g_MagicVeil.color.r = g_MagicVeil.color.g = g_MagicVeil.color.b = 255;
        g_MagicVeil.color.cd = 1;
        level = effect->frame * 409;
    } else {
        level = 0x1000;
        if (effect->frame >= FADE_FRAME) {
            level = 0x1000 - (effect->frame - FADE_FRAME) * 682;
            if (level < 0) {
                level = 0;
            }
        }
    }
    if (effect->frame == HIT_FRAME) {
        if ((g_BattleReflectTargetMask >> g_MagicTarget) & 1) {
            event = BattleEventQueuePush(BATTLE_EVENT_TARGET_REFLECT);
        } else {
            event = BattleEventQueuePush(BATTLE_EVENT_TARGET_DAMAGE);
        }
        event->target = g_MagicTarget;
    }
    if (effect->frame >= ATTACK_FRAMES) {
        g_MagicVeil.color.cd = 0;
        effect->startFrame = EFFECT_DONE;
    }
    g_MagicVeil.level = level;
    effect->frame++;
}

void MagicBeginSuperFlare(void) {
    MagicFlareEffect* effect;
    MagicFlareEffect* explosion;

    effect = CURRENT_EFFECT;
    effect->startFrame = EFFECT_DONE;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSuperFlare)];
    BattleGetPartPosition(g_MagicTarget, FIRST_BONE(g_MagicTarget), &effect->pos);
    effect->frameIndex = 0;
    effect->size = g_BattleModels[g_MagicTarget].collisionRadius + 0x200;
    if (effect->size > MAX_UNIT_RADIUS) {
        effect->size = MAX_UNIT_RADIUS;
    }
    effect->pos.vy = -effect->size;
    explosion = &g_BattleEffectSlots[BattleEffectRegister(MagicStartSuperExplosion)];
    explosion->pos = effect->pos;
    explosion->size = effect->size << 1;
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x174);
}
