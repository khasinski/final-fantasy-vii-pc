//! PSYQ=3.3 CC1=2.6.3
#include "vahamut2.h"

typedef struct {
    s16 shape; // EFFECT_DONE at the end
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    SVECTOR acceleration;
    Vahamut2Tumble* tumble;
} HOST_SLOT Vahamut2Debris;

extern ModelRenderDesc g_MagicDebrisDesc;
extern ModelWork* g_MagicDebrisWork;
extern Vahamut2Tumble* g_MagicTumble;
extern VECTOR* g_MagicDebrisWay;

void MagicDrawDebris(void) {
    Vahamut2Debris* debris = (Vahamut2Debris*)CURRENT_EFFECT;
    s32 frame = debris->frame;
    s32 t;

    if (frame < 20) {
        g_MagicDebrisDesc.color = 0;
    } else {
        frame -= 20;
        if (frame < 10) {
            t = (frame << 12) / 10;
            g_MagicDebrisDesc.color = t;
        } else {
            debris->shape = EFFECT_DONE;
            return;
        }
    }
    RotMatrixYXZ(&debris->tumble->rotation, &g_MagicDebrisWork->matrix);
    PLACE_SCENE_MODEL(g_MagicDebrisWork, debris->pos.vx, debris->pos.vy, debris->pos.vz, debris->tumble->scale);
    SetFarColor(0, 0, 0);
    g_MagicDebrisDesc.model = g_MagicRockModels[debris->shape];
    g_BattlePrim = BattleModelAddPrims(&g_MagicDebrisDesc, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        debris->pos.vx += debris->velocity.vx;
        debris->pos.vy += debris->velocity.vy;
        debris->pos.vz += debris->velocity.vz;
        debris->velocity.vx = ((debris->velocity.vx * 31) >> 5) + debris->acceleration.vx;
        debris->velocity.vy = (debris->velocity.vy * 31) >> 5;
        debris->velocity.vz = ((debris->velocity.vz * 31) >> 5) + debris->acceleration.vz;
        t = MagicEaseCamera((debris->frame << 12) / 30, -0x2E0);
        debris->tumble->rotation.vx += (t * 786) >> 12;
        debris->tumble->rotation.vy += 0; // no-op in the original; kept for the matching load/store
        debris->tumble->rotation.vz += (t * 37) >> 12;
        debris->frame++;
    }
}

// The beam draws rocks from the ground towards the ball and then blows them away.
void MagicSpawnDebris(void) {
    Vahamut2Effect* effect = CURRENT_EFFECT;
    Vahamut2Debris* debris;
    s32 force;
    s32 i;

    if (!g_BattlePaused) {
        for (i = 0; i < 1; i++) { // single-iteration loop in the original; kept for matching codegen
            debris = (Vahamut2Debris*)&g_BattleEffectSlots[BattleEffectRegister(MagicDrawDebris)];
            debris->shape = rand() % 3;
            debris->pos.vx = rand() % 6000 - 3000;
            debris->pos.vy = 0;
            debris->pos.vz = rand() % 6000 - 3000;
            g_MagicDebrisWay->vx = g_MagicChargePos.vx - debris->pos.vx;
            g_MagicDebrisWay->vy = g_MagicChargePos.vy - debris->pos.vy;
            g_MagicDebrisWay->vz = g_MagicChargePos.vz - debris->pos.vz;
            while (TOO_LONG_TO_NORMALIZE(g_MagicDebrisWay->vx) || TOO_LONG_TO_NORMALIZE(g_MagicDebrisWay->vy) ||
                   TOO_LONG_TO_NORMALIZE(g_MagicDebrisWay->vz)) {
                g_MagicDebrisWay->vx >>= 1;
                g_MagicDebrisWay->vy >>= 1;
                g_MagicDebrisWay->vz >>= 1;
            }
            VectorNormal(g_MagicDebrisWay, g_MagicDebrisWay);
            force = rand() % 200 + 300;
            debris->velocity.vx = (force * g_MagicDebrisWay->vx) >> 12;
            debris->velocity.vy = (force * g_MagicDebrisWay->vy) >> 12;
            debris->velocity.vz = (force * g_MagicDebrisWay->vz) >> 12;
            force = rand() % 30 + 70;
            debris->acceleration.vx = (-g_MagicDebrisWay->vx * force) >> 12;
            debris->acceleration.vy = 0;
            debris->acceleration.vz = (-g_MagicDebrisWay->vz * force) >> 12;
            // All the rocks share one rotation and scale: the pointer never moves on.
            g_MagicTumble->scale = rand() % 256 + 0x20;
            debris->tumble = g_MagicTumble;
        }
        if (++effect->frame >= 40) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
