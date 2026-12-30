//! PSYQ=3.5
#include "antlion.h"
#include "effect_prims.h"

#define GRAIN_FRAMES 10
#define GRAIN_FADE_FRAMES 5
#define GRAIN_RATE (3 * ONE_PIECE) // in a frame

extern AntlionEffect g_BattleEffectSlots[];

// A grain of sand that jumps up and is carried around the middle of the pit. rot.vy is its speed.
void MagicDrawSandParticle(void) {
    AntlionEffect* effect = CURRENT_EFFECT;
    POLY_F4* poly = g_BattlePrim;
    s32 frame = effect->frame;
    u16 x;
    u16 y;

    if (frame < GRAIN_FRAMES) {
        PRIM_WORD(poly->r0) = PRIM_WORD(g_MagicSandColor);
    } else {
        frame -= GRAIN_FRAMES;
        if (frame < GRAIN_FADE_FRAMES) {
            DpqColor(&g_MagicSandColor, (frame << 12) / GRAIN_FADE_FRAMES, (CVECTOR*)&poly->r0);
            poly->code = PRIM_POLY_F4 | PRIM_TRANS;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    SetRotMatrix(&g_MagicView);
    SetTransMatrix(&g_MagicView);
    g_MagicSandWork->otz = RotTransPers(&effect->pos, (s32*)&poly->x0, &g_MagicSandWork->p, &g_MagicSandWork->flag);
    if (!(g_MagicSandWork->flag & GTE_CLIP_FLAGS)) {
        setlen(poly, 5);
        x = poly->x0;
        y = poly->y0;
        poly->x2 = x;
        poly->x1 = poly->x3 = x + 2;
        poly->y1 = y;
        poly->y2 = poly->y3 = y + 2;
        AddPrim(&g_CurrentDb->ot[g_MagicSandWork->otz >> 2], poly);
        g_BattlePrim = poly + 1;
    }
    if (!g_BattlePaused) {
        effect->frame++;
        g_MagicSandWork->rot.vx = 0;
        g_MagicSandWork->rot.vy = 128;
        g_MagicSandWork->rot.vz = 0;
        RotMatrix(&g_MagicSandWork->rot, &g_MagicSandWork->mat);
        g_MagicSandWork->rot.vx = effect->pos.vx;
        g_MagicSandWork->rot.vy = effect->pos.vy + effect->rot.vy;
        g_MagicSandWork->rot.vz = effect->pos.vz;
        ApplyMatrixSV(&g_MagicSandWork->mat, &g_MagicSandWork->rot, &effect->pos);
        effect->rot.vy = (effect->rot.vy * 7) >> 3;
    }
}

// Throws up to three grains in a frame, anywhere in the part of the pit that is open.
void MagicSpawnSandParticles(void) {
    AntlionEffect* effect = CURRENT_EFFECT;
    AntlionEffect* sand;
    s32 frame;
    s32 time;
    s32 rate;
    s32 angle;
    s32 distance;

    if (g_BattlePaused) {
        return;
    }
    frame = effect->frame;
    if (frame < PIT_OPEN_FRAMES) {
        time = (frame << 12) / PIT_OPEN_FRAMES;
        rate = (time * GRAIN_RATE) >> 12;
    } else {
        frame -= PIT_OPEN_FRAMES;
        if (frame < PIT_STAY_FRAMES) {
            rate = GRAIN_RATE;
        } else {
            frame -= PIT_STAY_FRAMES;
            if (frame < PIT_CLOSE_FRAMES) {
                time = (frame << 12) / PIT_CLOSE_FRAMES;
                rate = ((FP12_ONE - time) * GRAIN_RATE) >> 12;
            } else {
                effect->startFrame = EFFECT_DONE;
                return;
            }
        }
    }
    g_MagicSandAccum += rate; // never read: the grains follow the rate alone
    while (rate >= ONE_PIECE) {
        rate -= ONE_PIECE;
        sand = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSandParticle)];
        angle = rand() & 0xFFF;
        distance = (((g_MagicPitScale * 0x1000) >> 12) * (rand() & 0xFFF)) >> 12;
        sand->pos.vx = (rsin(angle) * distance) >> 12;
        sand->pos.vz = (rcos(angle) * distance) >> 12;
        // original bug: MagicGetPitHeight expects a place on the battlefield, this one counts from g_MagicPlace
        sand->pos.vy = MagicGetPitHeight(&sand->pos);
        sand->rot.vy = -(rand() % 100 + 200);
    }
    effect->frame++;
}
