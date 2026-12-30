//! PSYQ=3.3 CC1=2.6.3
#include "tifa.h"

// Everything is as large as Tifa, within limits.
#define DOLPHIN_MIN_SIZE 0x100
#define DOLPHIN_MAX_SIZE 1600

#define DOLPHIN_POSES 13
#define FLASH_COUNT 6

extern SpriteRenderDesc g_MagicRiseDrop;
extern s32 g_MagicSplashColumnModel[];
extern s32 g_MagicSplashCrownModel[];
extern SVECTOR* g_MagicDolphinFrames[DOLPHIN_POSES]; // the vertices of each pose
extern s32 g_MagicDolphinModel[];
s32 g_MagicFlashFrames[FLASH_COUNT];
extern s32 g_MagicFlashHeights[FLASH_COUNT];

// A drop of water that shoots up, slows down and fades out.
void MagicDrawRiseDrop(void) {
    TifaBlowDrop* effect = &CURRENT_EFFECT->drop;
    CVECTOR* color;
    s32 shade;

    if (effect->frame < effect->delay) {
        if (!g_BattlePaused) {
            effect->frame++;
        }
        return;
    }
    if (effect->frame >= 2) {
        shade = -0x80 - ((effect->frame - 2) << 4); // from 0x80 down, in a byte the same as -0x80
    } else {
        shade = 0x80;
    }
    color = &g_MagicRiseDrop.color;
    color->b = shade;
    color->g = shade;
    color->r = shade;
    BattleSetBillboardMatrix(&effect->pos, effect->scale, -(effect->scale >> 3));
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicRiseDrop, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= effect->duration) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pos.vy += effect->velY;
        effect->velY += effect->accelY;
        if (effect->velY > 0) {
            effect->velY >>= 1;
        }
        effect->accelY += effect->accelY >> 5;
        effect->frame++;
    }
}

// The water that the dolphin throws up when it leaps out of the ground: a tall funnel.
void MagicDrawSplashColumn(void) {
    SVECTOR rot;
    MATRIX mat;
    VECTOR scale;
    TifaBlowSplash* effect = &CURRENT_EFFECT->splash;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    PLACE_MODEL(rot, mat, scale, effect->pos, effect->scale);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicSplashColumnModel, MODEL_SEMI_TRANS, 0x80, BLEND_ADD, 0);
    if (effect->frame >= effect->fadeStart) {
        SCRATCH_MODEL->color = 0x80 - FADE_PROGRESS(effect, 0x80);
    }
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= effect->duration) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->scale += effect->scaleVel;
        effect->scaleVel -= effect->scaleVel >> 3;
        effect->frame++;
    }
}

// The low crown around it, which gets wider and flatter.
void MagicDrawSplashCrown(void) {
    SVECTOR rot;
    MATRIX mat;
    VECTOR scale;
    TifaBlowSplash* effect = &CURRENT_EFFECT->splash;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &mat);
    mat.t[0] = effect->pos.vx;
    mat.t[1] = effect->pos.vy;
    mat.t[2] = effect->pos.vz;
    scale.vx = scale.vz = effect->scale;
    scale.vy = effect->scaleY;
    ScaleMatrix(&mat, &scale);
    CompMatrix(&g_BattleWorldView.m, &mat, &mat);
    SetRotMatrix(&mat);
    SetTransMatrix(&mat);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicSplashCrownModel, MODEL_SEMI_TRANS, 0x80, BLEND_ADD, 0);
    if (effect->frame >= effect->fadeStart) {
        SCRATCH_MODEL->color = 0x80 - FADE_PROGRESS(effect, 0x80);
    }
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= effect->duration) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->scale += effect->scaleVel;
        effect->scaleVel -= effect->scaleVel >> 3;
        effect->scaleY += effect->scaleYVel;
        effect->frame++;
    }
}

