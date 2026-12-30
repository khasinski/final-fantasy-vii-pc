//! PSYQ=3.3 CC1=2.6.3
#include "meteor_rain.h"
#include "draw_model.h"
#include "wrap_cylinder.h"
#include "attack_target.h"

#define BLAST_COUNT 64
#define RAIN_COUNT 8

// Of the attack
#define PILLAR_FRAME 1
#define GLINT_FRAME 25
#define GATHER_FRAME 28
#define RAIN_FRAME 40
#define FIRST_HIT_FRAME 50 // from here one target is hit in every frame that three divides
#define LIGHTEN_FRAME 67
#define ATTACK_FRAMES 75

MagicSprayParticle g_MagicBlasts[6][BLAST_COUNT];

// Smaller explosions all over the place a meteor fell on.
void MagicUpdateBlasts(void) {
    MagicMeteorEffect* effect = CURRENT_EFFECT;
    MagicSprayParticle* blasts = g_MagicBlasts[effect->index];
    s32 size;
    s32 n;
    s32 i;

    for (i = 0; i < BLAST_COUNT; i++) {
        if (blasts[i].active) {
            g_MagicBlastSprite.frameIndex = blasts[i].frame;
            BattleSetBillboardMatrix(&blasts[i].pos, blasts[i].size, -(blasts[i].size >> 3));
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBlastSprite, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
            if (!g_BattlePaused) {
                if (blasts[i].frame >= 7) {
                    blasts[i].active = 0;
                }
                blasts[i].frame++;
            }
        }
    }
    if (!g_BattlePaused) {
        if (effect->frame >= 16) {
            effect->startFrame = EFFECT_DONE;
        }
        if (effect->frame < 6) {
            size = effect->size;
            for (i = 0; i < 2; i++) {
                for (n = 0; n < BLAST_COUNT; n++) {
                    if (!blasts[n].active) {
                        break;
                    }
                }
                if (n >= BLAST_COUNT) {
                    break;
                }
                blasts[n].active = 1;
                blasts[n].frame = 0;
                blasts[n].pos.vx = effect->pos.vx + (rand() % (size * 2) - size);
                blasts[n].pos.vy = effect->pos.vy - rand() % size;
                blasts[n].pos.vz = effect->pos.vz + (rand() % (size * 2) - size);
                blasts[n].size = rand() % 2048 + 0x2000;
            }
        }
        effect->frame++;
    }
}

// The parts of the explosion of a meteor: a dome of fire and a cone of flames around it that opens upwards. Each turns
// and grows, both slower and slower, then fades.
#define DRAW_BLAST_MODEL(function, blastModel)                                                                         \
    void function(void) {                                                                                              \
        MagicMeteorEffect* effect = CURRENT_EFFECT;                                                                    \
        SVECTOR rotation;                                                                                              \
        MATRIX matrix;                                                                                                 \
        VECTOR scale;                                                                                                  \
                                                                                                                       \
        rotation.vx = 0;                                                                                               \
        rotation.vy = effect->u.model.yaw;                                                                             \
        rotation.vz = 0;                                                                                               \
        PLACE_MODEL(rotation, matrix, scale, effect->pos, effect->size);                                               \
        SET_MODEL_DESC(SCRATCH_MODEL, blastModel, MODEL_SEMI_TRANS, 128, BLEND_ADD, 0);                                \
        if (effect->frame >= 8) {                                                                                      \
            SCRATCH_MODEL->color = 128 - (effect->frame - 8) * 16;                                                     \
        }                                                                                                              \
        g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);                      \
        if (effect->frame >= 16) {                                                                                     \
            effect->startFrame = EFFECT_DONE;                                                                          \
        }                                                                                                              \
        if (!g_BattlePaused) {                                                                                         \
            effect->u.model.yaw += effect->u.model.spin;                                                               \
            effect->u.model.spin -= effect->u.model.spin / 5;                                                          \
            effect->size += effect->growth;                                                                            \
            effect->growth -= effect->growth >> 2;                                                                     \
            effect->frame++;                                                                                           \
        }                                                                                                              \
    }

DRAW_BLAST_MODEL(MagicDrawDome, g_MagicDomeModel)
DRAW_BLAST_MODEL(MagicDrawFlameCone, g_MagicFlameConeModel)

void MagicDrawShock(void) {
    MagicMeteorEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    PLACE_MODEL(rotation, matrix, scale, effect->pos, effect->size);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicShockModel, MODEL_DEPTH_CUE | MODEL_SEMI_TRANS, 0, 0, 0);
    if (effect->frame >= 4) {
        SCRATCH_MODEL->color = (effect->frame - 4) * 512;
    }
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 12) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->size += effect->growth;
        effect->frame++;
    }
}

