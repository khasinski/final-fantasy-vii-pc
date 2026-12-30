//! PSYQ=3.3 CC1=2.6.3
#include "bushin2.h"
#include "play_sound.h"

#define ROUNDS_START 42

// The rest of the time line, in frames
#define ORB_FRAME 20
#define WALK_FRAME 69    // three steps towards the first target
#define TUNNEL_FRAME 169 // the background of the last hit
#define WAVE_FRAME 171
#define BURST_FRAME 185
#define FLASH_FRAME 250
#define SCENE_BACK_FRAME 265
#define ATTACK_FRAMES 280

#define BURST_FRAMES 40
#define BURST_FADE_FRAME 32
#define FLASH_FRAMES 20

ModelRenderDesc g_MagicBurst;
extern s16 g_MagicBurstFade;
s16 g_MagicFlashLevel;
s16 g_MagicRound;
s16 g_MagicHitDelay;
SVECTOR g_MagicTargetPos;
SVECTOR g_MagicBeside;
s16 g_MagicTargetAngle;
s16 g_MagicTarget;

// Shines behind the caster, below their hand, and sends out rays in random directions.
void MagicDrawBurst(void) {
    MATRIX local; // unused, like `view`: left over, MagicDrawBushinBeam in bushin2_rings.c has them for its model
    MATRIX view;
    SVECTOR pos;
    Bushin2Effect* effect = CURRENT_EFFECT;
    Bushin2Effect* ray;
    s32 z;

    BattleGetPartPosition(g_MagicCaster, g_BattleModels[g_MagicCaster].boneIndices[PART_HAND], &pos);
    z = pos.vz;
    if (MODEL_ROTATION(g_MagicCaster)->vy == 0) {
        z += 500;
    } else {
        z -= 500;
    }
    pos.vz = z;
    pos.vy += 700;
    BattleSetBillboardMatrix(&pos, effect->scale, 200);
    SetFarColor(0, 0, 0);
    g_MagicBurst.color = g_MagicBurstFade;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBurst, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (g_BattlePaused) {
        return;
    }
    if (effect->frame < 10) {
        effect->scale += (s16)(10 - effect->frame) * 20;
    }
    if (effect->frame < 28) {
        ray = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBushinRayB)];
        ray->pos.vx = pos.vx;
        ray->pos.vy = pos.vy;
        ray->pos.vz = pos.vz;
        ray->duration = rand() % 4096;
        ray->scale = rand() % 4096 + 0x2000;
    }
    if (effect->frame >= BURST_FADE_FRAME) {
        effect->scale += (s16)(BURST_FRAMES - effect->frame) * 200;
        g_MagicBurstFade += 0x200;
    }
    if (++effect->frame == BURST_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

// Whitens the whole screen and fades again, near the end.
void MagicDrawFlash(void) {
    Bushin2Effect* effect = CURRENT_EFFECT;

    g_BattlePrim = BattleAddScreenFlash(g_MagicFlashLevel, g_MagicFlashLevel, g_MagicFlashLevel);
    if (g_BattlePaused) {
        return;
    }
    g_MagicFlashLevel = (rsin(effect->frame * 102) * 384) >> 12;
    g_MagicFlashLevel = g_MagicFlashLevel >= 256 ? 255 : g_MagicFlashLevel;
    if (++effect->frame == FLASH_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

// The placement of the root of a model has the layout of a bone. The sounds of a hit need it,
// MODEL_POS does not match there.
#define CASTER_ROOT MODEL_ROOT(g_BattleModels[g_MagicCaster])
#define PLAY_CASTER_SOUND(op, sound) PLAY_SOUND_AT(MODEL_POS(g_MagicCaster), op, sound)

// The whole attack: the caster gathers strength, then stands in front of a target for each of the 15 hits.
void MagicUpdateBushin(void) {
    MATRIX matrix;
    SVECTOR rotation;
    SVECTOR offset;
    s32 flag;
    Bushin2Effect* effect = CURRENT_EFFECT;
    Bushin2Effect* child;
    BattleEvent* event;
    s16 distance; // or an angle, or a size
    s16 count;
    s16 i;
    s16 step;
    s32 angle;
    s16 target;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame >= WALK_FRAME && effect->frame < WALK_FRAME + 3) {
        g_BattleModels[g_MagicCaster].rootTrans.vx += effect->vel.vx;
        g_BattleModels[g_MagicCaster].rootTrans.vz += effect->vel.vz;
        MagicSpawnBushinDust(MODEL_POS(g_MagicCaster), 200, -100, 2);
    }
    if (effect->frame == WALK_FRAME) {
        PLAY_CASTER_SOUND(AKAO_PLAY_SLOT2, SFX_RUN_TO_ENEMY);
    }
    if (effect->frame == 18 || effect->frame == 185 || effect->frame == 245) {
        g_BattleActorStates[g_MagicCaster].flags |= ACTOR_FROZEN;
    }
    if (effect->frame == 60 || effect->frame == 235 || effect->frame == 270) {
        g_BattleActorStates[g_MagicCaster].flags &= ~(ACTOR_FROZEN | ACTOR_DRAW_LAST);
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBushinPillar)];
        BattleGetPartPosition(g_MagicCaster, FIRST_BONE(g_MagicCaster), &child->pos);
        child->pos.vy = 0;
        PLAY_CASTER_SOUND(AKAO_PLAY_SLOT2, 0x28E);
    }
    if (effect->frame == ORB_FRAME) {
        g_BattleEffectSlots[BattleEffectRegister(MagicDrawOrb)].scale = 0x6000;
        PLAY_CASTER_SOUND(AKAO_PLAY_SLOT1, 0x188);
    }
    if (effect->frame == 30) {
        PLAY_CASTER_SOUND(AKAO_PLAY_SLOT2, SFX_NULL); // silence
    }
    if (effect->frame == BURST_FRAME) {
        g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)].scale = 0x80;
    }
    if (effect->frame == BURST_FRAME) {
        PLAY_CASTER_SOUND(AKAO_PLAY_SLOT2, 0x241);
    }
    if (effect->frame == 219) {
        PLAY_CASTER_SOUND(AKAO_PLAY_SLOT2, 0x189);
    }
    if (effect->frame == WAVE_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBushinWaveA)];
        BattleGetPartPosition(g_MagicCaster, FIRST_BONE(g_MagicCaster), &child->pos);
        child->pos.vy = 0;
        PLAY_CASTER_SOUND(AKAO_PLAY_SLOT2, 0x30);
    }
    if (effect->frame >= WAVE_FRAME && effect->frame < WAVE_FRAME + 10) {
        BattleGetPartPosition(g_MagicCaster, g_BattleModels[g_MagicCaster].boneIndices[PART_FOOT], &offset);
        MagicSpawnBushinDust(&offset, 100, 100, 1);
    }
    if (effect->frame == TUNNEL_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawTunnel)];
        child->pos.vx = 0;
        child->pos.vy = -1000;
        child->pos.vz = 16000;
    }
    if (effect->frame == FLASH_FRAME) {
        BattleEffectRegister(MagicDrawFlash);
    }
    if (g_MagicRound < ROUND_COUNT && effect->frame == g_MagicRoundFrames[g_MagicRound] + ROUNDS_START) {
        target = g_BattleTargetSlots[g_MagicRound];
        g_MagicTarget = target;
        g_MagicTargetPos.vx = MODEL_POS(target)->vx;
        g_MagicTargetPos.vy = MODEL_POS(target)->vy;
        g_MagicTargetPos.vz = MODEL_POS(target)->vz;
        if (g_MagicTargetPos.vz < effect->pos.vz) {
            g_MagicTargetAngle = 0;
        } else {
            g_MagicTargetAngle = 0x800;
        }
        distance = g_BattleModels[g_MagicTarget].collisionRadius + TARGET_DISTANCE;
        g_MagicBeside.vx = g_MagicTargetPos.vx + ((rsin(g_MagicTargetAngle) * distance) >> 12);
        g_MagicBeside.vy = 0;
        g_MagicBeside.vz = g_MagicTargetPos.vz + ((rcos(g_MagicTargetAngle) * distance) >> 12);
        MODEL_POS(g_MagicCaster)->vx = g_MagicBeside.vx;
        MODEL_POS(g_MagicCaster)->vy = g_MagicBeside.vy;
        MODEL_POS(g_MagicCaster)->vz = g_MagicBeside.vz;
        MODEL_ROTATION(g_MagicCaster)->vx = 0;
        MODEL_ROTATION(g_MagicCaster)->vy = g_MagicTargetAngle;
        MODEL_ROTATION(g_MagicCaster)->vz = 0;
        g_MagicHitDelay = g_MagicHitFrames[g_MagicRound] - g_MagicRoundFrames[g_MagicRound];
        BattleSpawnTrail(g_BattleWeaponModels[g_MagicCaster].bones, 800, 0x208020, 4,
                         g_MagicRoundFrames[g_MagicRound + 1] - g_MagicRoundFrames[g_MagicRound]);
        BattleGetPartPosition(g_MagicCaster, g_BattleModels[g_MagicCaster].boneIndices[PART_FOOT], &offset);
        MagicSpawnBushinDust(&offset, 200, -100, 4);
    }
    if (g_MagicHitDelay > 0 && --g_MagicHitDelay == 0) {
        event = BattleEventQueuePush(BATTLE_EVENT_TARGET_SEQUENCE);
        event->target = g_MagicTarget;
        event->u.hit = g_MagicRound;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicSpawnHitSprites)];
        child->target = g_MagicTarget;
        child->scale = g_MagicHitScales[g_MagicRound];
        child->duration = g_MagicHitDurations[g_MagicRound];
        if (g_MagicRound != LAST_ROUND) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBushinRingA)];
            BattleGetPartPosition(g_MagicTarget, FIRST_BONE(g_MagicTarget), &child->pos);
            distance = g_MagicRingRolls[g_MagicRound];
            if (distance == ROLL_UPRIGHT) {
                rotation.vx = 0x400;
                rotation.vy = 0;
                rotation.vz = 0;
            } else {
                rotation.vx = 0;
                rotation.vy = g_MagicTargetAngle;
                rotation.vz = distance;
            }
            child->vel.vx = rotation.vx;
            child->vel.vy = rotation.vy;
            child->vel.vz = rotation.vz;
            child->scale = g_MagicRingScales[g_MagicRound];
            child->fade = 0;
            child->duration = 4;
            count = g_MagicBeamCounts[g_MagicRound];
            if (count > 0) {
                count += count;
                step = 0x1000 / count;
                for (i = 0; i < count; i++) {
                    distance = rand() % 200 + 200;
                    child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBushinBeam)];
                    BattleGetPartPosition(g_MagicTarget, FIRST_BONE(g_MagicTarget), &child->pos);
                    angle = i * step;
                    offset.vx = (rsin(angle) * distance) >> 12;
                    offset.vy = 0;
                    offset.vz = (rcos(angle) * distance) >> 12;
                    RotMatrix(&rotation, &matrix);
                    matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                    SetRotMatrix(&matrix);
                    SetTransMatrix(&matrix);
                    RotTransSV(&offset, &child->vel, &flag);
                    child->scale = rand() % 0x6000 + 0x2000;
                }
            }
            distance = g_MagicWaveScales[g_MagicRound];
            if (distance > 0) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBushinWaveB)];
                BattleGetPartPosition(g_MagicTarget, FIRST_BONE(g_MagicTarget), &child->pos);
                child->pos.vy = 0;
                child->scale = distance;
            }
            if (g_MagicRound < LAST_ROUND) {
                if (g_MagicRound == LAST_ROUND - 1) {
                    g_BattleStageHideFlags |= STAGE_HIDE_SCENE;
                } else {
                    g_BattleStageTint.color.r = g_MagicStageColors[g_MagicRound].r;
                    g_BattleStageTint.color.g = g_MagicStageColors[g_MagicRound].g;
                    g_BattleStageTint.color.b = g_MagicStageColors[g_MagicRound].b;
                }
            }
            PLAY_SOUND_AT(&CASTER_ROOT->trans, AKAO_PLAY_SLOT2, 0x13C);
            PLAY_SOUND_AT(&CASTER_ROOT->trans, AKAO_PLAY_SLOT1, SFX_SWORD_CRIT);
        } else {
            for (i = 0; i < 4; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBushinRingB)];
                BattleGetPartPosition(g_MagicTarget, FIRST_BONE(g_MagicTarget), &child->pos);
                child->vel.vx = 0;
                child->vel.vy = 0;
                child->vel.vz = i * 0x200;
                child->scale = g_MagicRingScales[LAST_ROUND];
                child->fade = 0;
                child->duration = 6;
            }
            for (i = 0; i < g_MagicBeamCounts[LAST_ROUND]; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBushinBeam)];
                BattleGetPartPosition(g_MagicTarget, FIRST_BONE(g_MagicTarget), &child->pos);
                offset.vx = 0;
                offset.vy = 0;
                offset.vz = rand() % 200 + 400;
                rotation.vx = rand() % 4096;
                rotation.vy = rand() % 4096;
                rotation.vz = 0;
                RotMatrix(&rotation, &matrix);
                matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                SetRotMatrix(&matrix);
                SetTransMatrix(&matrix);
                RotTransSV(&offset, &child->vel, &flag);
                child->scale = rand() % 0x2000 + 0x6000;
            }
            PLAY_SOUND_AT(&CASTER_ROOT->trans, AKAO_PLAY_SLOT2, 0x285);
            PLAY_SOUND_AT(&CASTER_ROOT->trans, AKAO_PLAY_SLOT1, 0x22A);
        }
        if (g_MagicRound >= 5) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBushinHit)];
            BattleGetPartPosition(g_MagicTarget, FIRST_BONE(g_MagicTarget), &child->pos);
            child->scale = 0x3000;
            child->fade = 0;
        }
        g_MagicRound++;
    }
    if (effect->frame == SCENE_BACK_FRAME) {
        g_BattleStageTint.level = 0;
        g_BattleStageHideFlags &= ~STAGE_HIDE_SCENE;
    }
    if (++effect->frame == ATTACK_FRAMES) {
        g_MagicDone = 1;
        g_BattleMenuLocked = 0;
        effect->startFrame = EFFECT_DONE;
    }
}
