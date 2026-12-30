//! PSYQ=3.3 CC1=2.6.3
#include "lasboss.h"
#include "summon_camera.h"

// Of MagicUpdateAttack
#define CHARGED_FRAME 70 // the charge has its full size, the smoke ends
#define BEAM_FRAME 110   // the charge, by now a little smaller, disappears
#define TUNNEL_FRAME 130
#define TUNNEL_CLOSE_FRAME 170
#define HIT_FRAME 180
#define TUNNEL_END_FRAME 190
#define ATTACK_FRAMES 200

#define TUNNEL_FRAMES 10 // of two pieces one behind the other, then the next two follow
// The burst and the beam last until the tunnel begins.
#define STARBURST_FRAMES (TUNNEL_FRAME - CHARGED_FRAME)
#define BEAM_FRAMES (TUNNEL_FRAME - BEAM_FRAME)

void MagicDrawBolt(void) {
    MATRIX turn;
    MATRIX matrix;
    SVECTOR rotation; // unused: left over, MagicDrawSpike in thunder2_spike.c turns its picture so
    s32 flag;
    MagicLasbossEffect* effect = CURRENT_EFFECT;
    s16 i;

    for (i = 0; i < 3; i++) {
        matrix.m[2][i] = 0;
        matrix.m[1][i] = 0;
        matrix.m[0][i] = 0;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->pos, (VECTOR*)matrix.t, &flag);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = 0x3000;
    RotMatrixYXZ(&effect->velocity, &turn);
    MulMatrix(&matrix, &turn);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    g_MagicBolt.frameIndex = effect->frame;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicBolt, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        if (++effect->frame == g_MagicBoltFrameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Grows while it draws in sparks and gives off lightning, then shrinks a little.
void MagicDrawCharge(void) {
    SVECTOR rotation;
    SVECTOR pos;
    MATRIX matrix;
    s32 flag;
    MagicLasbossEffect* effect = CURRENT_EFFECT;
    MagicLasbossEffect* child;
    s16 angle;
    s16 radius;
    s16 i;

    BattleSetBillboardMatrix(&effect->pos, effect->scale, -400);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicCharge, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame < CHARGED_FRAME - SPARK_FRAMES) {
            for (i = 0; i < 2; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSpark)];
                child->pos.vx = effect->pos.vx;
                child->pos.vy = effect->pos.vy;
                child->pos.vz = effect->pos.vz;
                rotation.vx = rand() % 1600 - 800;
                rotation.vy = rand() % 1600 - 800;
                rotation.vz = 0;
                RotMatrixZYX(&rotation, &matrix);
                matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                SetRotMatrix(&matrix);
                SetTransMatrix(&matrix);
                RotTransSV(&g_MagicSparkVelocity, &child->velocity, &flag);
                child->pos.vx += -child->velocity.vx * SPARK_FRAMES;
                child->pos.vy += -child->velocity.vy * SPARK_FRAMES;
                child->pos.vz += -child->velocity.vz * SPARK_FRAMES;
            }
            if (rand() % 4 == 0) {
                angle = rand() % 4096;
                radius = effect->scale / 5 + 200;
                pos.vx = effect->pos.vx + ((rcos(angle) * radius) >> 12);
                pos.vy = effect->pos.vy + ((rsin(angle) * radius) >> 12);
                pos.vz = effect->pos.vz;
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBolt)];
                child->pos.vx = pos.vx;
                child->pos.vy = pos.vy;
                child->pos.vz = pos.vz;
                child->velocity.vx = 0;
                child->velocity.vy = 0;
                child->velocity.vz = rand() % 800 + 0x670;
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawImpactExact)];
                child->pos.vx = pos.vx;
                child->pos.vy = pos.vy;
                child->pos.vz = pos.vz;
            }
        }
        if (effect->frame < CHARGED_FRAME) {
            effect->scale += 80;
        } else {
            effect->scale -= 40;
        }
        if (++effect->frame == BEAM_FRAME) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Rises in a widening spiral around the caster.