// Light drawn into the caster.
void MagicDrawGather(void) {
    MagicMeteorEffect* effect = CURRENT_EFFECT;
    // Not used: BattleSetBillboardMatrix does the work for which other effects keep these three.
    SVECTOR unusedRotation;
    MATRIX unusedMatrix;
    VECTOR unusedScale; // see above
    ModelRenderDesc* model = SCRATCH_MODEL;

    BattleSetBillboardMatrix(&effect->pos, effect->size, -576);
    SET_MODEL_DESC(model, g_MagicGatherModel, MODEL_DEPTH_CUE | MODEL_SEMI_TRANS, 0, 0, 0);
    if (effect->frame < 6) {
        SCRATCH_MODEL->color = 0x1000 - effect->frame * 682;
    } else if (effect->frame >= 17) {
        SCRATCH_MODEL->color = (effect->frame - 17) * 409;
    } else {
        SCRATCH_MODEL->color = 0;
    }
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(model, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 27) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame < 8) {
            effect->size -= effect->growth;
        }
        effect->frame++;
    }
}

void MagicDrawPillar(void) {
    MagicMeteorEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    u16 level;

    rotation.vx = 0;
    rotation.vy = effect->u.model.yaw;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    scale.vx = scale.vz = effect->u.model.width;
    scale.vy = effect->u.model.height;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SCRATCH_MODEL->model = g_MagicPillarModel;
    SCRATCH_MODEL->flags = MODEL_NO_CULL | MODEL_SEMI_TRANS;
    SCRATCH_MODEL->uvOffset = 0;
    level = 128;
    SCRATCH_MODEL->color = level;
    SCRATCH_MODEL->tpage = BLEND_ADD;
    SCRATCH_MODEL->clut = 0;
    if (effect->frame >= 12) {
        SCRATCH_MODEL->color = level - (effect->frame - 12) * 16;
    }
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 20) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->u.model.yaw += effect->u.model.spin;
        effect->u.model.spin -= effect->u.model.spin >> 6;
        effect->u.model.width += effect->u.model.widthGrowth;
        if (effect->frame < 9) {
            effect->u.model.height += effect->u.model.heightGrowth;
        }
        effect->frame++;
    }
}

void MagicDrawGlint(void) {
    MagicMeteorEffect* effect = CURRENT_EFFECT;

    g_MagicGlint.u = effect->frame * 32;
    BattleSetBillboardMatrix(&effect->pos, effect->size, -(effect->size >> 3));
    g_MagicPrimBuffer = BattleEffectSpriteAdd(&g_MagicGlint, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 7) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pos.vy += effect->growth;
        effect->growth -= effect->growth >> 4;
        effect->frame++;
    }
}

