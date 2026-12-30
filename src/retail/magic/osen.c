//! PSYQ=3.3 CC1=2.6.3
#include "osen.h"
#include "screen_wave.h"
#include "effect_prims.h"

#define SHOT_FRAMES 35
#define SHOT_FADE_FRAMES 8
#define SHOT_FLIGHT_FRAMES 30 // to the targets; the shot goes on beyond them
#define VEIL_FRAMES 60
#define VEIL_FADE_FRAMES 16 // like the tunnel it fades out for one frame less, so a level of 1 is left at the end
#define TUNNEL_FRAMES 50
#define TUNNEL_FADE_FRAMES 8
#define CLOUD_STRIPS 8

// Of the attack
#define SHOTS_END_FRAME 12
#define ARRIVE_FRAME SHOT_FLIGHT_FRAMES // of the first shot: veil and tunnel, from the next frame on impacts
#define IMPACT_END_FRAME 40
#define HIT_FRAME 80
#define ATTACK_FRAMES 100

SpriteRenderDesc g_MagicVeil;
extern s16 g_MagicVeilLevel;
s32 g_MagicShotFrameCount; // of its animation
SpriteRenderDesc g_MagicShot;
extern u16 g_MagicTunnelLevel;
extern VECTOR g_MagicTunnelScale;
extern ModelRenderDesc g_MagicTunnel;

