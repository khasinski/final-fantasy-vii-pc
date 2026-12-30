//! PSYQ=3.3 CC1=2.6.3
#include "napalm.h"

#define EXPLOSION_FRAMES 30

extern s16 g_MagicExplosionLevel;
extern ModelRenderDesc g_MagicExplosion;
extern s32 g_MagicExplosionDiscModel[];
extern s32 g_MagicExplosionCrownModel[];
extern s32 g_MagicExplosionFromModel[];
#undef g_MagicExplosionFrom
#define g_MagicExplosionFrom ((SVECTOR*)(g_MagicExplosionFromModel + 1)) // those in the model
extern s32 g_MagicExplosionToModel[];
#undef g_MagicExplosionTo
#define g_MagicExplosionTo ((SVECTOR*)(g_MagicExplosionToModel + 1)) // those in the model

#ifndef EXPLOSION_BODY_FLAGS
#define EXPLOSION_BODY_FLAGS (MODEL_NO_CULL | MODEL_SEMI_TRANS) // rocket has a solid one
#endif

// The explosion on the ground: a dome that turns, grows and becomes a mushroom cloud, with a crown and a disc.
void MagicDrawExplosion(void) {
    MATRIX world;
    MATRIX view;
    SVECTOR angles;
    SVECTOR tail; // unused, like the two below: left over, MagicDrawMissile in missile_draw.c has them for its tail
    SVECTOR puff;
    SVECTOR step;
    VECTOR scale;
    MagicNapalmEffect* effect = CURRENT_EFFECT;
    MagicNapalmEffect* dust;
    SVECTOR* from;
    SVECTOR* to;
    SVECTOR* vertices;
    SVECTOR* a;
    SVECTOR* b;
    SVECTOR* vertex;
    s16 count;
    s16 radius;
    s16 angle;
    s16 i;

    angles.vy = effect->frame * 0x20;
    angles.vx = angles.vz = 0;
    RotMatrix(&angles, &world);
    scale.vx = scale.vy = scale.vz = effect->frame * 400 + 0x1000;
    ScaleMatrix(&world, &scale);
    world.t[0] = effect->pos.vx;
    world.t[1] = effect->pos.vy;
    world.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicExplosion.flags = EXPLOSION_BODY_FLAGS;
    g_MagicExplosion.model = g_MagicExplosionModel;
    g_MagicExplosion.color = g_MagicExplosionLevel << 4;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicExplosion, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicExplosion.flags = MODEL_NO_CULL | MODEL_SEMI_TRANS;
    g_MagicExplosion.model = g_MagicExplosionCrownModel;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicExplosion, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicExplosion.flags = MODEL_DEPTH_CUE | MODEL_NO_CULL | MODEL_SEMI_TRANS;
    g_MagicExplosion.model = g_MagicExplosionDiscModel;
    g_MagicExplosion.color = 0x1000 - g_MagicExplosionLevel * 0x200;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicExplosion, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        from = g_MagicExplosionFrom;
        to = g_MagicExplosionTo;
        vertices = MODEL_VERTICES(g_MagicExplosionModel);
        count = g_MagicExplosionModel[0];
        count /= 8; // in two steps: with MODEL_VERTEX_COUNT it does not match
        for (i = 0; i < count; i++) {
            a = &from[i];
            b = &to[i];
            vertex = &vertices[i];
            vertex->vx = a->vx + (b->vx - a->vx) * effect->frame / EXPLOSION_FRAMES;
            vertex->vy = a->vy + (b->vy - a->vy) * effect->frame / EXPLOSION_FRAMES;
            vertex->vz = a->vz + (b->vz - a->vz) * effect->frame / EXPLOSION_FRAMES;
        }
        if (effect->frame < 22) {
            radius = effect->frame * 80;
            for (i = 0; i < 4; i++) {
                angle = rand() % 0x1000;
                dust = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawDust)];
                dust->pos.vx = effect->pos.vx + (rcos(angle) * radius >> 12);
                dust->pos.vz = effect->pos.vz + (rsin(angle) * radius >> 12);
                dust->pos.vy = -150;
                dust->type = PUFF_DUST;
            }
        }
        g_BattleCameraTarget.vy += effect->frame % 2 * 16 - 8;
        if (effect->frame >= EXPLOSION_FRAMES - 7) {
            // Original bug: one for all explosions and never set back, wrong if several units are hit
            g_MagicExplosionLevel--;
        }
        effect->frame++;
        if (effect->frame == EXPLOSION_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
