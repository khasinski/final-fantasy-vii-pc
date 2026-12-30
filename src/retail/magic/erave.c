//! PSYQ=3.3 CC1=2.6.3
#include "erave.h"

#define RUN_FRAME 15    // the caster runs to the first target
#define ARRIVE_FRAME 21 // ... and covers what is left of the way
#define ARRIVED_FRAME 24
#define RETURN_FRAME 114
#define RETURNED_FRAME 122
#define ATTACK_FRAMES 135
#define RED_LEVEL 48
#define RED_FADE_FRAMES 16
#define RED_END 119 // the last frame at the full level

// Puts the place in front of a target into g_MagicNextPos and returns the target.
s32 MagicFaceTarget(s32 index) {
    s32 target = g_BattleTargetSlots[index];
    s32 angle;
    s32 distance;

    BattleGetPartPosition(target, FIRST_BONE(target), &g_MagicNextPos);
    distance = ((g_BattleModels[g_MagicSource].collisionRadius * g_BattleModels[g_MagicSource].scale) >> 12) +
               ((g_BattleModels[target].collisionRadius * g_BattleModels[target].scale) >> 12);
    angle = g_BattleModels[target].defaultRotY;
    g_MagicNextPos.vx += (rsin(angle) * distance) >> 12;
    g_MagicNextPos.vz -= (rcos(angle) * distance) >> 12;
    g_MagicNextPos.pad = angle + 0x800;
    return target;
}

// The same with the place next to it on the straight way from the caster.
s32 MagicApproachTarget(s32 index) {
    s32 target = g_BattleTargetSlots[index];
    s32 angle;
    s32 yaw;
    s32 distance;

    BattleGetPartPosition(target, FIRST_BONE(target), &g_MagicNextPos);
    distance = ((g_BattleModels[g_MagicSource].collisionRadius * g_BattleModels[g_MagicSource].scale) >> 12) +
               ((g_BattleModels[target].collisionRadius * g_BattleModels[target].scale) >> 12);
    yaw = ratan2(g_BattleModels[target].rootTrans.vx - g_BattleModels[g_MagicSource].rootTrans.vx,
                 g_BattleModels[target].rootTrans.vz - g_BattleModels[g_MagicSource].rootTrans.vz);
    angle = 0x800 - yaw;
    g_MagicNextPos.vx -= (rsin(angle) * distance) >> 12;
    g_MagicNextPos.vz += (rcos(angle) * distance) >> 12;
    g_MagicNextPos.pad = yaw + 0x800;
    return target;
}

