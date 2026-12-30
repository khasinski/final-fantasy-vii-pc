//! PSYQ=3.3 CC1=2.6.3

#include "confu.h"
#include "draw_model.h"

#define MAX_EFFECTS 96 // from then on the doll throws up no more dust or stars
#define DUSTS 22
#define DUST_FRAMES 12
#define STARS 24
#define FALLING_STARS 18 // a frame
#define ORBIT_STARS 8

// Of the version without the attack
#define GROUP_LEAVE_FRAME 42
#define GROUP_HIT_FRAME 54
#define GROUP_FRAMES 60

#define BOUNCE_FRAMES 20   // after the hit
#define BOUNCE_HEIGHT -160 // where the doll bounces again then

// The upward speed and the gravity of a hop, and of the jump on the head
#define HOP_VELOCITY -380
#define HOP_GRAVITY 96
#define JUMP_VELOCITY -1800
#define JUMP_GRAVITY 220

void MagicDrawDust(void) {
    MagicStarEffect* effect = CURRENT_EFFECT;

    g_MagicDust.frameIndex = effect->frame;
    BattleSetBillboardMatrix(&effect->pos, effect->size, -(effect->size >> 3));
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicDust, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= DUST_FRAMES - 1) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vz += effect->velocity.vz;
        effect->frame++;
    }
}

// Dust in every direction along the ground.
void MagicSpawnDust(void) {
    MagicOrbitEffect* effect = (MagicOrbitEffect*)CURRENT_EFFECT;
    MagicStarEffect* dust;
    VECTOR direction;
    s32 scale;
    s32 radius;
    s32 i;

    if (effect->frame <= 0) {
        effect->frame++;
        return;
    }
    scale = effect->scale;
    for (i = 0; i < DUSTS; i++) {
        if (g_BattleEffectCount >= MAX_EFFECTS) {
            break;
        }
        dust = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDust)];
        dust->pos = effect->pos;
        dust->pos.vy -= 60;
        direction.vx = rand() % 0x1000 - 0x800;
        direction.vy = 0;
        direction.vz = rand() % 0x1000 - 0x800;
        VectorNormal(&direction, &direction);
        radius = effect->radius + rand() % 448;
        dust->velocity.vx = ((radius * direction.vx) >> 12) / DUST_FRAMES;
        dust->velocity.vy = 0;
        dust->velocity.vz = ((radius * direction.vz) >> 12) / DUST_FRAMES;
        radius = rand() % 0x800 + 0xA00;
        dust->size = (scale * radius) >> 12;
    }
    effect->startFrame = EFFECT_DONE;
    effect->frame++;
}

// A star that bounces on the ground. Every fourth frame it is twice as bright.
void MagicDrawStar(void) {
    MagicStarEffect* effect = CURRENT_EFFECT;
    u8 level;

    BattleSetBillboardMatrix(&effect->pos, effect->size, -(effect->size >> 3));
    if (effect->frame < 6) {
        level = effect->frame * 17;
    } else if (effect->frame >= 12) {
        level = 104 - (effect->frame - 12) * 13;
    } else {
        level = 104;
    }
    if (effect->frame % 4 == effect->blink) {
        level <<= 1;
    }
    g_MagicStar.color.r = g_MagicStar.color.g = g_MagicStar.color.b = level;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicStar, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 20) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vy += effect->gravity;
        effect->gravity -= effect->gravity >> 4;
        effect->angle += effect->spin;
        if (effect->pos.vy >= 0) {
            effect->velocity.vy = -(rand() % 300 + 40);
            effect->gravity += rand() % 50;
        }
        effect->frame++;
    }
}

// Stars in every direction from the head that was hit.
void MagicSpawnStars(void) {
    MagicOrbitEffect* effect = (MagicOrbitEffect*)CURRENT_EFFECT;
    MagicStarEffect* star;
    VECTOR direction;
    s32 scale;
    s32 radius;
    s32 i;

    if (effect->frame <= 0) {
        effect->frame++;
        return;
    }
    scale = effect->scale;
    for (i = 0; i < STARS; i++) {
        if (g_BattleEffectCount >= MAX_EFFECTS) {
            break;
        }
        star = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawStar)];
        star->pos = effect->pos;
        direction.vx = rand() % 0x1000 - 0x800;
        direction.vy = 0;
        direction.vz = rand() % 0x1000 - 0x800;
        VectorNormal(&direction, &direction);
        radius = effect->radius + rand() % 672 + 224;
        star->velocity.vx = ((radius * direction.vx) >> 12) / 10;
        star->velocity.vy = -(rand() % 380 + 60);
        star->velocity.vz = ((radius * direction.vz) >> 12) / 10;
        radius = rand() % 0xC00 + 0xA00;
        star->size = (scale * radius) >> 12;
        star->blink = rand() % 4;
        star->gravity = rand() % 72 + 28;
    }
    effect->startFrame = EFFECT_DONE;
    effect->frame++;
}