// The dolphin of Dolphin Blow: it leaps up and bends. From frame 8 on its nose tips down while it sinks slowly.
void MagicDrawDolphin(void) {
    SVECTOR rot;
    MATRIX mat;
    VECTOR scale;
    TifaBlowDolphin* effect = &CURRENT_EFFECT->dolphin;
    TifaDrawCtx* ctx;
    s32 frameIdx;
    s32 cue;

    rot.vx = effect->rotX;
    rot.vy = g_BattleModels[g_MagicCaster].rootRot.vy + 0x800;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &mat);
    mat.t[0] = effect->pos.vx;
    mat.t[1] = effect->pos.vy;
    mat.t[2] = effect->pos.vz;
    scale.vx = scale.vy = scale.vz = effect->scale;
    ScaleMatrix(&mat, &scale);
    CompMatrix(&g_BattleWorldView.m, &mat, &mat);
    SetRotMatrix(&mat);
    SetTransMatrix(&mat);
    frameIdx = effect->frame;
    if (frameIdx >= DOLPHIN_POSES) {
        frameIdx = DOLPHIN_POSES - 1;
    }
    ctx = TIFA_CTX;
    ctx->vertices = g_MagicDolphinFrames[frameIdx];
    ctx->model = g_MagicDolphinModel;
    ctx->ot = g_CurrentDb->ot;
    ctx->otShift = 12;
    ctx->prim = g_MagicPrimBuffer;
    if (effect->frame >= effect->fadeStart) {
        cue = FADE_PROGRESS(effect, 0x1000);
    } else {
        cue = 0;
    }
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = MagicDrawG3Model(ctx, cue);
    if (effect->frame >= effect->duration) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velX;
        effect->pos.vy += effect->velY;
        effect->pos.vz += effect->velZ;
        effect->velY += effect->accelY;
        if (effect->velY > 0) {
            effect->velY >>= 2;
        }
        effect->accelY += effect->accelY / 14;
        if (effect->frame >= 8) {
            effect->rotX += effect->rotXVel;
            effect->rotXVel += 5;
        }
        effect->frame++;
    }
}

