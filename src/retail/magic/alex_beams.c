//! PSYQ=3.3 CC1=2.6.3
#include "alex.h"
#include "work_types.h"
#include "effect_prims.h"
#include <inline_o.h>

#define BEAM_FRAMES 6 // a slice ages by two in each frame
#define COLOR_STEP (0x1000 / 3)
#define WHITE_FRAMES 10 // of the sweep
#define FIRE_HOLD_FRAMES 15
#define FIRE_SPREAD_FRAMES 15
#define FIRE_FRAMES 35
#define FIRE_START_DEPTH 100 // of the band, before and behind the line
#define FIRE_END_DEPTH 1000

typedef struct {
    SVECTOR to; // also the angles of the sweep
    SVECTOR from;
    MATRIX rot;
} AlexSweepWork;

extern SVECTOR g_MagicEyePos[2];
extern ProjectWork* g_MagicBeamWork;
extern QuadWork* g_MagicFireWork;
extern AlexSweepWork* g_MagicSweepWork;
POLY_G3* g_MagicBeamPoly;
POLY_G4* g_MagicFirePoly;

// From white over blue and purple to black.
s32 MagicCalcBeamColor(s32 t) {
    u8 r;
    u8 g;
    u8 b;

    if (t < COLOR_STEP) {
        t *= 3;
        r = (-(t * 0x80) >> 12) + 0x80;
        g = (-(t * 0x40) >> 12) + 0x80;
        b = 0x80;
    } else if ((t -= COLOR_STEP) < COLOR_STEP) {
        t *= 3;
        r = (t * 0x20) >> 12;
        g = (-(t * 0x40) >> 12) + 0x40;
        b = (-(t * 0x40) >> 12) + 0x80;
    } else if ((t -= COLOR_STEP) < COLOR_STEP) {
        t *= 3;
        r = (-(t * 0x20) >> 12) + 0x20;
        g = 0;
        b = (-(t * 0x40) >> 12) + 0x40;
    } else {
        return 0;
    }
    return r | (g << 8) | (b << 16);
}

// One slice of the beam: a triangle from an eye to the line that the beam swept over the ground.
void MagicDrawBeam(void) {
    AlexEffect* effect = CURRENT_EFFECT;
    s32 atTo;
    s32 atFrom;
    s32 color;
    s32 t;
    POLY_G3* poly;

    g_MagicBeamPoly = g_BattlePrim;
    SetRotMatrix(&g_MagicView);
    SetTransMatrix(&g_MagicView);
    gte_ldv3(&g_MagicEyePos[effect->state], &effect->pos, &effect->vel);
    gte_rtpt();
    gte_stsxy3(&g_MagicBeamPoly->x0, &g_MagicBeamPoly->x1, &g_MagicBeamPoly->x2);
    gte_stdp(&g_MagicBeamWork->p);
    gte_stflg(&g_MagicBeamWork->flag);
    gte_avsz3();
    gte_stotz(&g_MagicBeamWork->otz);
    if (!(g_MagicBeamWork->flag & GTE_CLIP_FLAGS)) {
        t = (effect->frame << 12) / BEAM_FRAMES;
        atTo = effect->colorTo + (((FP12_ONE - effect->colorTo) * t) >> 12);
        t = ((effect->frame + 1) << 12) / BEAM_FRAMES;
        atFrom = effect->colorFrom + (((FP12_ONE - effect->colorFrom) * t) >> 12);
        color = MagicCalcBeamColor(atTo);
        atFrom = MagicCalcBeamColor(atFrom);
        poly = g_MagicBeamPoly;
        PRIM_WORD(poly->r0) = color | G3_CODE_TRANS;
        PRIM_WORD(poly->r1) = color;
        PRIM_WORD(poly->r2) = atFrom;
        setlen(poly, 6);
        AddPrim(&g_CurrentDb->ot[g_MagicBeamWork->otz >> 2], poly);
        g_BattlePrim = g_MagicBeamPoly + 1;
    }
    if (!g_BattlePaused) {
        effect->frame += 2;
        if (effect->frame >= BEAM_FRAMES) {
            effect->state = EFFECT_DONE;
        }
    }
}

