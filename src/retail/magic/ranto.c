//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "ranto.h"

// Big Brawl: Cid hits eight times, each time from another place.
#define ROUND_COUNT 8

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 pad14[5];
    s16 caster;
} HOST_SLOT MagicDashEffect;

extern MagicDashEffect g_BattleEffectSlots[];
SpriteRenderDesc g_MagicDust;
s16 g_MagicRound;
extern s16 g_MagicRoundFrames[ROUND_COUNT];
s16 g_MagicTargets;    // never read
SVECTOR g_MagicCenter; // of the targets

void MagicDrawDust(void) {
    MagicDashEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x4000, 0);
    g_MagicDust.frameIndex = effect->frame;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicDust, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (++effect->frame == g_MagicDustFrames.frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The caster is put beside a target, anywhere around it, for every hit. Meanwhile dust flies up from its place and from
// all around the center.
void MagicUpdateDash(void) {
    MagicDashEffect* effect = CURRENT_EFFECT;
    MagicDashEffect* dust;
    BattleEvent* event;
    SVECTOR pos;
    SVECTOR beside;
    SVECTOR* targetPos;
    s16 angle;
    s16 distance;
    s16 target;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (g_MagicRound < ROUND_COUNT && effect->frame == g_MagicRoundFrames[g_MagicRound]) {
        target = g_BattleTargetSlots[g_MagicRound];
        targetPos = MODEL_POS(target);
        pos.vx = targetPos->vx;
        pos.vy = targetPos->vy;
        pos.vz = targetPos->vz;
        angle = rand() % 4096;
        distance = g_BattleModels[target].collisionRadius + 1500;
        beside.vx = pos.vx += (rsin(angle) * distance) >> 12;
        beside.vy = 0;
        beside.vz = pos.vz += (rcos(angle) * distance) >> 12;
        MODEL_POS(effect->caster)->vx = beside.vx;
        MODEL_POS(effect->caster)->vy = beside.vy;
        MODEL_POS(effect->caster)->vz = beside.vz;
        MODEL_ROTATION(effect->caster)->vx = 0;
        MODEL_ROTATION(effect->caster)->vy = angle;
        MODEL_ROTATION(effect->caster)->vz = 0;
        event = BattleEventQueuePush(BATTLE_EVENT_TARGET_SEQUENCE);
        event->target = target;
        event->u.hit = g_MagicRound;
        BattlePlaySoundAtActor(SFX_SPEAR_CRIT, target, 0);
        g_MagicRound++;
    }
    if (effect->frame >= 31 && effect->frame < 71) {
        for (i = 0; i < 2; i++) {
            dust = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDust)];
            dust->pos.vx = MODEL_POS(effect->caster)->vx;
            dust->pos.vy = MODEL_POS(effect->caster)->vy;
            dust->pos.vz = MODEL_POS(effect->caster)->vz;
            angle = rand() % 4096;
            dust->velocity.vx = (rsin(angle) * 200) >> 12;
            dust->velocity.vy = -rand() % 100;
            dust->velocity.vz = (rcos(angle) * 200) >> 12;
        }
        for (i = 0; i < 2; i++) {
            dust = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDust)];
            angle = rand() % 4096;
            distance = rand() % 4000;
            dust->pos.vx = g_MagicCenter.vx + ((rsin(angle) * distance) >> 12);
            dust->pos.vy = 0;
            dust->pos.vz = g_MagicCenter.vz + ((rcos(angle) * distance) >> 12);
            angle = rand() % 4096;
            dust->velocity.vx = (rsin(angle) * 100) >> 12;
            dust->velocity.vy = -rand() % 100;
            dust->velocity.vz = (rcos(angle) * 100) >> 12;
        }
    }
    if (++effect->frame == 80) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicStart(s32 targets, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    g_MagicTargets = targets;
    BattleEntityGetCenter(targets, &g_MagicCenter);
    g_BattleEffectSlots[BattleEffectRegister(MagicUpdateDash)].caster = caster;
}
