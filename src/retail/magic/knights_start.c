//! PSYQ=3.3 CC1=2.6.3
#include "knights.h"

extern KnightEffect g_BattleEffectSlots[];
extern s16 g_MagicKnightSwordBones[];
extern s32 g_MagicKnightParams[];
extern KnightView g_MagicKnightViews[KNIGHTS];
extern s32 g_MagicKnightCount;

// Word offsets in the file header. The model keeps pointers into this buffer for the whole attack.
enum { KNIGHT_SKELETON_OFFSET = 1, KNIGHT_ANIMATION_OFFSET = 2 };

// The two model slots alternate, but the view, sword bone and parameter tables advance through all 13 knights.
void MagicStartKnight(s32* file, KnightModel* knight, void (*update)()) {
    SVECTOR target;
    SVECTOR eye;
    MATRIX look;
    KnightEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(update)];

    BattleWaitCdrom();
    MagicInitKnightSkeleton((KnightSkeletonInit*)(file + file[KNIGHT_SKELETON_OFFSET]), knight);
    knight->animData = file + file[KNIGHT_ANIMATION_OFFSET];
    knight->animCursor = 0;
    knight->rot.vx = knight->rot.vy = knight->rot.vz = 0;
    knight->aim = KNIGHT_AIM_ROTATION;
    knight->tilt.vx = knight->tilt.vy = knight->tilt.vz = 0;
    knight->scale = 0x1000;
    knight->swordBone = g_MagicKnightSwordBones[g_MagicKnightCount];
    knight->fade = 0;
    knight->param = g_MagicKnightParams[g_MagicKnightCount];
    knight->flags = 0;
    effect->knight = knight;

    ApplyMatrixSV(&g_MagicPlace, &g_MagicKnightViews[g_MagicKnightCount].target, &target);
    target.vx += g_MagicPlace.t[0];
    target.vy += g_MagicPlace.t[1];
    target.vz += g_MagicPlace.t[2];
    ApplyMatrixSV(&g_MagicPlace, &g_MagicKnightViews[g_MagicKnightCount].eye, &eye);
    eye.vx += g_MagicPlace.t[0];
    eye.vy += g_MagicPlace.t[1];
    eye.vz += g_MagicPlace.t[2];
    BattleLookAt(&look, &eye, &target, &g_BattleCameraUp);
    CompMatrix(&look, &g_MagicPlace, &knight->place);
    g_MagicKnightCount++;
}