// A picture that turns straight in front of the camera.
void MagicDrawVeil(void) {
    MagicShotEffect* effect = CURRENT_EFFECT;

    MagicSetSceneMatrix(&effect->pos, &effect->velocity, 0x1000);
    g_MagicVeil.color.r = g_MagicVeil.color.g = g_MagicVeil.color.b = g_MagicVeilLevel * 6;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicVeil, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->velocity.vz += 16;
        if (effect->frame < VEIL_FADE_FRAMES) {
            g_MagicVeilLevel++;
        }
        if (effect->frame >= VEIL_FRAMES - VEIL_FADE_FRAMES + 1) {
            g_MagicVeilLevel--;
        }
        if (++effect->frame == VEIL_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A dark cloud in strips, each moved sideways along a sine wave.
void MagicDrawCloud(s16 amplitude, s16 phase, s16 step, s16 level) {
    SVECTOR quad[4];
    s32 p;
    s32 flag;
    u16 clut;
    u16 tpage;
    POLY_FT4* prim;
    s32 x0;
    s32 color;
    s32 x1;
    s32 otz;
    s16 i;

    color = FT4_CODE_TRANS | (level << 16) | (level << 8) | level;
    tpage = GetTPage(0, 2, 0x380, 0);
    clut = GetClut(0x80, 0x1E3);
    prim = g_MagicPrimBuffer;
    for (i = 0; i < CLOUD_STRIPS; i++) {
        x0 = (rsin(phase + i * step) * amplitude) >> 12;
        x1 = (rsin(phase + (i + 1) * step) * amplitude) >> 12;
        quad[0].vx = x0 - 63;
        quad[1].vx = x0 + 63;
        quad[2].vx = x1 - 63;
        quad[3].vx = x1 + 63;
        quad[0].vy = quad[1].vy = i * 127 / CLOUD_STRIPS - 63;
        quad[2].vy = quad[3].vy = (i + 1) * 127 / CLOUD_STRIPS - 63;
        quad[0].vx <<= 3;
        quad[1].vx <<= 3;
        quad[2].vx <<= 3;
        quad[3].vx <<= 3;
        quad[0].vy <<= 3;
        quad[1].vy <<= 3;
        quad[2].vy <<= 3;
        quad[3].vy <<= 3;
        quad[0].vz = quad[1].vz = quad[2].vz = quad[3].vz = 0;
        otz = RotTransPers4(&quad[0], &quad[1], &quad[2], &quad[3], (s32*)&prim->x0, (s32*)&prim->x1,
                            (s32*)&prim->x2, (s32*)&prim->x3, &p, &flag);
        if (otz > 0) {
            setlen(prim, 9);
            PRIM_WORD(prim->r0) = color;
            prim->u0 = prim->u2 = 0x80;
            prim->u1 = prim->u3 = 0xFF;
            prim->v0 = prim->v1 = i * 127 / CLOUD_STRIPS;
            prim->v2 = prim->v3 = (i + 1) * 127 / CLOUD_STRIPS;
            prim->tpage = tpage;
            prim->clut = clut;
            addPrim(&g_CurrentDb->ot[otz >> 2], prim);
            prim++;
        }
    }
    g_MagicPrimBuffer = prim;
}

// Wavy lines of light with a dark cloud that sways.
void MagicDrawShot(void) {
    MagicShotEffect* effect = CURRENT_EFFECT;
    s16 level = effect->frame >= SHOT_FRAMES - SHOT_FADE_FRAMES ? SHOT_FRAMES - effect->frame : SHOT_FADE_FRAMES;
    MATRIX* view = BattleSetBillboardMatrix(&effect->pos, 0x1800, 0);

    if (view->t[2] > 0) {
        // The author passes what the entry holds, not its address: the mode comes behind the prim added last.
        BattleAddDrawModePrim(OT_LAST_PACKET(g_CurrentDb->ot[view->t[2] >> 4]), BLEND_ADD);
        MagicDrawCloud(8, effect->phase, 800, level * 4);
    }
    BattleSetBillboardMatrix(&effect->pos, 0x1800, 0);
    g_MagicShot.frameIndex = effect->frame % g_MagicShotFrameCount;
    g_MagicShot.color.r = g_MagicShot.color.g = g_MagicShot.color.b = level * 12;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicShot, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    effect->phase += 0x100;
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (++effect->frame == SHOT_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A spinning tunnel straight in front of the camera that grows longer.
void MagicDrawTunnel(void) {
    MagicShotEffect* effect = CURRENT_EFFECT;
    MATRIX matrix;
    MATRIX facing; // unused: left over, MagicDrawDrop in bushin2_scene.c turns its model by it
    SVECTOR rotation;
#ifndef RETAIL_JP
    s32 x;
    s32 y;
#endif

#ifndef RETAIL_JP
    ReadGeomOffset(&x, &y);
    SetGeomOffset(160, 100);
#endif
    g_MagicTunnelScale.vy = effect->frame * 300 + 0x2000;
    rotation.vx = WAVE_TILT;
    rotation.vy = effect->frame << 4;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    ScaleMatrix(&matrix, &g_MagicTunnelScale);
    matrix.t[0] = 0;
    matrix.t[1] = WAVE_Y;
    matrix.t[2] = 8000;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    g_MagicTunnel.color = g_MagicTunnelLevel * 16;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicTunnel, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
#ifndef RETAIL_JP
    SetGeomOffset(x, y);
#endif
    if (!g_BattlePaused) {
        if (effect->frame < TUNNEL_FADE_FRAMES) {
            g_MagicTunnelLevel++;
        }
        if (effect->frame >= TUNNEL_FRAMES - TUNNEL_FADE_FRAMES + 1) {
            g_MagicTunnelLevel--;
        }
        if (++effect->frame == TUNNEL_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdateAttack(void) {
    MagicShotEffect* effect = CURRENT_EFFECT;
    MagicShotEffect* child;
    SVECTOR offset;
    SVECTOR rotation;
    MATRIX matrix;
    s32 flag;
    s16 angle;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame < SHOTS_END_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawShot)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        angle = rand() & 0xFFF;
        offset.vx = (rcos(angle) * 80) >> 12;
        offset.vy = (rsin(angle) * 80) >> 12;
        offset.vz = 0;
        rotation.vx = rotation.vz = 0;
        rotation.vy = ratan2(effect->velocity.vx - effect->pos.vx, effect->velocity.vz - effect->pos.vz);
        RotMatrixYXZ(&rotation, &matrix);
        matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        RotTransSV(&offset, &offset, &flag);
        child->velocity.vx = (effect->velocity.vx - effect->pos.vx) / SHOT_FLIGHT_FRAMES + offset.vx;
        child->velocity.vy = (effect->velocity.vy - effect->pos.vy) / SHOT_FLIGHT_FRAMES + offset.vy;
        child->velocity.vz = (effect->velocity.vz - effect->pos.vz) / SHOT_FLIGHT_FRAMES + offset.vz;
        child->phase = 50;
    }
    if (effect->frame > ARRIVE_FRAME && effect->frame < IMPACT_END_FRAME) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawImpact)];
                BattleGetPartPosition(i, FIRST_BONE(i), &child->pos);
                child->pos.vx += rand() % 800 - 400;
                child->pos.vy += rand() % 800 - 400;
                child->pos.vz += rand() % 800 - 400;
                child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawBattleImpact)];
                BattleGetPartPosition(i, FIRST_BONE(i), &child->pos);
                child->pos.vx += rand() % 1200 - 600;
                child->pos.vy += rand() % 1200 - 600;
                child->pos.vz += rand() % 1200 - 600;
            }
        }
    }
    if (effect->frame == ARRIVE_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawVeil)];
        child->pos.vx = 0;
        child->pos.vy = 0;
        child->pos.vz = 2000;
        child->velocity.vx = child->velocity.vy = child->velocity.vz = 0;
    }
    if (effect->frame == ARRIVE_FRAME) {
        BattleEffectRegister(MagicDrawTunnel);
    }
    if (effect->frame == HIT_FRAME) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                BattleQueueTargetImpact(i);
            }
        }
    }
    if (++effect->frame == ATTACK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicStart(s32 targets, s32 caster) {
    MagicShotEffect* effect;

    BattleEffectRegister(MagicFlipPage);
    g_MagicTargets = targets;
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattlePlaySoundAtActor(0xBA, caster, 0);
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)];
    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_ATTACK], &effect->pos);
    BattleEntityGetCenter(targets, &effect->velocity);
}