// The version without the attack, also for a single target: the doll only shows itself above the targets.
void MagicUpdateGroup(void) {
    MagicOrbitEffect* effect = (MagicOrbitEffect*)CURRENT_EFFECT;
    BattleEvent* event;
    s32 i;

    if (effect->frame == 1) {
        event = BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_START);
        event->pos = effect->pos;
        event->u.rotY = effect->angle;
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x19F);
    } else if (effect->frame == GROUP_LEAVE_FRAME) {
        BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_END);
    }
    if (effect->frame >= 1 && effect->frame < 1 + DESCENT_FRAMES) {
        g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vy += effect->descent;
    }
    if (effect->frame >= GROUP_LEAVE_FRAME && effect->frame < GROUP_LEAVE_FRAME + DESCENT_FRAMES) {
        g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vy -= effect->descent;
    }
    if (effect->frame == GROUP_HIT_FRAME) {
        HIT_TARGETS();
    }
    if (effect->frame >= GROUP_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

#include "fall_time.c"

// The doll appears above the caster, hops to the target, jumps on its head, and bounces off.
void MagicUpdateDoll(void) {
    MagicHopEffect* effect = (MagicHopEffect*)CURRENT_EFFECT;
    MagicOrbitEffect* child;
    BattleEvent* event;
    VECTOR delta;
    VECTOR unused[2]; // the original reserves this space
    SVECTOR unused2;  // the original reserves this space
    s32 distance;
    s32 speed;
    s32 time;

    switch (effect->state) {
    case HOP_APPEAR:
        event = BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_START);
        event->pos = effect->pos;
        event->u.rotY = effect->angle;
        effect->state = HOP_DESCEND;
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x1A1);
        break;
    case HOP_DESCEND:
        effect->pos.vy += effect->descent;
        if (effect->frame >= 1 + DESCENT_FRAMES) {
            effect->velocity.vx = (g_MagicHopSpeed * g_MagicHopDirection.vx) >> 12;
            effect->velocity.vy = -300;
            effect->velocity.vz = (g_MagicHopSpeed * g_MagicHopDirection.vz) >> 12;
            effect->velocity.pad = 68;
            g_MagicHopSpeed += 20;
            effect->state = HOP_APPROACH;
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x19F);
        }
        break;
    case HOP_APPROACH:
        if (effect->pos.vy < 0) {
            effect->pos.vx += effect->velocity.vx;
            effect->pos.vy += effect->velocity.vy;
            effect->pos.vz += effect->velocity.vz;
            effect->velocity.vy += effect->velocity.pad;
            effect->velocity.pad -= effect->velocity.pad >> 4;
            if (effect->pos.vy > 0) {
                effect->pos.vy = 0;
            }
        } else {
            if (g_MagicTarget == g_MagicCaster) {
                BattleGetPartPosition(g_MagicTarget, g_BattleModels[g_MagicTarget].boneIndices[PART_HEAD],
                                      &g_MagicTargetHead);
            }
            time = MagicGetFallTime(0, HOP_VELOCITY, HOP_GRAVITY, 0);
            speed = g_MagicHopSpeed << 1;
            time *= speed;
            time *= time;
            delta.vx = g_MagicTargetHead.vx - effect->pos.vx;
            delta.vy = 0;
            delta.vz = g_MagicTargetHead.vz - effect->pos.vz;
            distance = VectorNormal(&delta, &delta); // squared, like the way of a hop in `time`
            g_MagicHopDirection = delta;
            if (time < distance) {
                effect->velocity.vx = (g_MagicHopSpeed * delta.vx) >> 12;
                effect->velocity.vy = HOP_VELOCITY;
                effect->velocity.vz = (g_MagicHopSpeed * delta.vz) >> 12;
                effect->velocity.pad = HOP_GRAVITY;
                g_MagicHopSpeed += 20;
                effect->pos.vy += effect->velocity.vy;
                effect->velocity.vy += effect->velocity.pad;
                BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x99);
            } else {
                time = MagicGetFallTime(0, JUMP_VELOCITY, JUMP_GRAVITY, g_MagicTargetHead.vy);
                if (time == 0) {
                    time = 1;
                }
                speed = SquareRoot0(distance) / time;
                effect->velocity.vx = (speed * delta.vx) >> 12;
                effect->velocity.vy = JUMP_VELOCITY;
                effect->velocity.vz = (speed * delta.vz) >> 12;
                effect->velocity.pad = JUMP_GRAVITY;
                effect->pos.vy += effect->velocity.vy;
                effect->state = HOP_ATTACK;
                effect->velocity.vy += effect->velocity.pad;
                BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x1A9);
            }
        }
        break;
    case HOP_ATTACK:
        if (effect->pos.vy < g_MagicTargetHead.vy || effect->velocity.vy < 0) {
            effect->pos.vx += effect->velocity.vx;
            effect->pos.vy += effect->velocity.vy;
            effect->pos.vz += effect->velocity.vz;
            effect->velocity.vy += effect->velocity.pad;
            effect->velocity.pad -= effect->velocity.pad >> 4;
            if (effect->pos.vy > g_MagicTargetHead.vy) {
                effect->pos.vy = g_MagicTargetHead.vy;
            }
        } else {
            g_MagicSwing.vx = rand() % 66 + 132;
            // BUG: adds the Y parts instead of multiplying them; both are 0.
            distance = g_MagicHopDirection.vx * g_MagicDollFront.vx + (g_MagicHopDirection.vy + g_MagicDollFront.vy) +
                       g_MagicHopDirection.vz * g_MagicDollFront.vz;
            if (distance < 0) {
                g_MagicSwing.vx = -g_MagicSwing.vx;
            }
            g_MagicSwing.vz = (rand() % 24 + 48) * (rand() % 2 - 1); // to one side or not at all
            distance = rand() % 80 + 160;
            effect->velocity.vx = (distance * g_MagicHopDirection.vx) >> 12;
            effect->velocity.vy = -(rand() % 120 + 400);
            effect->velocity.vz = (distance * g_MagicHopDirection.vz) >> 12;
            effect->velocity.pad = rand() % 40 + 70;
            effect->state = HOP_BOUNCE;
            effect->timer = 0;
            effect->pos.vy += effect->velocity.vy;
            effect->velocity.vy += effect->velocity.pad;
        }
        break;
    case HOP_BOUNCE:
        if (effect->timer < BOUNCE_FRAMES) {
            effect->pos.vx += effect->velocity.vx;
            effect->pos.vy += effect->velocity.vy;
            effect->pos.vz += effect->velocity.vz;
            effect->velocity.vy += effect->velocity.pad;
            effect->velocity.pad -= effect->velocity.pad >> 4;
            if (effect->pos.vy > BOUNCE_HEIGHT) {
                effect->pos.vy = BOUNCE_HEIGHT;
            }
        } else {
            effect->state = HOP_LEAVE;
        }
        if (effect->timer == 4) {
            BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_END);
            BattleQueueTargetImpact(g_MagicTarget);
        }
        if (effect->pos.vy >= BOUNCE_HEIGHT) {
            effect->velocity.vy = -(rand() % 50 + 250);
            effect->velocity.pad = rand() % 30 + 50;
            effect->pos.vy += effect->velocity.vy;
            effect->velocity.vy += effect->velocity.pad;
        }
        effect->timer++;
        break;
    case HOP_LEAVE:
        effect->state = HOP_GONE;
        effect->startFrame = EFFECT_DONE;
        break;
    case HOP_GONE:
        break;
    }
    g_BattleModels[EFFECT_MODEL_SLOT].rootTrans = effect->pos;
    if (effect->timer < BOUNCE_FRAMES) {
        g_BattleModels[EFFECT_MODEL_SLOT].rootRot.vx += g_MagicSwing.vx;
        g_BattleModels[EFFECT_MODEL_SLOT].rootRot.vz += g_MagicSwing.vz;
    }
    if (effect->pos.vy >= 0) {
        child = (MagicOrbitEffect*)&g_BattleEffectSlots[BattleEffectRegister(MagicSpawnDust)];
        child->pos = effect->pos;
        child->radius = effect->radius;
        child->scale = 0x1555;
    }
    if (effect->timer == 0) {
        child = (MagicOrbitEffect*)&g_BattleEffectSlots[BattleEffectRegister(MagicSpawnStars)];
        child->pos = effect->pos;
        child->radius = effect->radius;
        child->scale = STAR_SCALE;
    }
    g_BattleTrianglesTested = g_MagicTargetHead.vy; // the counter takes the height of the target
    effect->frame++;
}

