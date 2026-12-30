//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "effect_data.h"
#include "effect_prims.h"
#include "daichi.h"

// Two ribbons of light, one each way round, wind in towards the target along the ground, then up around it, and leave
// sparkles behind.
#define RIBBON_LENGTH 21
#define RIBBON_HALF_WIDTH 100
#define RIBBON_RADIUS 3000
#define RIBBON_SPEED 83
#define RIBBON_ARC 128000 // how far a point goes in a step: divided by the radius it is the angle

// A ribbon takes two steps a frame.
#define CLOSE_STEPS 30
#define RISE_STEPS 60
#define RISE_HEIGHT 2000
#define SHRINK_STEP 40 // of the rise: the ribbon gets shorter after it

#define SPARKLE_SPREAD 300
#define HIT_FRAME 15 // the ribbons have closed in

#define RIBBON_TPAGE PAGE(1, 832, 0)

// The ribbon's latest points; next is where the coming one goes.
typedef struct {
    s16 next;
    s16 count; // of the quads between them
    SVECTOR points[RIBBON_LENGTH];
} MagicRibbon;

typedef struct {
    s16 startFrame; // of the attack: its target
    s16 frame;      // of a ribbon: its step
    MagicRibbon* ribbon;
    SVECTOR pos;
    s16 radius;
    s16 speed;
    s16 angle;
    s16 pad16[5];
} HOST_SLOT MagicRibbonEffect;

// The renderer's variables, in the scratchpad.
typedef struct {
    SVECTOR vertices[4];
    s32 otz;
    s32 p;
    s32 flag;
    s32 color;
} MagicRibbonWork;

extern MagicRibbonEffect g_BattleEffectSlots[];
s32 g_MagicRibbonCount;
extern SpriteRenderDesc g_MagicSparkle;
extern MagicRibbonWork* g_MagicRibbonWork;
extern SVECTOR* g_MagicRibbonPoint;
s32 g_MagicRibbonAngle;
MagicRibbon g_MagicRibbons[965];

void MagicDrawSparkle(void) {
    MagicRibbonEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x1000, 0);
    g_MagicSparkle.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSparkle, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame >= (u8)g_MagicSparkles.frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A strip of quads through the points, with a rounded picture at both ends.
void MagicDrawRibbon(MagicRibbon* ribbon, s32 level) {
    POLY_FT4* poly;
    s32 shade;
    s32 index;
    s32 next;
    s32 i;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    shade = (level * 0x80) >> 12;
    g_MagicRibbonWork->color = FT4_CODE_TRANS | (shade << 16) | (shade << 8) | shade;
    index = (ribbon->next + RIBBON_LENGTH - ribbon->count - 1) % RIBBON_LENGTH;
    poly = g_MagicPrimBuffer;
    for (i = 0; i < ribbon->count; i++) {
        g_MagicRibbonWork->vertices[0].vx = ribbon->points[index].vx;
        g_MagicRibbonWork->vertices[0].vy = ribbon->points[index].vy - RIBBON_HALF_WIDTH;
        g_MagicRibbonWork->vertices[0].vz = ribbon->points[index].vz;
        g_MagicRibbonWork->vertices[1].vx = ribbon->points[index].vx;
        g_MagicRibbonWork->vertices[1].vy = ribbon->points[index].vy + RIBBON_HALF_WIDTH;
        g_MagicRibbonWork->vertices[1].vz = ribbon->points[index].vz;
        next = (index + 1) % RIBBON_LENGTH;
        g_MagicRibbonWork->vertices[2].vx = ribbon->points[next].vx;
        g_MagicRibbonWork->vertices[2].vy = ribbon->points[next].vy - RIBBON_HALF_WIDTH;
        g_MagicRibbonWork->vertices[2].vz = ribbon->points[next].vz;
        g_MagicRibbonWork->vertices[3].vx = ribbon->points[next].vx;
        g_MagicRibbonWork->vertices[3].vy = ribbon->points[next].vy + RIBBON_HALF_WIDTH;
        g_MagicRibbonWork->vertices[3].vz = ribbon->points[next].vz;
        g_MagicRibbonWork->otz = RotAverage4(&g_MagicRibbonWork->vertices[0], &g_MagicRibbonWork->vertices[1],
                                             &g_MagicRibbonWork->vertices[2], &g_MagicRibbonWork->vertices[3],
                                             (s32*)&poly->x0, (s32*)&poly->x1, (s32*)&poly->x2, (s32*)&poly->x3,
                                             &g_MagicRibbonWork->p, &g_MagicRibbonWork->flag);
        if (!(g_MagicRibbonWork->flag & GTE_CLIP_FLAGS)) {
            setlen(poly, 9);
            PRIM_WORD(poly->r0) = g_MagicRibbonWork->color;
            if (i == 0) {
                PRIM_HALF(poly->u0) = UV(64, 63);
                PRIM_HALF(poly->u1) = UV(127, 63);
                PRIM_HALF(poly->u2) = UV(64, 0);
                PRIM_HALF(poly->u3) = UV(127, 0);
            } else if (i == ribbon->count - 1) {
                PRIM_HALF(poly->u0) = UV(64, 0);
                PRIM_HALF(poly->u1) = UV(127, 0);
                PRIM_HALF(poly->u2) = UV(64, 63);
                PRIM_HALF(poly->u3) = UV(127, 63);
            } else {
                PRIM_HALF(poly->u0) = UV(0, 0);
                PRIM_HALF(poly->u1) = UV(63, 0);
                PRIM_HALF(poly->u2) = UV(0, 63);
                PRIM_HALF(poly->u3) = UV(63, 63);
            }
            poly->clut = PALETTE(1);
            poly->tpage = RIBBON_TPAGE;
            AddPrim(&g_CurrentDb->ot[g_MagicRibbonWork->otz >> 2], poly);
            poly++;
        }
        index = next;
    }
    g_MagicPrimBuffer = poly;
}

