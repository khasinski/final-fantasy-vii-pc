//! PSYQ=3.3 CC1=2.6.3
#include "catastro.h"

#define SHAKE_FRAMES 100
#define FLARE_GROW_FRAMES 3
#define FLARE_FADE_FRAMES 5

extern ModelRenderDesc g_MagicFlare;

// Moves the view up and down while the beam burns.
void MagicShakeScreen(void) {
    MagicCatastroEffect* effect = CURRENT_EFFECT;

    if (g_BattlePaused) {
        return;
    }

    if (effect->frame & 1) {
        g_BattleWorldView.u.trans.vy = 100;
    } else {
        g_BattleWorldView.u.trans.vy = -100;
    }

    effect->frame++;
    if (effect->frame >= SHAKE_FRAMES) {
        g_BattleWorldView.u.trans.vy = 0;
        effect->startFrame = EFFECT_DONE;
    }
}

// Flashes at the end of the weapon when the beam starts, in front of everything.
void MagicDrawFlare(void) {
    MagicCatastroEffect* effect = CURRENT_EFFECT;
    s32 frame;
    s16 scale;

    frame = effect->frame;
    if (frame < FLARE_GROW_FRAMES) {
        g_MagicFlare.color = 0;
        scale = frame * 0x2000 / FLARE_GROW_FRAMES;
    } else if ((frame -= FLARE_GROW_FRAMES) < FLARE_FADE_FRAMES) {
        g_MagicFlare.color = frame * 0x1000 / FLARE_FADE_FRAMES;
        scale = 0x2000;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    BattleSetBillboardMatrix(&effect->pos, scale, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicFlare, &g_CurrentDb->otFront[1], 0, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// The matrix that turns the vertical axis from one point to the other. Returns the distance.
s32 MagicAimBeam(SVECTOR* from, SVECTOR* to, MATRIX* matrix) {
    VECTOR side;
    VECTOR axis = {0, -0x1000, 0, 0};
    VECTOR front;
    s32 length;

    axis.vx = to->vx - from->vx;
    axis.vy = to->vy - from->vy;
    axis.vz = to->vz - from->vz;
    length = SquareRoot0(VectorNormal(&axis, &axis));
    side.vx = axis.vy;
    side.vy = -axis.vx;
    side.vz = 0;
    VectorNormal(&side, &side);
    OuterProduct12(&side, &axis, &front);
    VectorNormal(&front, &front);
    matrix->m[0][0] = side.vx;
    matrix->m[1][0] = side.vy;
    matrix->m[2][0] = side.vz;
    matrix->m[0][1] = axis.vx;
    matrix->m[1][1] = axis.vy;
    matrix->m[2][1] = axis.vz;
    matrix->m[0][2] = front.vx;
    matrix->m[1][2] = front.vy;
    matrix->m[2][2] = front.vz;
    matrix->t[0] = from->vx;
    matrix->t[1] = from->vy;
    matrix->t[2] = from->vz;
    return length;
}
