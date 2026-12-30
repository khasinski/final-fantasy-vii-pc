//! PSYQ=3.3 CC1=2.7.2
//! JP: PSYQ=3.3 CC1=2.6.3
#include "garyu.h"

#ifdef RETAIL_JP
#define IS_TARGET(i, mask) ((1 << (i)) & g_MagicTargets)
#else
#define IS_TARGET(i, mask) (mask = 1 << (i), g_MagicTargets & mask)
#endif

// g_MagicTornadoFlags for MagicWaitForFlag
#define FLAG_HIT 0x40
#define FLAG_ENDED 0x80

#define LIFT ((MagicLiftEffect*)child)
#define FLASH ((MagicFlashEffect*)child)

// Frames of the attack
#define CHARGE_FRAME 24
#define FLASH_FRAME 30
#define TORNADO_FRAME 37
#define WIND_FRAME 53
#define LIFT_FRAME 60
#define HIT_FRAME 95
#define CALM_FRAME 105
#define SECOND_HIT_FRAME 110
#define ATTACK_FRAMES 120

void MagicUpdateAttack(void) {
    MagicTornadoEffect* effect;
    MagicTornadoEffect* child;
    MagicTornadoEffect* tornado;
    SVECTOR point;
    s32 same[NUM_BATTLE_ACTOR];
    s32 count;
    s32 value;
    s32 mask;
    s32 i;
    s32 j;
    s32 k;

    if (g_MagicTornadoFlags & TORNADO_WAITING) {
        return;
    }
    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_DETACHED;
    if (effect->frame == CHARGE_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCharge)];
        child->pos = g_MagicCasterPos;
        FLASH->spin = 300;
        FLASH->size = FLASH->growth = 0x3D7;
        FLASH->angle = 0;
        FLASH->shrink = 0x333;
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x130);
    }
    if (effect->frame == FLASH_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlash)];
        point.vx = 0;
        point.vy = 0;
        point.vz = -WEAPON_LENGTH;
        MagicGetBonePoint(WEAPON_MATRIX(g_MagicCaster), &point, &child->pos);
        FLASH->size = 0x1CCC;
    }
    if (effect->frame == TORNADO_FRAME) {
        tornado = &g_BattleDetachedSlots[BattleDetachedRegister(MagicUpdateTornado)];
        point.vx = 0;
        point.vy = 0;
        point.vz = 0;
        MagicGetBonePoint(WEAPON_MATRIX(g_MagicCaster), &point, &g_MagicCasterPos);
        tornado->pos = g_MagicCasterPos;
        tornado->velocity.vx = (effect->pos.vx - g_MagicCasterPos.vx) / 10 * 2;
        tornado->velocity.vz = (effect->pos.vz - g_MagicCasterPos.vz) / 10 * 2;
    }
    if (effect->frame == WIND_FRAME) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, AKAO_PAN_CENTER, 0x182);
    } else if (effect->frame == CALM_FRAME || (g_MagicTornadoFlags & TORNADO_CANCELLED)) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, AKAO_PAN_CENTER, SFX_NULL);
    }
    if (effect->frame == TORNADO_FRAME) {
        BattleDetachedRegister(MagicDrawSmoke);
        g_MagicTornadoPos = g_MagicCasterPos;
        g_MagicTornadoPos.pad = 600;
    }
    if (effect->frame == LIFT_FRAME) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            mask = g_MagicTargets & (1 << i);
            if (mask) {
                count = 0;
                for (j = 0; j < NUM_BATTLE_ACTOR; j++) {
                    if (i != j && g_BattleModels[i].rootTrans.vx == g_BattleModels[j].rootTrans.vx &&
                        g_BattleModels[i].rootTrans.vz == g_BattleModels[j].rootTrans.vz) {
                        same[count++] = j;
                    }
                }
                child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicLiftTarget)];
                LIFT->slot = i;
                LIFT->killed = g_BattleKilledTargetMask & (1 << i);
                for (j = 0; j < count; j++) {
                    k = same[j];
                    if (g_MagicLiftGroups[k].delay >= 0) {
                        LIFT->delay = g_MagicLiftGroups[k].delay;
                        break;
                    }
                }
                if (j >= count) {
                    LIFT->speed = -(rand() % 30 + 40);
                    LIFT->spin = 0;
                    value = rand() % 34 + 28;
                    LIFT->spinChange = value;
                    if (LIFT->speed & 1) {
                        LIFT->spinChange = -value;
                    }
                    LIFT->delay = rand() % 7 + 1;
                    LIFT->wait = 0;
                    BattleGetPartPosition(i, g_BattleModels[i].boneIndices[PART_HEAD], &point);
                    LIFT->ground = point.vy;
                    g_MagicLiftGroups[i].delay = LIFT->delay;
                    g_MagicLiftGroups[i].count = count;
                    for (k = 0; k < count; k++) {
                        g_MagicLiftGroups[i].slots[k] = same[k];
                    }
                }
            }
        }
    }
    if (effect->frame == HIT_FRAME) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if (IS_TARGET(i, mask)) {
                BattleQueueTargetImpact(i);
            }
        }
        g_MagicTornadoFlags = TORNADO_WAITING | FLAG_HIT;
    }
    if (effect->frame == SECOND_HIT_FRAME && !(g_MagicTornadoFlags & TORNADO_CANCELLED)) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if (IS_TARGET(i, mask)) {
                BattleQueueTargetImpact(i);
            }
        }
    }
    if (effect->frame >= ATTACK_FRAMES || (g_MagicTornadoFlags & TORNADO_CANCELLED)) {
        effect->startFrame = EFFECT_DONE;
        g_MagicTornadoFlags |= TORNADO_DONE | FLAG_ENDED | FLAG_HIT;
    }
    effect->frame++;
}

