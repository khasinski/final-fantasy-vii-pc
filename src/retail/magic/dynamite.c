//! PSYQ=3.3 CC1=2.6.3
#include "dynamite.h"

#define HELD_FRAMES 53
#define LIGHT_FRAME 25 // of the held stick: its fuse burns from here on
#define FUSE_SPARKS 10
#define HAND_BONE(slot) g_BattleModels[slot].boneIndices[PART_HAND]

extern SVECTOR g_MagicFuseEnd; // of the stick
extern SVECTOR g_MagicSparkOffset;
extern SVECTOR g_MagicStickRotation;
extern VECTOR g_MagicStickScale;
extern ModelRenderDesc g_MagicStick;
extern VECTOR g_MagicHeldStickScale;
extern ModelRenderDesc g_MagicHeldStick;

// Sparks at the burning end of the fuse, each a line and a dot in random directions.
void MagicDrawFuse(SVECTOR* pos, SVECTOR* rotation, s16 heading) {
    SVECTOR angles;
    SVECTOR base;
    SVECTOR tip;
    MATRIX matrix;
    s32 flag;
    s32 p;
    LINE_G2* line;
    TILE_1* dot;
    s32 otz;
    s16 i;

    RotMatrix(rotation, &matrix);
    RotMatrixY(heading, &matrix);
    matrix.t[0] = pos->vx;
    matrix.t[1] = pos->vy;
    matrix.t[2] = pos->vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTransSV(&g_MagicFuseEnd, &base, &flag);
    for (i = 0; i < FUSE_SPARKS; i++) {
        angles.vx = rand() % 4096;
        angles.vy = rand() % 4096;
        angles.vz = 0;
        RotMatrixYXZ(&angles, &matrix);
        matrix.t[0] = base.vx;
        matrix.t[1] = base.vy;
        matrix.t[2] = base.vz;
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        g_MagicSparkOffset.vz = rand() % 100 + 100;
        RotTransSV(&g_MagicSparkOffset, &tip, &flag);
        SetRotMatrix(&g_BattleWorldView.m);
        SetTransMatrix(&g_BattleWorldView.m);
        line = g_MagicPrimBuffer;
        SetLineG2(line);
        SetSemiTrans(line, 1);
        otz = RotTransPers(&base, (s32*)&line->x0, &p, &flag);
        if (otz > 0) {
            line->r0 = line->g0 = line->b0 = line->b1 = 0;
            line->g1 = 0x40;
            line->r1 = 0x80;
            RotTransPers(&tip, (s32*)&line->x1, &p, &flag);
            AddPrim(&g_CurrentDb->ot[otz >> 2], line);
            g_MagicPrimBuffer = line + 1;
        }
        angles.vx = rand() % 4096;
        angles.vy = rand() % 4096;
        angles.vz = 0;
        RotMatrixYXZ(&angles, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        g_MagicSparkOffset.vz = rand() % 100 + 100;
        RotTransSV(&g_MagicSparkOffset, &tip, &flag);
        SetRotMatrix(&g_BattleWorldView.m);
        SetTransMatrix(&g_BattleWorldView.m);
        dot = g_MagicPrimBuffer;
        SetTile1(dot);
        SetSemiTrans(dot, 1);
        otz = RotTransPers(&tip, (s32*)&dot->x0, &p, &flag);
        if (otz > 0) {
            dot->r0 = 0x80;
            dot->g0 = 0x40;
            dot->b0 = 0;
            AddPrim(&g_CurrentDb->ot[otz >> 2], dot);
            g_MagicPrimBuffer = dot + 1;
        }
    }
}

// Tumbles in an arc to the target.
void MagicDrawStick(void) {
    MATRIX heading; // unused: left over, MagicDrawMissile in rocket.c turns its model along the path with it
    MATRIX matrix;
    MATRIX view;
    MagicBombEffect* effect = CURRENT_EFFECT;

    g_MagicStickRotation.vz = -effect->frame * 512;
    g_MagicStickRotation.vy = effect->heading + 0x400;
    RotMatrix(&g_MagicStickRotation, &matrix);
    ScaleMatrix(&matrix, &g_MagicStickScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicStick, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    MagicDrawFuse(&effect->pos, &g_MagicStickRotation, 0);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vy += 20;
        if (++effect->frame == THROW_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The stick in the hand of the caster.
void MagicDrawHeldStick(void) {
    MATRIX unused; // the original reserves this space
    MATRIX matrix;
    MATRIX view;
    SVECTOR rotation;
    SVECTOR pos;
    SVECTOR offset;
    s32 flag;
    MagicBombEffect* effect = CURRENT_EFFECT;
    s16 heading;

    BattleGetPartPosition(effect->caster, HAND_BONE(effect->caster), &pos);
    rotation.vx = g_BattleModels[effect->caster].bones[HAND_BONE(effect->caster)].rot.vx;
    rotation.vy = g_BattleModels[effect->caster].bones[HAND_BONE(effect->caster)].rot.vy;
    rotation.vz = g_BattleModels[effect->caster].bones[HAND_BONE(effect->caster)].rot.vz;
    heading = g_BattleModels[effect->caster].rootRot.vy;
    RotMatrix(&rotation, &matrix);
    RotMatrixY(heading, &matrix);
    offset.vx = 20;
    offset.vy = -50;
    offset.vz = -30;
    matrix.t[0] = pos.vx;
    matrix.t[1] = pos.vy;
    matrix.t[2] = pos.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTransSV(&offset, &pos, &flag);
    rotation.vx -= 600;
    rotation.vz -= 400;
    RotMatrix(&rotation, &matrix);
    RotMatrixY(heading, &matrix);
    ScaleMatrix(&matrix, &g_MagicHeldStickScale);
    matrix.t[0] = pos.vx;
    matrix.t[1] = pos.vy;
    matrix.t[2] = pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicHeldStick, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= LIGHT_FRAME) {
        SVECTOR unused2[2]; // the original reserves this space

        MagicDrawFuse(&pos, &rotation, heading);
    }
    if (!g_BattlePaused) {
        if (++effect->frame == HELD_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
