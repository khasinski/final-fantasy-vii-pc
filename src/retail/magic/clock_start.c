//! PSYQ=3.3 CC1=2.6.3

#include "clock.h"

#define BODY_MODEL_RADIUS 1000
#define DIAL_MODEL_RADIUS 1120
#define SHRINK_FRAMES (CLOCK_FRAMES - CLOCK_STRIKE_FRAME)

// Put a clock sized to the target in front of it: the body, and a dial and a hand on
// either side.
void MagicAttachTarget(s32 target, s32 caster) {
    MagicClockEffect* body;
    MagicClockEffect* part;
    s32 radius;
    s16 size;
    s16 dialSize;
    s32 dialOffset;
    s32 handOffset;

    body = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawClockBody)];
    BattleGetPartPosition(target, FIRST_BONE(target), &body->pos);
    body->angle = 0;
    body->heading = g_BattleModels[target].rootRot.vy;
    radius = g_BattleModels[target].collisionRadius + 256;
    if (radius > MAX_UNIT_RADIUS) {
        radius = MAX_UNIT_RADIUS;
    }
    body->distance = radius;
    if (radius > MAX_UNIT_RADIUS_SMALL) {
        radius = MAX_UNIT_RADIUS_SMALL;
    }
    size = radius * 4096 / BODY_MODEL_RADIUS;
    body->scale = 0;
    body->growth = body->shrink = size;
    body->growth /= BODY_GROWTH_FRAMES;
    body->shrink /= SHRINK_FRAMES;
    body->target = target;

    part = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawClockDial)];
    part->pos = body->pos;
    part->angle = 0;
    part->heading = body->heading;
    dialOffset = radius / 5;
    part->approach = dialOffset;
    part->distance = body->distance + dialOffset;
    part->approach /= SHRINK_FRAMES;
    part->scale = 0;
    dialSize = radius * 4096 / DIAL_MODEL_RADIUS;
    part->growth = part->shrink = dialSize;
    part->growth /= DIAL_GROWTH_FRAMES;
    part->shrink /= SHRINK_FRAMES;

    part = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawClockHand)];
    part->pos = body->pos;
    part->angle = 2048;
    part->heading = body->heading;
    handOffset = radius * 264 / 1000;
    part->approach = handOffset;
    part->distance = body->distance + handOffset;
    part->approach /= SHRINK_FRAMES;
    part->scale = part->shrink = size;
    part->growth = size / HAND_SWEEP_FRAMES;
    part->scale <<= 1;
    part->maxScale = part->scale;
    part->shrink /= SHRINK_FRAMES;

    part = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawClockDial)];
    part->pos = body->pos;
    part->angle = 0;
    part->heading = body->heading;
    part->approach = dialOffset;
    part->distance = body->distance - dialOffset;
    part->approach /= SHRINK_FRAMES;
    part->scale = 0;
    part->growth = part->shrink = dialSize;
    part->growth /= DIAL_GROWTH_FRAMES;
    part->shrink /= SHRINK_FRAMES;

    part = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawClockHand)];
    part->pos = body->pos;
    part->angle = 2048;
    part->heading = body->heading;
    part->approach = handOffset;
    part->distance = body->distance - handOffset;
    part->approach /= SHRINK_FRAMES;
    part->scale = part->shrink = size;
    part->growth = size / HAND_SWEEP_FRAMES;
    part->scale <<= 1;
    part->maxScale = part->scale;
    part->shrink /= SHRINK_FRAMES;
}