void MagicUpdateAttack(void) {
    MagicEraveEffect* effect = CURRENT_EFFECT;
    MagicEraveEffect* child;
    VECTOR direction;
    BattleEvent* event;
    u8 level;

    if (effect->frame <= 0) {
        level = 0;
    } else if (effect->frame < RED_FADE_FRAMES + 1) {
        level = effect->frame * (RED_LEVEL / RED_FADE_FRAMES);
    } else if (effect->frame >= RED_END) {
        level = RED_LEVEL - (effect->frame - RED_END) * (RED_LEVEL / RED_FADE_FRAMES);
    } else {
        level = RED_LEVEL;
    }
    g_BattlePrim = BattleAddScreenFlash(level, 0, 0);
    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        g_MagicSavedPos = g_BattleModels[g_MagicSource].rootTrans;
        g_MagicSourcePos = g_MagicSavedPos;
        g_MagicSavedRotation = g_BattleModels[g_MagicSource].rootRot;
        effect->u.attack.target = MagicApproachTarget(effect->u.attack.hit);
        g_BattleModels[g_MagicSource].rootRot.vy = g_MagicNextPos.pad;
    } else if (effect->frame >= RUN_FRAME && effect->frame < ARRIVE_FRAME) {
        if (effect->frame == RUN_FRAME) {
            direction.vx = g_MagicNextPos.vx - g_MagicSourcePos.vx;
            direction.vy = 0;
            direction.vz = g_MagicNextPos.vz - g_MagicSourcePos.vz;
            VectorNormal(&direction, &direction);
            g_MagicStep.vx = (direction.vx * 50) >> 12;
            g_MagicStep.vz = (direction.vz * 50) >> 12;
        }
        g_MagicSourcePos.vx += g_MagicStep.vx;
        g_MagicSourcePos.vz += g_MagicStep.vz;
    } else if (effect->frame >= ARRIVE_FRAME && effect->frame < ARRIVED_FRAME) {
        if (effect->frame == ARRIVE_FRAME) {
            g_MagicStep.vx = (g_MagicNextPos.vx - g_MagicSourcePos.vx) / (ARRIVED_FRAME - ARRIVE_FRAME);
            g_MagicStep.vz = (g_MagicNextPos.vz - g_MagicSourcePos.vz) / (ARRIVED_FRAME - ARRIVE_FRAME);
        }
        g_MagicSourcePos.vx += g_MagicStep.vx;
        g_MagicSourcePos.vz += g_MagicStep.vz;
    } else if (effect->frame >= RETURN_FRAME && effect->frame < RETURNED_FRAME) {
        if (effect->frame == RETURN_FRAME) {
            g_MagicStep.vx = (g_MagicSavedPos.vx - g_MagicSourcePos.vx) / (RETURNED_FRAME - RETURN_FRAME);
            g_MagicStep.vz = (g_MagicSavedPos.vz - g_MagicSourcePos.vz) / (RETURNED_FRAME - RETURN_FRAME);
        }
        g_MagicSourcePos.vx += g_MagicStep.vx;
        g_MagicSourcePos.vz += g_MagicStep.vz;
    } else if (effect->frame >= RETURNED_FRAME && effect->frame < RETURNED_FRAME + 4) {
        g_MagicSourcePos = g_MagicSavedPos;
    }
    if (effect->u.attack.hit < HIT_COUNT && effect->frame == g_MagicMoveFrames[effect->u.attack.hit]) {
        effect->u.attack.target = MagicFaceTarget(effect->u.attack.hit);
        g_MagicSourcePos.vx = g_MagicNextPos.vx;
        g_MagicSourcePos.vz = g_MagicNextPos.vz;
        g_BattleModels[g_MagicSource].rootRot.vy = g_MagicNextPos.pad;
    }
    if (effect->u.attack.hit < HIT_COUNT && effect->frame == g_MagicHitFrames[effect->u.attack.hit]) {
        event = BattleEventQueuePush(BATTLE_EVENT_TARGET_SEQUENCE);
        event->target = effect->u.attack.target;
        event->u.hit = effect->u.attack.hit;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateHit)];
        BattleGetPartPosition(g_MagicSource, g_BattleModels[g_MagicSource].boneIndices[PART_HEAD], &child->pos);
        child->u.attack.target = effect->u.attack.hit;
        child->u.attack.hit = g_BattleTargetEffects[effect->u.attack.hit].damage;
        effect->u.attack.hit++;
    }
    if (effect->frame == g_MagicFootDustFrames[effect->u.attack.footDust]) {
        BattleSpawnFootDust(g_MagicSource);
        effect->u.attack.footDust++;
    }
    if (effect->frame == g_MagicSoundFrames[effect->u.attack.sound]) {
        BattleGetPartPosition(g_MagicSource, g_BattleModels[g_MagicSource].boneIndices[PART_HEAD], &effect->pos);
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos),
                          g_MagicSounds[effect->u.attack.sound]);
        effect->u.attack.sound++;
    }
    g_BattleModels[g_MagicSource].rootTrans = g_MagicSourcePos;
    if (effect->frame >= ATTACK_FRAMES) {
        g_BattleModels[g_MagicSource].rootTrans = g_MagicSavedPos;
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicBeginAnimation(void) {
    MagicEraveEffect* effect = CURRENT_EFFECT;

    effect->startFrame = EFFECT_DONE;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)];
    effect->u.attack.footDust = 0;
    effect->u.attack.sound = 0;
    effect->u.attack.hit = 0;
}

void MagicStart(s32 targets, s32 source) {
    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicBeginAnimation);
    g_MagicTargets = targets;
    g_MagicSource = source;
}
