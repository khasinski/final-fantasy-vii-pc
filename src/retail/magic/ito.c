//! PSYQ=3.3 CC1=2.6.3
#include "ito.h"

#define SPIT_FRAMES 10
#define LINES_FADE 32 // the frame in which the lines begin to fade

s32 g_MagicSpitFrameCount;

void MagicDrawSpit(void) {
    MagicThreadEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x3000, 0);
    g_MagicSpit.frameIndex = effect->frame % g_MagicSpitFrameCount;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSpit, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == SPIT_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawWeb(void) {
    MagicThreadEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x2000, 0);
    g_MagicWeb.frameIndex = effect->frame;
    g_MagicWeb.frames = g_MagicWebFrames[effect->kind];
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicWeb, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == g_MagicWebFrames[effect->kind]->frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

MagicTrailPiece* MagicAddLine(void) {
    s16 i;

    for (i = 0; i < LINE_COUNT; i++) {
        if (g_MagicLines[i].active == 0) {
            g_MagicLines[i].active = 1;
            g_MagicLines[i].frame = 0;
            return &g_MagicLines[i];
        }
    }
    return NULL;
}

void MagicDrawLines(u32 level) {
    s32 p;
    s32 flag;
    LINE_F2* line;
    s32 otz;
    s16 i;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    for (i = 0; i < LINE_COUNT; i++) {
        if (g_MagicLines[i].active != 0) {
            line = g_MagicPrimBuffer;
            SetLineF2(line);
            line->code = PRIM_LINE_F2 | PRIM_TRANS;
            RotTransPers(&g_MagicLines[i].from, (s32*)&line->x0, &p, &flag);
            otz = RotTransPers(&g_MagicLines[i].to, (s32*)&line->x1, &p, &flag);
            if (otz > 0) {
                line->r0 = line->g0 = line->b0 = level >> 1;
                AddPrim(&g_CurrentDb->ot[otz >> 2], line);
                g_MagicPrimBuffer = line + 1;
            }
        }
    }
}

// Original bug: every target starts one of these, and each draws and ages the lines of all.
void MagicUpdateLines(void) {
    MagicThreadEffect* effect = CURRENT_EFFECT;
    s16 frame = effect->frame;
    s16 level;
    s16 i;

    if (frame >= LINES_FADE) {
        level = (THREAD_FRAMES - frame) << 4;
    } else {
        level = 0x80;
    }
    MagicDrawLines(level);
    if (!g_BattlePaused) {
        for (i = 0; i < LINE_COUNT; i++) {
            if (g_MagicLines[i].active != 0) {
                if (++g_MagicLines[i].frame == LINE_FRAMES) {
                    g_MagicLines[i].active = 0;
                }
            }
        }
        if (++effect->frame == THREAD_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
