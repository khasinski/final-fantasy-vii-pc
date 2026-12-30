//! PSYQ=3.3 CC1=2.7.2
//! JP: PSYQ=3.3 CC1=2.6.3
#include "garyu.h"
#include "draw_model.h"

#define BURST_COUNT 48
#define LIFT_FRAMES 35
#define DROP_FRAMES 10
// In the first Japanese release a target that was killed stays up in the air.
#ifdef RETAIL_JP
#define LANDS(effect) (!(effect)->killed)
#else
#define LANDS(effect) 1
#endif

MagicSprayParticle g_MagicSmoke[SMOKE_COUNT];
MagicSprayParticle g_MagicBurst[NUM_BATTLE_ACTOR][BURST_COUNT];
extern SpriteRenderDesc g_MagicSmokeSprite;
extern SpriteRenderDesc g_MagicBurstSprite;
extern SpriteRenderDesc g_MagicDustSprite;
extern s32 g_MagicFlashModel[];
extern s32 g_MagicChargeModel[];

#include "bone_point.c"

// Smoke that the foot of the tornado throws out.
void MagicDrawSmoke(void) {
    MagicTornadoEffect* effect = CURRENT_DETACHED;
    s32 size;
    s32 angle;
    s32 distance;
    s16 radius;
    s32 i;
    s32 j;

    for (i = 0; i < SMOKE_COUNT; i++) {
        if (g_MagicSmoke[i].active) {
            g_MagicSmokeSprite.frameIndex = g_MagicSmoke[i].frame << 1;
            BattleSetBillboardMatrix(&g_MagicSmoke[i].pos, g_MagicSmoke[i].size, -(g_MagicSmoke[i].size >> 3));
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSmokeSprite, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
            if (!g_BattlePaused) {
                g_MagicSmoke[i].pos.vx += g_MagicSmoke[i].velocity.vx;
                g_MagicSmoke[i].pos.vz += g_MagicSmoke[i].velocity.vz;
                g_MagicSmoke[i].velocity.vx -= g_MagicSmoke[i].velocity.vx >> 3;
                g_MagicSmoke[i].velocity.vz -= g_MagicSmoke[i].velocity.vz >> 3;
                if (g_MagicSmoke[i].frame >= 7) {
                    g_MagicSmoke[i].active = 0;
                }
                g_MagicSmoke[i].frame++;
            }
        }
    }
    if (g_BattlePaused) {
        return;
    }
    if (effect->frame >= 75) {
        effect->startFrame = EFFECT_DONE;
    }
    if (effect->frame < 65) {
        radius = g_MagicTornadoPos.pad / 3;
        size = radius * 16;
        for (i = 0; i < 9; i++) {
            for (j = 0; j < SMOKE_COUNT; j++) {
                if (!g_MagicSmoke[j].active) {
                    break;
                }
            }
            if (j >= SMOKE_COUNT) {
                break;
            }
            g_MagicSmoke[j].active = 1;
            g_MagicSmoke[j].frame = 0;
            angle = rand() % 0x1000;
            distance = g_MagicTornadoPos.pad + rand() % (g_MagicTornadoPos.pad >> 2);
            g_MagicSmoke[j].pos.vx = g_MagicTornadoPos.vx + ((rcos(angle) * distance) >> 12);
            g_MagicSmoke[j].pos.vy = 0;
            g_MagicSmoke[j].pos.vz = g_MagicTornadoPos.vz - ((rsin(angle) * distance) >> 12);
            distance = rand() % 50 + 60 + effect->frame * 8;
            g_MagicSmoke[j].velocity.vx = (rcos(angle) * distance) >> 12;
            g_MagicSmoke[j].velocity.vz = -((rsin(angle) * distance) >> 12);
            angle = rand() % 2560 + 0x800 + effect->frame * 8;
            g_MagicSmoke[j].size = (size * angle) >> 12;
        }
    }
    effect->frame++;
}

