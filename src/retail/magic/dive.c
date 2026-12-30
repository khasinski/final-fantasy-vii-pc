//! PSYQ=3.3 CC1=2.6.3
#include "dive.h"
#include "dive_spark.h"

// Dragon Dive: the caster comes down on one target after another. Where he hits, a burst swells and sparks rise from it
// while the screen flashes in purple.
#define ATTACK_FRAMES 240
#define JUMP_SOUND_FRAME 54
#define DIVE_DISTANCE 3500 // from the target to where the dive begins, besides its radius

// Of one dive
#define DIVE_FRAMES 28
#define HIT_FRAME 10
#define BURST_FRAME 15

#define BURST_FRAMES 15
#define BURST_SWELL_FRAMES 5  // from one shape to the other; then it grows upwards
#define BURST_SHRINK_FRAME 10 // narrower from here on, but still taller
#define SPARK_RADIUS 1500     // of the circle on which the sparks rise

#define FLASH_FRAMES 15 // a third each: brighter, only the red goes, the blue goes too
#define FLASH_STEP 24

extern s32 g_DiveBurstModel[];
#undef g_MagicBurstVertices
#define g_MagicBurstVertices ((SVECTOR*)(g_DiveBurstModel + 1)) // those in the model
extern s16 g_MagicFlashRed;
extern s16 g_MagicFlashBlue;
extern SpriteRenderDesc g_MagicSpark;
extern SVECTOR g_MagicBurstRotation;
ModelRenderDesc g_MagicBurst;

extern s16 g_MagicHits;

void MagicDrawFlash(void) {
    MagicDiveEffect* effect = CURRENT_EFFECT;

    g_BattlePrim = BattleAddScreenFlash(g_MagicFlashRed, 0, g_MagicFlashBlue);
    if (!g_BattlePaused) {
        if (effect->frame < FLASH_FRAMES / 3) {
            g_MagicFlashRed += FLASH_STEP;
            g_MagicFlashBlue += FLASH_STEP;
        }
        if (effect->frame >= FLASH_FRAMES / 3 && effect->frame < FLASH_FRAMES / 3 * 2) {
            g_MagicFlashRed -= FLASH_STEP;
        }
        if (effect->frame >= FLASH_FRAMES / 3 * 2) {
            g_MagicFlashBlue -= FLASH_STEP;
        }
        if (++effect->frame == FLASH_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawSpark(void) {
    MagicDiveEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x4000, 0);
    g_MagicSpark.frameIndex = effect->frame;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicSpark, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->pos.vy += effect->velocity.vy;
        if (++effect->frame == g_MagicSparkAnim.frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The vertex on its way from one shape to the other.
#define MORPH(axis)                                                                                                    \
    (from->axis + (to->axis - from->axis) * (effect->frame + 1) / BURST_SWELL_FRAMES)

void MagicDrawBurst(void) {
    MagicDiveEffect* effect = CURRENT_EFFECT;
    MagicDiveEffect* spark;
    SVECTOR* starts;
    SVECTOR* ends;
    SVECTOR* vertices;
    SVECTOR* from;
    SVECTOR* to;
    SVECTOR* vertex;
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    s16 angle;
    s16 i;

    RotMatrixYXZ(&g_MagicBurstRotation, &matrix);
    scale.vx = effect->velocity.vx;
    scale.vy = effect->velocity.vy;
    scale.vz = effect->velocity.vz;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = 0;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBurst, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame < BURST_SHRINK_FRAME) {
            if (effect->frame < BURST_SWELL_FRAMES) {
                starts = g_MagicBurstFrom;
                ends = g_MagicBurstTo;
                vertices = g_MagicBurstVertices;
                for (i = 0; i < BURST_VERTICES; i++) {
                    from = starts + i;
                    to = ends + i;
                    vertex = vertices + i;
                    vertex->vx = MORPH(vx);
                    vertex->vy = MORPH(vy);
                    vertex->vz = MORPH(vz);
                }
            } else {
                effect->velocity.vy += 400;
            }
        }
        if (effect->frame >= BURST_SHRINK_FRAME) {
            effect->velocity.vx -= 400;
            effect->velocity.vz -= 400;
            effect->velocity.vy += 200;
        } else {
            spark = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSpark)];
            angle = rand() % 4096;
            spark->pos.vx = effect->pos.vx + ((rsin(angle) * SPARK_RADIUS) >> 12);
            spark->pos.vz = effect->pos.vz + ((rcos(angle) * SPARK_RADIUS) >> 12);
            spark->pos.vy = -rand() % 1000;
            spark->velocity.vy = -400;
        }
        if (++effect->frame == BURST_FRAMES) {
            effect->startFrame = EFFECT_DONE;
            starts = g_MagicBurstFrom;
            vertices = g_MagicBurstVertices;
            for (i = 0; i < BURST_VERTICES; i++) {
                from = starts + i;
                vertex = vertices + i;
                vertex->vx = from->vx;
                vertex->vy = from->vy;
                vertex->vz = from->vz;
            }
        }
    }
}

