//! PSYQ=3.3 CC1=2.6.3
#include "odin1.h"

#define RAIN_COUNT 360

typedef struct {
    SVECTOR end;
    s32 pad8[8];
    s32 depth;
    s32 p;
    s32 flag;
} MagicRainWork;

extern MagicRainWork* g_MagicRainWork; // in the scratchpad
extern s32 g_MagicRainNext;
MagicParticle g_MagicRain[RAIN_COUNT];

// A line from where the drop is to where it will be.
void MagicDrawRainDrop(MagicParticle* drop) {
    LINE_G2* line;

    g_MagicRainWork->end.vx = drop->pos.vx + drop->velocity.vx;
    g_MagicRainWork->end.vy = drop->pos.vy + drop->velocity.vy;
    g_MagicRainWork->end.vz = drop->pos.vz + drop->velocity.vz;
    if (g_MagicRainWork->end.vy > 0) {
        drop->startFrame = EFFECT_DONE;
        return;
    }
    SetRotMatrix(&g_MagicView);
    SetTransMatrix(&g_MagicView);
    line = g_BattlePrim;
    g_MagicRainWork->depth =
        RotTransPers3(&drop->pos, &g_MagicRainWork->end, &g_MagicRainWork->end, (s32*)&line->x0, (s32*)&line->x1,
                      (s32*)&line->x1, &g_MagicRainWork->p, &g_MagicRainWork->flag);
    if (!(g_MagicRainWork->flag & GTE_CLIP_FLAGS)) {
        setlen(line, 4);
        PRIM_WORD(line->r0) = G2_CODE_TRANS;
        PRIM_WORD(line->r1) = 0x808080;
        AddPrim(&g_CurrentDb->ot[g_MagicRainWork->depth >> 2], line);
        g_BattlePrim = line + 1;
    }
    if (!g_BattlePaused) {
        drop->pos.vy = g_MagicRainWork->end.vy;
        drop->pos.vx = g_MagicRainWork->end.vx;
        drop->pos.vz = g_MagicRainWork->end.vz;
    }
}

// Starts slowly and pours for the last 120 frames.
void MagicUpdateRain(void) {
    MagicOdinEffect* effect = CURRENT_EFFECT;
    MagicParticle* drop;
    s32 frame;
    s32 rate;
    s32 i;
    s32 j;

    if (!g_BattlePaused) {
        if (effect->frame == 0) {
            for (j = 0; j < RAIN_COUNT; j++) {
                g_MagicRain[j].startFrame = EFFECT_DONE;
            }
        }
        frame = effect->frame;
        rate = 128;
        if (frame >= 110) {
            frame -= 110;
            if (frame < 15) {
                rate = (((frame << 12) / 15 * 0xE80) >> 12) + 128;
            } else {
                frame -= 15;
                if (frame < 120) {
                    rate = 0xF00;
                } else {
                    effect->startFrame = EFFECT_DONE;
                    return;
                }
            }
        }
        ADD_FRACTION(rate, effect->frame);
        while (rate >= ONE_PIECE) {
            drop = &g_MagicRain[g_MagicRainNext];
            drop->startFrame = 0;
            drop->frame = 0;
            g_MagicRainNext = (g_MagicRainNext + 1) % RAIN_COUNT;
            rate -= ONE_PIECE;
            drop->pos.vx = rand() % 9000 - 4500;
            drop->pos.vy = rand() % 500 - 5000;
            drop->pos.vz = rand() % 5000;
            drop->velocity.vx = 0;
            drop->velocity.vy = 500;
            drop->velocity.vz = -50;
        }
        effect->frame++;
    }
    for (i = 0; i < RAIN_COUNT; i++) {
        if (g_MagicRain[i].startFrame != EFFECT_DONE) {
            MagicDrawRainDrop(&g_MagicRain[i]);
        }
    }
}
