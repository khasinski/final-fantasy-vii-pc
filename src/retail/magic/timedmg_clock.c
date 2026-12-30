//! PSYQ=3.3 CC1=2.6.3
#include "timedmg.h"

#define HAND_WORK ((MatrixTurnWork*)PSX_SCRATCHPAD(0x000))

// The two hands in front of the target: the long one turns a sixteenth of a circle a frame, the short one twelve
// times slower.
void MagicDrawClockHands(void) {
    TimeDmgEffect* effect = CURRENT_EFFECT;
    MATRIX* mat = &HAND_WORK->matrix;
    SVECTOR* rot = &HAND_WORK->rotation;
    s32 frame = effect->frame;
    s32 ox;
    s32 oy;

    if (frame < CLOCK_OPEN_FRAMES) {
        g_MagicHandDesc.color.cd = PRIM_POLY_FT4 | PRIM_TRANS;
        g_MagicHandDesc.color.r = g_MagicHandDesc.color.g = g_MagicHandDesc.color.b = (frame << 7) / CLOCK_OPEN_FRAMES;
    } else {
        frame -= CLOCK_OPEN_FRAMES;
        if (frame < CLOCK_RUN_FRAMES) {
            PRIM_WORD(g_MagicHandDesc.color) = FT4_GREY;
        } else {
            frame -= CLOCK_RUN_FRAMES;
            if (frame < CLOCK_CLOSE_FRAMES) {
                g_MagicHandDesc.color.cd = PRIM_POLY_FT4 | PRIM_TRANS;
                g_MagicHandDesc.color.r = g_MagicHandDesc.color.g = g_MagicHandDesc.color.b =
                    (-(frame << 7)) / CLOCK_CLOSE_FRAMES + 0x80;
            } else {
                effect->startFrame = EFFECT_DONE;
                return;
            }
        }
    }

    ReadGeomOffset(&ox, &oy);
    rot->vx = 0;
    rot->vy = 0;
    rot->vz = effect->frame * 0x100;
    RotMatrixYXZ(rot, mat);
    ScaleMatrix(mat, &g_MagicHandScale0);
    mat->t[0] = (g_MagicScreenPos.vx - ox) * 4;
    mat->t[1] = (g_MagicScreenPos.vy - oy) * 4;
    mat->t[2] = ReadGeomScreen() * 4;
    SetRotMatrix(mat);
    SetTransMatrix(mat);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicHandDesc, &g_CurrentDb->otFront[1], 0, g_MagicPrimBuffer);

    rot->vz = rot->vz / 12;
    RotMatrixYXZ(rot, mat);
    ScaleMatrix(mat, &g_MagicHandScale1);
    SetRotMatrix(mat);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicHandDesc, &g_CurrentDb->otFront[1], 0, g_MagicPrimBuffer);

    if (!g_BattlePaused) {
        effect->frame++;
    }
}
