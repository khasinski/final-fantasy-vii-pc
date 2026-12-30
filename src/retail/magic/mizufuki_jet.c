//! PSYQ=3.3 CC1=2.6.3
#include "mizufuki.h"

#define HIT_FRAME 55
#ifdef RETAIL_JP
#define SPLASH_END 18
#else
#define SPLASH_END 19
#endif

// Original bug: each target of the attack overwrites them, while sprites to the one before may still fly.
s16 g_MagicFlightFrames;

#ifndef RETAIL_JP
void MagicDrawSpray(void) {
    s32 p;
    s32 flag;
    s32 otz;
    TILE_1* prim;
    MagicWaterEffect* effect = CURRENT_DETACHED;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    prim = g_BattlePrim;
    SetTile1(prim);
    otz = RotTransPers(&effect->pos, (s32*)&prim->x0, &p, &flag);
    if (otz > 0) {
        prim->r0 = prim->g0 = prim->b0 = 0x80;
        AddPrim(&g_CurrentDb->ot[otz >> 2], prim);
        g_BattlePrim = prim + 1;
    }
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vx -= effect->velocity.vx / 4;
        effect->velocity.vy -= effect->velocity.vy / 4;
        effect->velocity.vz -= effect->velocity.vz / 4;
        effect->frame++;
        if (effect->frame == SPRAY_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
#endif

void MagicDrawStream(void) {
    MagicWaterEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x2000, 0);
    g_MagicStream.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicStream, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->frame++;
        if (effect->frame == g_MagicStreamFrames) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A small glow or a bubble that spirals up around the fountain.
void MagicDrawFoam(void) {
    SVECTOR pos;
    MagicWaterEffect* effect = CURRENT_EFFECT;

    pos.vx = effect->pos.vx + ((rsin(effect->angle) * effect->radius) >> 12);
    pos.vz = effect->pos.vz + ((rcos(effect->angle) * effect->radius) >> 12);
    pos.vy = effect->pos.vy;
    BattleSetBillboardMatrix(&pos, 0x1000, 0);
    g_MagicFoam.frames = g_MagicFoamAnims[effect->type];
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicFoam, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vy -= 200;
        effect->angle += 0x100;
        effect->radius += 100;
        effect->frame++;
        if (effect->frame == FOAM_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A bubble that is thrown up and outwards, at full brightness for 13 frames and then darker.
void MagicDrawDrop(void) {
    MagicWaterEffect* effect = CURRENT_EFFECT;
    s16 frame = effect->frame;
    s16 level;

    if (frame < 12) {
        level = 8;
    } else {
        level = DROP_FRAMES - frame;
    }
    BattleSetBillboardMatrix(&effect->pos, 0x800, 0);
    g_MagicDrop.color.r = g_MagicDrop.color.g = g_MagicDrop.color.b = level << 4;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicDrop, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vy += 10;
        effect->frame++;
        if (effect->frame == DROP_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The water turns on the ground, and streams and bubbles rise from it.
void MagicDrawFountain(void) {
    SVECTOR angles;
    MATRIX view;
    MATRIX world;
    MagicWaterEffect* child;
    s16 angle;
    s16 i;
    MagicWaterEffect* effect = CURRENT_EFFECT;

    angles.vx = angles.vz = 0;
    angles.vy = effect->frame << 6;
    RotMatrixYXZ(&angles, &world);
    ScaleMatrix(&world, &g_MagicFountainScale);
    world.t[0] = effect->pos.vx;
    world.t[1] = effect->pos.vy + 400;
    world.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicFountain.color = g_MagicFountainLevel << 3;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicFountain, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame < 37) {
            for (i = 0; i < 2; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawStream)];
                child->pos.vx = effect->pos.vx;
                child->pos.vy = effect->pos.vy;
                child->pos.vz = effect->pos.vz;
                child->velocity.vx = (rsin(effect->frame * 0xC0 + i * 0x800) * 70) >> 12;
                child->velocity.vz = (rcos(effect->frame * 0xC0 + i * 0x800) * 70) >> 12;
                child->velocity.vy = -180;
            }
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFoam)];
            child->pos.vx = effect->pos.vx;
            child->pos.vy = effect->pos.vy;
            child->pos.vz = effect->pos.vz;
            child->angle = rand() % 0x1000;
            child->radius = 0;
            child->type = rand() % 2;
            for (i = 0; i < 2; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDrop)];
                child->pos.vx = effect->pos.vx;
                child->pos.vy = effect->pos.vy;
                child->pos.vz = effect->pos.vz;
                angle = rand() % 0x1000;
                child->velocity.vx = (rsin(angle) * 120) >> 12;
                child->velocity.vz = (rcos(angle) * 120) >> 12;
                child->velocity.vy = -100 - rand() % 100;
            }
        }
        if (effect->frame < 16) {
            g_MagicFountainLevel++;
        }
        if (effect->frame >= 30) { // original bug: once less than up, a level of 1 stays
            g_MagicFountainLevel--;
        }
        effect->frame++;
        if (effect->frame == FOUNTAIN_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// One sprite of the jet; the first of every frame breaks on the target.
void MagicDrawJet(void) {
#ifdef RETAIL_JP
    SVECTOR unused; // the original reserves this space
#else
    SVECTOR angles;
    SVECTOR velocity;
    MATRIX rotation;
    s16 i;
#endif
    MagicWaterEffect* child;
    MagicWaterEffect* effect = CURRENT_EFFECT;

    // the cast is needed by the compiler
    BattleSetBillboardMatrix(&effect->pos, (s16)(effect->type * 200 + 0x1000), 0);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicJet, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->angle += 0x80; // original dead update; MagicDrawJet never reads angle
        if (effect->frame == g_MagicFlightFrames) {
            if (effect->target == 0) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSplash)];
                BattleGetPartPosition(g_MagicTarget, FIRST_BONE(g_MagicTarget), &child->pos);
                child->pos.vx += rand() % 800 - 400;
                child->pos.vy += rand() % 800 - 400;
                child->pos.vz += rand() % 800 - 400;
                child->type = 0;
#ifndef RETAIL_JP
                for (i = 0; i < SPRAY_COUNT; i++) {
                    child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawSpray)];
                    BattleGetPartPosition(g_MagicTarget, FIRST_BONE(g_MagicTarget), &child->pos);
                    velocity.vx = 0;
                    velocity.vy = 0;
                    velocity.vz = rand() % 100 + 250;
                    angles.vx = rand();
                    angles.vy = rand();
                    angles.vz = 0;
                    RotMatrix(&angles, &rotation);
                    ApplyMatrixSV(&rotation, &velocity, &child->velocity);
                }