// One meteor: waits, sends it from the caster down to its spot and lets it explode there.
void MagicUpdateMeteor(void) {
    MagicMeteorEffect* effect;
    MagicMeteorEffect* meteor;
    MagicMeteorEffect* child;
    s32 radius;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->index < effect->pos.pad) {
        effect->index++;
        return;
    }
    if (effect->frame == 0) {
        meteor = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawMeteor)];
        meteor->pos = g_MagicSource;
        meteor->u.velocity.vx = (effect->pos.vx - meteor->pos.vx) / FLIGHT_FRAMES;
        meteor->u.velocity.vy = (effect->pos.vy - meteor->pos.vy) / FLIGHT_FRAMES;
        meteor->u.velocity.vz = (effect->pos.vz - meteor->pos.vz) / FLIGHT_FRAMES;
        meteor->index = effect->size;
    }
    if (effect->frame == FLIGHT_FRAMES - 1) {
        radius = effect->size * 700 / METEOR_SIZE;
        radius += radius >> 1;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDome)];
        child->pos = effect->pos;
        child->u.model.yaw = rand() % 4096;
        child->u.model.spin = rand() % 240 + 300;
        child->size = 0;
        child->growth = (radius << 12) / 1200;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlameCone)];
        child->pos = effect->pos;
        child->u.model.yaw = rand() % 4096;
        child->u.model.spin = -(rand() % 240 + 300);
        child->size = 0;
        child->growth = (radius << 12) / 1200;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawShock)];
        child->pos = effect->pos;
        child->size = child->growth = (radius << 12) / 2100;
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), SFX_BLAST);
    }
    if (effect->frame == 7) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateBlasts)];
        child->pos = effect->pos;
        child->size = effect->size / 2;
        child->index = effect->u.spot.number;
    }
    if (effect->frame >= effect->u.spot.number * 3 + 20) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicUpdateMeteorRain(void) {
    MagicMeteorEffect* effect;
    MagicMeteorEffect* child;
    BattleEvent* event;
    s32 target; // or the size of the gathering light at first
    s32 radius;
    s32 i; // or the size of the caster, or the target hit now
    s32 fade;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame == PILLAR_FRAME) {
        i = g_MagicSource.pad + 288;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPillar)];
        child->pos = g_MagicSource;
        child->pos.vy = 0;
        child->u.model.yaw = 0;
        child->u.model.spin = -288;
        child->u.model.width = (i << 12) / 750;
        child->u.model.widthGrowth = (s16)((i << 12) / 750) / 9;
        child->u.model.height = 0;
        child->u.model.heightGrowth = (s16)(child->u.model.width / 9) * 2;
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x21B);
    }
    if (effect->frame == GLINT_FRAME) {
        BattleGetPartPosition(g_MagicCaster, FIRST_BONE(g_MagicCaster), &g_MagicSource);
        for (i = 0; i < 8; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawGlint)];
            child->pos = g_MagicSource;
            child->pos.vx += rand() % 400 - 200;
            child->pos.vz += rand() % 400 - 200;
            g_MagicSource.vy += rand() % 60 + 150 + i * 4;
            child->size = 0x2000 - (i << 9);
            child->growth = rand() % 30 + (s16)(i + 80);
        }
        BattleAkaoCommand(AKAO_PLAY_SLOT1, BattlePositionToStereoPan(&effect->pos), 0x30);
    }
    if (effect->frame == GATHER_FRAME) {
        i = g_MagicSource.pad + 576;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawGather)];
        BattleGetPartPosition(g_MagicCaster, FIRST_BONE(g_MagicCaster), &child->pos);
        target = i * 8;
        child->size = (target << 12) / 1000;
        child->growth = ((target - i) << 12) / 8000;
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x188);
    }
    if (effect->frame == RAIN_FRAME) {
        BattleGetPartPosition(g_MagicCaster, FIRST_BONE(g_MagicCaster), &g_MagicSource);
        for (i = 0; i < RAIN_COUNT; i++) {
            target = g_BattleTargetSlots[i];
            if (target == TARGET_LIST_END) {
                break;
            }
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateMeteor)];
            BattleGetPartPosition(target, FIRST_BONE(target), &child->pos);
            radius = g_BattleModels[target].collisionRadius + 288;
            if (radius > MAX_UNIT_RADIUS) {
                radius = MAX_UNIT_RADIUS;
            }
            child->pos.vx += rand() % (radius * 2) - radius;
            child->pos.vy = 0;
            child->pos.vz += rand() % (radius * 2) - radius;
            child->pos.pad = rand() % 9 + (i >> 1) + 1;
            child->u.spot.number = i;
            child->u.spot.target = target;
            child->size = rand() % 768 + 1280;
            child->index = 0;
        }
    }
    if (effect->frame < 16) {
        g_BattleStageTint.color.r = 0x54;
        g_BattleStageTint.color.g = 0x1C;
        g_BattleStageTint.color.b = 4;
        fade = effect->frame * 144;
    } else if (effect->frame < LIGHTEN_FRAME) {
        fade = 0x900;
    } else {
        fade = 0x900 - (effect->frame - LIGHTEN_FRAME) * 288;
    }
    if (effect->frame >= FIRST_HIT_FRAME && effect->frame % 3 == 0) {
        i = g_BattleTargetSlots[effect->index];
        if (i != TARGET_LIST_END) {
            event = BattleEventQueuePush(BATTLE_EVENT_TARGET_SEQUENCE);
            event->target = i;
            event->u.hit = effect->index;
            effect->index++;
        }
    }
    if (effect->frame >= ATTACK_FRAMES) {
        fade = 0;
        effect->startFrame = EFFECT_DONE;
    }
    g_BattleStageTint.level = fade;
    effect->frame++;
}

void MagicBeginAnimation(void) {
    MagicMeteorEffect* effect = CURRENT_EFFECT;
    MagicMeteorEffect* child;

    effect->startFrame = EFFECT_DONE;
    BattleGetPartPosition(g_MagicCaster, FIRST_BONE(g_MagicCaster), &g_MagicSource);
    g_MagicSource.pad = g_BattleModels[g_MagicCaster].collisionRadius;
    child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateMeteorRain)];
    child->index = 0;
    WRAP_WORK->model = g_MagicPillarModel;
    MagicWrapPillar(WRAP_WORK);
}

void MagicStart(s32 targets, s32 caster) {
    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicBeginAnimation);
    g_MagicTargets = targets;
    g_MagicCaster = caster;
}