// Dolphin Blow: the dolphin leaps out of the ground in front of Tifa and towards Tifa, drops rise around it and flashes
// mark the hit. A model faces against (rsin, rcos) of its turn, so a negative distance lies in front of it. Every spawn
// works out the distance again; with one shared value the registers differ.
void MagicTifaDolphinBlow(void) {
    TifaEffect* effect;
    TifaEffect* spawned;
    s32 size;
    s32 dist;
    s32 radius;
    s32 height;
    s32 speed;
    s32 accel;
    s32 i; // also the turn of Tifa: the original has both in one variable

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    BattleGetPartPosition(g_MagicCaster, TIFA_BODY, &g_MagicCasterPos);
    if (effect->hit.frame == 10) {
        size = g_BattleModels[g_MagicCaster].collisionRadius + 50;
        i = g_BattleModels[g_MagicCaster].rootRot.vy;
        if (size > DOLPHIN_MAX_SIZE) {
            size = DOLPHIN_MAX_SIZE;
        }
        if (size < DOLPHIN_MIN_SIZE) {
            size = DOLPHIN_MIN_SIZE;
        }
        effect->hit.scale = size;
        spawned = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDolphin)];
        dist = -(size * 300 / 256);
        spawned->dolphin.pos.vx = g_MagicCasterPos.vx + ((dist * rsin(i)) >> 12);
        spawned->dolphin.pos.vz = g_MagicCasterPos.vz + ((dist * rcos(i)) >> 12);
        // Original bug: nothing has set the height, it is what the last effect left in the slot.
        spawned->dolphin.pos.vy -= size * 400 / 256;
        spawned->dolphin.velX = (g_MagicCasterPos.vx - spawned->dolphin.pos.vx) / 20;
        spawned->dolphin.velY = -(size * 480) / 256;
        spawned->dolphin.velZ = (g_MagicCasterPos.vz - spawned->dolphin.pos.vz) / 20;
        spawned->dolphin.accelY = size * 60 / 256;
        spawned->dolphin.scale = size * 16;
        spawned->dolphin.rotX = 0;
        spawned->dolphin.rotXVel = 5;
        spawned->dolphin.duration = 20;
        spawned->dolphin.fadeStart = 14;
        spawned = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSplashCrown)];
        dist = -(size * 300 / 256);
        spawned->splash.pos.vx = g_MagicCasterPos.vx + ((dist * rsin(i)) >> 12);
        spawned->splash.pos.vy = 0;
        spawned->splash.pos.vz = g_MagicCasterPos.vz + ((dist * rcos(i)) >> 12);
        spawned->splash.scaleY = (size << 12) / 750;
        spawned->splash.scale = spawned->splash.scaleVel = spawned->splash.scaleY / 3;
        spawned->splash.scaleYVel = -(spawned->splash.scaleY / 24);
        spawned->splash.duration = 20;
        spawned->splash.fadeStart = 14;
        spawned = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSplashColumn)];
        dist = -(size * 300 / 256);
        spawned->splash.pos.vx = g_MagicCasterPos.vx + ((dist * rsin(i)) >> 12);
        spawned->splash.pos.vy = 0;
        spawned->splash.pos.vz = g_MagicCasterPos.vz + ((dist * rcos(i)) >> 12);
        spawned->splash.scale = spawned->splash.scaleVel = (size << 12) / 1350;
        spawned->splash.duration = 20;
        spawned->splash.fadeStart = 14;
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&g_MagicCasterPos), 0x196);
    }
    if (effect->hit.frame >= 10 && effect->hit.frame < 14) {
        size = g_BattleModels[g_MagicCaster].collisionRadius;
        i = g_BattleModels[g_MagicCaster].rootRot.vy;
        if (size > MAX_UNIT_RADIUS_SMALL) {
            size = MAX_UNIT_RADIUS_SMALL;
        }
        if (size < DOLPHIN_MIN_SIZE) {
            size = DOLPHIN_MIN_SIZE;
        }
        dist = -(effect->hit.scale * 300 / 256);
        g_MagicBurstPos.vx = g_MagicCasterPos.vx + ((dist * rsin(i)) >> 12);
        g_MagicBurstPos.vz = g_MagicCasterPos.vz + ((dist * rcos(i)) >> 12);
        radius = size * 580 / 256;
        speed = size * 470 / 256;
        accel = size * 58 / 256;
        height = size * 300 / 256;
        for (i = 0; i < 18; i++) {
            spawned = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRiseDrop)];
            spawned->drop.pos.vx = g_MagicBurstPos.vx + rand() % (radius * 2) - radius;
            spawned->drop.pos.vy = -(rand() % height);
            spawned->drop.pos.vz = g_MagicBurstPos.vz + rand() % (radius * 2) - radius;
            spawned->drop.velY = -(speed + rand() % (speed >> 2));
            spawned->drop.accelY = accel + rand() % (accel >> 2);
            dist = rand() % 0x500 + 0x700;
            spawned->drop.scale = (size * (dist << 3)) >> 12;
            spawned->drop.duration = 10;
            spawned->drop.delay = rand() % 4;
        }
    }
    if (effect->hit.frame >= g_MagicFlashFrames[0] && effect->hit.frame <= g_MagicFlashFrames[FLASH_COUNT - 1]) {
        BattleGetPartPosition(effect->hit.target, FIRST_BONE(effect->hit.target), &g_MagicBurstPos);
        for (i = 0; i < FLASH_COUNT; i++) {
            if (effect->hit.frame == g_MagicFlashFrames[i]) {
                spawned = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlash)];
                spawned->hit.pos.vx = g_MagicBurstPos.vx + rand() % 500 - 250;
                spawned->hit.pos.vy = g_MagicFlashHeights[i];
                spawned->hit.pos.vz = g_MagicBurstPos.vz + rand() % 500 - 250;
                size = rand() % 0x400 + 0xD00;
                spawned->hit.scale = (size * 0x999) >> 12;
            }
        }
    }
    if (effect->hit.frame == 10 || effect->hit.frame == 16) {
        BattleSpawnFootDust(g_MagicCaster);
        MagicSpawnFootSparkles(1);
    }
    if (effect->hit.frame == 11) {
        BattleQueueTargetImpact(effect->hit.target);
    }
    if (effect->hit.frame >= 23) {
        effect->hit.startFrame = EFFECT_DONE;
    }
    effect->hit.frame++;
}