// The ground burns along the line of the beam: a band that grows and turns red. Here state is the frame of the
// sweep in which it starts, so that the whole line changes at once.
void MagicDrawGroundFire(void) {
    AlexEffect* effect = CURRENT_EFFECT;
    s32 depth;
    s32 color;
    s32 t;
    POLY_G4* poly;

    g_MagicFirePoly = g_BattlePrim;
    SetRotMatrix(&g_MagicView);
    SetTransMatrix(&g_MagicView);
    t = effect->frame + effect->state;
    if (t < FIRE_HOLD_FRAMES) {
        depth = FIRE_START_DEPTH;
        color = 0x808080;
    } else if ((t -= FIRE_HOLD_FRAMES) < FIRE_SPREAD_FRAMES) {
        s32 part = (t << 12) / FIRE_SPREAD_FRAMES;
        s32 shade = (-(part * 0x80) >> 12) + 0x80;

        depth = ((part * (FIRE_END_DEPTH - FIRE_START_DEPTH)) >> 12) + FIRE_START_DEPTH;
        color = 0x80 | (shade << 8) | (shade << 16);
    } else {
        depth = FIRE_END_DEPTH;
        color = 0x80;
    }
    g_MagicFireWork->corners[0].vx = g_MagicFireWork->corners[2].vx = effect->pos.vx;
    g_MagicFireWork->corners[0].vz = effect->pos.vz - depth;
    g_MagicFireWork->corners[2].vz = effect->pos.vz;
    g_MagicFireWork->corners[0].vy = g_MagicFireWork->corners[2].vy = 0;
    g_MagicFireWork->corners[1].vx = g_MagicFireWork->corners[3].vx = effect->vel.vx;
    g_MagicFireWork->corners[1].vz = effect->vel.vz - depth;
    g_MagicFireWork->corners[3].vz = effect->vel.vz;
    g_MagicFireWork->corners[1].vy = g_MagicFireWork->corners[3].vy = 0;
    RotTransPers4(&g_MagicFireWork->corners[0], &g_MagicFireWork->corners[1], &g_MagicFireWork->corners[2],
                  &g_MagicFireWork->corners[3], (s32*)&g_MagicFirePoly->x0, (s32*)&g_MagicFirePoly->x1,
                  (s32*)&g_MagicFirePoly->x2, (s32*)&g_MagicFirePoly->x3, &g_MagicFireWork->p,
                  &g_MagicFireWork->flag);
    if (!(g_MagicFireWork->flag & GTE_CLIP_FLAGS)) {
        poly = g_MagicFirePoly;
        PRIM_WORD(poly->r0) = PRIM_WORD(poly->r1) = G4_CODE_TRANS;
        PRIM_WORD(poly->r2) = PRIM_WORD(poly->r3) = color;
        setlen(poly, 8);
        AddPrim(OT_BACK, poly);
        g_MagicFirePoly++;
    }
    g_MagicFireWork->corners[0].vz += depth;
    g_MagicFireWork->corners[2].vz += depth;
    g_MagicFireWork->corners[1].vz += depth;
    g_MagicFireWork->corners[3].vz += depth;
    RotTransPers4(&g_MagicFireWork->corners[0], &g_MagicFireWork->corners[1], &g_MagicFireWork->corners[2],
                  &g_MagicFireWork->corners[3], (s32*)&g_MagicFirePoly->x0, (s32*)&g_MagicFirePoly->x1,
                  (s32*)&g_MagicFirePoly->x2, (s32*)&g_MagicFirePoly->x3, &g_MagicFireWork->p,
                  &g_MagicFireWork->flag);
    if (!(g_MagicFireWork->flag & GTE_CLIP_FLAGS)) {
        poly = g_MagicFirePoly;
        PRIM_WORD(poly->r0) = PRIM_WORD(poly->r1) = color | G4_CODE_TRANS;
        PRIM_WORD(poly->r2) = PRIM_WORD(poly->r3) = G4_CODE_TRANS;
        setlen(poly, 8);
        AddPrim(OT_BACK, poly);
        g_MagicFirePoly++;
    }
    g_BattlePrim = g_MagicFirePoly;
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame + effect->state >= FIRE_FRAMES) {
            effect->state = EFFECT_DONE;
        }
    }
}

// Moves the end of a beam along a waving line on the ground, two steps each frame. Here pos holds the angle on
// the line, the phase of the wave and the direction, vel the speed of the first two and scale the height of the wave.
void MagicSweepBeam(void) {
    AlexEffect* effect = CURRENT_EFFECT;
    AlexEffect* child;
    s32 step;
    s32 i;

    if (!g_BattlePaused) {
        g_MagicSweepWork->to.vx = 0;
        g_MagicSweepWork->to.vy = effect->pos.vz;
        g_MagicSweepWork->to.vz = 0;
        RotMatrixYXZ(&g_MagicSweepWork->to, &g_MagicSweepWork->rot);
        for (i = 0; i < 2; i++) {
            g_MagicSweepWork->from.vx = (rcos(effect->pos.vx) * 3000) >> 12;
            g_MagicSweepWork->from.vy = 0;
            g_MagicSweepWork->from.vz =
                ((rsin(effect->pos.vx) * 1000) >> 12) + ((effect->scale * rsin(effect->pos.vy)) >> 12);
            ApplyMatrixSV(&g_MagicSweepWork->rot, &g_MagicSweepWork->from, &g_MagicSweepWork->from);
            g_MagicSweepWork->from.vz += ALEX_TARGET_Z;
            effect->pos.vx += effect->vel.vx;
            effect->pos.vy += effect->vel.vy;
            g_MagicSweepWork->to.vx = (rcos(effect->pos.vx) * 3000) >> 12;
            g_MagicSweepWork->to.vy = 0;
            g_MagicSweepWork->to.vz =
                ((rsin(effect->pos.vx) * 1000) >> 12) + ((effect->scale * rsin(effect->pos.vy)) >> 12);
            ApplyMatrixSV(&g_MagicSweepWork->rot, &g_MagicSweepWork->to, &g_MagicSweepWork->to);
            g_MagicSweepWork->to.vz += ALEX_TARGET_Z;

            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBeam)];
            child->state = effect->state;
            child->frame = 1 - i;
            if (effect->frame < WHITE_FRAMES) {
                child->colorTo = 0;
                child->colorFrom = 0;
            } else {
                step = (effect->frame - WHITE_FRAMES) * 2 + i;
                child->colorFrom = (step << 12) / ((SWEEP_FRAMES - WHITE_FRAMES) * 2);
                child->colorTo = ((step + 1) << 12) / ((SWEEP_FRAMES - WHITE_FRAMES) * 2);
            }
            child->pos = g_MagicSweepWork->to;
            child->vel = g_MagicSweepWork->from;

            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawGroundFire)];
            child->state = effect->frame;
            child->pos = g_MagicSweepWork->to;
            child->vel = g_MagicSweepWork->from;
        }
        effect->frame++;
        if (effect->frame >= SWEEP_FRAMES) {
            effect->state = EFFECT_DONE;
        }
    }
}
