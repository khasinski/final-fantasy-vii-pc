//! PSYQ=3.3 CC1=2.6.3
#include "mod.h"

// Of the attack
#define SERPENT_FRAME 10
// After the serpent has arrived
#define HIT_FRAME 20
#define FIRST_SPARKLES_FRAME 40
#define SECOND_SPARKLES_FRAME 60
#define END_FRAME 90
// Of the serpent: until then its level is 0 and it adds nothing to the picture
#define APPEAR_FRAME 24

void MagicDrawSparkle(void) {
    MagicSerpentEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x3000, 0);
    g_MagicSparkle.frameIndex = effect->frame;
    g_MagicSparkle.frames = g_MagicSparkleAnims[effect->type];
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSparkle, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->type == 2) {
            effect->pos.vy -= 100;
        }
        effect->frame++;
        if (effect->frame == g_MagicSparkleAnims[effect->type]->frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The head flies to the target, then coils up around it. Each segment is at a point of the trail that the head leaves,
// the newest first, and is turned away from the next, older one.
void MagicDrawSerpent(void) {
    MATRIX world;
    MATRIX view;
    SVECTOR pos;
    SVECTOR next;
    SVECTOR direction;
    VECTOR scale;
    SVECTOR* point;
    SVECTOR* behind;
    SVECTOR* near;
    MagicSerpentEffect* sparkle;
    s16 segment;
    s16 i;
    MagicSerpentEffect* effect = CURRENT_EFFECT;

    if (effect->frame >= 15) {
        for (segment = 0; segment < SEGMENT_COUNT; segment++) {
            point = &g_MagicTrail[(g_MagicTrailCursor + segment + 1) & (TRAIL_LENGTH - 1)];
            pos.vx = point->vx;
            pos.vy = point->vy;
            pos.vz = point->vz;
            behind = &g_MagicTrail[(g_MagicTrailCursor + segment + 2) & (TRAIL_LENGTH - 1)];
            next.vx = behind->vx;
            next.vy = behind->vy;
            next.vz = behind->vz;
            direction.vx = next.vx - pos.vx;
            direction.vy = next.vy - pos.vy;
            direction.vz = next.vz - pos.vz;
            BattleMatrixFromDirection(&direction, &world);
            scale.vx = scale.vy = scale.vz = g_MagicSegmentScales[segment];
            ScaleMatrix(&world, &scale);
            world.t[0] = pos.vx;
            world.t[1] = pos.vy;
            world.t[2] = pos.vz;
            CompMatrix(&g_BattleWorldView.m, &world, &view);
            SetRotMatrix(&view);
            SetTransMatrix(&view);
            SetFarColor(0, 0, 0);
            g_MagicSegment.color = 0x1000 - g_MagicSegmentLevel * 0x1000 / FULL_LEVEL;
            g_MagicSegment.flags =
                g_MagicSegmentLevel != FULL_LEVEL ? MODEL_DEPTH_CUE | MODEL_SEMI_TRANS : MODEL_DEPTH_CUE;
            if (segment == 0) {
                for (i = 0; i < 4; i++) {
                    g_MagicSegment.model = g_MagicHeadModels[i];
                    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicSegment, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
                }
                g_MagicSegment.model = g_MagicTongues[effect->frame % 3];
                g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicSegment, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
            } else {
                g_MagicSegment.model = g_MagicSegmentModels[segment];
                g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicSegment, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
            }
        }
    }
    if (!g_BattlePaused) {
        if (effect->frame < effect->step) {
            effect->pos.vx += effect->velocity.vx;
            effect->pos.vz += effect->velocity.vz;
            effect->pos.vy += (rsin(effect->frame * 400) * 120) >> 12;
        } else {
            if (effect->radius != 800) {
                effect->radius += 80;
            }
            effect->pos.vy += ((rsin(effect->frame * 0x200) * 50) >> 12) - 100;
        }
        if (effect->step + 5 < effect->frame) {
            segment = rand() % SEGMENT_COUNT + 1;
            sparkle = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSparkle)];
            near = &g_MagicTrail[(g_MagicTrailCursor + segment) & (TRAIL_LENGTH - 1)];
            sparkle->pos.vx = near->vx;
            sparkle->pos.vy = near->vy;
            sparkle->pos.vz = near->vz;
            sparkle->pos.vx += rand() % 1000 - 500;
            sparkle->pos.vy += rand() % 1000 - 500;
            sparkle->pos.vz += rand() % 1000 - 500;
            sparkle->type = 2;
        }
        g_MagicTrail[g_MagicTrailCursor].vx = effect->pos.vx + ((rsin(effect->frame << 8) * effect->radius) >> 12);
        g_MagicTrail[g_MagicTrailCursor].vz = effect->pos.vz + ((rcos(effect->frame << 8) * effect->radius) >> 12);
        g_MagicTrail[g_MagicTrailCursor].vy = effect->pos.vy;
        g_MagicTrailCursor = (g_MagicTrailCursor - 1) & (TRAIL_LENGTH - 1);
        if (effect->frame >= APPEAR_FRAME && effect->frame < APPEAR_FRAME + FULL_LEVEL) {
            g_MagicSegmentLevel++;
        }
        if (effect->step + 50 < effect->frame) {
            g_MagicSegmentLevel--;
            if (g_MagicSegmentLevel == 0) {
                effect->startFrame = EFFECT_DONE;
            }
        }
        effect->frame++;
    }
}

