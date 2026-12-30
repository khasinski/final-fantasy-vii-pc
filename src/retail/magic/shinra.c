//! PSYQ=3.3 CC1=2.6.3
#include "shinra.h"

// All Creation, a limit break of Yuffie.

#define BEAM_VERTICES 122

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR offset;
    s16 yaw;
    s16 pad16[4];
    s16 caster;
} HOST_SLOT MagicBeamEffect;

extern MagicBeamEffect g_BattleEffectSlots[];
extern SVECTOR g_MagicBeamShort[BEAM_VERTICES]; // a dome, the shape that the model has at first
extern SVECTOR g_MagicBeamLong[BEAM_VERTICES];
extern s32 g_ShinraBeamModel[];
#undef g_MagicBeamVertices
#define g_MagicBeamVertices ((SVECTOR*)(g_ShinraBeamModel + 1)) // those of the model

// A ring on the ground around the caster that shrinks and gets brighter.
void MagicDrawRing(void) {
    MagicBeamEffect* effect = CURRENT_EFFECT;
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;

    RotMatrix(&g_MagicRingRotation, &matrix);
    scale.vx = scale.vy = scale.vz = 0x6000 - effect->frame * 1200;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicRing.color = 0x1000 - effect->frame * 200;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicRing, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == 20) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A dome of light grows in front of the caster. It stretches to a beam, which shoots out and then gets thinner.
void MagicDrawBeam(void) {
    MagicBeamEffect* effect = CURRENT_EFFECT;
    MATRIX matrix;
    MATRIX view;
    s16 step;
    s16 i;
    SVECTOR* from;
    SVECTOR* to;
    SVECTOR* vertex;
    SVECTOR* shortShape;
    SVECTOR* longShape;
    SVECTOR* vertices;

    g_MagicBeamRotation.vy = effect->frame * 64;
    RotMatrix(&g_MagicBeamRotation, &matrix);
    RotMatrixY(effect->yaw, &matrix);
    ScaleMatrix(&matrix, &g_MagicBeamScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicBeam.color = g_MagicBeamFade;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBeam, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame < 40) {
            g_MagicBeamScale.vx = g_MagicBeamScale.vy = g_MagicBeamScale.vz = (rsin(effect->frame * 25) * 3600) >> 12;
        }
        if (effect->frame >= 45 && effect->frame < 70) {
            step = effect->frame - 45;
            if (step < 4) { // Original bug: the last step is 3, so the shape stops at three quarters of the way
                shortShape = g_MagicBeamShort;
                longShape = g_MagicBeamLong;
                vertices = g_MagicBeamVertices;
                for (i = 0; i < BEAM_VERTICES; i++) {
                    from = shortShape + i;
                    to = longShape + i;
                    vertex = vertices + i;
                    vertex->vx = from->vx + (to->vx - from->vx) * step / 4;
                    vertex->vy = from->vy + (to->vy - from->vy) * step / 4;
                    vertex->vz = from->vz + (to->vz - from->vz) * step / 4;
                }
            } else {
                g_MagicBeamScale.vy += 800;
            }
        }
        if (effect->frame >= 70) {
            g_MagicBeamScale.vx = g_MagicBeamScale.vz -= 180;
        }
        if (effect->frame == 80) {
            g_MagicBeam.flags |= MODEL_SEMI_TRANS;
        }
        if (++effect->frame == 90) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A flash that begins white and dies away through red, then a white one that fades slowly.
void MagicDrawFlash(void) {
    MagicBeamEffect* effect = CURRENT_EFFECT;
    s16 red;

    red = g_MagicFlashRed + g_MagicFlashLevel;
    if (red > 240) {
        red = 240;
    }
    g_BattlePrim = BattleAddScreenFlash(red, g_MagicFlashLevel, g_MagicFlashLevel);
    if (!g_BattlePaused) {
        if (effect->frame < 30) {
            g_MagicFlashLevel -= 8;
        }
        if (effect->frame >= 30 && effect->frame < 40) {
            g_MagicFlashLevel += 24;
        }
        if (effect->frame >= 55) {
            g_MagicFlashLevel -= 8;
        }
        if (g_MagicFlashRed > 0) {
            g_MagicFlashRed -= 6;
        }
        if (++effect->frame == 86) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdateAttack(void) {
    MagicBeamEffect* effect = CURRENT_EFFECT;
    MagicBeamEffect* child;
    SVECTOR rotation; // unused, like the three below: left over, MagicUpdatePath in mizu.c has them for its water
    SVECTOR speed;
    SVECTOR path;
    MATRIX matrix;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 40) {
        BattleGetPartPosition(effect->caster, FIRST_BONE(effect->caster), &effect->pos);
        effect->pos.vy -= 200;
        effect->yaw = ratan2(g_MagicTargetPos.vx - effect->pos.vx, g_MagicTargetPos.vz - effect->pos.vz);
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBeam)];
        child->yaw = effect->yaw;
        child->offset.vx = (rsin(effect->yaw) * 120) >> 12;
        child->offset.vz = (rcos(effect->yaw) * 120) >> 12;
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        child->pos.vx += child->offset.vx * 3;
        child->pos.vz += child->offset.vz * 3;
        g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0x18;
        BattleStartStageFade(0x1000, 40);
        BattlePlaySoundAtActor(0x136, effect->caster, 0);
    }
    if (effect->frame >= 40 && effect->frame < 70 && effect->frame % 10 == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRing)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = 0;
        child->pos.vz = effect->pos.vz;
    }
    if (effect->frame == 85) {
        BattleEffectRegister(MagicDrawFlash);
        BattlePlaySoundAtActor(0x176, effect->caster, 0);
    }
    if (effect->frame == 155) {
        HIT_TARGETS();
    }
    if (++effect->frame == 185) {
        BattleStartStageFade(0, 10);
        g_BattleMenuLocked = 0;
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicStart(s32 targets, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    g_MagicTargets = targets;
    BattleEntityGetCenter(targets, &g_MagicTargetPos);
    g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)].caster = caster;
    g_BattleMenuLocked = 1;
}