// Dust from under a target that hits the ground.
void MagicDrawBurst(void) {
    MagicBurstEffect* effect = (MagicBurstEffect*)CURRENT_EFFECT;
    MagicSprayParticle* particles = g_MagicBurst[effect->index];
    s32 size;
    s32 angle;
    s32 distance;
    s32 i;
    s32 j;

    for (i = 0; i < BURST_COUNT; i++) {
        if (particles[i].active) {
            g_MagicBurstSprite.frameIndex = particles[i].frame;
            BattleSetBillboardMatrix(&particles[i].pos, particles[i].size, -(particles[i].size >> 3));
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBurstSprite, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
            if (!g_BattlePaused) {
                particles[i].pos.vx += particles[i].velocity.vx;
                particles[i].pos.vz += particles[i].velocity.vz;
                particles[i].velocity.vx -= particles[i].velocity.vx >> 3;
                particles[i].velocity.vz -= particles[i].velocity.vz >> 3;
                if (particles[i].frame >= 15) {
                    particles[i].active = 0;
                }
                particles[i].frame++;
            }
        }
    }
    if (g_BattlePaused) {
        return;
    }
    if (effect->frame >= 20) {
        effect->startFrame = EFFECT_DONE;
    }
    if (effect->frame < effect->frames) {
        size = effect->particleSize * 16;
        for (i = 0; i < effect->count; i++) {
            for (j = 0; j < BURST_COUNT; j++) {
                if (!particles[j].active) {
                    break;
                }
            }
            if (j >= BURST_COUNT) {
                break;
            }
            particles[j].active = 1;
            particles[j].frame = 0;
            angle = rand() % 0x1000;
            distance = effect->radius + rand() % effect->radiusRange;
            particles[j].pos.vx = effect->pos.vx + ((rcos(angle) * distance) >> 12);
            particles[j].pos.vy = effect->pos.vy;
            particles[j].pos.vz = effect->pos.vz - ((rsin(angle) * distance) >> 12);
            distance = effect->speed + rand() % effect->speedRange + (effect->radius >> 4);
            particles[j].velocity.vx = (rcos(angle) * distance) >> 12;
            particles[j].velocity.vz = -((rsin(angle) * distance) >> 12);
            angle = rand() % 2816 + 0x600;
            particles[j].size = (size * angle) >> 12;
        }
    }
    effect->frame++;
}

// Targets that stand in the same place are lifted as one.
void MagicLiftTarget(void) {
    MagicLiftEffect* effect;
    MagicBurstEffect* burst;
    s32 slot;
    s32 other;
    s16 radius;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    effect = (MagicLiftEffect*)CURRENT_DETACHED;
    slot = effect->slot;
    if (effect->wait < effect->delay) {
        if (++effect->wait == effect->delay) {
            if (g_MagicLiftGroups[slot].delay > 0) {
                g_BattleModels[slot].specialFlags |= BATTLE_MODEL_NO_SHADOW | BATTLE_MODEL_NO_CURSOR;
                for (i = 0; i < g_MagicLiftGroups[slot].count; i++) {
                    other = g_MagicLiftGroups[slot].slots[i];
                    g_BattleModels[other].specialFlags |= BATTLE_MODEL_NO_SHADOW | BATTLE_MODEL_NO_CURSOR;
                }
            }
        }
        return;
    }
    if (g_MagicTornadoFlags & TORNADO_CANCELLED) {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    if (g_MagicTornadoFlags & TORNADO_WAITING) {
        return;
    }
    if (g_MagicLiftGroups[slot].delay > 0) {
        if (effect->frame < LIFT_FRAMES) {
            if (g_BattleModels[slot].rootTrans.vy >= -9999) {
                g_BattleModels[slot].rootTrans.vy += effect->speed;
                effect->speed += effect->speed / 6;
                g_BattleModels[slot].rootRot.vy += effect->spin;
                effect->spin += effect->spinChange;
                effect->spinChange += effect->spinChange >> 4;
            }
        } else if (!effect->killed) {
            if (effect->frame == LIFT_FRAMES) {
                effect->speed = g_BattleModels[slot].rootTrans.vy;
                effect->fall = effect->speed / DROP_FRAMES;
            }
            effect->speed -= effect->fall;
            g_BattleModels[slot].rootTrans.vy = effect->speed + effect->ground;
            g_BattleModels[slot].rootRot.vz = 0x800;
            g_BattleModels[slot].rootRot.vy += effect->spin;
            effect->spin += effect->spinChange;
            effect->spinChange -= effect->spinChange >> 3;
        }
        for (i = 0; i < g_MagicLiftGroups[slot].count; i++) {
            other = g_MagicLiftGroups[slot].slots[i];
            g_BattleModels[other].rootTrans = g_BattleModels[slot].rootTrans;
            g_BattleModels[other].rootRot = g_BattleModels[slot].rootRot;
        }
    }
    if (effect->frame >= LIFT_FRAMES + DROP_FRAMES) {
        if (LANDS(effect) && g_MagicLiftGroups[slot].delay > 0) {
            if (!effect->killed) {
                burst = (MagicBurstEffect*)&g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)];
                burst->pos = g_MagicSavedTrans[slot];
                burst->pos.vy = 0;
                burst->speed = 90;
                burst->speedRange = 70;
                radius = g_BattleModels[slot].collisionRadius / 3;
                burst->radius = radius * 2;
                burst->radiusRange = burst->radius >> 3;
                burst->frames = 2;
                burst->count = 10;
                burst->particleSize = burst->radius + 224;
                if (burst->particleSize > MAX_UNIT_RADIUS_SMALL) {
                    burst->particleSize = MAX_UNIT_RADIUS_SMALL;
                }
                burst->index = slot;
                for (i = 0; i < BURST_COUNT; i++) {
                    g_MagicBurst[slot][i].active = 0;
                }
#ifndef RETAIL_JP
                BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&burst->pos), 0xA6);
#endif
            }
            g_BattleModels[slot].rootTrans.vy = g_MagicSavedTrans[slot].vy;
            g_BattleModels[slot].rootRot = g_MagicSavedRot[slot];
            if (!(g_MagicSavedFlags[slot] & BATTLE_MODEL_NO_SHADOW)) {
                g_BattleModels[slot].specialFlags &= ~BATTLE_MODEL_NO_SHADOW;
            }
            if (!(g_MagicSavedFlags[slot] & BATTLE_MODEL_NO_CURSOR)) {
                g_BattleModels[slot].specialFlags &= ~BATTLE_MODEL_NO_CURSOR;
            }
            for (i = 0; i < g_MagicLiftGroups[slot].count; i++) {
                other = g_MagicLiftGroups[slot].slots[i];
                g_BattleModels[other].rootTrans.vy = g_MagicSavedTrans[other].vy;
                g_BattleModels[other].rootRot = g_MagicSavedRot[other];
                if (!(g_MagicSavedFlags[other] & BATTLE_MODEL_NO_SHADOW)) {
                    g_BattleModels[other].specialFlags &= ~BATTLE_MODEL_NO_SHADOW;
                }
                if (!(g_MagicSavedFlags[other] & BATTLE_MODEL_NO_CURSOR)) {
                    g_BattleModels[other].specialFlags &= ~BATTLE_MODEL_NO_CURSOR;
                }
            }
