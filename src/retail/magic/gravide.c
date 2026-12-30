//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"

// A shot of dark orbs flies to the target. There it swells to a dark sphere that shrinks again, in arcs of lightning.
#define SHOT_FRAMES 8
#define ORBS_PER_FRAME 3
#define SPHERE_FRAMES 36
#define SPHERE_BRAKE 40 // stops the growth after half of the frames

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 scale;
    s16 growth; // of the scale in a frame
    s16 target;
    s16 pad1A[3];
} HOST_SLOT MagicGravityEffect;

extern MagicGravityEffect g_BattleEffectSlots[];
extern SpriteRenderDesc g_MagicOrb;
extern SpriteRenderDesc g_MagicSphere;
extern SpriteRenderDesc g_MagicLightning;

void MagicDrawOrb(void) {
    MagicGravityEffect* effect = CURRENT_EFFECT;
    s32 depth;

    g_MagicOrb.frameIndex = effect->frame;
    depth = BattleSetBillboardMatrix(&effect->pos, 0x800, 0)->t[2];
    if (depth > 0) {
        // Takes the content of the bucket for its address, a mistake of the original.
        BattleAddDrawModePrim(OT_LAST_PACKET(g_CurrentDb->ot[depth >> 4]), BLEND_ADD);
        g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicOrb, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    }
    if (!g_BattlePaused) {
        effect->frame += 3;
        if (effect->frame >= 5) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawSphere(void) {
    MagicGravityEffect* effect = CURRENT_EFFECT;
    s32 depth = BattleSetBillboardMatrix(&effect->pos, effect->scale, -(effect->scale >> 4))->t[2];

    if (depth > 0) {
        // The same mistake as in MagicDrawOrb.
        BattleAddDrawModePrim(OT_LAST_PACKET(g_CurrentDb->ot[depth >> 4]), BLEND_ADD);
        g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSphere, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    }
    if (!g_BattlePaused) {
        effect->scale += effect->growth;
        effect->growth -= SPHERE_BRAKE;
        if (++effect->frame >= SPHERE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawLightning(void) {
    MagicGravityEffect* effect = CURRENT_EFFECT;

    g_MagicLightning.frameIndex = effect->frame % 12;
    BattleSetBillboardMatrix(&effect->pos, 0x1000, -200);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicLightning, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame >= SPHERE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Leaves ORBS_PER_FRAME orbs on its way every frame.
void MagicUpdateShot(void) {
    MagicGravityEffect* effect = CURRENT_EFFECT;
    MagicGravityEffect* orb;

    if (g_BattlePaused) {
        return;
    }
    orb = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawOrb)];
    orb->pos = effect->pos;
    orb->frame = 2;
    effect->pos.vx += effect->velocity.vx;
    effect->pos.vy += effect->velocity.vy;
    effect->pos.vz += effect->velocity.vz;
    orb = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawOrb)];
    orb->pos = effect->pos;
    orb->frame = 1;
    effect->pos.vx += effect->velocity.vx;
    effect->pos.vy += effect->velocity.vy;
    effect->pos.vz += effect->velocity.vz;
    orb = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawOrb)];
    orb->pos = effect->pos;
    effect->pos.vx += effect->velocity.vx;
    effect->pos.vy += effect->velocity.vy;
    effect->pos.vz += effect->velocity.vz;
    if (++effect->frame >= SHOT_FRAMES) {
        orb = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawLightning)];
        orb->pos = effect->pos;
        orb = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSphere)];
        orb->pos = effect->pos;
        orb->scale = 0x200;
        orb->growth = 720;
        BattleQueueTargetImpact(effect->target);
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(MODEL_POS(effect->target)), SFX_GRAVIDE_2);
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicAttachTarget(s32 target, s32 caster) {
    MagicGravityEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateShot)];

    BattleGetPartPosition(caster, FIRST_BONE(caster), &effect->pos);
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->velocity);
    effect->target = target;
    effect->velocity.vx = (effect->velocity.vx - effect->pos.vx) / (SHOT_FRAMES * ORBS_PER_FRAME);
    effect->velocity.vy = (effect->velocity.vy - effect->pos.vy) / (SHOT_FRAMES * ORBS_PER_FRAME);
    effect->velocity.vz = (effect->velocity.vz - effect->pos.vz) / (SHOT_FRAMES * ORBS_PER_FRAME);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(MODEL_POS(caster)), SFX_GRAVIDE);
}
