//! PSYQ=3.3 CC1=2.6.3
#include "meteor_rain.h"

#define METEOR_SPARKS 1

#define WORK ((CometWork*)PSX_SCRATCHPAD(0x000))

extern ModelRenderDesc g_MagicMeteorRock;
extern ModelRenderDesc g_MagicMeteorFlame;
extern SVECTOR g_MagicRockRotation;
extern VECTOR g_MagicMeteorScale;
extern MATRIX g_MagicShadowMatrix;
extern ModelRenderDesc g_MagicMeteorShadow;

void MagicDrawMeteorSpark(void) {
    MagicMeteorEffect* effect = CURRENT_EFFECT;
    TILE_1* tile = g_MagicPrimBuffer;
    s32 otz;
    s32 p;
    s32 flag;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    otz = RotTransPers(&effect->pos, (s32*)&tile->x0, &p, &flag);
    if (!(flag & GTE_CLIP_FLAGS)) {
        SetTile1(tile);
        tile->r0 = 255;
        tile->g0 = rand();
        tile->b0 = 0;
        AddPrim(&g_CurrentDb->ot[otz >> 2], tile);
        g_MagicPrimBuffer = tile + 1;
    }
    if (!g_BattlePaused) {
        if (effect->frame < 3) {
            effect->pos.vx += effect->u.velocity.vx;
            effect->pos.vy += effect->u.velocity.vy;
            effect->pos.vz += effect->u.velocity.vz;
        }
        if (++effect->frame >= 5) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The rock tumbles in flames that point back along its way; below them is its shadow on the ground.
void MagicDrawMeteor(void) {
    MagicMeteorEffect* effect = CURRENT_EFFECT;
    MagicMeteorEffect* spark;
    SVECTOR direction;
    SVECTOR* offset = &WORK->offset;
    VECTOR* pos = &WORK->pos;
    s32 flag;
    s32 angle;
    s32 i;

    g_MagicMeteorScale.vx = g_MagicMeteorScale.vy = g_MagicMeteorScale.vz = effect->index;
    g_MagicShadowMatrix.m[0][0] = g_MagicShadowMatrix.m[1][1] = g_MagicShadowMatrix.m[2][2] =
        (effect->index << 12) / METEOR_SIZE;
    direction.vx = -effect->u.velocity.vx;
    direction.vy = -effect->u.velocity.vy;
    direction.vz = -effect->u.velocity.vz;
    BattleMatrixFromDirection(&direction, &WORK->world);
    WORK->world.t[0] = effect->pos.vx;
    WORK->world.t[1] = effect->pos.vy;
    WORK->world.t[2] = effect->pos.vz;
    ScaleMatrix(&WORK->world, &g_MagicMeteorScale);
    CompMatrix(&g_BattleWorldView.m, &WORK->world, &WORK->view);
    SetRotMatrix(&WORK->view);
    SetTransMatrix(&WORK->view);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicMeteorFlame, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    RotMatrixYXZ(&g_MagicRockRotation, &WORK->rock);
    CompMatrix(&WORK->view, &WORK->rock, &WORK->rock);
    SetRotMatrix(&WORK->rock);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicMeteorRock, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicShadowMatrix.t[0] = effect->pos.vx;
    g_MagicShadowMatrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &g_MagicShadowMatrix, &WORK->view);
    SetRotMatrix(&WORK->view);
    SetTransMatrix(&WORK->view);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicMeteorShadow, g_CurrentDb->otShadow, 1, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        SetRotMatrix(&WORK->world);
        SetTransMatrix(&WORK->world);
        for (i = 0; i < METEOR_SPARKS; i++) {
            angle = i * 4096 / METEOR_SPARKS + rand() % 4096;
            offset->vx = (rsin(angle) * 1000) >> 12;
            offset->vy = (rcos(angle) * 1000) >> 12;
            offset->vz = rand() % 1000;
            RotTrans(offset, pos, &flag);
            spark = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawMeteorSpark)];
            spark->pos.vx = pos->vx;
            spark->pos.vy = pos->vy;
            spark->pos.vz = pos->vz;
            offset->vz = 0;
            ApplyRotMatrix(offset, pos);
            spark->u.velocity.vx = -pos->vx / 3;
            spark->u.velocity.vy = -pos->vy / 3;
            spark->u.velocity.vz = -pos->vz / 3;
        }
        g_MagicMeteorFlame.uvOffset ^= 0x80;
        g_MagicRockRotation.vx += 128;
        g_MagicRockRotation.vy += 256;
        g_MagicRockRotation.vz += 384;
        if (++effect->frame >= FLIGHT_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
        effect->pos.vx += effect->u.velocity.vx;
        effect->pos.vy += effect->u.velocity.vy;
        effect->pos.vz += effect->u.velocity.vz;
    }
}