#endif
            }
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
        if (effect->frame == JET_SPRITE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdateJet(void) {
    MagicWaterEffect* effect = CURRENT_EFFECT;
    MagicWaterEffect* child;
    s16 angle;
    s16 i;
#ifdef RETAIL_JP
    VECTOR unused[3]; // the original reserves this space
#else
    VECTOR unused; // the original reserves this space
#endif

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawImpactExact)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
    }
    if (effect->frame < JET_SPAWN_FRAMES) {
        for (i = 0; i < JET_SPRITES; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawJet)];
            child->pos.vx = effect->pos.vx;
            child->pos.vy = effect->pos.vy;
            child->pos.vz = effect->pos.vz;
            child->pos.vx += effect->velocity.vx * (JET_SPRITES - 1 - i) / JET_SPRITES;
            child->pos.vy += effect->velocity.vy * (JET_SPRITES - 1 - i) / JET_SPRITES;
            child->pos.vz += effect->velocity.vz * (JET_SPRITES - 1 - i) / JET_SPRITES;
            child->velocity.vx = effect->velocity.vx;
            child->velocity.vy = effect->velocity.vy;
            child->velocity.vz = effect->velocity.vz;
            child->type = (JET_SPAWN_FRAMES - effect->frame) * JET_SPRITES - i;
            child->angle = rand() % 0x1000; // unread by MagicDrawJet
            child->unused = rand() % 2;
            child->radius = child->type * 20 + rand() % 200; // unread by MagicDrawJet
            child->target = i;
        }
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(effect->target);
    }
    if (effect->frame >= 10 && effect->frame < SPLASH_END) {
        angle = effect->frame * 0x200 - 0x1800;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSplash)];
        BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
        child->pos.vx += (rcos(angle) * 600) >> 12;
        child->pos.vy += (rsin(angle) * 600) >> 12;
        child->type = 1;
    }
    if (effect->frame == 15) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFountain)];
        BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
        child->pos.vy = 0;
        BattlePlaySoundAtActor(0x1BE, effect->target, 0);
    }
    effect->frame++;
    if (effect->frame == JET_FRAMES) {
        BattleStartStageFade(0, 10);
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicLaunch(s32 target, s32 caster) {
    VECTOR direction;
    VECTOR distance;
    SVECTOR pos;
    MagicWaterEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateJet)];

    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_MOUTH], &effect->pos);
    BattleGetPartPosition(target, FIRST_BONE(target), &pos);
    distance.vx = pos.vx - effect->pos.vx;
    distance.vy = pos.vy - effect->pos.vy;
    distance.vz = pos.vz - effect->pos.vz;
    VectorNormal(&distance, &direction);
    effect->velocity.vx = (direction.vx * 1000) >> 12;
    effect->velocity.vy = (direction.vy * 1000) >> 12;
    effect->velocity.vz = (direction.vz * 1000) >> 12;
    g_MagicFlightFrames = effect->velocity.vz != 0 ? distance.vz / effect->velocity.vz : 1;
    effect->target = g_MagicTarget = target;
#ifdef RETAIL_JP
    BattlePlaySoundAtActor(0xEB, caster, 0);
#endif
}

void MagicStart(s32 targets, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 4, MagicLaunch);
    g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
    BattleStartStageFade(0xC00, 10);
}