void MagicUpdateDive(void) {
    MagicDiveEffect* effect = CURRENT_EFFECT;
    MagicDiveEffect* burst;
    BattleEvent* event;
    VECTOR unused[2]; // the original reserves this space

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == HIT_FRAME) {
        event = BattleEventQueuePush(BATTLE_EVENT_TARGET_SEQUENCE);
        event->target = effect->target;
        event->u.hit = effect->hit;
        effect->velocity.vy = -210; // not read
        BattleSpawnKeyframeEffectOnUnitScaled(effect->target, 0x23, 0x1000);
        BattlePlaySoundAtActor(SFX_SPEAR_CRIT, effect->caster, 0);
    }
    if (effect->frame == BURST_FRAME) {
        burst = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)];
        burst->pos.vx = g_BattleModels[effect->target].rootTrans.vx;
        burst->pos.vy = g_BattleModels[effect->target].rootTrans.vy;
        burst->pos.vz = g_BattleModels[effect->target].rootTrans.vz;
        burst->velocity.vz = burst->velocity.vy = burst->velocity.vx = 2000;
        BattleEffectRegister(MagicDrawFlash);
        BattlePlaySoundAtActor(SFX_BLAST, effect->caster, 0);
    }
    if (++effect->frame == DIVE_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    g_BattleModels[effect->caster].rootTrans.vx = effect->pos.vx;
    g_BattleModels[effect->caster].rootTrans.vy = effect->pos.vy;
    g_BattleModels[effect->caster].rootTrans.vz = effect->pos.vz;
    g_BattleModels[effect->caster].rootRot.vy = effect->yaw;
}

// Sends the caster down on one target after another, and puts it back at the end.
void MagicUpdateDives(void) {
    MagicDiveEffect* effect = CURRENT_EFFECT;
    MagicDiveEffect* dive;
    SVECTOR pos;
    SVECTOR unused[2]; // the original reserves this space
    s16 target;
    s16 angle;
    s16 distance;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == JUMP_SOUND_FRAME) {
        BattlePlaySoundAtActor(0x30, effect->caster, 0);
    }
    if (g_MagicHits < HIT_COUNT && effect->frame == g_MagicDiveFrames[g_MagicHits]) {
        dive = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateDive)];
        dive->caster = effect->caster;
        target = g_BattleTargetSlots[g_MagicHits];
        dive->hit = g_MagicHits;
        dive->target = target;
        pos.vx = MODEL_POS(target)->vx;
        pos.vy = MODEL_POS(target)->vy;
        pos.vz = MODEL_POS(target)->vz;
        dive->yaw = angle = ratan2(pos.vx - effect->pos.vx, pos.vz - effect->pos.vz) + 0x800;
        distance = g_BattleModels[target].collisionRadius + DIVE_DISTANCE;
        pos.vx += (rsin(angle) * distance) >> 12;
        dive->pos.vx = pos.vx;
        dive->pos.vy = 0;
        pos.vz += (rcos(angle) * distance) >> 12;
        dive->pos.vz = pos.vz;
        g_MagicHits++;
    }
    if (++effect->frame == ATTACK_FRAMES) {
        g_BattleModels[effect->caster].rootTrans.vx = effect->pos.vx;
        g_BattleModels[effect->caster].rootTrans.vy = effect->pos.vy;
        g_BattleModels[effect->caster].rootTrans.vz = effect->pos.vz;
        g_BattleModels[effect->caster].rootRot.vy = effect->yaw;
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicStart(s32 targets, s32 caster) {
    MagicDiveEffect* effect;
    SVECTOR* pos;

    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateDives)];
    effect->caster = caster;
    effect->yaw = g_BattleModels[caster].rootRot.vy;
    pos = MODEL_POS(caster);
    effect->pos.vx = pos->vx;
    effect->pos.vy = pos->vy;
    effect->pos.vz = pos->vz;
}