// One of the eight stars around the head of a single target.
void MagicDrawOrbitStar(void) {
    MagicOrbitEffect* effect = (MagicOrbitEffect*)CURRENT_EFFECT;
    SVECTOR rotation;
    SVECTOR offset;
    MATRIX view;
    VECTOR scale;
    u8 level;

    rotation.vx = 0;
    rotation.vy = effect->angle;
    rotation.vz = 0;
    RotMatrix(&rotation, &view);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = effect->distance;
    ApplyMatrix(&view, &offset, (VECTOR*)view.t);
    view.t[0] += effect->pos.vx;
    view.t[1] += effect->pos.vy;
    view.t[2] += effect->pos.vz;
    scale.vx = scale.vy = scale.vz = effect->radius;
    ScaleMatrix(&view, &scale);
    CompMatrix(&g_BattleWorldView.m, &view, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    if (effect->frame < 8) {
        level = effect->frame * 13;
    } else if (effect->frame >= 21) {
        level = 104 - (effect->frame - 21) * 13;
    } else {
        level = 104;
    }
    g_MagicOrbitStar.color.r = g_MagicOrbitStar.color.g = g_MagicOrbitStar.color.b = level;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicOrbitStar, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 29) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->angle += effect->spin;
        effect->frame++;
    }
}

