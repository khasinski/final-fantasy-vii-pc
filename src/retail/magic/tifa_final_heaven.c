//! PSYQ=3.3 CC1=2.6.3
#include "tifa_attack.h"
#include "magic/event_files.h"

SVECTOR g_MagicDashStep;
extern RECT g_MagicGroundArea;

// Final Heaven: the fist gathers light, Tifa darts to the target and the ground bursts under it.
void MagicTifaFinalHeaven(void) {
    VECTOR dir;
    VECTOR side;
    SVECTOR offset;
    MATRIX matrix;
    RECT ground;
    TifaBlastEffect* effect;
    TifaEffect* added;
    TifaEffect* burst;
    BattleEvent* event;
    s32 i;
    s32 value;
    s32 spread;
    s32 model;
    s32 level;
    s32 scale;
    s32 time; // the frame, later the duration of a rock

    offset.vx = 0;
    offset.vy = 0;
    offset.vz = -180;
    MagicGetBonePoint(&g_BattleModels[g_MagicCaster].bones[TIFA_HAND].m, &offset, &g_MagicTifaChargePos);
    if (g_BattlePaused) {
        return;
    }
    effect = &CURRENT_EFFECT->blast;
    if (effect->frame == 0) {
        added = &g_BattleEffectSlots[BattleEffectRegister(MagicTifaChargeOrb)];
        added->orb.scale = 0;
        added->orb.step = 150;
        added->orb.angle = 0;
        MagicBuildCircle(CIRCLE_POINTS, 0x400);
    }
    if (effect->frame == 12) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&g_MagicTifaChargePos), 0x241);
    }
    time = (u16)effect->frame; // the cast is needed by the compiler
    if (time >= 12 && time < 62) {
        for (i = 0; i < 6; i++) {
            if (g_BattleEffectCount >= 90) {
                break;
            }
            added = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawChargeLine)];
            added->line.pos = g_MagicTifaChargePos;
            dir.vx = rand() % 4096 - 2048;
            dir.vy = rand() % 4096 - 2048;
            dir.vz = rand() % 4096 - 2048;
            VectorNormal(&dir, &dir);
            value = effect->frame * 9 + 350 + rand() % 240;
            added->line.pos.vx += (value * dir.vx) >> 12;
            added->line.pos.vy += (value * dir.vy) >> 12;
            added->line.pos.vz += (value * dir.vz) >> 12;
            added->line.len = rand() % 100 + 210;
            added->line.lenStep = (effect->frame >> 1) + 16 + rand() % 16;
            added->line.speed = (effect->frame >> 1) + 22 + rand() % 26;
            added->line.green = (effect->frame >> 1) + 10 + rand() % 56;
            added->line.prevDist = added->line.lastDist = 10000;
        }
    }
    if (effect->frame == 68) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            g_BattleActorStates[i].flags |= ACTOR_FROZEN;
        }
        BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &effect->pos);
        i = g_BattleModels[effect->target].collisionRadius + 300;
        if (i < 1000) {
            i = 1000;
        }
        if (i > MAX_UNIT_RADIUS) {
            i = MAX_UNIT_RADIUS;
        }
        effect->scale = i + (i >> 1);
        ground.x = effect->pos.vx;
        ground.y = effect->pos.vz;
        ground.w = ground.h = i * 2;
        MagicRenderGround(&ground, &g_MagicGroundArea);
        BattleGetPartPosition(g_MagicCaster, FIRST_BONE(g_MagicCaster), &g_MagicCasterPos);
        g_MagicDashStep.vx = (effect->pos.vx - g_MagicCasterPos.vx) / 3;
        g_MagicDashStep.vz = (effect->pos.vz - g_MagicCasterPos.vz) / 3;
        event = BattleEventQueuePush(BATTLE_EVENT_LOAD_FILE);
        event->u.file = EVENT_FILE_TIFATIFA;
        event->buffer = g_MagicTexture;
    }
    if (effect->frame >= 68 && effect->frame < 71) {
        g_MagicBurstPos = g_MagicTifaChargePos;
        for (i = 0; i < 7; i++) {
            burst = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawHitRay)];
            burst->ray.duration = 10;
            burst->ray.follow = 1;
            dir.vx = rand() % 4096 - 2048;
            dir.vy = rand() % 4096 - 2048;
            dir.vz = rand() % 4096 - 2048;
            VectorNormal(&dir, &dir);
            burst->ray.direction.vx = dir.vx;
            burst->ray.direction.vy = dir.vy;
            burst->ray.direction.vz = dir.vz;
            burst->ray.direction.pad = rand() % 96 + 126;
            burst->ray.width = burst->ray.widthStep = (rand() % 300 + 1000) / burst->ray.duration;
            burst->ray.length = 4500;
            burst->ray.lengthStep = 0;
            side.vx = -dir.vy - dir.vz;
            side.vy = dir.vx - dir.vz;
            side.vz = dir.vx + dir.vy;
            VectorNormal(&side, &side);
            value = rand() % 4096;
            MagicRotateAboutAxis(value, &matrix, &dir);
            ApplyMatrixLV(&matrix, &side, &side);
            burst->ray.side.vx = side.vx;
            burst->ray.side.vy = side.vy;
            burst->ray.side.vz = side.vz;
        }
    }
    if (effect->frame == 80) {
        BattleWaitCdrom();
        BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    }
    if (effect->frame == 82) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            g_BattleActorStates[i].flags &= ~(u32)ACTOR_FROZEN; // unsigned: the original masks with 0xFFFD, not with -3
        }
    }
    if (effect->frame == 85) {
        added = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawGlint)];
        added->hit.pos = effect->pos;
        added->hit.scale = (effect->scale * 0x3000) / 1000;
    }
    if (effect->frame == 89) {
        added = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawHeavenPillar)];
        added->blast.pos = effect->pos;
        added->blast.pos.vy = 0;
        added->blast.scale = added->blast.scaleVel = (effect->scale << 12) / 4290;
        added->blast.rotY = rand() % 4096;
        added->blast.duration = 18;
        added->blast.fadeStart = 12;
        for (i = 0; i < 3; i++) {
            spread = rand() % 100;
            value = effect->scale + 100 + i * (spread + 100) + rand() % 200;
            added = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawHeavenRing)];
            added->blast.pos = effect->pos;
            added->blast.pos.vy = -(i * (spread * 4 + 700) + 500 + rand() % 650);
            added->blast.pos.pad = 2293; // the vertical scale
            added->blast.scale = added->blast.scaleVel = (value << 12) / 3750;
            added->blast.rotY = rand() % 4096;
            added->blast.rotYVel = rand() % 64 + 46;
            added->blast.duration = 18;
            added->blast.fadeStart = 12;
        }
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x176);
    }
    if (effect->frame >= 89 && effect->frame < 95) {
        value = effect->scale + (effect->scale >> 1);
        spread = value * 2;
        for (i = 0; i < 12; i++) {
            model = rand() % ROCK_MODELS;
            burst = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDebrisRock)];
            burst->rock.pos = effect->pos;
            burst->rock.pos.vx += rand() % spread - value;
            burst->rock.pos.vy -= rand() % (value >> 2) + 450;
            burst->rock.pos.vz += rand() % spread - value;
            burst->rock.velY = -(rand() % 240 + 380);
            burst->rock.accelY = rand() % 16 + 24;
            burst->rock.pos.pad = burst->rock.rotX = burst->rock.rotZ = rand() % 4096;
            burst->rock.rotXVel = rand() % 180 + 96;
            burst->rock.rotZVel = rand() % 200 + 78;
            scale = g_MagicRockScales[model] << 12;
            scale /= g_MagicRockSizes[model];
            burst->rock.scale = (scale * (rand() % 5632 + 1280)) >> 12;
            burst->rock.model = model;
            time = rand() % 10 + 12;
            burst->rock.duration = time;
            burst->rock.fadeStart = time - 6;
        }
    }
    if (effect->frame == 89) {
        g_BattleEffectSlots[BattleEffectRegister(MagicTifaHeavenTarget)].thrown.target = effect->target;
    }
    if (effect->frame == 11 || effect->frame == 69) {
        BattleSpawnFootDust(g_MagicCaster);
    }
    if (effect->frame >= 82 && effect->frame < 88) {
        BattleSpawnFootDust(g_MagicCaster);
    }
    if (effect->frame >= 85 && effect->frame < 95) {
        g_BattleWorldView.u.trans.vy = (effect->frame & 1) * 340;
    }
    if (effect->frame >= 84 && effect->frame < 87) {
        g_BattleModels[g_MagicCaster].rootTrans.vx += g_MagicDashStep.vx;
        g_BattleModels[g_MagicCaster].rootTrans.vz += g_MagicDashStep.vz;
    }
    if (effect->frame == 82) {
        added = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFinalHeavenTrail)];
        added->trail.duration = 10;
        added->trail.trail = g_MagicNextTrail;
        MagicNewTrail(16);
        MagicNewTrail(16);
        MagicNewTrail(16);
    }
    if (effect->frame < 16) {
        g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
        level = effect->frame << 7;
    } else if (effect->frame >= 117) {
        level = 0x800 - ((effect->frame - 117) << 8);
    } else {
        level = 0x800;
    }
    if (effect->frame >= 125) {
        level = 0;
        g_BattleWorldView.u.trans.vy = 0;
        effect->startFrame = EFFECT_DONE;
        g_BattleMenuLocked = 0;
    }
    g_BattleStageTint.level = level;
    effect->frame++;
}