void MagicDrawSmoke(void) {
    SVECTOR pos;
    MagicLasbossEffect* effect = CURRENT_EFFECT;

    pos.vx = effect->pos.vx + ((rsin(effect->angle) * effect->scale) >> 12);
    pos.vz = effect->pos.vz + ((rcos(effect->angle) * effect->scale) >> 12);
    pos.vy = effect->pos.vy;
    BattleSetBillboardMatrix(&pos, effect->smokeSize, 0);
    g_MagicSmoke.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSmoke, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vy += effect->velocity.vy;
        effect->angle -= 64;
        effect->scale += 40;
        effect->velocity.vy -= 40;
        if (++effect->frame == g_MagicSmokeFrameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawDust(void) {
    MagicLasbossEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x2000, 0);
    g_MagicDust.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicDust, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vy -= 50;
        if (++effect->frame == g_MagicDustFrameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawStarburst(void) {
    MATRIX matrix;
    MATRIX view;
    SVECTOR rotation;
    MagicLasbossEffect* effect = CURRENT_EFFECT;

    rotation.vx = effect->frame << 8;
    rotation.vy = effect->frame << 8;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    ScaleMatrix(&matrix, &g_MagicStarburstScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicStarburst, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == STARBURST_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicSpawnDust(void) {
    MagicLasbossEffect* effect = CURRENT_EFFECT;
    MagicLasbossEffect* child;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame % 2 == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDust)];
        child->pos.vx = effect->pos.vx;
        child->pos.vz = effect->pos.vz + rand() % 800 - 400;
        child->pos.vy = -rand() % 400;
        child->velocity.vx = 100;
        child->velocity.vy = -400;
        child->velocity.vz = -400 - rand() % 200;
    }
    if (++effect->frame == 10) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicDrawBeam(void) {
    MATRIX matrix;
    MATRIX view;
    MagicLasbossEffect* effect = CURRENT_EFFECT;
    MagicLasbossEffect* child;

    RotMatrixYXZ(&g_MagicBeamRotation, &matrix);
    g_MagicBeamScale.vy = effect->frame * 0x640;
    ScaleMatrix(&matrix, &g_MagicBeamScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBeam, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame < 15) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicSpawnDust)];
            child->pos.vx = 2000;
            child->pos.vz = effect->pos.vz + effect->frame * 800;
            child->pos.vy = 0;
        }
        if (++effect->frame == BEAM_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawTunnel(void) {
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    MagicLasbossEffect* effect = CURRENT_EFFECT;

    RotMatrixYXZ(&g_MagicTunnelRotation, &matrix);
    scale.vy = 0x5000;
    scale.vx = scale.vz = g_MagicTunnelScale;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicTunnel, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vz += 698;
        if (++effect->frame == TUNNEL_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Shakes the camera, more and more.
void MagicUpdateShake(void) {
    MagicLasbossEffect* effect = CURRENT_EFFECT;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame < CHARGED_FRAME) {
        g_MagicShake++;
    }
    g_BattleCameraTarget.vy += -g_MagicShake / 2 + effect->frame % 2 * g_MagicShake;
    g_BattleCameraPos.vy += -g_MagicShake / 2 + effect->frame % 2 * g_MagicShake;
    if (++effect->frame == CHARGED_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicUpdateAttack(void) {
    MagicLasbossEffect* effect = CURRENT_EFFECT;
    MagicLasbossEffect* child;
    SVECTOR unused[7]; // the original reserves this space
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCharge)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        child->scale = 0;
        PLAY_SOUND(AKAO_PLAY_SLOT2, AKAO_PAN_CENTER, 0x13D);
    }
    if (effect->frame < CHARGED_FRAME) {
        if (effect->frame < 40) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSmoke)];
            child->pos.vx = effect->pos.vx;
            child->pos.vy = -400;
            child->pos.vz = effect->pos.vz;
            child->velocity.vy = -50;
            child->angle = rand() % 2048 - 1024;
            child->scale = rand() % 1000 + 500;
            child->smokeSize = 0x3000;
        } else {
            for (i = 0; i < 2; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSmoke)];
                child->pos.vx = effect->pos.vx;
                child->pos.vy = -400;
                child->pos.vz = effect->pos.vz;
                child->velocity.vy = -50;
                child->angle = rand() % 2048 - 1024;
                child->scale = rand() % 3000 + 1000;
                child->smokeSize = 0x4000;
            }
        }
    }
    if (effect->frame == CHARGED_FRAME) {
        BattleEffectRegister(MagicDrawFlash);
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawStarburst)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        PLAY_SOUND(AKAO_PLAY_SLOT2, AKAO_PAN_CENTER, 0x182);
        PLAY_SOUND(AKAO_PLAY_SLOT1, AKAO_PAN_CENTER, 0x241);
    }
    if (effect->frame == BEAM_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBeam)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
    }
    if (effect->frame == TUNNEL_FRAME) {
        PLAY_SOUND(AKAO_PLAY_SLOT0, AKAO_PAN_CENTER, 0x13E);
    }
    if (effect->frame >= TUNNEL_FRAME && effect->frame < TUNNEL_END_FRAME) {
        if (effect->frame % TUNNEL_FRAMES == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawTunnel)];
            child->pos.vx = effect->pos.vx;
            child->pos.vy = effect->pos.vy;
            child->pos.vz = effect->pos.vz;
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawTunnel)];
            child->pos.vx = effect->pos.vx;
            child->pos.vy = effect->pos.vy;
            child->pos.vz = effect->pos.vz - 6995;
        }
        if (rand() % 2 == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBolt)];
            child->pos.vx = 1000;
            child->pos.vy = effect->pos.vy + rand() % 1000 - 500;
            child->pos.vz = rand() % 4000 - 2000;
            child->velocity.vx = 0;
            child->velocity.vy = 0;
            child->velocity.vz = rand() % 1024 - 0x600;
        }
        for (i = 0; i < 3; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDust)];
            child->pos.vx = rand() % 600 + 1600;
            child->pos.vz = rand() % 4000 - 1000;
            child->pos.vy = -rand() % 400;
            child->velocity.vx = 0;
            child->velocity.vy = -200;
            child->velocity.vz = rand() % 100 + 400;
        }
        if (effect->frame >= TUNNEL_CLOSE_FRAME) {
            g_MagicTunnelScale -= 600;
        }
    }
    if (effect->frame == HIT_FRAME) {
        HIT_TARGETS();
    }
    if (++effect->frame == ATTACK_FRAMES) {
        PLAY_SOUND(AKAO_PLAY_SLOT2, AKAO_PAN_CENTER, SFX_NULL); // silence
        g_BattleMenuLocked = 0;
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicStart(s32 targets, s32 caster) {
    MagicLasbossEffect* effect;

    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    g_MagicTargets = targets;
    BattleEntityGetCenter(targets, &g_MagicCenter);
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)];
    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[15], &effect->pos);
    BattleEntityGetCenter(g_MagicTargets, &effect->velocity);
    g_MagicCameraMatrix.t[0] = g_MagicCameraMatrix.t[1] = 0;
    g_MagicCameraMatrix.t[2] = 0;
    RotMatrixYXZ(&g_MagicCameraRotation, &g_MagicCameraMatrix);
    MagicSpawnCamera(g_MagicCameraScript, &g_MagicCameraMatrix, caster);
    BattleEffectRegister(MagicUpdateShake);
    g_BattleMenuLocked = 1;
}
