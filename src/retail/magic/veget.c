//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "launch.h"
#include "veget.h"

// Feeding a chocobo: one of eight vegetables, a model for each kind of greens, is thrown in front of it.
#define FLOOR_SPARKLES 5
#define FLY_FRAMES 15
#define BOUNCE_FRAMES 4
#define REST_FRAMES 10
#define FADE_FRAMES 10

typedef struct {
    s16 target;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    SVECTOR rotation;
    s16 gravity;
    s16 pad1E;
} HOST_SLOT MagicThrowEffect;

typedef struct {
    SVECTOR from;
    SVECTOR to;
} MagicThrowPath;

// Work area in the scratchpad; the two have nothing to do with each other.
typedef struct {
    SVECTOR sparkle; // place of a sparkle on the floor
    MATRIX matrix;   // of the item, then of its shadow
} MagicThrowWork;

extern MagicThrowEffect g_BattleEffectSlots[];
extern MagicThrowWork* g_MagicScratch;
extern MagicThrowPath* g_MagicThrowPath;

void MagicStart(); // called without a prototype: the targets and the caster pass through

#define START_ITEM(index)                                                                                              \
    void MagicStartItem##index(void) {                                                                                 \
        g_MagicItemModel = g_MagicItem##index;                                                                         \
        MagicStart();                                                                                                  \
    }

START_ITEM(0)
START_ITEM(1)
START_ITEM(2)
START_ITEM(3)
START_ITEM(4)
START_ITEM(5)
START_ITEM(6)
START_ITEM(7)

// Five sparkles in a circle on the floor around it
#define SPAWN_FLOOR_SPARKLES(effect, angle, i)                                                                         \
    for (i = 0; i < FLOOR_SPARKLES; i++) {                                                                             \
        angle = (i << 12) / FLOOR_SPARKLES + rand() % (0x1000 / FLOOR_SPARKLES);                                       \
        g_MagicScratch->sparkle.vx = effect->pos.vx + ((rsin(angle) * 100) >> 12);                                      \
        g_MagicScratch->sparkle.vy = 0;                                                                                 \
        g_MagicScratch->sparkle.vz = effect->pos.vz + ((rcos(angle) * 100) >> 12);                                      \
        BattleSpawnSparkleEffect(&g_MagicScratch->sparkle, 0x1000, 0x1000);                                             \
    }

// Flies to its place, bounces once, lies there and fades.
void MagicDrawItem(void) {
    MagicThrowEffect* effect = CURRENT_EFFECT;
    s32 angle;
    s32 frame;
    s32 i;

    if (effect->frame == 0) {
        g_MagicItem.flags = MODEL_PRIM_PACKET_BITS | MODEL_DEPTH_CUE;
        g_MagicItem.color = 0;
        g_MagicShadow.color = 0;
        g_MagicItem.model = g_MagicItemModel;
    }
    RotMatrix(&effect->rotation, &g_MagicScratch->matrix);
    g_MagicScratch->matrix.t[0] = g_MagicShadowMatrix.t[0] = effect->pos.vx;
    g_MagicScratch->matrix.t[1] = effect->pos.vy;
    g_MagicScratch->matrix.t[2] = g_MagicShadowMatrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &g_MagicScratch->matrix, &g_MagicScratch->matrix);
    SetRotMatrix(&g_MagicScratch->matrix);
    SetTransMatrix(&g_MagicScratch->matrix);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicItem, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicShadowMatrix.t[1] = 0;
    CompMatrix(&g_BattleWorldView.m, &g_MagicShadowMatrix, &g_MagicScratch->matrix);
    SetRotMatrix(&g_MagicScratch->matrix);
    SetTransMatrix(&g_MagicScratch->matrix);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicShadow, g_CurrentDb->otShadow, 0, g_MagicPrimBuffer);
    if (g_BattlePaused) {
        return;
    }
    frame = effect->frame;
    if (frame < FLY_FRAMES) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vy += effect->gravity;
    } else {
        frame -= FLY_FRAMES;
        if (frame < BOUNCE_FRAMES) {
            if (frame == 0) {
                effect->velocity.vx /= 4;
                effect->velocity.vy = -60;
                effect->velocity.vz /= 4;
                SPAWN_FLOOR_SPARKLES(effect, angle, i);
                BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0xCC);
            }
            effect->pos.vx += effect->velocity.vx;
            effect->pos.vy += effect->velocity.vy;
            effect->pos.vz += effect->velocity.vz;
            effect->velocity.vy += 30;
        } else {
            frame -= BOUNCE_FRAMES;
            if (frame < REST_FRAMES) {
                if (frame == 0) {
                    SPAWN_FLOOR_SPARKLES(effect, angle, i);
                    effect->pos.vy = 0;
                }
            } else {
                frame -= REST_FRAMES;
                if (frame < FADE_FRAMES) {
                    if (frame == 0) {
                        g_MagicItem.flags |= MODEL_SEMI_TRANS;
                    }
                    g_MagicItem.color = g_MagicShadow.color = (frame << 12) / FADE_FRAMES;
                } else {
                    BattleQueueTargetImpact(effect->target);
                    effect->target = EFFECT_DONE;
                    return;
                }
            }
        }
    }
    effect->frame++;
}

void MagicAttachTarget(s32 target, s32 caster) {
    MagicThrowEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawItem)];

    effect->target = target;
    BattleGetPartPosition(caster, FIRST_BONE(caster), &g_MagicThrowPath->from);
    effect->pos = g_MagicThrowPath->from;
    g_MagicThrowPath->to.vx = g_BattleModels[target].rootTrans.vx -
                             ((rsin(g_BattleModels[target].rootRot.vy) *
                               (g_BattleModels[target].collisionRadius + 300)) >>
                              12);
    g_MagicThrowPath->to.vy = 0;
    g_MagicThrowPath->to.vz = g_BattleModels[target].rootTrans.vz -
                             ((rcos(g_BattleModels[target].rootRot.vy) *
                               (g_BattleModels[target].collisionRadius + 300)) >>
                              12);
    // 15 frames of flight and 4 of the bounce at a quarter of the speed make 16 steps.
    effect->velocity.vx = (g_MagicThrowPath->to.vx - g_MagicThrowPath->from.vx) / 16;
    effect->velocity.vy = -200;
    effect->velocity.vz = (g_MagicThrowPath->to.vz - g_MagicThrowPath->from.vz) / 16;
    // With this it is back on the floor after about 14 frames.
    effect->gravity = (2800 - g_MagicThrowPath->from.vy) / 98;
    effect->rotation.vx = effect->rotation.vy = effect->rotation.vz = 0;
}
