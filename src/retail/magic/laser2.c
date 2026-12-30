//! PSYQ=3.3 CC1=2.6.3
#include "laser2.h"

MagicTrailPiece* MagicAddLaserTrail(void) {
    s16 i;

    for (i = 0; i < TRAIL_COUNT; i++) {
        if (g_MagicTrails[i].active == 0) {
            g_MagicTrails[i].active = 1;
            g_MagicTrails[i].frame = 0;
            return &g_MagicTrails[i];
        }
    }
    return NULL;
}

// Every piece of a trail is an upright band that fades out.
void MagicDrawLaserTrails(void) {
    s16 i;
    SVECTOR v0;
    SVECTOR v1;
    SVECTOR v2;
    SVECTOR v3;
    s32 p;
    s32 flag;
    s32 otz;
    POLY_G4* poly;
    MagicTrailPiece* trail;
    s16 level;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    for (i = 0; i < TRAIL_COUNT; i++) {
        if (g_MagicTrails[i].active != 0) {
            trail = &g_MagicTrails[i];
            v0.vx = trail->from.vx;
            v0.vy = trail->from.vy + TRAIL_HALF_HEIGHT;
            v0.vz = trail->from.vz;
            v2.vx = trail->from.vx;
            v2.vy = trail->from.vy - TRAIL_HALF_HEIGHT;
            v2.vz = trail->from.vz;
            v1.vx = trail->to.vx;
            v1.vy = trail->to.vy + TRAIL_HALF_HEIGHT;
            v1.vz = trail->to.vz;
            v3.vx = trail->to.vx;
            v3.vy = trail->to.vy - TRAIL_HALF_HEIGHT;
            v3.vz = trail->to.vz;

            poly = g_MagicPrimBuffer;
            otz = RotAverage4(&v0, &v1, &v2, &v3, (s32*)&poly->x0, (s32*)&poly->x1, (s32*)&poly->x2,
                              (s32*)&poly->x3, &p, &flag);
            if (otz > 0) {
                poly->code = PRIM_POLY_G4 | PRIM_TRANS;
                setlen(poly, 8);
                level = 0x80 - g_MagicTrails[i].frame * 16;
                poly->r0 = poly->r1 = poly->r2 = poly->r3 = 0;
                poly->g0 = poly->g1 = poly->g2 = poly->g3 = level >> 1;
                poly->b0 = poly->b1 = poly->b2 = poly->b3 = level;
                AddPrim(&g_CurrentDb->ot[otz >> 2], poly);
                g_MagicPrimBuffer = poly + 1;
            }
        }
    }
}

