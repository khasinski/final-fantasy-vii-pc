//! PSYQ=3.3 CC1=2.6.3
#include "knights_attack.h"
#include "knights_09.h"

// A rock that flies along `path` and shrinks, or a flash that uses only pos and size. knights_attack.h declares
// the slots as KnightEffect, hence the casts.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR path;
    CVECTOR angle; // 256 steps per turn
    CVECTOR spin;
    s16 size;
    s16 pad1E;
} HOST_SLOT KnightRock;

extern KnightOrbitWork* g_MagicRockWork;
extern KnightTrailDesc g_MagicTrail9A;
extern KnightTrailDesc g_MagicTrail9B;
extern KnightOrbitWork* g_MagicKnight9Work;

void MagicDrawRock(void) {
    KnightRock* rock = (KnightRock*)CURRENT_EFFECT;
    s32 t = (rock->frame << 12) / 30;
    s32 ease;

    ease = MagicEaseCamera(t, 0x1E0);
    g_MagicRockWork->v.vx = rock->angle.r << 4;
    g_MagicRockWork->v.vy = rock->angle.g << 4;
    g_MagicRockWork->v.vz = rock->angle.b << 4;
    RotMatrixYXZ(&g_MagicRockWork->v, &g_MagicRockWork->mat);
    g_MagicRockWork->mat.t[0] = rock->pos.vx + ((rock->path.vx * ease) >> 12);
    g_MagicRockWork->mat.t[1] = rock->pos.vy + ((rock->path.vy * ease) >> 12);
    g_MagicRockWork->mat.t[2] = rock->pos.vz + ((rock->path.vz * ease) >> 12);
    ease = MagicEaseCamera(t, -0x1E0);
    g_MagicRockWork->scale.vx = g_MagicRockWork->scale.vy = g_MagicRockWork->scale.vz =
        (rock->size * LERP(0x1000, 0, ease)) >> 12;
    ScaleMatrix(&g_MagicRockWork->mat, &g_MagicRockWork->scale);
    CompMatrix(&g_MagicView, &g_MagicRockWork->mat, &g_MagicRockWork->mat);
    SetRotMatrix(&g_MagicRockWork->mat);
    SetTransMatrix(&g_MagicRockWork->mat);
    g_BattlePrim = BattleModelAddPrims(&g_MagicRock, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        if (++rock->frame >= 30) {
            rock->startFrame = EFFECT_DONE;
            return;
        }
        rock->angle.r += rock->spin.r;
        rock->angle.g += rock->spin.g;
        rock->angle.b += rock->spin.b;
    }
}

