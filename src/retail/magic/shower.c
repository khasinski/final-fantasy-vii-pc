//! PSYQ=3.3 CC1=2.6.3
#include "shower.h"

extern SpriteRenderDesc g_MagicDrop;
extern ModelRenderDesc g_MagicDisc;
extern SVECTOR g_MagicDiscRotation;
s32 g_MagicOrbFrameCount; // of its animation
extern SpriteRenderDesc g_MagicOrb;
extern SpriteRenderDesc g_MagicOrbitDrop;

void MagicDrawDrop(void) {
    MagicShowerEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, effect->scale, 0);
    g_MagicDrop.color.r = g_MagicDrop.color.g = g_MagicDrop.color.b =
        effect->frame >= 22 ? (30 - effect->frame) << 4 : 128;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicDrop, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vy += 10;
        if (++effect->frame == 30) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Always faces the camera. Widens at the target and fades while drops leap out of the ground under it.
void MagicDrawDisc(void) {
    MATRIX matrix;
    MATRIX turn;
    s32 flag;
    s16 i;
    MagicShowerEffect* effect = CURRENT_EFFECT;
    MagicShowerEffect* child;
    s16 angle;

    for (i = 0; i < 3; i++) {
        matrix.m[2][i] = 0;
        matrix.m[1][i] = 0;
        matrix.m[0][i] = 0;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->pos, (VECTOR*)matrix.t, &flag);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = effect->frame * 200 + 0x800;
    RotMatrixYXZ(&g_MagicDiscRotation, &turn);
    MulMatrix(&matrix, &turn);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    g_MagicDisc.color = effect->frame * 64;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicDisc, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame < 35) {
            for (i = 0; i < 2; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDrop)];
                child->pos.vx = effect->pos.vx;
                child->pos.vy = 0;
                child->pos.vz = effect->pos.vz;
                angle = rand() % 4096;
                child->velocity.vx = (rsin(angle) * 60) >> 12;
                child->velocity.vz = (rcos(angle) * 60) >> 12;
                child->velocity.vy = -150 - rand() % 50;
                child->scale = rand() % 3 * 256 + 0x600;
            }
        }
        if (++effect->frame == 60) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// An orb of water with a drop that circles it.
void MagicDrawOrb(void) {
    SVECTOR pos;
    MagicShowerEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x2000, 0);
    g_MagicOrb.frameIndex = effect->picture;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicOrb, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    pos.vx = effect->pos.vx + ((rcos(effect->angle) * effect->radius) >> 12);
    pos.vy = effect->pos.vy + ((rsin(effect->angle) * effect->radius) >> 12);
    pos.vz = effect->pos.vz;
    BattleSetBillboardMatrix(&pos, effect->scale, 0);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicOrbitDrop, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->angle += 0x100;
        if (++effect->frame >> 1 == g_MagicOrbFrameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Stays at the caster and sends an orb a frame towards the target. The direction swings once to each side, aslant.
void MagicUpdateOrbs(void) {
    MagicShowerEffect* effect = CURRENT_EFFECT;
    MagicShowerEffect* child;
    SVECTOR rotation;
    SVECTOR offset;
    MATRIX matrix;
    s32 flag;
    s16 size;

    if (!g_BattlePaused) {
        size = ((rsin(effect->frame << 6) * 320) >> 12) + 320;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawOrb)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        child->picture = effect->frame >> 1;
        child->scale = size * 5;
        child->radius = size;
        child->angle = rand() % 4096;
        offset.vy = offset.vx = 0;
        offset.vz = effect->scale;
        rotation.vx = 0;
        rotation.vy = -rsin(effect->frame * 0x88) / 16;
        rotation.vz = 0x200;
        RotMatrixZYX(&rotation, &matrix);
        RotMatrixY(effect->angle, &matrix);
        matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        RotTransSV(&offset, &child->velocity, &flag);
        if (++effect->frame == 32) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
