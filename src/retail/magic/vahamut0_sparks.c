//! PSYQ=3.3 CC1=2.6.3
#include "vahamut0.h"

// A ray that turns around the mouth: a triangle drawn flat on the screen, which gets wide and thin again.
void MagicUpdateSpark(void) {
    Vahamut0Effect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    POLY_G3* prim;
    s32 depth;
    s32 t;

    if (frame < 3) {
        t = (frame << 12) / 3;
        g_MagicSparkWork->scale.vx = (effect->scale * t) >> 12;
    } else {
        frame -= 3;
        if (frame < 6) {
            g_MagicSparkWork->scale.vx = effect->scale;
        } else {
            frame -= 6;
            if (frame < 3) {
                t = (frame << 12) / 3;
                g_MagicSparkWork->scale.vx = (effect->scale * (FP12_ONE - t)) >> 12;
            } else {
                effect->startFrame = EFFECT_DONE;
                return;
            }
        }
    }

    SetRotMatrix(&VAHAMUT0_MOUTH_MATRIX);
    SetTransMatrix(&VAHAMUT0_MOUTH_MATRIX);
    g_MagicSparkWork->otz =
        RotTransPers(&effect->pos, (s32*)&g_MagicSparkWork->screen, &g_MagicSparkWork->p, &g_MagicSparkWork->flag);
    RotMatrixYXZ(&effect->rot, &g_MagicSparkWork->matrix);
    ReadGeomOffset(&g_MagicSparkWork->offsetX, &g_MagicSparkWork->offsetY);
    g_MagicSparkWork->matrix.t[0] = g_MagicSparkWork->screen.vx - g_MagicSparkWork->offsetX;
    g_MagicSparkWork->matrix.t[1] = g_MagicSparkWork->screen.vy - g_MagicSparkWork->offsetY;
    g_MagicSparkWork->matrix.t[2] = ReadGeomScreen();
    g_MagicSparkWork->scale.vy = g_MagicSparkWork->scale.vz = 0x1000;
    ScaleMatrix(&g_MagicSparkWork->matrix, &g_MagicSparkWork->scale);
    SetRotMatrix(&g_MagicSparkWork->matrix);
    SetTransMatrix(&g_MagicSparkWork->matrix);
    prim = MagicProjectTriG3();
    PRIM_WORD(prim->r0) = G3_CODE_TRANS | 0x808080;
    PRIM_WORD(prim->r1) = 0x802020;
    PRIM_WORD(prim->r2) = 0x802020;
    depth = g_MagicSparkWork->otz >> 2;
    if (depth > 0) {
        AddPrim(&g_CurrentDb->ot[depth], prim);
    }
    if (!g_BattlePaused) {
        effect->frame++;
        effect->rot.vz += effect->spin;
    }
}

// Starts one ray per frame, each turned away from the last. The rate is in 1/256 rays.
void MagicSpawnSparks(void) {
    Vahamut0Effect* effect = CURRENT_EFFECT;
    Vahamut0Effect* child;
    s32 rate;
    s32 angle;

    if (!g_BattlePaused) {
        rate = ONE_PIECE;
        ADD_FRACTION(rate, effect->frame);
        while (rate >= ONE_PIECE) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSpark)];
            child->startFrame = effect->frame;
            child->pos.vx = 0;
            child->pos.vy = 150;
            child->pos.vz = -750;
            child->rot.vx = child->rot.vy = 0;
            angle = (rand() & 0x7FF) + 0x400;
            angle += g_MagicSparkAngle;
            child->rot.vz = g_MagicSparkAngle = angle;
            child->spin = rand() % 32 + 32;
            if (rand() & 0x800) {
                child->spin = -child->spin;
            }
            rate -= ONE_PIECE;
            child->scale = rand() % 2560 + 0x600;
        }
        effect->frame++;
        if (effect->frame >= 63) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