void MagicUpdateRibbon(void) {
    MagicRibbonEffect* effect = CURRENT_EFFECT;
    MagicRibbonEffect* sparkle;
    s32 level;
    s32 ratio;
    s32 height;
    s32 frame;
    s32 i;

    if (effect->frame == 0) {
        // A mistake of the original: only this point is not moved to effect->pos.
        effect->ribbon->points[0].vx = (effect->radius * rcos(effect->angle)) >> 12;
        effect->ribbon->points[0].vy = 0;
        effect->ribbon->points[0].vz = (-effect->radius * rsin(effect->angle)) >> 12;
        effect->ribbon->count = 0;
        effect->ribbon->next = 1;
    }
    if (!g_BattlePaused) {
        for (i = 0; i < 2; i++) {
            effect->angle += RIBBON_ARC / effect->radius;
            frame = effect->frame;
            if (frame < CLOSE_STEPS) {
                effect->radius += effect->speed;
                ratio = (frame << 12) / CLOSE_STEPS;
                if (effect->ribbon->count < RIBBON_LENGTH - 1) {
                    effect->ribbon->count++;
                }
                height = 0;
                level = ratio;
            } else if ((frame -= CLOSE_STEPS) < RISE_STEPS) {
                ratio = (frame << 12) / RISE_STEPS;
                height = -(ratio * RISE_HEIGHT) >> 12;
                if (frame > SHRINK_STEP) {
                    if (effect->ribbon->count > 0) {
                        effect->ribbon->count--;
                    }
                }
                level = (effect->ribbon->count << 12) / (RIBBON_LENGTH - 1);
            } else {
                effect->startFrame = EFFECT_DONE;
                return;
            }
            effect->ribbon->points[effect->ribbon->next].vx = g_MagicRibbonPoint->vx =
                effect->pos.vx + ((effect->radius * rcos(effect->angle)) >> 12);
            effect->ribbon->points[effect->ribbon->next].vy = g_MagicRibbonPoint->vy = height;
            effect->ribbon->points[effect->ribbon->next].vz = g_MagicRibbonPoint->vz =
                effect->pos.vz - ((effect->radius * rsin(effect->angle)) >> 12);
            effect->ribbon->next = (effect->ribbon->next + 1) % RIBBON_LENGTH;
            effect->frame++;
        }
        for (i = 0; i < 1; i++) {
            sparkle = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSparkle)];
            sparkle->pos.vx = g_MagicRibbonPoint->vx + (rand() % (SPARKLE_SPREAD * 2) - SPARKLE_SPREAD);
            sparkle->pos.vy = g_MagicRibbonPoint->vy + (rand() % (SPARKLE_SPREAD * 2) - SPARKLE_SPREAD);
            sparkle->pos.vz = g_MagicRibbonPoint->vz + (rand() % (SPARKLE_SPREAD * 2) - SPARKLE_SPREAD);
        }
    }
    // While the battle is paused the level is not set, a mistake of the original.
    MagicDrawRibbon(effect->ribbon, level);
}

void MagicUpdateLight(void) {
    MagicRibbonEffect* effect = CURRENT_EFFECT;
    MagicRibbonEffect* ribbon;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        ribbon = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateRibbon)];
        ribbon->pos = effect->pos;
        ribbon->radius = RIBBON_RADIUS;
        ribbon->speed = -RIBBON_SPEED;
        ribbon->ribbon = &g_MagicRibbons[g_MagicRibbonCount++];
        ribbon->angle = g_MagicRibbonAngle;
    }
    if (effect->frame == 0) {
        ribbon = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateRibbon)];
        ribbon->pos = effect->pos;
        ribbon->radius = -RIBBON_RADIUS;
        ribbon->speed = RIBBON_SPEED;
        ribbon->ribbon = &g_MagicRibbons[g_MagicRibbonCount++];
        ribbon->angle = g_MagicRibbonAngle;
        g_MagicRibbonAngle ^= 0x800;
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(effect->startFrame);
    }
    if (effect->frame == HIT_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicSpawnLight(s32 target, s32 caster) {
    MagicRibbonEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateLight)];

    effect->startFrame = target;
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->pos);
}
