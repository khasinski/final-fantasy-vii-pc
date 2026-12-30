//! PSYQ=3.3 CC1=2.6.3
#include "geki2.h"

// Frames of the attack
#define BREAK_FRAME 5
#define SPREAD_END 20 // until then stones and dust fly up, further and further away
#define SHOCK_START 25
#define SHOCK_END 29
#define HIT_FRAME 26
#define IMPACTS_END 30
#define PUFFS_END 37
#define BRIGHTEN_FRAME 39
#define SHAKE_FRAMES 48
#define ATTACK_FRAMES 55
#define RING_COUNT 7

extern VECTOR g_MagicShockScale;
extern SVECTOR g_MagicShockRotation;
extern ModelRenderDesc g_MagicShock;
extern s16 g_MagicRingScales[8];
extern s16 g_MagicRingHeights[8];

// Flies up and fades. It has a slot of the other list.
void MagicDrawStone(void) {
    MagicQuakeEffect* effect = CURRENT_DETACHED;

    BattleSetBillboardMatrix(&effect->pos, 0x2000, 0);
    g_MagicStone.frameIndex = effect->kind;
    g_MagicStone.color.r = g_MagicStone.color.g = g_MagicStone.color.b = (rcos(effect->frame << 6) * 128) >> 12;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicStone, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->pos.vy -= 300;
        if (++effect->frame == 16) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawShock(void) {
    MATRIX view;
    MATRIX matrix;
    MagicQuakeEffect* effect = CURRENT_EFFECT;

    RotMatrixYXZ(&g_MagicShockRotation, &matrix);
    g_MagicShockScale.vx = g_MagicShockScale.vz = effect->frame * 400 + 0x800;
    g_MagicShockScale.vy = ((rcos(effect->frame * 68) * 0x400) >> 12) + 0x400;
    ScaleMatrix(&matrix, &g_MagicShockScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicShock.color = (rcos(effect->frame * 68) * 128) >> 12;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicShock, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == 15) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdateQuake(void) {
    MagicQuakeEffect* effect = CURRENT_EFFECT;
    MagicQuakeEffect* child;
    SVECTOR speed; // unused, like the two below: left over, MagicUpdateFlames in kaen2_ball.c throws flames with them
    SVECTOR rotation;
    MATRIX matrix;
    s16 radius;
    s16 angle;
    s16 i;
    s16 j;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == BREAK_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDome)];
        child->pos.vx = 0;
        child->pos.vy = 0;
        child->pos.vz = 0;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawTube)];
        child->pos.vx = 0;
        child->pos.vy = 0;
        child->pos.vz = 0;
        for (i = 0; i < RING_COUNT; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRing)];
            child->pos.vx = 0;
            child->pos.vy = g_MagicRingHeights[i];
            child->pos.vz = 0;
            child->scale = g_MagicRingScales[i];
            child->speed = g_MagicRingScales[i] / 3;
        }
    }
    if (effect->frame >= BREAK_FRAME && effect->frame < SPREAD_END && effect->frame % 3 == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawColumn)];
        child->pos.vx = 0;
        child->pos.vy = 0;
        child->pos.vz = 0;
    }
    if (effect->frame >= BREAK_FRAME && effect->frame < SPREAD_END) {
        radius = effect->frame * 360;
        for (i = 0; i < 2; i++) {
            child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawStone)];
            angle = rand() % 4096;
            child->pos.vx = (rcos(angle) * radius) >> 12;
            child->pos.vz = (rsin(angle) * radius) >> 12;
            child->pos.vy = 0;
            child->kind = rand() % 6;
        }
        for (i = 0; i < 8; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDust)];
            angle = rand() % 4096;
            child->pos.vx = (rcos(angle) * radius) >> 12;
            child->pos.vz = (rsin(angle) * radius) >> 12;
            child->pos.vy = 0;
            child->velocity.vx = 0;
            child->velocity.vy = -200;
            child->velocity.vz = 0;
        }
    }
    if (effect->frame == SHOCK_START) {
        BattlePlaySoundAtActor(SFX_BLAST, -1, AKAO_PAN_CENTER);
    }
    if (effect->frame >= SHOCK_START && effect->frame < SHOCK_END && effect->frame % 2 == 0) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawShock)];
                BattleGetPartPosition(i, FIRST_BONE(i), &child->pos);
                child->pos.vy = 0;
            }
        }
    }
    if (effect->frame >= HIT_FRAME && effect->frame < IMPACTS_END) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            for (j = 0; j < 2; j++) {
                if ((g_MagicTargets >> i) & 1) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawImpactExact)];
                    BattleGetPartPosition(i, FIRST_BONE(i), &child->pos);
                    child->pos.vx += -600 + rand() % 1200;
                    child->pos.vy += -600 + rand() % 1200;
                    child->pos.vz += -600 + rand() % 1200;
                }
            }
        }
    }
    if (effect->frame >= HIT_FRAME && effect->frame < PUFFS_END) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                for (j = 0; j < 2; j++) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuff)];
                    BattleGetPartPosition(i, FIRST_BONE(i), &child->pos);
                    child->speed = rand() % 200 + 500;
                    child->pos.vy = -child->speed - 200;
                    child->angle = 320;
                    child->velocity.vx = 0;
                    child->velocity.vy = rand();
                    child->velocity.vz = 0;
                }
            }
        }
    }
    if (effect->frame == HIT_FRAME) {
        HIT_TARGETS();
    }
    if (effect->frame < SHAKE_FRAMES) {
        g_BattleCameraTarget.vy += 32 - effect->frame % 2 * 64;
    }
    if (effect->frame == BRIGHTEN_FRAME) {
        BattleStartStageFade(0, 16);
    }
    if (++effect->frame == ATTACK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}