// One rock a frame, for ten frames.
void MagicEmitRocks(void) {
    KnightEffect* effect = CURRENT_EFFECT;
    KnightRock* rock;
    s32 rate;
    s32 length;

    if (!g_BattlePaused) {
        for (rate = WITH_FRACTION(ONE_PIECE, effect->frame); rate >= ONE_PIECE; rate -= ONE_PIECE) {
            rock = (KnightRock*)&g_BattleEffectSlots[BattleEffectRegister(MagicDrawRock)];
            g_MagicRockVec->vx = rand() % 8000 - 4000;
            g_MagicRockVec->vy = 0;
            g_MagicRockVec->vz = rand() % 8000 - 4000;
            rock->pos.vx = g_MagicRockFrom.vx + g_MagicRockVec->vx;
            rock->pos.vy = g_MagicRockFrom.vy;
            rock->pos.vz = g_MagicRockFrom.vz + g_MagicRockVec->vz;
            g_MagicRockVec->vx = g_MagicRockTo.vx - g_MagicRockFrom.vx;
            g_MagicRockVec->vy = g_MagicRockTo.vy - g_MagicRockFrom.vy;
            g_MagicRockVec->vz = g_MagicRockTo.vz - g_MagicRockFrom.vz;
            length = rand() % 0x400 + 0x1400;
            rock->path.vx = (g_MagicRockVec->vx * length) >> 12;
            rock->path.vy = (g_MagicRockVec->vy * length) >> 12;
            rock->path.vz = (g_MagicRockVec->vz * length) >> 12;
            *(s32*)&rock->angle = rand() & 0xFFFFFF; // rand() has only 15 bits: the third angle starts at 0
            rock->spin.r = rand() % 4 - 2;
            rock->spin.g = rand() % 4 - 2;
            rock->spin.b = rand() % 4 - 2;
            rock->size = rand() % 0x1000 + 0x2000;
        }
        if (++effect->frame >= 10) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawBurst(void) {
    KnightRock* burst = (KnightRock*)CURRENT_EFFECT;
    s32 frame = burst->frame;
    s32 scale;

    if (frame < 5) {
        scale = (burst->size * MagicEaseCamera((frame << 12) / 5, 0x1FF)) >> 12;
    } else if ((frame -= 5) < 5) {
        scale = (burst->size * (FP12_ONE - MagicEaseCamera((frame << 12) / 5, -0x1FF))) >> 12;
    } else {
        burst->startFrame = EFFECT_DONE;
        return;
    }
    MagicSetSpriteMatrix(&burst->pos, scale, -500);
    g_BattlePrim = BattleModelAddPrims(&g_MagicBurst, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        burst->frame++;
    }
}

// The blow of the ninth knight: rocks fall from g_MagicRockFrom, then bursts around the middle of the scene. The
// emitter does not read the place and the path that it gets here.
void MagicCastKnight9(void) {
    KnightEffect* effect = CURRENT_EFFECT;
    KnightRock* child;
    s32 rate;

    if (!g_BattlePaused) {
        if (effect->frame == 0) {
            child = (KnightRock*)&g_BattleEffectSlots[BattleEffectRegister(MagicEmitRocks)];
            child->pos.vx = effect->pos.vx * 2;
            child->pos.vy = effect->pos.vy * 2;
            child->pos.vz = effect->pos.vz * 2;
            child->path.vx = -child->pos.vx / 30;
            child->path.vy = -child->pos.vy / 30;
            child->path.vz = -child->pos.vz / 30;
        }
        if (effect->frame >= 30 && effect->frame < 40) { // frames 36..39 unreachable (ends at frame 35)
            for (rate = WITH_FRACTION(0x80, effect->frame - 30); rate >= ONE_PIECE; rate -= ONE_PIECE) {
                child = (KnightRock*)&g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)];
                child->pos.vx = rand() % 6000 - 3000;
                child->pos.vy = 0;
                child->pos.vz = rand() % 6000 - 3000;
                child->size = rand() % 0x800 + 0x800;
            }
        }
        if (effect->frame == 30) {
            MagicQueueKnightDamage();
        }
        if (effect->frame == 35) {
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
}

s32 MagicUpdateKnight9(void) {
    KnightEffect* effect = CURRENT_EFFECT;
    KnightModel* knight = effect->knight;
    s32 frame;
    s32 t;
    s32 ease;
    s32 angle;
    s32 radius;

    if (effect->frame != 0) {
        MagicDrawKnight(knight);
    } else {
        MagicSpawnSwordTrail(knight, 95, &g_MagicTrail9A);
        MagicSpawnSwordTrail(knight, 95, &g_MagicTrail9B);
    }
    if (!g_BattlePaused) {
        if (effect->frame == 71) {
            MagicGetKnightPart(&knight->bones[HAND_BONE].m,
                               &g_BattleEffectSlots[BattleEffectRegister(MagicCastKnight9)].pos);
        }
        frame = effect->frame;
        if (frame < 40) {
            if (frame == 0) {
                knight->aim = KNIGHT_AIM_POINT;
                knight->rot.vx = 0;
                knight->rot.vy = 0;
                knight->rot.vz = 20000;
            }
            t = (frame << 12) / 40;
            ease = MagicEaseCamera(t, -0x3D0);
            angle = LERP(0x300, 0x680, ease);
            radius = LERP(5000, 12000, ease);
            ease = MagicEaseCamera(t, -0x1FF);
            knight->scale = LERP(8, 0x1000, ease);
            knight->fade = 0x1000 - ease;
        } else if ((frame -= 40) < 40) {
            if (frame == 0) {
                knight->scale = 0x1000;
                knight->fade = 0;
            }
            angle = 0x680;
            radius = 12000;
        } else if ((frame -= 40) < 15) {
            t = (frame << 12) / 15;
            ease = MagicEaseCamera(t, 0x2FF);
            angle = 0x680;
            radius = LERP(12000, 20000, ease);
        } else {
            effect->startFrame = EFFECT_DONE;
            return 0;
        }
        PLACE_ON_ORBIT(knight, &g_MagicKnight9Orbit, g_MagicKnight9Work, angle, radius, 0x800, 20000);
        if (knight->pos.vz > 20000) {
            knight->tilt.vz = 0x800;
        } else {
            knight->tilt.vz = 0;
        }
        MagicStepKnightSkeleton(knight);
        effect->frame++;
    }
    return 0;
}