// A bug of the original: every target starts this task, and each of them draws and ages all the pieces.
void MagicUpdateLaserTrails(void) {
    Laser2BeamEffect* effect = CURRENT_EFFECT;
    s16 i;

    MagicDrawLaserTrails();
    if (!g_BattlePaused) {
        for (i = 0; i < TRAIL_COUNT; i++) {
            if (g_MagicTrails[i].active != 0) {
                if (++g_MagicTrails[i].frame == TRAIL_FRAMES) {
                    g_MagicTrails[i].active = 0;
                }
            }
        }
        if (++effect->frame == ATTACK_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicGetLaserEnd(Laser2BeamEffect* effect, SVECTOR* out) {
    out->vx = effect->pos.vx + ((rcos(effect->angle) * effect->radius) >> 12);
    out->vy = effect->pos.vy;
    out->vz = effect->pos.vz + ((rsin(effect->angle) * effect->radius) >> 12);
}

void MagicUpdateLaserBeam(void) {
    Laser2BeamEffect* effect = CURRENT_EFFECT;
    MagicTrailPiece* trail;
    SVECTOR unused0; // the original reserves this space
    SVECTOR unused1; // the original reserves this space

    if (!g_BattlePaused) {
        trail = MagicAddLaserTrail();
        if (trail != NULL) {
            MagicGetLaserEnd(effect, &trail->from);
        }
        if (effect->frame < FLIGHT_FRAMES) {
            effect->pos.vx += effect->velocity.vx;
            effect->pos.vy += effect->velocity.vy;
            effect->pos.vz += effect->velocity.vz;
            effect->radius = (rsin(effect->frame * 200) * effect->maxRadius) >> 12;
        } else {
            effect->angle += effect->angleSpeed;
            effect->radius -= effect->radius / 16;
        }
        if (trail != NULL) {
            MagicGetLaserEnd(effect, &trail->to);
        }
        if (++effect->frame == BEAM_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Fires ten beams that swing out to both sides and close in on the target, each at another height, then shows the hits.
void MagicUpdateLaserMain(void) {
    SVECTOR offset;
    SVECTOR targetPos;
    MATRIX matrix;
    s32 flag;
    Laser2BeamEffect* effect = CURRENT_EFFECT;
    Laser2BeamEffect* child;
    s16 height;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawMuzzle)];
        child->velocity.vx = child->velocity.vz = 0;
        child->velocity.vy = ratan2(effect->velocity.vx - effect->pos.vx, effect->velocity.vz - effect->pos.vz);
        offset.vx = offset.vy = 0;
        offset.vz = 400;
        RotMatrixYXZ(&child->velocity, &matrix);
        matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        RotTransSV(&offset, &offset, &flag);
        child->pos.vx = effect->pos.vx + offset.vx;
        child->pos.vy = effect->pos.vy + offset.vy;
        child->pos.vz = effect->pos.vz + offset.vz;
        child->velocity.vy -= 0x400;
        BattleGetPartPosition(effect->target, g_BattleModels[effect->target].boneIndices[PART_HEAD], &targetPos);
        height = targetPos.vy - 200;
        for (i = 0; i < BEAM_COUNT; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateLaserBeam)];
            child->pos.vx = effect->pos.vx + offset.vx;
            child->pos.vy = effect->pos.vy + offset.vy;
            child->pos.vz = effect->pos.vz + offset.vz;
            child->velocity.vx = (effect->velocity.vx - child->pos.vx) / FLIGHT_FRAMES;
            child->velocity.vy = (height / BEAM_COUNT * i - child->pos.vy) / FLIGHT_FRAMES;
            child->velocity.vz = (effect->velocity.vz - child->pos.vz) / FLIGHT_FRAMES;
            if (!(i & 1)) {
                child->angle = rand() % 512 - 0x100;
                child->angleSpeed = g_MagicLaserDir * 0x180;
            } else {
                child->angle = rand() % 512 + 0x700;
                child->angleSpeed = -(g_MagicLaserDir * 0x180);
            }
            child->radius = 0;
            child->maxRadius = (rsin(i * 204) * 900 >> 12) + 300;
        }
    }
    if (effect->frame == FLIGHT_FRAMES) {
        BattleQueueTargetImpact(effect->target);
    }
    if (effect->frame > FLIGHT_FRAMES && effect->frame < 15) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawImpact)];
        // Original bug: g_BattleHitActor instead of the target, wrong if several units are hit
        BattleGetPartPosition(effect->target, FIRST_BONE(g_BattleHitActor), &child->pos);
        child->pos.vx += rand() % 1000 - 500;
        child->pos.vy += rand() % 1000 - 500;
        child->pos.vz += rand() % 1000 - 500;
    }
    if (++effect->frame == ATTACK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicSpawnLaserTarget(s32 target, s32 caster) {
    Laser2BeamEffect* child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateLaserMain)];

    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_MOUTH], &child->pos);
    BattleGetPartPosition(target, FIRST_BONE(target), &child->velocity);
    child->target = target;
    if (child->pos.vz > child->velocity.vz) {
        g_MagicLaserDir = -1;
    }
    BattleEffectRegister(MagicUpdateLaserTrails);
}

void MagicStart(s32 targets, s32 caster) {
    s16 i;

    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTimData, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 4, MagicSpawnLaserTarget);
    BattlePlaySoundAtActor(0x6C, caster, AKAO_PAN_CENTER);
    for (i = 0; i < TRAIL_COUNT; i++) {
        g_MagicTrails[i].active = 0;
    }
}
