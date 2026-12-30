//! PSYQ=3.3 CC1=2.6.3
#include "bacume.h"

extern SpriteRenderDesc g_MagicSpark;

// A light that comes in towards the axis on its way back to the mouth.
void MagicDrawSpark(void) {
    MagicSuctionEffect* effect = CURRENT_EFFECT;
    SVECTOR pos;
    MATRIX matrix;
    s32 flag;

    pos.vx = effect->offset.vx;
    pos.vy = effect->offset.vy;
    pos.vz = effect->offset.vz;
    RotMatrixYXZ(&effect->rotation, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTransSV(&pos, &pos, &flag);
    BattleSetBillboardMatrix(&pos, 0x2000, 0);
    g_MagicSpark.frameIndex = effect->frame % 2;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSpark, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->offset.vx += -effect->offset.vx / 4;
        effect->offset.vy += -effect->offset.vy / 4;
        effect->offset.vz -= FLIGHT_SPEED;
        if (++effect->frame == FLIGHT_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Moves like the light, but leaves a trail.
void MagicUpdateStreak(void) {
    MagicSuctionEffect* effect = CURRENT_EFFECT;
    MagicTrailPiece* trail;
    SVECTOR unused; // the original reserves this space
    SVECTOR from;
    SVECTOR to;
    MATRIX matrix;
    s32 flag;

    if (g_BattlePaused) {
        return;
    }
    from.vx = effect->offset.vx;
    from.vy = effect->offset.vy;
    from.vz = effect->offset.vz;
    to.vx = effect->offset.vx += -effect->offset.vx / 4;
    to.vy = effect->offset.vy += -effect->offset.vy / 4;
    to.vz = effect->offset.vz -= FLIGHT_SPEED;
    RotMatrixYXZ(&effect->rotation, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTransSV(&from, &from, &flag);
    RotTransSV(&to, &to, &flag);
    trail = MagicAddTrail();
    if (trail != NULL) {
        trail->from.vx = from.vx;
        trail->from.vy = from.vy;
        trail->from.vz = from.vz;
        trail->to.vx = to.vx;
        trail->to.vy = to.vy;
        trail->to.vz = to.vz;
        trail->frame = 0;
    }
    if (++effect->frame == FLIGHT_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}
