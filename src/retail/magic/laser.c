//! PSYQ=3.3 CC1=2.6.3

#include "effect_data.h"

#define LASER_LIFETIME 8
#define MUZZLE_FRAME_COUNT 3

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR endPos; // of the beam
    s16 target;
    s16 caster;
    s16 pad18[4];
} HOST_SLOT MagicLaserEffect;

extern MagicLaserEffect g_BattleEffectSlots[];
extern SpriteRenderDesc g_MagicMuzzle;
extern SpriteRenderDesc g_MagicHit;

// A quad between the two projected ends, as wide as the depth makes it.
void MagicDrawBeam(void) {
    DVECTOR start;
    DVECTOR end;
    VECTOR dir;
    s32 p;
    s32 flag;
    MagicLaserEffect* effect;
    POLY_FT4* prim;
    s32 otz;
    s32 screen;
    s32 v;

    effect = CURRENT_EFFECT;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    otz = RotTransPers(&effect->pos, (s32*)&start, &p, &flag);
    otz += RotTransPers(&effect->endPos, (s32*)&end, &p, &flag);
    otz /= 2;
    if (otz > 0) {
        prim = g_MagicPrimBuffer;
        g_MagicPrimBuffer = prim + 1;
        dir.vx = end.vx - start.vx;
        dir.vy = end.vy - start.vy;
        dir.vz = 0;
        VectorNormal(&dir, &dir);
        screen = ReadGeomScreen();
        dir.vx = (screen * dir.vx) / otz >> 6;
        dir.vy = (screen * dir.vy) / otz >> 6;
        setlen(prim, 9);
        PRIM_WORD(prim->r0) = FT4_GREY_TRANS;
        prim->x0 = start.vx + dir.vy;
        prim->y0 = start.vy - dir.vx;
        prim->x1 = start.vx - dir.vy;
        prim->y1 = start.vy + dir.vx;
        prim->x2 = end.vx + dir.vy;
        prim->y2 = end.vy - dir.vx;
        prim->x3 = end.vx - dir.vy;
        prim->y3 = end.vy + dir.vx;
        prim->u1 = 0;
        prim->u0 = 0;
        prim->u3 = 255;
        prim->u2 = 255;
        v = effect->frame * 32;
        prim->v0 = prim->v2 = v;
        v = (effect->frame * 32) | 31;
        prim->tpage = PAGE(1, 896, 0);
        prim->clut = PALETTE(0);
        prim->v1 = prim->v3 = v;
        // The author passes what the entry holds, not its address: the beam comes behind the prim that was added last.
        AddPrim(OT_LAST_PACKET(g_CurrentDb->ot[otz >> 2]), prim);
    }
    if (!g_BattlePaused) {
        if (++effect->frame == LASER_LIFETIME) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawMuzzle(void) {
    MagicLaserEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x1000, -200);
    g_MagicMuzzle.frameIndex = effect->frame % MUZZLE_FRAME_COUNT;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicMuzzle, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == LASER_LIFETIME) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawHit(void) {
    MagicLaserEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x1000, -200);
    g_MagicHit.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicHit, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == LASER_LIFETIME) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdateLaser(void) {
    SVECTOR offset; // the original reserves this space
    MATRIX matrix;  // the original reserves this space
    VECTOR muzzle;  // a bug of the original: never set, the flash appears where the stack says
    MagicLaserEffect* effect = CURRENT_EFFECT;
    MagicLaserEffect* child;

    if (!g_BattlePaused) {
        if (effect->frame == 3) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBeam)];
            BattleGetPartPosition(effect->caster, g_BattleModels[effect->caster].boneIndices[PART_ATTACK], &child->pos);
            BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->endPos);
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawMuzzle)];
            child->pos.vx = muzzle.vx;
            child->pos.vy = muzzle.vy;
            child->pos.vz = muzzle.vz;
            BattleAkaoCommand(AKAO_PLAY_SOUND, &child->endPos, 0x3A); // a bug of the original: no pan, an address
        } else if (effect->frame == 7) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawHit)];
            BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
            BattleQueueTargetImpact(effect->target);
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
}

void MagicAttachTarget(s32 target, s32 caster) {
    MagicLaserEffect* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateLaser)];
    effect->target = target;
    effect->caster = caster;
}
