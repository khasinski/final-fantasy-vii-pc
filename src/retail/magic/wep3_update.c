//! PSYQ=3.3 CC1=2.7.2
#include "wep3.h"

SVECTOR g_MagicBurstPos; // the middle of the spheres

#define FIRE_START 64
#define FIRE_END 95
#define SHAKE_END 111
#define END_FRAME 130

// Emerald WEAPON charges with rising balls of light, spheres and rays, then fires an orb in every second frame.
void MagicUpdateAttack(void) {
    MagicWeaponEffect* effect;
    MagicWeaponEffect* child;
    s32 angle; // also a random factor of a size
    s32 radius;
    s32 level;
    s32 count;
    s32 size;
    s32 mask;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame < FIRE_START) {
        BattleGetPartPosition(g_MagicCaster, g_BattleModels[g_MagicCaster].boneIndices[PART_ATTACK], &g_MagicCasterPos);
        g_MagicCasterPos.pad = g_BattleModels[g_MagicCaster].collisionRadius + 0x100;
        g_MagicDirection.vx = g_MagicTargetPos.vx - g_MagicCasterPos.vx;
        g_MagicDirection.vy = g_MagicTargetPos.vy - g_MagicCasterPos.vy;
        g_MagicDirection.vz = g_MagicTargetPos.vz - g_MagicCasterPos.vz;
        VectorNormal(&g_MagicDirection, &g_MagicDirection);
    }
    if (effect->frame >= 6 && effect->frame < 41) {
        if (effect->frame < 20) {
            count = 3;
        } else if (effect->frame < 30) {
            count = 2;
        } else {
            count = 1;
        }
        size = 0x4CC;
        for (i = 0; i < count; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSpark)];
            angle = rand() % 0x1000;
            radius = g_MagicCasterPos.pad / 3 * 2 + rand() % 100;
            child->pos.vx = g_MagicCasterPos.vx + ((rcos(angle) * radius) >> 12);
            child->pos.vy = g_MagicCasterPos.vy + (200 - rand() % 400);
            child->pos.vz = g_MagicCasterPos.vz + ((rsin(angle) * radius) >> 12);
            radius = rand() % 90 + 90;
            child->velocity.vx = (rcos(angle) * radius) >> 12;
            child->velocity.vy = -(rand() % 20 + 26);
            child->velocity.vz = (rsin(angle) * radius) >> 12;
            angle = rand() % 0x600 + 0xD00;
            child->size = (size * angle) >> 12;
        }
    }
    if (effect->frame == 14) {
        g_MagicBurstPos.vx = g_MagicCasterPos.vx + ((g_MagicDirection.vx * 240) >> 12);
        g_MagicBurstPos.vy = g_MagicCasterPos.vy + ((g_MagicDirection.vy * 240) >> 12);
        g_MagicBurstPos.vz = g_MagicCasterPos.vz + ((g_MagicDirection.vz * 240) >> 12);
        size = 0x14CC;
        for (i = 0; i < 3; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSphere)];
            angle = (rand() % 0x400 + 0x200) * i;
            radius = 280 - rand() % 560;
            radius += i * 70;
            child->pos.vx = g_MagicBurstPos.vx + ((rcos(angle) * radius) >> 12);
            child->pos.vy = g_MagicBurstPos.vy + (-80 - rand() % 160);
            child->pos.vz = g_MagicBurstPos.vz + ((rsin(angle) * radius) >> 12);
            angle = rand() % 0x900 + 0xB00;
            child->velocity.vx = rand() % 0x1000;
            child->velocity.vy = rand() % 0x80 + 0x40;
            child->velocity.vz = child->velocity.vx >> 1;
            child->velocity.pad = rand() % 96 + 32;
            child->size = 0;
            child->growth = (size * angle) >> 12;
            child->delay = rand() % 6;
            child->growFrames = rand() % 14 + 28;
            child->growth /= child->growFrames;
        }
    }
    if (effect->frame == 20) {
        g_BattleEffectSlots[BattleEffectRegister(MagicUpdateRays)].delay = 0;
    }
    if (effect->frame >= FIRE_START && effect->frame < FIRE_END && !(effect->frame & 1)) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateOrb)];
        child->pos = g_MagicTargetPos;
        child->pos.vx += 2200 - rand() % 4400;
        child->pos.vy = -(rand() % 700 + 150);
        child->pos.vz += 1100 - rand() % 2200;
        child->delay = effect->delay;
        if (++effect->delay >= TRAIL_COUNT) {
            effect->delay = 0;
        }
    }
    if (effect->frame == 60) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawGlow)];
        child->pos = g_MagicCasterPos;
        child->size = child->growth = 0xAAA;
    }
    if (effect->frame >= 66 && effect->frame < SHAKE_END) {
        g_BattleWorldView.u.trans.vy = (effect->frame & 1) * 80;
    }
    if (effect->frame == 6) {
        BattleAkaoCommand(AKAO_PLAY_SLOT2, BattlePositionToStereoPan(&g_MagicCasterPos), 0x1CF);
    }
    if (effect->frame == 44) {
        BattleAkaoCommand(AKAO_PLAY_SLOT2, BattlePositionToStereoPan(&g_MagicCasterPos), 0x78);
    }
    if (effect->frame == 20) {
        BattleAkaoCommand(AKAO_PLAY_SLOT1, BattlePositionToStereoPan(&g_MagicCasterPos), 0x217);
    }
    if (effect->frame < 20) {
        g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
        level = 0;
    } else if (effect->frame >= 20 && effect->frame < 60) {
        level = (effect->frame - 20) * 51;
    } else if (effect->frame >= END_FRAME - 8) {
        level = 0x800 - (effect->frame - (END_FRAME - 8)) * 0x100;
    } else {
        level = 0x800;
    }
    if (effect->frame == END_FRAME - 10) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            mask = 1 << i;
            if (g_MagicTargets & mask) {
                BattleQueueTargetImpact(i);
            }
        }
    }
    if (effect->frame >= END_FRAME) {
        level = 0;
        g_BattleWorldView.u.trans.vy = 0;
        effect->startFrame = EFFECT_DONE;
    }
    g_BattleStageTint.level = level;
    effect->frame++;
}

void MagicBeginAnimation(void) {
    MagicWeaponEffect* effect = CURRENT_EFFECT;
    MagicWeaponEffect* child;

    effect->startFrame = EFFECT_DONE;
    child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)];
    child->delay = 0;
    BattleEntityGetCenter(g_MagicTargets, &g_MagicTargetPos);
}

void MagicStart(s32 targets, s32 caster) {
    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicBeginAnimation);
    g_MagicTargets = targets;
    g_MagicCaster = caster;
}
