//! PSYQ=3.3 CC1=2.6.3
#include "tupon.h"
#include "effect_prims.h"
#include "effect_data.h"

#define MAX_HOLES 250
#define HOLE_CORNERS 6

typedef struct {
    s32 interp;
    s32 flags;
} TuponHoleWork;

extern TuponEffect g_BattleEffectSlots[];
extern ModelWork* g_MagicFallWork;
extern TuponHoleWork* g_MagicHoleWork;
extern ProjectWork* g_MagicGrainWork;
extern s32 g_MagicHoleCount;
SVECTOR g_MagicHoles[MAX_HOLES][HOLE_CORNERS];

// Smoke where something hits the sky: A in the view of the scene, for a piece of the ground, B in that of the battle,
// for a target. Both are declared with a result that they never set: with void the compiler would fill the delay slot
// of the last branch. The cast of frameCount is needed by the compiler too.
s32 MagicDrawSubSmokeA(MagicParticle* effect) {
    MagicSetSpriteMatrix(&effect->pos, effect->scale, -1000);
    g_MagicSmokeDescA.frameIndex = effect->frame;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicSmokeDescA, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame >= (u8)g_MagicSmokeAnim.frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
    return 0;
}

s32 MagicDrawSubSmokeB(MagicParticle* effect) {
    BattleSetBillboardMatrix(&effect->pos, effect->scale, -1000);
    g_MagicSmokeDescB.frameIndex = effect->frame;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicSmokeDescB, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame >= (u8)g_MagicSmokeAnim.frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
    return 0;
}

// A piece of the ground that falls into the sky and bounces there once.
void MagicUpdateFallingGround(MagicParticle* effect) {
    MagicParticle* smoke;

    g_MagicFallWork->rotation.vx = effect->rotX << 4;
    g_MagicFallWork->rotation.vy = effect->rotY << 4;
    g_MagicFallWork->rotation.vz = effect->rotZ << 4;
    RotMatrixYXZ(&g_MagicFallWork->rotation, &g_MagicFallWork->matrix);
    g_MagicFallWork->matrix.t[0] = effect->pos.vx;
    g_MagicFallWork->matrix.t[1] = effect->pos.vy;
    g_MagicFallWork->matrix.t[2] = effect->pos.vz;
    g_MagicFallWork->scale.vx = g_MagicFallWork->scale.vy = g_MagicFallWork->scale.vz = effect->scale;
    ScaleMatrix(&g_MagicFallWork->matrix, &g_MagicFallWork->scale);
    CompMatrix(&g_MagicView, &g_MagicFallWork->matrix, &g_MagicFallWork->matrix);
    MagicDrawDebrisModel(&g_MagicFallWork->matrix, effect->startFrame, effect->uvOffset);
    if (!g_BattlePaused) {
        effect->pos.vy += effect->velocity.vy;
        if (effect->pos.vy <= SKY_HEIGHT) {
            smoke = MagicAddParticle((MagicParticleTask)MagicDrawSubSmokeA);
            if (smoke != NULL) {
                smoke->pos.vx = effect->pos.vx;
                smoke->pos.vy = SKY_HEIGHT;
                smoke->pos.vz = effect->pos.vz;
                smoke->scale = rand() % 0x5000 + 0x3000;
            }
            effect->frame++;
            if (effect->frame == 1) {
                effect->pos.vy = SKY_HEIGHT;
                effect->velocity.vy = rand() % 200 + 100;
            } else {
                effect->startFrame = EFFECT_DONE;
            }
        } else {
            effect->velocity.vy = ((effect->velocity.vy * 31) >> 5) - 50;
            effect->rotX += 1;
            effect->rotY += 8;
            effect->rotZ += 16;
        }
    }
}