// A star that is thrown outwards from above a group, falls and bounces.
void MagicDrawFallingStar(void) {
    MagicStarEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    SVECTOR offset; // unused: left over, MagicDrawOrbitStar moves its star away from the middle by it
    MATRIX view;
    VECTOR scale;
    u8 level;

    rotation.vx = 0;
    rotation.vy = effect->angle;
    rotation.vz = 0;
    PLACE_MODEL(rotation, view, scale, effect->pos, effect->size);
    if (effect->frame < 6) {
        level = effect->frame * 17;
    } else if (effect->frame >= 21) {
        level = 104 - (effect->frame - 21) * 13;
    } else {
        level = 104;
    }
    g_MagicFallingStar.color.r = g_MagicFallingStar.color.g = g_MagicFallingStar.color.b = level;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicFallingStar, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 29) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vy += effect->gravity;
        effect->gravity -= effect->gravity >> 4;
        effect->angle += effect->spin;
        if (effect->pos.vy >= 0) {
            effect->velocity.vy = -(rand() % 80 + 250);
            effect->gravity += rand() % 50;
            effect->spin = rand() % 48 + 16;
            if (effect->angle < 0) {
                effect->spin = -effect->spin;
            }
        }
        effect->frame++;
    }
}

void MagicSpawnOrbit(void) {
    MagicOrbitEffect* effect = (MagicOrbitEffect*)CURRENT_EFFECT;
    MagicOrbitEffect* star;
    s32 scale;
    s32 i;

    if (effect->frame == STAR_FALL_FRAME) {
        scale = STAR_SCALE;
        for (i = 0; i < ORBIT_STARS; i++) {
            star = (MagicOrbitEffect*)&g_BattleEffectSlots[BattleEffectRegister(MagicDrawOrbitStar)];
            star->pos = effect->pos;
            star->angle = i * 0x1000 / ORBIT_STARS;
            star->spin = 0x55;
            star->radius = scale;
            star->distance = effect->radius;
        }
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x19E);
    }
    if (effect->frame >= GROUP_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

// Stars fall in a ring around the center of a group, each facing outwards.
void MagicSpawnFallingStars(void) {
    MagicOrbitEffect* effect = (MagicOrbitEffect*)CURRENT_EFFECT;
    MagicStarEffect* star;
    VECTOR direction;
    VECTOR forward = {0, 0, 0x1000};
    VECTOR axis;
    s32 radius;
    s32 scale;
    s32 i;

    if (effect->frame >= STAR_FALL_FRAME && effect->frame < STAR_FALL_FRAME + 4) {
        scale = STAR_SCALE;
        for (i = 0; i < FALLING_STARS; i++) {
            star = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFallingStar)];
            star->pos = effect->pos;
            direction.vx = rand() % 0x1000 - 0x800;
            direction.vy = 0;
            direction.vz = rand() % 0x1000 - 0x800;
            VectorNormal(&direction, &direction);
            star->angle = MagicGetRotationAxis(&forward, &direction, &axis);
            if (axis.vy < 0) {
                star->angle = -star->angle;
            }
            star->spin = 0;
            radius = effect->radius + rand() % 448;
            star->velocity.vx = star->pos.vx + ((radius * direction.vx) >> 12);
            star->velocity.vy = 0;
            star->velocity.vz = star->pos.vz + ((radius * direction.vz) >> 12);
            star->velocity.vx = (star->velocity.vx - star->pos.vx) / 16;
            star->velocity.vy = -(rand() % 60 + 250);
            star->velocity.vz = (star->velocity.vz - star->pos.vz) / 16;
            star->size = scale;
            star->gravity = -star->pos.vy / 24;
        }
    }
    if (effect->frame == STAR_FALL_FRAME) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x19E);
    }
    if (effect->frame >= GROUP_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}
