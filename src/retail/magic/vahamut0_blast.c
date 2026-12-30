//! PSYQ=3.3 CC1=2.6.3
#include "vahamut0.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    s16 speed;
    s16 pad06;
    s16 distance;
    s16 pad0A;
    SVECTOR rot;
    s16 pad14[6];
} Vahamut0Ray;

// The column could stay wide for some frames first. That time is zero, but the test for it is in the code.
#define COLUMN_START 0
#define COLUMN_FRAMES 15

// The flash where the blast lands: grows for 15 frames and fades in the last ten.
void MagicDrawHitFlash(void) {
    Vahamut0Effect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 t;

    if (frame < 5) {
        g_MagicHitFlashModel.color = 0;
    } else {
        frame -= 5;
        if (frame < 10) {
            t = (frame << 12) / 10;
            g_MagicHitFlashModel.color = t;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }

    t = (effect->frame << 12) / 15;
    MagicSetSpriteMatrix(&g_MagicHitFlashPos, t, 0);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicHitFlashModel, &g_CurrentDb->otFront[1], 0, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// The dome of the blast, drawn twice, the second time a little smaller.
void MagicDrawDome(void) {
    MATRIX mat = {{{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, {0, 0, 0}};
    Vahamut0Effect* effect = CURRENT_EFFECT;
    s32 frame;

    if (effect->frame == 0) {
        g_MagicDomeModel.model = (s32*)FILE_PART(g_MagicFile, 1);
    }

    frame = effect->frame;
    if (frame < 89) {
        mat.m[0][0] = mat.m[1][1] = mat.m[2][2] = (MagicEaseCamera((frame << 12) / 89, -0x280) * 0x2000) >> 12;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }

    CompMatrix(&g_MagicView, &mat, &g_MagicDomeWork->matrix);
    SetRotMatrix(&g_MagicDomeWork->matrix);
    SetTransMatrix(&g_MagicDomeWork->matrix);
    g_BattlePrim = BattleModelAddPrims(&g_MagicDomeModel, g_CurrentDb->ot, 12, g_BattlePrim);
    g_MagicDomeWork->scale.vx = g_MagicDomeWork->scale.vy = g_MagicDomeWork->scale.vz = 0xF00;
    ScaleMatrix(&g_MagicDomeWork->matrix, &g_MagicDomeWork->scale);
    SetRotMatrix(&g_MagicDomeWork->matrix);
    g_BattlePrim = BattleModelAddPrims(&g_MagicDomeModel, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// One of the rings around the column: spreads and fades.
void MagicUpdateWaveRing(void) {
    Vahamut0Effect* effect = CURRENT_EFFECT;
    s32 frame;

    if (g_MagicWaveRingModel.model == NULL) {
        g_MagicWaveRingModel.model = (s32*)FILE_PART(g_MagicFile, 2);
    }

    frame = effect->frame;
    if (frame < 10) {
        g_MagicWaveRingModel.color = 0;
    } else {
        frame -= 10;
        if (frame < 5) {
            g_MagicWaveRingModel.color = (frame << 12) / 5;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }

    RotMatrixYXZ(&effect->rot, &g_MagicWaveRingWork->matrix);
    g_MagicWaveRingWork->matrix.t[0] = effect->pos.vx;
    g_MagicWaveRingWork->matrix.t[1] = effect->pos.vy;
    g_MagicWaveRingWork->matrix.t[2] = effect->pos.vz;
    g_MagicWaveRingWork->scale.vx = g_MagicWaveRingWork->scale.vz =
        (effect->scale * MagicEaseCamera((effect->frame << 12) / 15, -0x280)) >> 12;
    g_MagicWaveRingWork->scale.vy = 0x1000;
    ScaleMatrix(&g_MagicWaveRingWork->matrix, &g_MagicWaveRingWork->scale);
    CompMatrix(&g_MagicView, &g_MagicWaveRingWork->matrix, &g_MagicWaveRingWork->matrix);
    SetRotMatrix(&g_MagicWaveRingWork->matrix);
    SetTransMatrix(&g_MagicWaveRingWork->matrix);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicWaveRingModel, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Five rings at once, each higher and smaller than the last.
void MagicSpawnWaveRings(void) {
    Vahamut0Effect* effect = CURRENT_EFFECT;
    Vahamut0Effect* child;
    s32 size;
    s32 i;

    if (!g_BattlePaused) {
        size = 0x6000;
        for (i = 0; i < 5; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateWaveRing)];
            child->pos.vx = child->pos.vz = 0;
            child->pos.vy = i * -2000 - 5000;
            child->rot.vx = child->rot.vz = 0;
            child->rot.vy = rand() & 0xFFF;
            child->scale = size + 0x1000;
            size >>= 1;
        }
        effect->startFrame = EFFECT_DONE;
    }
}

// A ray that leaves the middle of the blast, gets longer and fades.
void MagicUpdateRay(Vahamut0Ray* ray) {
    s32 frame;
    s32 t;

    if (g_MagicRayModel.model == NULL) {
        g_MagicRayModel.model = (s32*)FILE_PART(g_MagicFile, 3);
    }

    frame = ray->frame;
    if (frame < 10) {
        g_MagicRayModel.color = 0;
    } else {
        frame -= 10;
        if (frame < 5) {
            g_MagicRayModel.color = (frame << 12) / 5;
        } else {
            ray->startFrame = EFFECT_DONE;
            return;
        }
    }

    RotMatrixYXZ(&ray->rot, g_MagicRayWork);
    g_MagicRayWork->t[0] = g_MagicRayWork->t[1] = g_MagicRayWork->t[2] = 0;
    CompMatrix(&g_MagicView, g_MagicRayWork, g_MagicRayWork);
    t = (ray->frame << 12) / 15;
    g_MagicRayMat.m[0][0] = g_MagicRayMat.m[1][1] = 0x1000;
    g_MagicRayMat.m[2][2] = t;
    g_MagicRayMat.t[2] = ray->distance + 2000;
    CompMatrix(g_MagicRayWork, &g_MagicRayMat, g_MagicRayWork);
    SetRotMatrix(g_MagicRayWork);
    SetTransMatrix(g_MagicRayWork);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicRayModel, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        ray->frame++;
        ray->distance += ray->speed;
    }
}

// Starts ten rays per frame at first and two at the end. The rate is in 1/256 rays.
void MagicSpawnRays(void) {
    Vahamut0Effect* effect = CURRENT_EFFECT;
    Vahamut0Ray* ray;
    s32 rate;

    if (!g_BattlePaused) {
        rate = (-(((effect->frame << 12) / 30) * (8 * ONE_PIECE)) >> 12) + 10 * ONE_PIECE;
        ADD_FRACTION(rate, effect->frame);
        while (rate >= ONE_PIECE) {
            rate -= ONE_PIECE;
            ray = (Vahamut0Ray*)MagicAddParticle((MagicParticleTask)MagicUpdateRay);
            ray->rot.vx = -rand() & 0x3FF;
            ray->rot.vy = rand() & 0xFFF;
            ray->rot.vz = 0;
            ray->distance = 0;
            ray->speed = rand() % 200 + 800;
        }
        effect->frame++;
        if (effect->frame >= 30) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// One puff; ends with its animation.
void MagicUpdateSmoke(Vahamut0Effect* smoke) {
    MagicSetSpriteMatrix(&smoke->pos, smoke->scale, 0);
    g_MagicSmokeSprite.frameIndex = smoke->frame;
    g_BattlePrim = MagicAddProjectedSprite(&g_MagicSmokeSprite, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        smoke->frame++;
        if (smoke->frame >= (u8)g_MagicSmokeAnim.frameCount) {
            smoke->startFrame = EFFECT_DONE;
        }
    }
}

// Smoke on the ground, on a circle that gets larger. The rate is in 1/256 puffs.
void MagicSpawnSmoke(void) {
    Vahamut0Effect* effect = CURRENT_EFFECT;
    Vahamut0Effect* smoke;
    s32 rate;
    s32 radius;
    s32 angle;
    s32 t;

    if (!g_BattlePaused) {
        t = (effect->frame << 12) / 30;
        rate = (-(t * (8 * ONE_PIECE)) >> 12) + 10 * ONE_PIECE;
        ADD_FRACTION(rate, effect->frame);
        radius = (t * 10000) >> 12;
        while (rate >= ONE_PIECE) {
            rate -= ONE_PIECE;
            smoke = MagicAddParticle(MagicUpdateSmoke);
            angle = rand() & 0xFFF;
            smoke->pos.vx = (radius * rsin(angle)) >> 12;
            smoke->pos.vy = 0;
            smoke->pos.vz = (radius * rcos(angle)) >> 12;
            smoke->scale = rand() % 1536 + 0x1000;
        }
        effect->frame++;
        if (effect->frame >= 30) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The column of light where the blast lands. It gets thinner from the start; the disc of light
// at its foot keeps its size.
void MagicDrawColumn(void) {
    Vahamut0Effect* effect = CURRENT_EFFECT;
    s32 frame;

    if (g_MagicColumnModel.model == NULL) {
        g_MagicColumnModel.model = (s32*)FILE_PART(g_MagicFile, 4);
        effect->pos.vx = effect->pos.vy = effect->pos.vz = 0;
    }

    frame = effect->frame;
    if (frame < COLUMN_START) {
        g_MagicColumnMat.m[0][0] = 0x7000;
    } else {
        frame -= COLUMN_START;
        if (frame < COLUMN_FRAMES) {
            g_MagicColumnMat.m[0][0] = (-(((frame << 12) / COLUMN_FRAMES) * 0x7000) >> 12) + 0x7000;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }

    SetRotMatrix(&g_MagicView);
    SetTransMatrix(&g_MagicView);
    RotTrans(&effect->pos, (VECTOR*)g_MagicColumnMat.t, &g_MagicColumnWork->flag);
    SetRotMatrix(&g_MagicColumnMat);
    SetTransMatrix(&g_MagicColumnMat);
    g_BattlePrim = BattleModelAddPrims(&g_MagicColumnModel, g_CurrentDb->ot, 12, g_BattlePrim);
    SetRotMatrix(&g_MagicColumnGlowMat);
    g_BattlePrim = BattleModelAddPrims(&g_MagicColumnGlowModel, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}