// The black holes that the pieces leave in the ground, two quads for every hexagon.
void MagicDrawHoles(void) {
    TuponEffect* effect = CURRENT_EFFECT;
    POLY_F4* poly = g_BattlePrim;
    s32 i;

    SetRotMatrix(&g_MagicView);
    SetTransMatrix(&g_MagicView);
    for (i = 0; i < g_MagicHoleCount; i++) {
        RotTransPers4(&g_MagicHoles[i][1], &g_MagicHoles[i][2], &g_MagicHoles[i][0], &g_MagicHoles[i][3],
                      (s32*)&poly->x0, (s32*)&poly->x1, (s32*)&poly->x2, (s32*)&poly->x3, &g_MagicHoleWork->interp,
                      &g_MagicHoleWork->flags);
        if (!(g_MagicHoleWork->flags & GTE_CLIP_FLAGS)) {
            setlen(poly, 5);
            PRIM_WORD(poly->r0) = PRIM_POLY_F4 << 24;
            AddPrim(OT_BACK, poly);
            poly++;
        }
        RotTransPers4(&g_MagicHoles[i][0], &g_MagicHoles[i][3], &g_MagicHoles[i][5], &g_MagicHoles[i][4],
                      (s32*)&poly->x0, (s32*)&poly->x1, (s32*)&poly->x2, (s32*)&poly->x3, &g_MagicHoleWork->interp,
                      &g_MagicHoleWork->flags);
        if (!(g_MagicHoleWork->flags & GTE_CLIP_FLAGS)) {
            setlen(poly, 5);
            PRIM_WORD(poly->r0) = PRIM_POLY_F4 << 24;
            AddPrim(OT_BACK, poly);
            poly++;
        }
    }
    g_BattlePrim = poly;
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame >= 45) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A falling grain of earth, a sprite of one pixel. Nothing in the effect starts it.
void MagicUpdateGrain(MagicParticle* effect) {
    POLY_FT4* poly = g_BattlePrim;
    u32 color = FT4_GREY;

    g_MagicGrainWork->otz = RotTransPers(&effect->pos, (s32*)&poly->x0, &g_MagicGrainWork->p, &g_MagicGrainWork->flag);
    if (!(g_MagicGrainWork->flag & GTE_CLIP_FLAGS)) {
        setlen(poly, 9);
        PRIM_WORD(poly->r0) = color;
        PRIM_WORD(poly->x1) = PRIM_WORD(poly->x0) + 1;
        PRIM_WORD(poly->x2) = PRIM_WORD(poly->x0) + 0x10000;
        PRIM_WORD(poly->x3) = PRIM_WORD(poly->x0) + 0x10001;
        PRIM_HALF(poly->u0) = effect->uvOffset;
        PRIM_HALF(poly->u1) = effect->uvOffset + 1;
        PRIM_HALF(poly->u2) = effect->uvOffset + 0x100;
        PRIM_HALF(poly->u3) = effect->uvOffset + 1; // Original bug: should be + 0x101
        poly->tpage = TPAGE(2, 1, 896, 0);
        AddPrim(&g_CurrentDb->ot[g_MagicGrainWork->otz >> 2], poly);
        g_BattlePrim = poly + 1;
    }
    if (!g_BattlePaused) {
        effect->frame++;
        effect->pos.vy += effect->velocity.vy;
        if (effect->pos.vy <= SKY_HEIGHT) {
            effect->startFrame = EFFECT_DONE;
        } else {
            effect->velocity.vy = ((effect->velocity.vy * 15) >> 4) - 50;
        }
    }
}

// Breaks five pieces per frame out of the ground, each with a hole of its size.
void MagicSpawnFallingGround(void) {
    TuponEffect* effect = CURRENT_EFFECT;
    MagicParticle* piece;
    s32 angle;
    s32 radius;
    s32 x;
    s32 z;
    s32 corner;
    s32 i;

    if (!g_BattlePaused) {
        for (i = 0; i < 5; i++) {
            piece = MagicAddParticle(MagicUpdateFallingGround);
            piece->startFrame = rand() % 3;
            angle = rand() & 0xFFF;
            radius = rand() % 7000 + 3000;
            x = (radius * rsin(angle)) >> 12;
            z = (radius * rcos(angle)) >> 12;
            piece->pos.vx = x;
            piece->pos.vy = 0;
            piece->velocity.vy = 0;
            piece->pos.vz = z + SUMMON_DISTANCE;
            *(s32*)&piece->rotX = rand() & 0xFFFFFF; // rand has 15 bits: rotZ starts at 0
            piece->scale = rand() % 0x600 + 0x100;
            piece->uvOffset = (u8)((x + 10000) / 250) | ((u8)((z + 10000) / 250) << 8);
            radius = (piece->scale * 625) >> 9;
            for (corner = 0; corner < HOLE_CORNERS; corner++) {
                angle = corner * (0x1000 / HOLE_CORNERS) + rand() % 512;
                g_MagicHoles[g_MagicHoleCount][corner].vx = ((radius * rsin(angle)) >> 12) + x;
                g_MagicHoles[g_MagicHoleCount][corner].vy = 0;
                g_MagicHoles[g_MagicHoleCount][corner].vz = ((radius * rcos(angle)) >> 12) + z + SUMMON_DISTANCE;
            }
            g_MagicHoleCount++;
        }
        effect->frame++;
        if (effect->frame >= 50) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A target falls into the sky too. It bounces once, the second impact deals the damage.
void MagicUpdateFallingTarget(void) {
    TuponEffect* effect = CURRENT_EFFECT;
    BattleModel* model;
    MagicParticle* smoke;
    s32 angle;
    s32 i;

    if (!g_BattlePaused) {
        model = &g_BattleModels[effect->startFrame];
        effect->velocity.vy -= 50;
        model->rootTrans.vy += effect->velocity.vy;
        if (model->rootTrans.vy - model->collisionRadius <= SKY_HEIGHT) {
            model->rootTrans.vy = model->collisionRadius + SKY_HEIGHT;
            for (i = 0; i < 5; i++) {
                smoke = MagicAddParticle((MagicParticleTask)MagicDrawSubSmokeB);
                angle = i * (0x1000 / 5) + rand() % (0x1000 / 5);
                smoke->pos.vx = model->rootTrans.vx + ((model->collisionRadius * rsin(angle)) >> 12);
                smoke->pos.vy = SKY_HEIGHT;
                smoke->pos.vz = model->rootTrans.vz + ((model->collisionRadius * rcos(angle)) >> 12);
                smoke->scale = rand() % 0x5000 + 0x3000;
            }
            if (effect->frame == 0) {
                effect->velocity.vy = rand() % 200 + 200;
                effect->frame++;
            } else {
                BattleQueueTargetImpact(effect->startFrame);
                effect->startFrame = EFFECT_DONE;
            }
        }
    }
}

void MagicDropTarget(s32 target, s32 caster) {
    TuponEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateFallingTarget)];

    effect->startFrame = target;
    effect->velocity.vy = 0;
}
