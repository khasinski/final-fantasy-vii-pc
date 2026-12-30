//! PSYQ=3.3 CC1=2.6.3

#include "comet.h"

#define COMET_SPARKS 3 // a frame

#define WORK ((CometWork*)PSX_SCRATCHPAD(0x000))

extern ModelRenderDesc g_MagicCometCore;
extern ModelRenderDesc g_MagicCometTail;
extern SVECTOR g_MagicCometRotation;
extern VECTOR g_MagicCometScale;
extern MATRIX g_MagicCometShadowMatrix;
extern ModelRenderDesc g_MagicCometShadow;

// Draws the tail along the flight path, the tumbling core and the shadow, then starts three sparks around the tail
// that close in on the path.
void MagicDrawComet(void) {
    MagicCometEffect* effect = CURRENT_EFFECT;
    MagicCometEffect* spark;
    SVECTOR* offset = &WORK->offset;
    VECTOR* pos = &WORK->pos;
    SVECTOR direction;
    s32 flag;
    s32 angle;
    s32 i;

    direction.vx = -effect->velocity.vx;
    direction.vy = -effect->velocity.vy;
    direction.vz = -effect->velocity.vz;
    BattleMatrixFromDirection(&direction, &WORK->world);
    WORK->world.t[0] = effect->pos.vx;
    WORK->world.t[1] = effect->pos.vy;
    WORK->world.t[2] = effect->pos.vz;
    ScaleMatrix(&WORK->world, &g_MagicCometScale);
    CompMatrix(&g_BattleWorldView.m, &WORK->world, &WORK->view);
    SetRotMatrix(&WORK->view);
    SetTransMatrix(&WORK->view);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicCometTail, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    RotMatrixYXZ(&g_MagicCometRotation, &WORK->rock);
    CompMatrix(&WORK->view, &WORK->rock, &WORK->rock);
    SetRotMatrix(&WORK->rock);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicCometCore, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicCometShadowMatrix.t[0] = effect->pos.vx;
    g_MagicCometShadowMatrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &g_MagicCometShadowMatrix, &WORK->view);
    SetRotMatrix(&WORK->view);
    SetTransMatrix(&WORK->view);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicCometShadow, g_CurrentDb->otShadow, 1, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        SetRotMatrix(&WORK->world);
        SetTransMatrix(&WORK->world);
        for (i = 0; i < COMET_SPARKS; i++) {
            angle = i * 4096 / COMET_SPARKS + rand() % (4096 / COMET_SPARKS);
            offset->vx = (rsin(angle) * 1000) >> 12;
            offset->vy = (rcos(angle) * 1000) >> 12;
            offset->vz = rand() % 1000;
            RotTrans(offset, pos, &flag);
            spark = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSpark)];
            spark->pos.vx = pos->vx;
            spark->pos.vy = pos->vy;
            spark->pos.vz = pos->vz;
            offset->vz = 0;
            ApplyRotMatrix(offset, pos);
            spark->velocity.vx = -pos->vx / SPARK_FLIGHT_FRAMES;
            spark->velocity.vy = -pos->vy / SPARK_FLIGHT_FRAMES;
            spark->velocity.vz = -pos->vz / SPARK_FLIGHT_FRAMES;
        }
        g_MagicCometTail.uvOffset ^= 0x80;
        g_MagicCometRotation.vx += 0x80;
        g_MagicCometRotation.vy += 0x100;
        g_MagicCometRotation.vz += 0x180;
        if (++effect->frame >= COMET_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
    }
}
