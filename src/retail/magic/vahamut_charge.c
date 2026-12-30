//! PSYQ=3.3 CC1=2.6.3
#include "vahamut.h"
#include "effect_prims.h"

// A line that runs into the mouth
typedef struct {
    s16 startFrame;
    s16 frame;
    s16 radius;
    s16 step;
    s16 pad08[2];
    SVECTOR rot;
    s16 pad14[6];
} HOST_SLOT VahamutLine;

#define LINE_LENGTH 500

extern ModelRenderDesc g_MagicCharge;
extern LineWork* g_MagicLineWork;

// Gathers for 30 frames and bursts in the last five.
void MagicDrawCharge(void) {
    VahamutEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s16 scale;

    if (frame < 25) {
        g_MagicCharge.color = 0;
        scale = frame * 0x180 / 25;
    } else if ((frame -= 25) < 5) {
        g_MagicCharge.color = 0;
        scale = 0x180;
    } else if ((frame -= 5) < 5) {
        scale = frame * 0xE80 / 5 + 0x180;
        g_MagicCharge.color = (frame << 12) / 5;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    MagicSetSpriteMatrix(&g_MagicMouth, scale, 0);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicCharge, &g_CurrentDb->otFront[1], 0, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// The line gets shorter on its way.
void MagicDrawChargeLine(void) {
    VahamutLine* effect = (VahamutLine*)CURRENT_EFFECT;
    LINE_G2* line;
    s32 t;

    if (!g_BattlePaused) {
        effect->radius += effect->step;
    }
    RotMatrixYXZ(&effect->rot, &g_MagicLineWork->matrix);
    g_MagicLineWork->matrix.t[0] = g_MagicMouth.vx;
    g_MagicLineWork->matrix.t[1] = g_MagicMouth.vy;
    g_MagicLineWork->matrix.t[2] = g_MagicMouth.vz;
    CompMatrix(&g_MagicView, &g_MagicLineWork->matrix, &g_MagicLineWork->matrix);
    SetRotMatrix(&g_MagicLineWork->matrix);
    SetTransMatrix(&g_MagicLineWork->matrix);
    line = g_BattlePrim;
    t = MagicEaseCamera((effect->frame << 12) / 10, 0x1FF);
    g_MagicLineWork->from.vx = effect->radius;
    g_MagicLineWork->from.vy = 0;
    g_MagicLineWork->from.vz = 0;
    g_MagicLineWork->to.vx = effect->radius + (((FP12_ONE - t) * LINE_LENGTH) >> 12);
    g_MagicLineWork->to.vz = 0;
    g_MagicLineWork->to.vy = 0;
    g_MagicLineWork->otz =
        RotTransPers3(&g_MagicLineWork->from, &g_MagicLineWork->to, &g_MagicLineWork->to, (s32*)&line->x0,
                      (s32*)&line->x1, (s32*)&line->x1, &g_MagicLineWork->p, &g_MagicLineWork->flag);
    if (!(g_MagicLineWork->flag & GTE_CLIP_FLAGS)) {
        setlen(line, 4);
        PRIM_WORD(line->r0) = G2_CODE_TRANS | 0xFFFF;
        PRIM_WORD(line->r1) = 0x02008080; // the 2 does nothing: it is outside the colour
        AddPrim(&g_CurrentDb->ot[g_MagicLineWork->otz >> 2], line);
        g_BattlePrim = line + 1;
    }
    if (!g_BattlePaused) {
        if (++effect->frame >= 10) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Four lines in each of 30 frames, from the front half around the mouth.
void MagicSpawnChargeLines(void) {
    VahamutEffect* effect = CURRENT_EFFECT;
    VahamutLine* line;
    s32 rate; // in 1/256 lines

    if (!g_BattlePaused) {
        rate = 4 * ONE_PIECE;
        ADD_FRACTION(rate, effect->frame);
        while (rate >= ONE_PIECE) {
            line = (VahamutLine*)&g_BattleEffectSlots[BattleEffectRegister(MagicDrawChargeLine)];
            line->rot.vx = rand() & 0xFFF;
            line->rot.vy = -0x400;
            line->rot.vz = rand() % 0x800 - 0x400;
            line->radius = rand() % 500 + 1000;
            line->step = -line->radius / 10;
            rate -= ONE_PIECE;
        }
        if (++effect->frame >= 30) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
