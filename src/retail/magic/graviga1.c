//! PSYQ=3.3 CC1=2.6.3
#include "graviga1.h"
#include "ball_flight.h"
#include "model_prims.h"

#define CIRCLE_SPARKS 16
#define STREAKS_PER_FRAME 5

// Frames of the attack: the stage gets paler, then the shot flies. The rest counts from its launch.
#define STAGE_FADE_FRAMES 4
#define CIRCLES_FRAME 12
#define HIT_FRAME 15

// The parts come, stay and go.
#define GLOW_GROW_FRAMES 15
#define GLOW_FRAMES 20
#define GLOW_FADE_FRAMES 15
#define CIRCLE_FADE_FRAMES 5
#define CIRCLE_FRAMES 30
#define CIRCLE_PULSE_FRAMES 30 // in which a circle widens and narrows once
#define LIGHTNING_FADE_FRAMES 5
#define LIGHTNING_FRAMES 40
#define STREAK_FRAMES 2   // to its full length, and as many until it is gone
#define STREAKS_FRAMES 40 // in which new ones start

// Work areas in the scratchpad
typedef struct {
    SVECTOR line[2]; // its start and its end
    SVECTOR way;     // from the start to the end
} MagicStreakWork;

typedef struct {
    VECTOR direction;
    SVECTOR normal;
} MagicNormalWork;

#define STREAK_WORK ((MagicStreakWork*)PSX_SCRATCHPAD(0x000))
#define NORMAL_WORK ((MagicNormalWork*)PSX_SCRATCHPAD(0x000))

extern BattleSpriteDesc g_MagicGlow;
extern BattleSpriteDesc g_MagicSpark;
extern SpriteRenderDesc g_MagicLightning;

