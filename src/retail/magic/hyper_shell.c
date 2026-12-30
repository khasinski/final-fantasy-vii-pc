//! PSYQ=3.3 CC1=2.6.3
#include "hyper.h"

// Moves the vertices of a model from one shape towards another.
#define MORPH_MODEL(model, fromShape, toShape)                                                                         \
    from = fromShape;                                                                                                  \
    to = toShape;                                                                                                      \
    vertices = MODEL_VERTICES(model);                                                                                  \
    for (i = 0; i < VERTEX_COUNT; i++) {                                                                               \
        a = &from[i];                                                                                                  \
        b = &to[i];                                                                                                    \
        vertex = &vertices[i];                                                                                         \
        vertex->vx = a->vx + (b->vx - a->vx) * frame / SHELL_FRAMES;                                                   \
        vertex->vy = a->vy + (b->vy - a->vy) * frame / SHELL_FRAMES;                                                   \
        vertex->vz = a->vz + (b->vz - a->vz) * frame / SHELL_FRAMES;                                                   \
    }

// The shell, a flat bell, swells to a tall one and breaks.
void MagicDrawShell(void) {
    MATRIX world;
    MATRIX spin; // unused: left over, MagicDrawShards in hyper_petal.c turns the shards by it
    MATRIX view;
    MagicJumpEffect* effect = CURRENT_EFFECT;
    MagicJumpEffect* shards;
    SVECTOR* vertices;
    SVECTOR* from;
    SVECTOR* to;
    SVECTOR* a;
    SVECTOR* b;
    SVECTOR* vertex;
    s16 i;
    s16 frame;

    RotMatrixYXZ(&g_MagicShellAngles, &world);
    g_MagicShellScale.vx = g_MagicShellScale.vy = g_MagicShellScale.vz = effect->frame * 200 + 0x2000;
    ScaleMatrix(&world, &g_MagicShellScale);
    world.t[0] = effect->pos.vx;
    world.t[1] = effect->pos.vy;
    world.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicShell.model = g_MagicShellInner;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicShell, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicShell.model = g_MagicShellOuter;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicShell, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicShell.model = g_MagicShellCore;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicShell, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        frame = effect->frame;
        MORPH_MODEL(g_MagicShellInner, g_MagicInnerFrom, g_MagicInnerTo);
        MORPH_MODEL(g_MagicShellOuter, g_MagicOuterFrom, g_MagicOuterTo);
        effect->frame++;
        if (effect->frame == SHELL_FRAMES) {
            shards = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawShards)];
            shards->pos.vx = effect->pos.vx;
            shards->pos.vy = effect->pos.vy;
            shards->pos.vz = effect->pos.vz;
            // Original bug: MagicUpdateAttack does not set the caster here, so the sound comes from actor 0.
            BattlePlaySoundAtActor(0x98, effect->caster, 0);
            effect->startFrame = EFFECT_DONE;
        }
    }
}
