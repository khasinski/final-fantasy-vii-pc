//! PSYQ=3.3 CC1=2.6.3
#include "gaishu.h"

// Rays of light run in to the middle of the targets, fewer and fewer. There a ring opens and a dome of light swells and
// rises away.
#define RAYS_START 20
#define RAYS_END 80
#define RAY_FRAMES 10
#define RAY_SPEED 800
#define RAY_TIP_SPEED 200
#define RING_FRAME 30
#define RING_FRAMES 60
#define DOME_FRAME 40
#define DOME_FRAMES 50
#define DOME_SWELL_FRAMES 30
#define FADE_IN_FRAMES 8
#define HIT_FRAME 80
#define ATTACK_FRAMES 100
#define STAGE_FADE_FRAMES 10

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR rotation;
    s16 pad14[5];
    s16 caster; // not read
} HOST_SLOT MagicGlowEffect;

extern MagicGlowEffect g_BattleEffectSlots[];

void MagicDrawCylinder(void) {
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    MagicGlowEffect* effect = CURRENT_EFFECT;

    g_MagicDomeRotation.vy = effect->frame << 7;
    RotMatrix(&g_MagicDomeRotation, &matrix);
    scale.vx = scale.vy = scale.vz = g_MagicDomeScale;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicCylinder.color = 0x1000 - g_MagicCylinderLevel * 512;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicCylinder, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame < DOME_SWELL_FRAMES) {
            g_MagicDomeScale += 600;
        } else {
            effect->pos.vy -= 300;
        }
        if (effect->frame < FADE_IN_FRAMES) {
            g_MagicCylinderLevel++;
        }
        if (effect->frame >= DOME_FRAMES - 7) {
            g_MagicCylinderLevel--;
        }
        if (++effect->frame == DOME_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawRing(void) {
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    MagicGlowEffect* effect = CURRENT_EFFECT;

    g_MagicRingRotation.vy = effect->frame << 5;
    RotMatrix(&g_MagicRingRotation, &matrix);
    scale.vx = scale.vy = scale.vz = effect->frame * 200 + 0x800;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicRing.color = 0x1000 - g_MagicRingLevel * 256;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicRing, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame < FADE_IN_FRAMES) {
            g_MagicRingLevel += 2;
        }
        if (effect->frame >= RING_FRAMES - 16) {
            g_MagicRingLevel--;
        }
        if (++effect->frame == RING_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawRay(void) {
    MATRIX matrix;
    SVECTOR start;
    SVECTOR end;
    s32 flag;
    s32 depth;
    MagicGlowEffect* effect = CURRENT_EFFECT;
    LINE_G2* line;
    s32 z;

    RotMatrixYXZ(&effect->rotation, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    start.vz = (RAY_FRAMES - effect->frame) * RAY_SPEED;
    start.vx = start.vy = 0;
    RotTransSV(&start, &start, &flag);
    end.vz = (RAY_FRAMES - effect->frame) * RAY_TIP_SPEED;
    end.vx = end.vy = 0;
    RotTransSV(&end, &end, &flag);
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    line = g_MagicPrimBuffer;
    SetLineG2(line);
    SetSemiTrans(line, 1);
    z = RotTransPers(&start, (s32*)&line->x0, &depth, &flag);
    if (z > 0) {
        line->r0 = line->g0 = line->b0 = 0;
        line->r1 = line->g1 = line->b1 = 128;
        RotTransPers(&end, (s32*)&line->x1, &depth, &flag);
        AddPrim(&g_CurrentDb->ot[z >> 2], line);
        g_MagicPrimBuffer = line + 1;
    }
    if (!g_BattlePaused) {
        if (++effect->frame == RAY_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdateGlow(void) {
    MagicGlowEffect* effect = CURRENT_EFFECT;
    MagicGlowEffect* child;
    SVECTOR unused[3]; // the original reserves this space
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == RAYS_START) {
        g_AkaoCmd.opcode = AKAO_PLAY_TWO_SOUNDS;
        g_AkaoCmd.params[0] = BattleEntityGetStereoPan(g_MagicTargets);
        g_AkaoCmd.params[1] = 0x130;
        g_AkaoCmd.params[2] = 0x145;
        AkaoExec();
    }
    if (effect->frame == RING_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRing)];
        child->pos.vx = g_MagicCenter.vx;
        child->pos.vy = g_MagicCenter.vy;
        child->pos.vz = g_MagicCenter.vz;
        g_BattleStageTint.color.r = g_BattleStageTint.color.g = 0;
        g_BattleStageTint.color.b = 0x40;
        BattleStartStageFade(0x1000, STAGE_FADE_FRAMES);
    }
    if (effect->frame >= RAYS_START && effect->frame < RAYS_END) {
        for (i = 0; i < (RAYS_END - effect->frame) / 10; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRay)];
            child->pos.vx = g_MagicCenter.vx;
            child->pos.vy = g_MagicCenter.vy;
            child->pos.vz = g_MagicCenter.vz;
            child->rotation.vx = 0;
            child->rotation.vy = rand() % 4096;
            child->rotation.vz = 0;
        }
    }
    if (effect->frame == DOME_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCylinder)];
        child->pos.vx = g_MagicCenter.vx;
        child->pos.vy = g_MagicCenter.vy;
        child->pos.vz = g_MagicCenter.vz;
    }
    if (effect->frame == HIT_FRAME) {
        HIT_TARGETS();
    }
    if (++effect->frame == ATTACK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
        BattleStartStageFade(0, STAGE_FADE_FRAMES);
    }
}

void MagicStart(s32 targets, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    g_MagicTargets = targets;
    BattleEntityGetCenter(targets, &g_MagicCenter);
    g_BattleEffectSlots[BattleEffectRegister(MagicUpdateGlow)].caster = caster;
}