void MagicBeginAnimation(void) {
    s32 i;

    CURRENT_EFFECT->startFrame = EFFECT_DONE;
    BattleGetPartPosition(g_MagicCaster, FIRST_BONE(g_MagicCaster), &g_MagicCasterPos);
    g_MagicCasterPos.pad = g_BattleModels[g_MagicCaster].collisionRadius;
    BattleEntityGetCenter(g_MagicTargets, &g_BattleDetachedSlots[BattleDetachedRegister(MagicUpdateAttack)].pos);
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        g_MagicSavedTrans[i] = g_BattleModels[i].rootTrans;
        g_MagicSavedRot[i] = g_BattleModels[i].rootRot;
        g_MagicSavedFlags[i] = g_BattleModels[i].specialFlags;
        g_MagicLiftGroups[i].delay = -1;
        g_MagicLiftGroups[i].count = 0;
    }
}

// Stays for a few frames after the part of the effect that it stands for.
void MagicWaitForFlag(void) {
    MagicTornadoEffect* effect = CURRENT_EFFECT;

    if (g_MagicTornadoFlags & effect->value) {
        if (++effect->frame >= 6) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// MagicSelectPage, but it ends with the tornado and not as the last effect.
void MagicSelectTornadoPage(void) {
    g_MagicPrimBuffer = !g_DbIndex ? g_MagicPages : g_MagicPages + PAGE_SIZE;
    if (g_MagicTornadoFlags & TORNADO_DONE) {
        *g_MagicPageTask = EFFECT_DONE;
    }
}

void MagicStart(s32 targets, s32 caster) {
    g_MagicPages = (u8*)g_MagicTexture;
    g_MagicPageTask = (s32*)&g_BattleDetachedSlots[BattleDetachedRegister(MagicSelectTornadoPage)];
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    g_BattleEffectSlots[BattleEffectRegister(MagicWaitForFlag)].value = FLAG_HIT;
    BattleEffectRegister(MagicBeginAnimation);
    g_MagicTargets = targets;
    g_MagicCaster = caster;
    g_MagicTornadoFlags = 0;
}

// The second mask. An attack at the caster itself ends the tornado.
void MagicStartAlternate(s32 targets, s32 caster) {
    g_BattleEffectSlots[BattleEffectRegister(MagicWaitForFlag)].value = FLAG_ENDED;
    g_MagicTornadoFlags &= ~TORNADO_WAITING;
    if (targets == (1 << caster)) {
        g_MagicTornadoFlags |= TORNADO_CANCELLED;
    }
    g_MagicTargets = targets;
    g_MagicCaster = caster;
}
