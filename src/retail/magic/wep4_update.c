//! PSYQ=3.3 CC1=2.7.2
#include "wep4.h"

// Dust from the start, discharges from frame 32, pillars in 92, geysers in 126, rocks and the targets from 128 on.
void MagicUpdateAttack(void) {
    MagicEruptionEffect* effect;
    MagicEruptionEffect* child;
    MagicEruptionEffect* rock; // also a thrown target
    SVECTOR pos;
    s32 value; // a width, a speed, a range or a random factor
    s32 size;  // of a geyser; also the speed of a pillar and the kind of a rock
    s32 total; // of the widths; also the size of the geysers, the spread of the rocks and the slot of a target
    s32 count; // of the geysers without a target; also the scale of a rock
    s32 i;

    BattleGetPartPosition(g_MagicCaster, FIRST_BONE(g_MagicCaster), &g_MagicCasterPos);
    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicSprayGround)];
        child->index = effect->index;
        effect->index++;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicSprayRight)];
        child->index = effect->index;
        effect->index++;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicSprayLeft)];
        child->index = effect->index;
        effect->index++;
    }
    if (effect->frame == 92) {
        pos.vx = g_MagicCasterPos.vx - 3000;
        pos.vy = g_MagicCasterPos.vy + 200;
        pos.vz = g_MagicCasterPos.vz + 200;
        for (total = 0; total < 6000;) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawWhitePillar)];
            value = (rand() % 500 + 400) & ~1;
            if (total + value > 6000) {
                value = 6002 - total;
            }
            child->size = value;
            child->pos.vx = pos.vx + (value >> 1);
            child->pos.vy = pos.vy;
            child->pos.vz = pos.vz;
            pos.vx += value;
            total += value;
            child->kind = rand() % 8 + 20;
            child->change = child->size / (WHITE_PILLAR_FRAMES - child->kind);
        }
        pos.vx = g_MagicCasterPos.vx - 2800;
        pos.vy = g_MagicCasterPos.vy + 300;
        pos.vz = g_MagicCasterPos.vz + 300;
        for (total = 0; total < 5600; total += value) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBluePillar)];
            value = (rand() % 300 + 200) & ~1;
            if (total + value > 5600) {
                value = 5602 - total;
            }
            child->size = value;
            child->pos.vx = pos.vx + (value >> 1);
            child->pos.vy = pos.vy;
            child->pos.vz = pos.vz;
            pos.vx += value;
            child->kind = rand() % 6 + 18;
            child->change = child->size / (PILLAR_FRAMES - child->kind);
        }
        pos.vx = g_MagicCasterPos.vx - 2600;
        pos.vy = g_MagicCasterPos.vy + 300;
        pos.vz = g_MagicCasterPos.vz + 100;
        for (total = 0; total < 5200;) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawGreenPillar)];
            value = (rand() % 220 + 180) & ~1;
            if (total + value > 5200) {
                value = 5202 - total;
            }
            child->size = value;
            child->pos.vx = pos.vx + (value >> 1);
            child->pos.vy = pos.vy;
            child->pos.vz = pos.vz;
            pos.vx += value;
            child->kind = rand() % 6 + 18;
            child->change = child->size / (PILLAR_FRAMES - child->kind);
            total += value;
            size = rand() % 160 + 60;
            if (g_MagicCasterPos.vx > pos.vx) {
                child->speed = size;
            } else {
                child->speed = -size;
            }
        }
    }
    if (effect->frame == 126) {
        total = 0x2A1A;
        for (i = 0; i < g_MagicTargetCount; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawGeyser)];
            // Bug of the original: i counts the list, the slot would be g_MagicTargets[i].
            BattleGetPartPosition(i, FIRST_BONE(i), &child->pos);
            value = g_BattleModels[i].collisionRadius * 3;
            child->pos.vx += rand() % (value * 2) - value;
            child->pos.vy = 0;
            child->pos.vz += rand() % (value * 2) - value;
            child->velocity.vx = rand() % 0x1000;
            value = rand() % 20 + 10;
            if (child->velocity.vx & 1) {
                child->velocity.vy = value;
            } else {
                child->velocity.vy = -value;
            }
            value = rand() % 1536 + 0xC00;
            size = (total * value) >> 12;
            child->size = size;
            child->kind = 0;
            child->change = size / 2;
            child->index = rand() % 6;
        }
        count = 6 - i;
        for (i = 0; i < count; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawGeyser)];
            child->pos = g_MagicCasterPos;
            child->pos.vx += -2750 + rand() % 5500;
            child->pos.vy = 0;
            child->pos.vz += -1500 + rand() % 3000;
            child->velocity.vx = rand() % 0x1000;
            value = rand() % 20 + 10;
            if (child->velocity.vx & 1) {
                child->velocity.vy = value;
            } else {
                child->velocity.vy = -value;
            }
            value = rand() % 1536 + 0xC00;
            size = (total * value) >> 12;
            child->size = size;
            child->kind = 0;
            child->change = size / 2;
            child->index = rand() % 6;
        }
    }
    if (effect->frame >= 128 && effect->frame < 133) {
        total = 3000;
        value = total * 2;
        for (i = 0; i < 10; i++) {
            size = rand() % ROCK_KINDS;
            rock = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRock)];
            rock->pos = g_MagicCasterPos;
            rock->pos.vx += rand() % value - total;
            rock->pos.vy = -(rand() % (total >> 2) + 450);
            rock->pos.vz += rand() % value - total;
            rock->velocity.vy = -(rand() % 350 + 190);
            rock->velocity.pad = rand() % 32 + 18;
            rock->pos.pad = rock->velocity.vx = rock->velocity.vz = rand() % 0x1000;
            rock->speed = rand() % 180 + 96;
            rock->change = rand() % 200 + 78;
            count = (g_MagicRockScales[size] << 12) / g_MagicRockSizes[size];
            rock->size = (count * (rand() % 3072 + 0x500)) >> 12;
            rock->kind = size;
            rock->index = rand() % 10 + 12;
            rock->fadeFrame = rock->index - 6;
        }
    }
    if (effect->frame == 128) {
        for (i = 0; i < g_MagicTargetCount; i++) {
            total = g_MagicTargets[i];
            rock = &g_BattleEffectSlots[BattleEffectRegister(MagicThrowTarget)];
            rock->index = total;
        }
    }
    if (effect->frame == 124) {
        BattleScreenFlashIn(1);
    }
    if (effect->frame == 125) {
        BattleScreenFlashOut(4);
    }
    if (effect->frame == 1) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&g_MagicCasterPos), 0x18C);
    }
    if (effect->frame == 92) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&g_MagicCasterPos), 0x130);
    }
    if (effect->frame == 126) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&g_MagicTargetPos), 0x176);
    }
    if (effect->frame >= 160) {
        effect->startFrame = EFFECT_DONE;
        g_BattleMenuLocked = 0;
    }
    effect->frame++;
}

void MagicBeginAnimation(void) {
    MagicEruptionEffect* effect = CURRENT_EFFECT;
    MagicEruptionEffect* child;

    effect->startFrame = EFFECT_DONE;
    child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)];
    child->index = 0;
    BattleEntityGetCenter(g_MagicTargetMask, &g_MagicTargetPos);
}

void MagicStart(s32 targets, s32 caster) {
    s32 i;

    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicBeginAnimation);
    g_MagicTargetMask = targets;
    g_MagicTargetCount = 0;
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        if ((targets >> i) & 1) {
            g_MagicTargets[g_MagicTargetCount] = i;
            g_MagicTargetCount++;
        }
    }
    g_MagicCaster = caster;
    g_BattleMenuLocked = 1;
}