// The dark glow at the target: grows, stays, then grows on while it fades.
void MagicDrawGlow(void) {
    MagicGravityEffect* effect = CURRENT_EFFECT;
    s32 frame;
    s16 size;
    s32 depth;

    frame = effect->frame;
    if (frame < GLOW_GROW_FRAMES) {
        g_MagicGlow.r = g_MagicGlow.g = g_MagicGlow.b = 0x80;
        size = frame * 0x2400 / GLOW_GROW_FRAMES + 0x100;
    } else if ((frame -= GLOW_GROW_FRAMES) < GLOW_FRAMES) {
        g_MagicGlow.r = g_MagicGlow.g = g_MagicGlow.b = 0x80;
        size = 0x2500;
    } else if ((frame -= GLOW_FRAMES) < GLOW_FADE_FRAMES) {
        g_MagicGlow.r = g_MagicGlow.g = g_MagicGlow.b = -(frame << 7) / GLOW_FADE_FRAMES + 0x80;
        size = frame * 0x1B00 / GLOW_FADE_FRAMES + 0x2500;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    depth = BattleSetBillboardMatrix(&effect->pos, size, effect->depth)->t[2];
    if (depth > 0) {
        BattleAddDrawModePrim(&g_CurrentDb->ot[depth >> 4], BLEND_ADD);
        g_MagicPrimBuffer = BattleEffectSpriteAdd(&g_MagicGlow, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Sparks on a figure of eight that turns around the target.
void MagicDrawCircle(void) {
    SVECTOR point;
    SVECTOR unused; // the original reserves this space
    MATRIX matrix;
    MagicGravityEffect* effect = CURRENT_EFFECT;
    s32 frame;
    s32 radius;
    s32 angle;
    s32 i;

    frame = effect->frame;
    if (frame < CIRCLE_FADE_FRAMES) {
        g_MagicSpark.r = g_MagicSpark.g = g_MagicSpark.b = (frame << 7) / CIRCLE_FADE_FRAMES;
    } else if ((frame -= CIRCLE_FADE_FRAMES) < CIRCLE_FRAMES) {
        g_MagicSpark.r = g_MagicSpark.g = g_MagicSpark.b = 0x80;
    } else if ((frame -= CIRCLE_FRAMES) < CIRCLE_FADE_FRAMES) {
        g_MagicSpark.r = g_MagicSpark.g = g_MagicSpark.b = -(frame << 7) / CIRCLE_FADE_FRAMES + 0x80;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    radius = (effect->depth *
              (((rsin(((effect->startFrame + effect->frame) << 12) / CIRCLE_PULSE_FRAMES) << 10) >> 12) + 0xC00)) >>
             12;
    for (i = 0; i < CIRCLE_SPARKS; i++) {
        angle = (effect->frame << 6) + (i << 8);
        point.vx = (((rsin(angle) * rcos(angle)) >> 12) * radius) >> 12;
        point.vy = (rcos(angle) * radius) >> 12;
        point.vz = 0;
        RotMatrixYXZ(&effect->velocity, &matrix);
        ApplyMatrixSV(&matrix, &point, &point);
        point.vx += effect->pos.vx;
        point.vy += effect->pos.vy;
        point.vz += effect->pos.vz;
        BattleSetBillboardMatrix(&point, 0x900, 0);
        g_MagicPrimBuffer = BattleEffectSpriteAdd(&g_MagicSpark, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    }
    if (!g_BattlePaused) {
        effect->velocity.vx += 0x50;
        effect->velocity.vy += 0x40;
        effect->velocity.vz += 0x50;
        effect->frame++;
    }
}

// One of the three flickers of lightning in front of the target.
void MagicDrawLightning(void) {
    MagicGravityEffect* effect = CURRENT_EFFECT;
    MATRIX* matrix;
    s32 frame;

    frame = effect->frame;
    if (frame < LIGHTNING_FADE_FRAMES) {
        g_MagicLightning.color.r = g_MagicLightning.color.g = g_MagicLightning.color.b =
            (frame << 7) / LIGHTNING_FADE_FRAMES;
    } else if ((frame -= LIGHTNING_FADE_FRAMES) < LIGHTNING_FRAMES) {
        g_MagicLightning.color.r = g_MagicLightning.color.g = g_MagicLightning.color.b = 0x80;
    } else if ((frame -= LIGHTNING_FRAMES) < LIGHTNING_FADE_FRAMES) {
        g_MagicLightning.color.r = g_MagicLightning.color.g = g_MagicLightning.color.b =
            -(frame << 7) / LIGHTNING_FADE_FRAMES + 0x80;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    g_MagicLightning.frameIndex = (effect->frame + effect->startFrame) % 12;
    matrix = BattleSetBillboardMatrix(&effect->pos, effect->size, effect->depth);
    matrix->t[0] += effect->velocity.vx;
    matrix->t[1] += effect->velocity.vy;
    SetTransMatrix(matrix);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicLightning, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Subtracted from the scene, see MagicUpdateStreaks.
void MagicDrawStreak(MagicStreak* streak) {
    SVECTOR* start = &STREAK_WORK->line[0];
    SVECTOR* end = &STREAK_WORK->line[1];
    SVECTOR* way = &STREAK_WORK->way;
    POLY_G4* prim;
    s32 frame;
    s32 otz;
    s32 p;
    s32 flag;

    end->vx = streak->end.vx;
    start->vx = streak->start.vx;
    way->vx = end->vx - start->vx;
    end->vy = streak->end.vy;
    start->vy = streak->start.vy;
    way->vy = end->vy - start->vy;
    way->vz = end->vz = start->vz = 0;
    frame = streak->frame;
    if (frame < STREAK_FRAMES) {
        end->vx = start->vx + way->vx * frame / STREAK_FRAMES;
        end->vy = start->vy + way->vy * frame / STREAK_FRAMES;
    } else if ((frame -= STREAK_FRAMES) < STREAK_FRAMES) {
        start->vx = start->vx + way->vx * frame / STREAK_FRAMES;
        start->vy = start->vy + way->vy * frame / STREAK_FRAMES;
    } else {
        streak->startFrame = EFFECT_DONE;
        return;
    }
    prim = g_MagicPrimBuffer;
    otz =
        RotTransPers3(&start[0], &start[1], &start[1], (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x2, &p, &flag);
    if (!(flag & GTE_CLIP_FLAGS)) {
        setlen(prim, 8);
        PRIM_WORD(prim->r0) = PRIM_WORD(prim->r1) = PRIM_WORD(prim->r3) = G4_CODE_TRANS;
        PRIM_WORD(prim->r2) = G4_CODE_TRANS | 0x606060;
        prim->x0 = prim->x2 + streak->cornerA.vx;
        prim->y0 = prim->y2 + streak->cornerA.vy;
        prim->x3 = prim->x2 + streak->cornerB.vx;
        prim->y3 = prim->y2 + streak->cornerB.vy;
        AddPrim(&g_CurrentDb->ot[otz >> 2], prim);
        g_MagicPrimBuffer = prim + 1;
    }
    if (!g_BattlePaused) {
        streak->frame++;
    }
}

// Returns how many there were, with those that ended now.
s32 MagicDrawStreaks(void) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < STREAK_COUNT; i++) {
        if (g_MagicStreaks[i].startFrame != EFFECT_DONE) {
            MagicDrawStreak(&g_MagicStreaks[i]);
            count++;
        }
    }
    return count;
}

// Lets new streaks start around the target, all of them pointing at it, until the time is over and the last is gone.
void MagicUpdateStreaks(void) {
    MagicGravityEffect* effect = CURRENT_EFFECT;
    VECTOR* direction = &NORMAL_WORK->direction;
    SVECTOR* normal = &NORMAL_WORK->normal;
    MATRIX* matrix;
    s32 near;
    s32 far;
    s32 angle;
    s32 sine;
    s32 cosine;
    s32 i;
    s32 j;

    if (!g_BattlePaused) {
        if (effect->frame < STREAKS_FRAMES) {
            for (i = 0; i < STREAKS_PER_FRAME; i++) {
                for (j = 0; j < STREAK_COUNT; j++) {
                    if (g_MagicStreaks[j].startFrame == EFFECT_DONE) {
                        g_MagicStreaks[j].frame = 0;
                        g_MagicStreaks[j].startFrame = 0;
                        near = rand() % 1500 + 500;
                        far = (near + 1000) + rand() % 1000;
                        angle = rand() & 0xFFF;
                        sine = rsin(angle);
                        cosine = rcos(angle);
                        g_MagicStreaks[j].start.vx = (far * sine) >> 12;
                        g_MagicStreaks[j].start.vy = (far * cosine) >> 12;
                        g_MagicStreaks[j].end.vx = (near * sine) >> 12;
                        g_MagicStreaks[j].end.vy = (near * cosine) >> 12;
                        direction->vx = g_MagicStreaks[j].end.vy - g_MagicStreaks[j].start.vy;
                        direction->vy = g_MagicStreaks[j].start.vx - g_MagicStreaks[j].end.vx;
                        direction->vz = 0;
                        VectorNormalS(direction, normal);
                        g_MagicStreaks[j].cornerA.vx = (normal->vx + normal->vy) >> 12;
                        g_MagicStreaks[j].cornerA.vy = (normal->vy - normal->vx) >> 12;
                        g_MagicStreaks[j].cornerB.vx = (normal->vy - normal->vx) >> 12;
                        g_MagicStreaks[j].cornerB.vy = (-normal->vy - normal->vx) >> 12;
                        break;
                    }
                }
            }
        }
        effect->frame++;
    }
    matrix = BattleSetBillboardMatrix(&effect->pos, 0x1000, 0);
    // What is added last is drawn first: the streaks are subtracted, then the mode is set back.
    BattleAddDrawModePrim(&g_CurrentDb->ot[matrix->t[2] >> 4], BLEND_ADD);
    if (MagicDrawStreaks() == 0) {
        effect->startFrame = EFFECT_DONE;
    }
    BattleAddDrawModePrim(&g_CurrentDb->ot[matrix->t[2] >> 4], BLEND_SUBTRACT);
}

// The course of the attack on one target.
void MagicUpdateAttack(void) {
    SVECTOR center;
    SVECTOR unused; // the original reserves this space
    MagicGravityEffect* effect = CURRENT_EFFECT;
    MagicGravityEffect* child;
    s32 frame;

    if (g_BattlePaused) {
        return;
    }
    frame = effect->frame;
    if (frame == 0) {
        BattleStartStageFade(0x400, STAGE_FADE_FRAMES);
        g_BattleStageTint.color.b = g_BattleStageTint.color.g = g_BattleStageTint.color.r = 0xFF;
    }
    frame -= STAGE_FADE_FRAMES;
    if (frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateBall)];
        BattleGetPartPosition(effect->caster, FIRST_BONE(effect->caster), &child->pos);
        center = effect->pos;
        child->velocity.vx = (center.vx - child->pos.vx) / FLIGHT_FRAMES;
        child->velocity.vy = (center.vy - child->pos.vy) / FLIGHT_FRAMES;
        child->velocity.vz = (center.vz - child->pos.vz) / FLIGHT_FRAMES;
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&child->pos), SFX_GRAVIDE);
    }
    if (frame == CIRCLES_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCircle)];
        child->startFrame = 0;
        child->pos = effect->pos;
        child->depth = 1000;
        child->velocity.vx = child->velocity.vy = child->velocity.vz = 0;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCircle)];
        child->startFrame = CIRCLE_PULSE_FRAMES / 2; // wide when the other one is narrow
        child->pos = effect->pos;
        child->depth = 1000;
        child->velocity.vx = 0;
        child->velocity.vy = 0x400;
        child->velocity.vz = 0;
    }
    if (frame == FLIGHT_FRAMES) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawLightning)];
        child->startFrame = 0;
        child->pos = effect->pos;
        child->velocity.vx = 0;
        child->velocity.vy = -500;
        child->depth = -g_BattleModels[effect->target].collisionRadius;
        child->size = 0x2000;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawLightning)];
        child->startFrame = 2;
        child->pos = effect->pos;
        child->velocity.vx = -300;
        child->velocity.vy = 0;
        child->depth = -g_BattleModels[effect->target].collisionRadius;
        child->size = 0x2000;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawLightning)];
        child->startFrame = 4;
        child->pos = effect->pos;
        child->velocity.vx = 300;
        child->velocity.vy = 200;
        child->depth = -g_BattleModels[effect->target].collisionRadius;
        child->size = 0x2000;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawGlow)];
        child->pos = effect->pos;
        child->depth = -g_BattleModels[effect->target].collisionRadius;
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&child->pos), SFX_GRAVIGA);
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateStreaks)];
        child->pos = effect->pos;
    }
    if (frame == HIT_FRAME) {
        BattleQueueTargetImpact(effect->target);
    }
    if (frame >= HIT_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}
