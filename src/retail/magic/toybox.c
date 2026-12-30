//! PSYQ=3.3 CC1=2.6.3
#include "toybox.h"
#include "draw_model.h"
#include "attack_target.h"
#include "geometry.h"

// A hammer swings down on the targets from the caster's side, or one of three toys drops on them from above: a weight,
// a fat chocobo or a house. Flashes fly off where the hammer lands, dust where a toy does.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 angle; // of the hammer in its swing; of a toy: the way it faces
    s16 spin;
    s16 yaw;
    s16 size;
    s16 growth;
    s16 offset; // of the hammer: from the targets towards the caster; of a toy: its height, negative above the ground
    s16 fall;   // of the hammer: its height; of a toy: its speed
    s16 pad1A[3];
} HOST_SLOT MagicToyEffect;

// The ring that flashes or dust start in, or one of them.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 radius; // of the ring: for the dust the outer one, for the flashes the middle one
    s16 inner;  // for the dust the inner radius, for the flashes half the width of the ring
    s16 pad10;
    s16 scale;
    s16 speed;     // of what starts in the ring
    s16 velocityX; // of a flash or a puff of dust
    s16 velocityZ;
    s16 pad1A[3];
} HOST_SLOT MagicRingEffect;

extern MagicToyEffect g_BattleEffectSlots[];

#define LAND_FRAME 6 // of a toy
#define HIT_FRAME 16
#define TOY_FRAMES 26

#define HAMMER_EFFECT MagicToyEffect
#define HAMMER_MODEL g_MagicHammerModel
#define HAMMER_HIT()                                                                                                   \
    {                                                                                                                  \
        s32 i;                                                                                                         \
        HIT_TARGETS();                                                                                                 \
    }
#include "hammer.c"

void MagicDrawToy(void) {
    MagicToyEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    s32 i;

    rotation.vx = 0;
    rotation.vy = effect->angle;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy + effect->offset;
    matrix.t[2] = effect->pos.vz;
    scale.vx = scale.vy = scale.vz = effect->size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicToyModel, MODEL_DEPTH_CUE | MODEL_PRIM_PACKET_BITS, 0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= TOY_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame == HIT_FRAME) {
            HIT_TARGETS();
        }
        if (effect->frame < LAND_FRAME) {
            effect->offset += effect->fall;
        }
        if (effect->frame == LAND_FRAME) {
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0xA6);
        }
        effect->frame++;
    }
}

// A flash that dies down to brown while it flies off along the ground, as in hanmmer.c.
void MagicDrawBurst(void) {
    MagicRingEffect* effect = (MagicRingEffect*)CURRENT_EFFECT;

    g_MagicBurst.u = effect->frame * 32;
    BattleSetBillboardMatrix(&effect->pos, effect->scale, 0);
    g_MagicPrimBuffer = BattleEffectSpriteAdd(&g_MagicBurst, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 7) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocityX;
        effect->pos.vz += effect->velocityZ;
        effect->frame++;
    }
}

void MagicDrawDust(void) {
    MagicRingEffect* effect = (MagicRingEffect*)CURRENT_EFFECT;

    g_MagicDust.frameIndex = effect->frame;
    BattleSetBillboardMatrix(&effect->pos, effect->scale, 0);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicDust, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 11) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocityX;
        effect->pos.vz += effect->velocityZ;
        effect->frame++;
    }
}

// In four frames a dozen each start at a random place of the ring and fly outwards.
#define UPDATE_RING(function, draw, firstFrame, radius)                                                                \
    void function(void) {                                                                                              \
        MagicRingEffect* effect = (MagicRingEffect*)CURRENT_EFFECT;                                                    \
        MagicRingEffect* child;                                                                                        \
        VECTOR direction;                                                                                              \
        s32 distance;                                                                                                  \
        s32 speed;                                                                                                     \
        s32 i;                                                                                                         \
                                                                                                                       \
        if (g_BattlePaused) {                                                                                          \
            return;                                                                                                    \
        }                                                                                                              \
        if (effect->frame >= firstFrame && effect->frame < firstFrame + 4) {                                           \
            for (i = 0; i < 12; i++) {                                                                                 \
                child = (MagicRingEffect*)&g_BattleEffectSlots[BattleEffectRegister(draw)];                            \
                direction.vx = rand() % 0x1000 - 0x800;                                                                \
                direction.vy = 0;                                                                                      \
                direction.vz = rand() % 0x1000 - 0x800;                                                                \
                VectorNormal(&direction, &direction);                                                                  \
                distance = radius;                                                                                     \
                child->pos.vx = effect->pos.vx + FIXED_MUL(distance, direction.vx);                                    \
                child->pos.vy = effect->pos.vy;                                                                        \
                child->pos.vz = effect->pos.vz + FIXED_MUL(distance, direction.vz);                                    \
                child->scale = effect->scale;                                                                          \
                speed = effect->speed + rand() % 32;                                                                   \
                child->velocityX = FIXED_MUL(speed, direction.vx);                                                     \
                child->velocityZ = FIXED_MUL(speed, direction.vz);                                                     \
            }                                                                                                          \
        }                                                                                                              \
        if (effect->frame >= TOY_FRAMES) {                                                                             \
            effect->startFrame = EFFECT_DONE;                                                                          \
        }                                                                                                              \
        effect->frame++;                                                                                               \
    }

