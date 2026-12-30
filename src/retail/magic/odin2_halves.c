//! PSYQ=3.3 CC1=2.6.3
#include "odin2.h"
#include "effect_data.h"
#include "effect_prims.h"

DVECTOR g_MagicHalfCorners[2][4];
extern RECT g_MagicPictureRect;
extern s32 g_MagicHalvesFrame;
s32 g_MagicCutSlope; // always 0: the cut is level
s32 g_MagicUpperOffset;
s32 g_MagicLowerOffset;
s32 g_MagicHalfSpeed;
// computed, but never given to the halves: they do not fade
s32 g_MagicHalfColor;
s32 g_MagicHalfFade;

// The picture of the target, cut in two along a line.
void MagicInitHalves(SVECTOR* pos, s32 slope) {
    s32 i;
    s32 j;
    s32 left;
    s32 right;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            setlen(&g_MagicHalves[i][j], 9);
            PRIM_WORD(g_MagicHalves[i][j].r0) = FT4_GREY;
            g_MagicHalves[i][j].tpage = TPAGE(2, 1, 768, 0);
            g_MagicHalves[i][j].u0 = g_MagicHalves[i][j].u2 = 0;
            g_MagicHalves[i][j].u1 = g_MagicHalves[i][j].u3 = 0xFF;
        }
        left = (slope * -128) >> 12;
        right = (slope * 127) >> 12;
        g_MagicHalves[i][0].v0 = g_MagicHalves[i][0].v1 = 0;
        g_MagicHalves[i][0].v2 = g_MagicHalves[i][1].v0 = left - 128;
        g_MagicHalves[i][0].v3 = g_MagicHalves[i][1].v1 = right - 128;
        g_MagicHalves[i][1].v2 = g_MagicHalves[i][1].v3 = 0xFF;
    }
    g_MagicHalfCorners[0][0].vx = g_MagicHalfCorners[0][2].vx = g_MagicHalfCorners[1][0].vx =
        g_MagicHalfCorners[1][2].vx = pos->vx - 128;
    g_MagicHalfCorners[0][1].vx = g_MagicHalfCorners[0][3].vx = g_MagicHalfCorners[1][1].vx =
        g_MagicHalfCorners[1][3].vx = pos->vx + 127;
    g_MagicHalfCorners[0][0].vy = g_MagicHalfCorners[0][1].vy = pos->vy - 128;
    g_MagicHalfCorners[0][2].vy = g_MagicHalfCorners[1][0].vy = pos->vy + left;
    g_MagicHalfCorners[0][3].vy = g_MagicHalfCorners[1][1].vy = pos->vy + right;
    g_MagicHalfCorners[1][2].vy = g_MagicHalfCorners[1][3].vy = pos->vy + 127;
}

// Slides a half along the cut.
void MagicMoveHalf(s32 offset, s32 slope, s32 frame, s32 half) {
    if (slope < 0) {
        offset = -offset;
    }
    g_MagicHalves[frame][half].x0 = g_MagicHalves[frame][half].x2 = g_MagicHalfCorners[half][0].vx + offset;
    g_MagicHalves[frame][half].x1 = g_MagicHalves[frame][half].x3 = g_MagicHalfCorners[half][1].vx + offset;
    g_MagicHalves[frame][half].y0 = g_MagicHalfCorners[half][0].vy + ((slope * offset) >> 12);
    g_MagicHalves[frame][half].y1 = g_MagicHalfCorners[half][1].vy + ((slope * offset) >> 12);
    g_MagicHalves[frame][half].y2 = g_MagicHalfCorners[half][2].vy + ((slope * offset) >> 12);
    g_MagicHalves[frame][half].y3 = g_MagicHalfCorners[half][3].vy + ((slope * offset) >> 12);
}

// Puts a picture of the unit in its place, whose halves slide apart. They go on sliding while the battle is
// paused: only the frame waits.
void MagicUpdateHalves(void) {
    MagicOdinEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;

    if (frame == 0) {
        if (!g_BattlePaused) {
            MagicDrawUnitPicture(effect->startFrame, &g_MagicPictureRect, &effect->pos);
            g_BattleModels[effect->startFrame].specialFlags = g_MagicTargetFlags[effect->startFrame];
            BattleModelDeactivate(effect->startFrame);
            g_MagicCutSlope = 0;
            MagicInitHalves(&effect->pos, 0);
            g_MagicUpperOffset = 0;
            g_MagicLowerOffset = 0;
            g_MagicHalfSpeed = 8;
            g_MagicHalfColor = FT4_GREY;
            g_MagicHalfFade = 0x404040;
            BattleScreenFlashIn(1);
        }
    } else if (frame > 0) {
        frame--;
        if (frame < 6) {
            if (frame == 0) {
                BattleScreenFlashOut(3);
            }
            g_MagicUpperOffset += g_MagicHalfSpeed;
            g_MagicLowerOffset -= g_MagicHalfSpeed;
            g_MagicHalfSpeed = (g_MagicHalfSpeed * 0xFF0) >> 12;
            MagicMoveHalf(g_MagicUpperOffset, g_MagicCutSlope, g_MagicHalvesFrame, 0);
            MagicMoveHalf(g_MagicLowerOffset, g_MagicCutSlope, g_MagicHalvesFrame, 1);
            AddPrim(&g_CurrentDb->ot[effect->pos.vz >> 2], &g_MagicHalves[g_MagicHalvesFrame][0]);
            AddPrim(&g_CurrentDb->ot[effect->pos.vz >> 2], &g_MagicHalves[g_MagicHalvesFrame][1]);
            g_MagicHalvesFrame ^= 1;
        } else {
            frame -= 6;
            if (frame < 2) {
                g_MagicUpperOffset += g_MagicHalfSpeed;
                g_MagicLowerOffset -= g_MagicHalfSpeed;
                g_MagicHalfSpeed = (g_MagicHalfSpeed * 0xFF0) >> 12;
                g_MagicHalfColor -= g_MagicHalfFade;
                MagicMoveHalf(g_MagicUpperOffset, g_MagicCutSlope, g_MagicHalvesFrame, 0);
                MagicMoveHalf(g_MagicLowerOffset, g_MagicCutSlope, g_MagicHalvesFrame, 1);
                AddPrim(&g_CurrentDb->ot[effect->pos.vz >> 2], &g_MagicHalves[g_MagicHalvesFrame][0]);
                AddPrim(&g_CurrentDb->ot[effect->pos.vz >> 2], &g_MagicHalves[g_MagicHalvesFrame][1]);
                g_MagicHalvesFrame ^= 1;
            } else {
                effect->startFrame = EFFECT_DONE;
                return;
            }
        }
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}
