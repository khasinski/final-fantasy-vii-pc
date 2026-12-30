//! PSYQ=3.3 CC1=2.6.3
#include "angermax.h"
#include "effect_data.h"
#include "effect_prims.h"

#define SPARK_FRAMES 5
#define SPARKS 15
#define FIRE_SOUND_FRAME 8

// A single frame of light on the target.
void MagicDrawHit(void) {
    MagicAngermaxEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x800, effect->depthBias);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicHit, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->startFrame = EFFECT_DONE;
    }
}

// A blast that turns into smoke.
void MagicDrawExplosion(void) {
    MagicAngermaxEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x2000, effect->depthBias);
    g_MagicExplosion.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicExplosion, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame >= (u8)g_MagicExplosionFrames.frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A 2x2 glowing spark: it fades within five frames while it slows down and drops.
void MagicDrawSpark(void) {
    TILE* tile = g_MagicPrimBuffer;
    MagicAngermaxEffect* effect = CURRENT_EFFECT;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    g_MagicProjectWork->otz =
        RotTransPers(&effect->pos, (u32*)&tile->x0, &g_MagicProjectWork->p, &g_MagicProjectWork->flag);
    if (!(g_MagicProjectWork->flag & GTE_CLIP_FLAGS)) {
        setlen(tile, 3);
        SetFarColor(0, 0, 0);
        DpqColor(&effect->color, (effect->frame << 12) / SPARK_FRAMES, (CVECTOR*)&tile->r0);
        PRIM_WORD(tile->w) = 0x20002; // two by two pixels
        AddPrim(&g_CurrentDb->ot[g_MagicProjectWork->otz >> 2], tile);
        g_MagicPrimBuffer = tile + 1;
    }
    if (!g_BattlePaused) {
        if (++effect->frame >= SPARK_FRAMES) {
            effect->startFrame = EFFECT_DONE;
            return;
        }
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vx = effect->velocity.vx * 7 >> 3;
        effect->velocity.vy = (effect->velocity.vy * 7 >> 3) + 10;
        effect->velocity.vz = effect->velocity.vz * 7 >> 3;
    }
}

// A blast somewhere on the target, and sparks to all sides of the line of fire, a little back to the caster.
void MagicSpawnHit(s32 target) {
    MagicAngermaxEffect* effect;
    s32 radius;
    s32 half;
    s32 offset;
    s32 i;

    BattleGetPartPosition(target, FIRST_BONE(target), &g_MagicHitWork->pos);
    radius = g_BattleModels[target].collisionRadius;
    offset = rand();
    half = radius / 2;
    g_MagicHitWork->pos.vx += offset % (half * 2) - half;
    g_MagicHitWork->pos.vy += rand() % (half * 2) - half;
    g_MagicHitWork->pos.vz += rand() % (half * 2) - half;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawHit)];
    effect->pos = g_MagicHitWork->pos;
    effect->depthBias = -radius;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawExplosion)];
    effect->pos = g_MagicHitWork->pos;
    effect->depthBias = -radius;
    for (i = 0; i < SPARKS; i++) {
        effect = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSpark)];
        effect->pos = g_MagicHitWork->pos;
        effect->color.r = 255;
        effect->color.g = rand();
        effect->color.b = 0;
        effect->color.cd = PRIM_TILE | PRIM_TRANS;
        g_MagicHitWork->vector.vx = rand() & 0xFFF;
        g_MagicHitWork->vector.vy = g_BattleModels[g_MagicCaster].rootRot.vy - 0x400;
        g_MagicHitWork->vector.vz = rand() % 256 + 0x300;
        RotMatrixYXZ(&g_MagicHitWork->vector, &g_MagicHitWork->matrix);
        g_MagicHitWork->vector.vx = rand() % 200 + 300;
        g_MagicHitWork->vector.vy = 0;
        g_MagicHitWork->vector.vz = 0;
        ApplyMatrixSV(&g_MagicHitWork->matrix, &g_MagicHitWork->vector, &effect->velocity);
    }
}