#ifdef RETAIL_JP
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&burst->pos), 0xA6);
#endif
        }
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicDrawDust(void) {
    MagicTornadoEffect* effect = CURRENT_EFFECT;
    u8 level;

    g_MagicDustSprite.frameIndex = effect->frame;
    if (effect->frame >= 7) {
        level = 0x60 - (effect->frame - 7) * 12;
    } else {
        level = 0x60;
    }
    g_MagicDustSprite.color.r = g_MagicDustSprite.color.g = g_MagicDustSprite.color.b = level;
    BattleSetBillboardMatrix(&effect->pos, effect->value, -(effect->value >> 3));
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicDustSprite, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 15) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vx -= effect->velocity.vx >> 3;
        effect->velocity.vz -= effect->velocity.vz >> 3;
        effect->frame++;
    }
}

void MagicDrawFlash(void) {
    MagicFlashEffect* effect = (MagicFlashEffect*)CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    scale.vx = scale.vy = scale.vz = (effect->size * g_MagicFlashScales[effect->frame]) >> 12;
    ScaleMatrix(&matrix, &scale);
    BattleSetMatrixPosition(&effect->pos, -(effect->size >> 3), &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicFlashModel, MODEL_DEPTH_CUE | MODEL_SEMI_TRANS, 0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= FLASH_FRAMES - 1) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Light at the tip of the caster's weapon.
void MagicDrawCharge(void) {
    MagicFlashEffect* effect = (MagicFlashEffect*)CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    SVECTOR tip;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = effect->angle;
    RotMatrix(&rotation, &matrix);
    scale.vx = scale.vy = scale.vz = effect->size;
    ScaleMatrix(&matrix, &scale);
    tip.vx = 0;
    tip.vy = 0;
    tip.vz = -WEAPON_LENGTH;
    MagicGetBonePoint(WEAPON_MATRIX(g_MagicCaster), &tip, &effect->pos);
    BattleSetMatrixPosition(&effect->pos, -(effect->size >> 3), &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicChargeModel, MODEL_DEPTH_CUE | MODEL_SEMI_TRANS, 0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 12) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->angle += effect->spin;
        if (effect->frame < 5) {
            effect->size += effect->growth;
        }
        if (effect->frame >= 6) {
            effect->size -= effect->shrink;
        }
        effect->frame++;
    }
}

// Not used.
void MagicAddDust(void) {
    MagicBurstEffect* effect;
    MagicTornadoEffect* dust;
    s32 size;
    s32 angle;
    s32 distance;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    size = 0xDC0;
    effect = (MagicBurstEffect*)CURRENT_EFFECT;
    for (i = 0; i < effect->count; i++) {
        dust = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDust)];
        angle = rand() % 0x1000;
        distance = effect->radius + rand() % effect->radiusRange;
        dust->pos.vx = effect->pos.vx + ((rcos(angle) * distance) >> 12);
        dust->pos.vy = effect->pos.vy;
        dust->pos.vz = effect->pos.vz + ((rsin(angle) * distance) >> 12);
        distance = effect->speed + rand() % effect->speedRange;
        dust->velocity.vx = (rcos(angle) * distance) >> 12;
        dust->velocity.vy = 0;
        dust->velocity.vz = (rsin(angle) * distance) >> 12;
        angle = rand() % 2560 + 0x800;
        dust->value = (size * angle) >> 12;
    }
    if (effect->frame >= effect->frames) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}
