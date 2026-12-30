//! PSYQ=3.3 CC1=2.6.3
#include "knights_attack.h"

typedef struct {
    MATRIX mats[2];
    s32 flag;
} KnightBeamWork;

extern KnightRingDesc g_MagicArthurRing;
extern ModelRenderDesc g_MagicArthurBeam;
extern SVECTOR g_MagicArthurBeamPosA;
extern SVECTOR g_MagicArthurBeamPosB;
extern MATRIX g_MagicArthurBeamScale;
extern KnightBeamWork* g_MagicArthurBeamWork;
extern KnightTrailDesc g_MagicArthurTrail;

void MagicSpawnArthurRing(s32 actor) {
    SVECTOR pos;

    MagicGetBoneLocalPos(actor, FIRST_BONE(actor), &pos);
    MagicSpawnSlashRing(&g_MagicArthurRing, &pos);
}

// The eyes of King Arthur flash: two round glows that grow and then become a wide, flat streak.
void MagicDrawArthurBeams(void) {
    KnightEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 t;

    if (frame < 5) {
        t = (frame << 12) / 5;
        g_MagicArthurBeamScale.m[0][0] = g_MagicArthurBeamScale.m[1][1] = g_MagicArthurBeamScale.m[2][2] =
            (MagicEaseCamera(t, 0x1F0) * 0x400) >> 12;
    } else if ((frame -= 5) < 20) {
        t = (frame << 12) / 20;
        g_MagicArthurBeamScale.m[0][0] = LERP(0x400, 0x8000, MagicEaseCamera(t, -0x1F0));
        g_MagicArthurBeamScale.m[1][1] = LERP(0x400, 0, MagicEaseCamera(t, 0x4FF));
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    SetRotMatrix(&g_MagicView);
    SetTransMatrix(&g_MagicView);
    RotTrans(&g_MagicArthurBeamPosA, (VECTOR*)g_MagicArthurBeamWork->mats[0].t, &g_MagicArthurBeamWork->flag);
    RotTrans(&g_MagicArthurBeamPosB, (VECTOR*)g_MagicArthurBeamWork->mats[1].t, &g_MagicArthurBeamWork->flag);
    SetRotMatrix(&g_MagicArthurBeamScale);
    SetTransMatrix(&g_MagicArthurBeamWork->mats[0]);
    g_BattlePrim = BattleModelAddPrims(&g_MagicArthurBeam, &g_CurrentDb->otFront[1], 0, g_BattlePrim);
    SetTransMatrix(&g_MagicArthurBeamWork->mats[1]);
    g_BattlePrim = BattleModelAddPrims(&g_MagicArthurBeam, &g_CurrentDb->otFront[1], 0, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// King Arthur, the last knight: rises from the depth and strikes all targets.
s32 MagicUpdateArthur(void) {
    KnightEffect* effect = CURRENT_EFFECT;
    KnightModel* knight = effect->knight;
    s32 frame;
    s32 t;

    if (effect->frame != 0) {
        MagicDrawKnight(knight);
    } else {
        MagicSpawnSwordTrail(knight, ARTHUR_RISE_FRAMES + ARTHUR_HOLD_FRAMES + ARTHUR_STRIKE_FRAMES,
                             &g_MagicArthurTrail);
    }
    if (!g_BattlePaused) {
        if (effect->frame == 110) {
            BattleEffectRegister(MagicDrawArthurFlash);
        }
        if (effect->frame == 112) {
            MagicAnimationRegister(g_MagicTargets, 0, 0, MagicSpawnArthurRing);
            MagicSpawnImpactFromBone(knight);
            MagicQueueKnightDamage();
        }
        frame = effect->frame;
        if (frame < ARTHUR_RISE_FRAMES) {
            if (frame == 0) {
                knight->pos.vz = -5000;
                knight->pos.vx = 0;
                knight->rot.vy = 0x800;
            }
            t = MagicEaseCamera((frame << 12) / ARTHUR_RISE_FRAMES, 0x180);
            knight->pos.vy = LERP(10000, -2000, t);
            knight->fade = 0x1000 - t;
            knight->scale = t;
        } else if ((frame -= ARTHUR_RISE_FRAMES) < ARTHUR_HOLD_FRAMES) {
            if (frame == 0) {
                knight->pos.vy = -2000;
                knight->fade = 0;
                knight->scale = 0x1000;
            }
            if (frame == 5) {
                BattleEffectRegister(MagicDrawArthurBeams);
            }
        } else if ((frame -= ARTHUR_HOLD_FRAMES) >= ARTHUR_STRIKE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
            return 0;
        }
        // His skeleton stands still while his eyes flash.
        if (effect->frame < ARTHUR_RISE_FRAMES || effect->frame >= ARTHUR_RISE_FRAMES + ARTHUR_HOLD_FRAMES) {
            MagicStepKnightSkeleton(knight);
        }
        effect->frame++;
    }
    return 0;
}