// Nothing starts this. The light on the ground under the tip of the weapon, flickering;
// startFrame tells whether it is dim.
void MagicDrawGroundLight(void) {
    MagicAngermaxEffect* effect = CURRENT_EFFECT;
    MATRIX view;
    s32 p;
    s32 flag;
    POLY_FT4* prim;
    s32 otz;

    BattleComputeRelativeMatrix(&g_BattleWorldView.m, &g_BattleWeaponModels[g_MagicCaster].bones[0].m,
                                &g_MagicFloorWork->matrix);
    ApplyMatrixSV(&g_MagicFloorWork->matrix, &g_MagicTipOffset, &g_MagicFloorWork->vector);
    g_MagicFloorRotation.vy = rand() & 0x3FF;
    RotMatrixYXZ(&g_MagicFloorRotation, &g_MagicFloorMatrix);
    g_MagicFloorMatrix.t[0] = g_MagicFloorWork->vector.vx + g_MagicFloorWork->matrix.t[0];
    g_MagicFloorMatrix.t[2] = g_MagicFloorWork->vector.vz + g_MagicFloorWork->matrix.t[2];
    CompMatrix(&g_BattleWorldView.m, &g_MagicFloorMatrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    prim = g_BattlePrim;
    otz = RotAverage4(&g_MagicFloorCorner0, &g_MagicFloorCorner1, &g_MagicFloorCorner2, &g_MagicFloorCorner3,
                      (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &p, &flag);
    if (otz > 0) {
        setlen(prim, 9);
        if (effect->startFrame == 0) {
            PRIM_WORD(prim->r0) = FT4_GREY_TRANS;
        } else {
            PRIM_WORD(prim->r0) = FT4_CODE_TRANS | 0x202020;
        }
        prim->clut = getClut(112, 483);
        prim->tpage = PAGE(1, 640, 256);
        *(s16*)&prim->u0 = 0xC000; // (0, 192); s16 instead of PRIM_HALF is needed by the compiler
        *(s16*)&prim->u1 = 0xC03F;
        *(s16*)&prim->u2 = 0xFF00;
        *(s16*)&prim->u3 = 0xFF3F;
        AddPrim(&g_CurrentDb->ot[otz >> 2], prim);
        g_BattlePrim = prim + 1;
    }
    effect->startFrame = EFFECT_DONE;
}

// The muzzle flash in the frame of a shot: a cone at the gun arm and a flame before it.
void MagicDrawMuzzleFlash(void) {
    MagicAngermaxEffect* effect = CURRENT_EFFECT;

    CompMatrix(&g_BattleWeaponModels[g_MagicCaster].bones[0].m, &g_MagicMuzzleMatrix, g_MagicMuzzleWork);
    SetRotMatrix(g_MagicMuzzleWork);
    SetTransMatrix(g_MagicMuzzleWork);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicMuzzle, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    CompMatrix(&g_BattleWeaponModels[g_MagicCaster].bones[0].m, &g_MagicMuzzleTipMatrix, g_MagicMuzzleWork);
    SetRotMatrix(g_MagicMuzzleWork);
    SetTransMatrix(g_MagicMuzzleWork);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicMuzzleTip, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    effect->startFrame = EFFECT_DONE;
}

// Walks through the frames of the hits until there is no target left.
void MagicUpdateHits(void) {
    MagicAngermaxEffect* effect = CURRENT_EFFECT;
    BattleEvent* event;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == FIRE_SOUND_FRAME) {
        BattleAkaoCommand(AKAO_PLAY_SLOT2, BattlePositionToStereoPan(MODEL_POS(g_MagicCaster)), 0x111);
    }
    if (effect->frame == g_MagicHitFrames[effect->startFrame]) {
        g_MagicTarget = g_BattleTargetSlots[effect->startFrame];
        if (g_MagicTarget != TARGET_LIST_END) {
            BattleEffectRegister(MagicDrawMuzzleFlash);
            MagicSpawnHit(g_MagicTarget);
            event = BattleEventQueuePush(BATTLE_EVENT_TARGET_SEQUENCE);
            event->target = g_MagicTarget;
            event->u.hit = effect->startFrame++;
            BattleAkaoCommand(AKAO_PLAY_SLOT1, BattlePositionToStereoPan(MODEL_POS(g_MagicTarget)), SFX_SHOTGUN);
        } else {
            BattleAkaoCommand(AKAO_PLAY_SLOT2, AKAO_PAN_CENTER, SFX_NULL);
            effect->startFrame = EFFECT_DONE;
        }
    }
    effect->frame++;
}
