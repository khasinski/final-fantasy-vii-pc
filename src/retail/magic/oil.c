//! PSYQ=3.3 CC1=2.6.3
#include "jet.h"

#define FLAME_FRAMES 20
#define FLAME_FRAME 15
#define HIT_FRAME 40
#define PATH_FRAMES 50

extern MagicJetEffect g_BattleDetachedSlots[];
extern s16 g_MagicFlameShade;
extern ModelRenderDesc g_MagicFlame;
extern s32* g_MagicFlameModels[8];

// The vertical pillar of flames around the target.
void MagicDrawFlame(void) {
    MagicJetEffect* effect = CURRENT_EFFECT;
    MATRIX view;
    VECTOR scale;
    SVECTOR unused; // the original reserves this space
    SVECTOR rotation;
    MATRIX matrix;

    rotation.vx = 0x400;
    rotation.vy = rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    scale.vx = scale.vy = scale.vz = 0x2800;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    g_MagicFlame.model = g_MagicFlameModels[effect->frame % 8];
    g_MagicFlame.color = g_MagicFlameShade * 12;
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicFlame, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame < 8) {
            g_MagicFlameShade++;
        }
        if (effect->frame >= FLAME_FRAMES - 7) {
            g_MagicFlameShade--;
        }
        if (++effect->frame == FLAME_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdatePath(void) {
    MagicJetEffect* effect = CURRENT_EFFECT;
    MagicJetEffect* child;
    SVECTOR rotation; // unused, like `matrix`: left over, MagicUpdatePath in mizu.c turns its drops by them
    SVECTOR path;
    MATRIX matrix;
    s16 length;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawJet)];
        child->yaw = ratan2(effect->velocity.vx - effect->pos.vx, effect->velocity.vz - effect->pos.vz);
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        path.vx = child->velocity.vx = effect->velocity.vx - effect->pos.vx;
        path.vy = child->velocity.vy = effect->velocity.vy - effect->pos.vy;
        path.vz = child->velocity.vz = effect->velocity.vz - effect->pos.vz;
        length = SquareRoot0(path.vx * path.vx + path.vy * path.vy + path.vz * path.vz);
        child->length = (length << 12) / JET_BASE_LENGTH;
    }
    if (effect->frame == FLAME_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlame)];
        child->pos.vx = effect->velocity.vx;
        child->pos.vy = 0;
        child->pos.vz = effect->velocity.vz;
        BattlePlaySoundAtActor(SFX_FIRA, effect->target, 0);
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(effect->target);
    }
    if (effect->frame >= 5 && effect->frame < 9) {
        for (i = 0; i < 2; i++) {
            child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawSplash)];
            BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
            child->pos.vx += rand() % 1200 - 600;
            child->pos.vy += rand() % 1200 - 600;
            child->pos.vz += rand() % 1200 - 600;
            child->picture = 0;
        }
        child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawSplash)];
        BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
        child->pos.vx += rand() % 600 - 300;
        child->pos.vy += rand() % 600 - 300;
        child->pos.vz += rand() % 600 - 300;
        child->picture = 1;
    }
    if (++effect->frame == PATH_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}