UPDATE_RING(MagicUpdateBursts, MagicDrawBurst, SWING_END, effect->radius - effect->inner + rand() % (effect->inner * 2))

UPDATE_RING(MagicUpdateDust, MagicDrawDust, LAND_FRAME, effect->inner + rand() % (effect->radius - effect->inner + 100))

// The ring that starts with the hammer or the toy: one variable for both tasks, with two the code differs.
#define RING ((MagicRingEffect*)effect)

void MagicBeginHammer(void) {
    MagicToyEffect* slots;
    MagicToyEffect* effect;
    SVECTOR center;
    VECTOR direction;
    VECTOR axis;
    s32 angle;

    g_BattleEffectSlots[g_BattleEffectCursor].startFrame = EFFECT_DONE;
    BattleEntityGetCenter(g_MagicTargets, &center);
    center.vy = 0;
    BattleGetPartPosition(g_MagicCaster, FIRST_BONE(g_MagicCaster), &g_MagicCasterPos);
    direction.vx = g_MagicCasterPos.vx - center.vx;
    direction.vy = 0;
    direction.vz = g_MagicCasterPos.vz - center.vz;
    VectorNormal(&direction, &direction);
    angle = MagicGetRotationAxis(&g_MagicForward, &direction, &axis);
    slots = g_BattleEffectSlots;
    if (axis.vy < 0) {
        angle = -angle;
    }
    effect = &slots[BattleEffectRegister(MagicDrawHammer)];
    effect->pos = center;
    effect->angle = 0;
    effect->spin = -0x100;
    effect->yaw = angle;
    effect->size = 0;
    effect->growth = 0x49B;
    effect->offset = 0x7C9;
    effect->fall = 0x5A0;
    effect = &slots[BattleEffectRegister(MagicUpdateBursts)];
    RING->pos = center;
    RING->radius = 0x279;
    RING->inner = 0x13C;
    RING->scale = 0x39DF;
    RING->speed = 0x74;
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(g_MagicTargets), SFX_HAMMERBLOW);
}

#define BEGIN_TOY(function, toy, toySize, outerRadius, innerRadius, dustSize, dustSpeed)                               \
    void function(void) {                                                                                              \
        MagicToyEffect* slots;                                                                                         \
        MagicToyEffect* effect;                                                                                        \
        SVECTOR center;                                                                                                \
                                                                                                                       \
        g_BattleEffectSlots[g_BattleEffectCursor].startFrame = EFFECT_DONE;                                            \
        BattleEntityGetCenter(g_MagicTargets, &center);                                                                \
        center.vy = 0;                                                                                                 \
        slots = g_BattleEffectSlots;                                                                                   \
        effect = &slots[BattleEffectRegister(MagicDrawToy)];                                                           \
        effect->pos = center;                                                                                          \
        effect->angle = rand() % 0x1000;                                                                               \
        effect->size = toySize;                                                                                        \
        effect->offset = -3500;                                                                                        \
        effect->fall = 583;                                                                                            \
        g_MagicToyModel = toy;                                                                                         \
        effect = &slots[BattleEffectRegister(MagicUpdateDust)];                                                        \
        RING->pos = center;                                                                                            \
        RING->radius = outerRadius;                                                                                    \
        RING->inner = innerRadius;                                                                                     \
        RING->scale = dustSize;                                                                                        \
        RING->speed = dustSpeed;                                                                                       \
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(g_MagicTargets), 0x85);                            \
    }

BEGIN_TOY(MagicBeginToy1, g_MagicToyModel1, 0x19E7, 2600, 1700, 0x39DF, 211)

BEGIN_TOY(MagicBeginToy2, g_MagicToyModel2, 0x1124, 2300, 1400, 0x39DF, 211)

BEGIN_TOY(MagicBeginToy3, g_MagicToyModel3, 0x1200, 1400, 900, 0x2924, 150)

void MagicStartVariant(s32 targets, s32 caster, s32 variant) {
    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    g_MagicTargets = targets;
    g_MagicCaster = caster;
    switch (variant) {
    case 0:
        BattleEffectRegister(MagicBeginHammer);
        break;
    case 1:
        BattleEffectRegister(MagicBeginToy1);
        break;
    case 2:
        BattleEffectRegister(MagicBeginToy2);
        break;
    case 3:
        BattleEffectRegister(MagicBeginToy3);
        break;
    }
}