// A round glow on the ground, violet in the middle.
void MagicDrawGlow(void) {
    VECTOR scale;
    MATRIX world;
    MATRIX unused; // the original reserves this space
    MATRIX view;
    MagicSerpentEffect* effect = CURRENT_EFFECT;

    RotMatrix(&g_MagicGlowAngles, &world);
    scale.vx = scale.vy = scale.vz = effect->radius * 80;
    ScaleMatrix(&world, &scale);
    world.t[0] = effect->pos.vx;
    world.t[1] = effect->pos.vy;
    world.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicGlow, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->step++; // original dead update (copied from MagicDrawStreak)
        if (effect->frame < 16) {
            effect->radius += 8;
        }
        if (effect->frame >= GLOW_FRAMES - 15) {
            effect->radius -= 8;
        }
        effect->frame++;
        if (effect->frame == GLOW_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Short lines, one above the other, that run upwards: one of the places in a ring around the target.
void MagicDrawStreak(void) {
    SVECTOR pos;
    MagicSerpentEffect* effect = CURRENT_EFFECT;

    pos.vx = effect->pos.vx + ((rsin(effect->angle) * effect->radius * 8) >> 12);
    pos.vz = effect->pos.vz + ((rcos(effect->angle) * effect->radius * 8) >> 12);
    pos.vy = 0;
    BattleSetBillboardMatrix(&pos, 0x3000, 0);
    g_MagicStreak.frameIndex = effect->step % 4;
    g_MagicStreak.frames = g_MagicStreakAnims[effect->type];
    g_MagicStreak.color.r = g_MagicStreak.color.g = g_MagicStreak.color.b = effect->radius;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicStreak, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->step++;
        if (effect->frame < 16) {
            effect->radius += 8;
        }
        if (effect->frame >= GLOW_FRAMES - 15) {
            effect->radius -= 8;
        }
        effect->frame++;
        if (effect->frame == GLOW_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Sparkles around the caster, lower and lower: green ones, later red ones.
void MagicUpdateSparkles(void) {
    MagicSerpentEffect* effect = CURRENT_EFFECT;
    MagicSerpentEffect* sparkle;
    s16 angle;
    s16 i;
    s32 offset;
    s32 height;

    if (!g_BattlePaused) {
        for (i = 0; i < 2; i++) {
            angle = rand() % 0x1000;
            sparkle = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSparkle)];
            sparkle->pos.vx = effect->pos.vx + ((rsin(angle) * 400) >> 12);
            offset = rand();
            height = (u16)effect->pos.vy + effect->frame * 30; // the cast is needed by the compiler
            sparkle->pos.vy = offset % 600 + height - 800;
            sparkle->pos.vz = effect->pos.vz + ((rcos(angle) * 400) >> 12);
            sparkle->type = effect->type;
        }
        effect->frame++;
        if (effect->frame == SPARKLES_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdateAttack(void) {
    SVECTOR offset;
    MagicSerpentEffect* effect = CURRENT_EFFECT;
    MagicSerpentEffect* child;
    SVECTOR* point;
    s16 angle;
    s16 distance;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == SERPENT_FRAME) {
        angle = ratan2(effect->velocity.vx - effect->pos.vx, effect->velocity.vz - effect->pos.vz);
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSerpent)];
        child->pos.vx = effect->pos.vx - ((rsin(angle) * 4800) >> 12);
        child->pos.vz = effect->pos.vz - ((rcos(angle) * 4800) >> 12);
        child->pos.vy = -1200;
        for (i = 0; i < TRAIL_LENGTH; i++) {
            point = &g_MagicTrail[i];
            point->vx = child->pos.vx;
            point->vy = child->pos.vy;
            point->vz = child->pos.vz;
        }
        offset.vx = effect->velocity.vx - child->pos.vx;
        offset.vz = effect->velocity.vz - child->pos.vz;
        distance = SquareRoot0(offset.vx * offset.vx + offset.vz * offset.vz);
        child->radius = 0;
        child->step = distance / 200;
        child->velocity.vx = (rsin(angle) * 200) >> 12;
        child->velocity.vz = (rcos(angle) * 200) >> 12;
        child->velocity.vy = 1000 / distance; // original dead write; MagicDrawSerpent sets pos.vy via rsin
        effect->step = child->step + SERPENT_FRAME;
    }
    if (effect->frame == SERPENT_FRAME + APPEAR_FRAME) {
        PLAY_SOUND_AT(&effect->pos, AKAO_PLAY_SLOT2, 0x69);
    }
    if (effect->frame == effect->step) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawGlow)];
        child->pos.vx = effect->velocity.vx;
        child->pos.vy = effect->velocity.vy;
        child->pos.vz = effect->velocity.vz;
        child->radius = 0;
        for (i = 0; i < STREAK_COUNT; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawStreak)];
            child->pos.vx = effect->velocity.vx;
            child->pos.vy = effect->velocity.vy; // original dead write; MagicDrawStreak uses pos.vy = 0
            child->pos.vz = effect->velocity.vz;
            child->type = rand() % 2;
            child->step = rand() % 4;
            child->radius = 0;
            child->angle = i * 0x80;
        }
        g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0x10;
        BattleStartStageFade(0x1000, 10);
        PLAY_SOUND_AT(&effect->velocity, AKAO_PLAY_SLOT1, 0x241);
    }
    if (effect->frame == effect->step + HIT_FRAME) {
        BattleQueueTargetImpact(effect->target);
    }
    if (effect->frame == effect->step + FIRST_SPARKLES_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSparkles)];
        BattleGetPartPosition(effect->caster, FIRST_BONE(effect->caster), &child->pos);
        child->type = 0;
        PLAY_SOUND_AT(&effect->pos, AKAO_PLAY_SLOT2, SFX_ETHER);
    }
    if (effect->frame == effect->step + SECOND_SPARKLES_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSparkles)];
        BattleGetPartPosition(effect->caster, FIRST_BONE(effect->caster), &child->pos);
        child->type = 1;
        PLAY_SOUND_AT(&effect->pos, AKAO_PLAY_SLOT2, SFX_CURA);
    }
    effect->frame++;
    if (effect->frame == effect->step + END_FRAME) {
        BattleStartStageFade(0, 10);
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicAttachTarget(s32 target, s32 caster) {
    MagicSerpentEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)];

    BattleGetPartPosition(caster, FIRST_BONE(caster), &effect->pos);
    copyVector(&effect->velocity, MODEL_POS(target));
    effect->caster = caster;
    effect->target = target;
    effect->step = 300;
}
