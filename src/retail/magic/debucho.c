//! PSYQ=3.3 CC1=2.6.3
#include "debucho.h"
#include "summon_camera.h"
#include "view.h"

// The summoned fat chocobo falls from the sky: first its shadow grows on the ground, then it drops before a black
// backdrop, with a shock wave and dust, and the landing shakes the camera. It fades away before the targets are hit.

// The phases of the attack, which begins one frame late.
#define SHADOW_FRAMES 15
#define LOAD_FRAMES 15 // the model appears in the last one, high above
#define DROP_FRAMES 12
#define LANDED_FRAMES 48
#define LANDING_DELAY 3 // of these, before the shock wave
#define STAY_FRAMES 30
#define FADE_FRAMES 15
#define FALL_FRAMES 15 // the time the fall takes
#define FALL_HEIGHT 10000

// Of the shadow
#define SHADOW_GROW_FRAMES 45
#define SHADOW_STAY_FRAMES 30
#define SHADOW_FADE_FRAMES 15

// Of the shock wave
#define RING_FRAMES 15
#define RING_FADE_FRAMES 5

#define DUST_RADIUS 3500
#define DUST_FRAMES 16
#define BACKDROP_FRAMES 12
#define SHAKE_FRAMES 30
#define SHAKE_HEIGHT 500

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 size;
    s16 pad16[5];
} HOST_SLOT MagicDebuchoEffect;

extern MagicDebuchoEffect g_BattleEffectSlots[];
SpriteAnim* g_MagicDustFrames[DUST_FRAMES];

// The statement macro ends a scheduling region: written out, the arguments of CompMatrix are loaded too early.
#define INTERPOLATE(value, frame, frames, from, change)                                                                \
    do {                                                                                                               \
        value = ((frame) << 12) / (frames);                                                                            \
        value = ((value * (change)) >> 12) + (from);                                                                   \
    } while (0)

// The shadow of what is falling: it spreads and darkens, then fades after the fall. It grows by 0x6000 to nearly 0x7000
// and jumps back to 0x6000.
void MagicDrawShadow(void) {
    MagicDebuchoEffect* effect = CURRENT_EFFECT;
    s32 frame;

    frame = effect->frame;
    if (frame < SHADOW_GROW_FRAMES) {
        frame = (frame << 12) / SHADOW_GROW_FRAMES;
        g_MagicShadowMatrix.m[0][0] = g_MagicShadowMatrix.m[2][2] = ((frame * 0x6000) >> 12) + 0x1000;
        g_MagicShadow.color = 0x1000 - frame;
    } else if ((frame -= SHADOW_GROW_FRAMES) < SHADOW_STAY_FRAMES) {
        g_MagicShadowMatrix.m[0][0] = g_MagicShadowMatrix.m[2][2] = 0x6000;
        g_MagicShadow.color = 0;
    } else if ((frame -= SHADOW_STAY_FRAMES) < SHADOW_FADE_FRAMES) {
        g_MagicShadowMatrix.m[0][0] = g_MagicShadowMatrix.m[2][2] = 0x6000;
        frame = (frame << 12) / SHADOW_FADE_FRAMES;
        g_MagicShadow.color = frame;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    CompMatrix(&g_MagicView, &g_MagicShadowMatrix, g_MagicShadowView);
    SetRotMatrix(g_MagicShadowView);
    SetTransMatrix(g_MagicShadowView);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicShadow, g_CurrentDb->otShadow, 0, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// The shock wave of the landing.
void MagicDrawRing(void) {
    MagicDebuchoEffect* effect = CURRENT_EFFECT;
    s32 frame;
    s16 scale;

    frame = effect->frame;
    if (frame < RING_FRAMES - RING_FADE_FRAMES) {
        g_MagicRing.color = 0;
    } else {
        frame -= RING_FRAMES - RING_FADE_FRAMES;
        if (frame >= RING_FADE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
            return;
        }
        g_MagicRing.color = (frame << 12) / RING_FADE_FRAMES;
    }
    INTERPOLATE(frame, effect->frame, RING_FRAMES, 0x1000, 0x5000);
    scale = frame;
    g_MagicRingMatrix.m[0][0] = g_MagicRingMatrix.m[1][1] = g_MagicRingMatrix.m[2][2] = scale;
    CompMatrix(&g_MagicView, &g_MagicRingMatrix, g_MagicRingView);
    SetRotMatrix(g_MagicRingView);
    SetTransMatrix(g_MagicRingView);
    g_BattlePrim = BattleModelAddPrims(&g_MagicRing, OT_BACK, 0, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicDrawDust(void) {
    MagicDebuchoEffect* effect = CURRENT_EFFECT;

    MagicSetSpriteMatrix(&effect->pos, effect->size, 0);
    g_MagicDust.frames = g_MagicDustFrames[effect->frame];
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicDust, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        if (++effect->frame >= DUST_FRAMES) {
            effect->startFrame = EFFECT_DONE;
            return;
        }
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vx = (effect->velocity.vx * 15) >> 4;
        effect->velocity.vy = (effect->velocity.vy * 17) >> 4;
        effect->velocity.vz = (effect->velocity.vz * 15) >> 4;
    }
}

// Throws up dust in a circle.
void MagicUpdateDust(void) {
    MagicDebuchoEffect* effect = CURRENT_EFFECT;
    MagicDebuchoEffect* dust;
    s32 angle;
    s32 speed;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    for (i = 0; i < 15; i++) {
        dust = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDust)];
        angle = rand() & 0xFFF;
        speed = rand() % 200 + 100;
        dust->pos.vx = (rsin(angle) * DUST_RADIUS) >> 12;
        dust->pos.vy = 0;
        dust->pos.vz = (rcos(angle) * DUST_RADIUS) >> 12;
        dust->velocity.vx = (speed * rsin(angle)) >> 12;
        dust->velocity.vy = -(rand() % 100 + 50);
        dust->velocity.vz = (speed * rcos(angle)) >> 12;
        dust->size = rand() % 0x4000 + 0x4000;
    }
    if (++effect->frame >= 6) {
        effect->startFrame = EFFECT_DONE;
    }
}

// The landing shakes the camera, less and less.
void MagicShakeCamera(void) {
    MagicDebuchoEffect* effect = CURRENT_EFFECT;
    s32 offset;

    if (g_BattlePaused) {
        return;
    }
    if (!(effect->frame & 1)) {
        offset = effect->frame * -SHAKE_HEIGHT / SHAKE_FRAMES + SHAKE_HEIGHT;
        g_BattleCameraTarget.vy -= offset;
        g_BattleCameraPos.vy -= offset;
    }
    if (++effect->frame >= SHAKE_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicDropModel(void) {
    MagicDebuchoEffect* effect = CURRENT_EFFECT;

    if (g_BattlePaused) {
        return;
    }
    g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vy += FALL_HEIGHT / FALL_FRAMES;
    if (++effect->frame >= FALL_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

// Black over the stage and its shadows, behind everything else.
void MagicDrawBackdrop(void) {
    MagicDebuchoEffect* effect = CURRENT_EFFECT;

    AddPrim(OT_BACK, &g_MagicBackdrop[g_MagicBackdropIndex]);
    g_MagicBackdropIndex ^= 1;
    if (!g_BattlePaused) {
        if (++effect->frame >= BACKDROP_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdateDebucho(void) {
    MagicDebuchoEffect* effect = CURRENT_EFFECT;
    BattleEvent* event;
    s32 frame;
    s32 i;

    CompMatrix(&g_BattleWorldView.m, &g_MagicScene, &g_MagicView);
    if (g_BattlePaused) {
        return;
    }
    frame = effect->frame;
    if (frame > 0) {
        frame--;
        if (frame < SHADOW_FRAMES) {
            if (frame == 0) {
                BattleEffectRegister(MagicDrawShadow);
                BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x1FB, 0x1FC, 0x1FD);
            }
        } else if ((frame -= SHADOW_FRAMES) < LOAD_FRAMES) {
            if (frame == LOAD_FRAMES - 1) {
                event = BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_START);
                event->pos.vx = 0;
                event->pos.vy = -FALL_HEIGHT;
                event->pos.vz = g_MagicScene.t[2];
                event->u.rotY = g_MagicSceneRotation.vy;
            }
        } else if ((frame -= LOAD_FRAMES) < DROP_FRAMES) {
            if (frame == 0) {
                BattleEffectRegister(MagicDropModel);
                BattleEffectRegister(MagicDrawBackdrop);
            }
        } else if ((frame -= DROP_FRAMES) < LANDED_FRAMES) {
            if (frame >= LANDING_DELAY) {
                frame -= LANDING_DELAY;
                if (frame < STAY_FRAMES) {
                    if (frame == 0) {
                        BattleEffectRegister(MagicDrawRing);
                        BattleEffectRegister(MagicUpdateDust);
                        BattleEffectRegister(MagicShakeCamera);
                    }
                } else if ((frame -= STAY_FRAMES) < FADE_FRAMES) {
                    if (frame == 0) {
                        g_BattleModels[EFFECT_MODEL_SLOT].colorR = g_BattleModels[EFFECT_MODEL_SLOT].colorG =
                            g_BattleModels[EFFECT_MODEL_SLOT].colorB = 0;
                        for (i = 0; i < g_BattleModels[EFFECT_MODEL_SLOT].numBones; i++) {
                            g_BattleModels[EFFECT_MODEL_SLOT].boneFlags[i] |= MODEL_SEMI_TRANS;
                        }
                    }
                    g_BattleModels[EFFECT_MODEL_SLOT].blendAlpha = (frame << 12) / FADE_FRAMES;
                    if (frame == FADE_FRAMES - 1) {
                        BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_END);
                    }
                }
            }
        } else {
            for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                if ((g_MagicTargets >> i) & 1) {
                    BattleQueueTargetImpact(i);
                }
            }
            g_BattleStageHideFlags = 0;
            effect->startFrame = EFFECT_DONE;
        }
    }
    effect->frame++;
}

void MagicStart(s32 targets, s32 caster) {
    SVECTOR center;

    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    g_MagicTargets = targets;
    BattleEntityGetCenter(targets, &center);
    if (center.vz < g_BattleModels[caster].rootTrans.vz) {
        g_MagicSceneRotation.vy = 0x800;
    }
    g_MagicScene.t[2] = center.vz;
    RotMatrix(&g_MagicSceneRotation, &g_MagicScene);
    BattleEffectRegister(MagicUpdateDebucho);
    if (rand() & 0x100) {
        MagicSpawnCamera(g_MagicCameraNear, &g_MagicScene, caster);
    } else {
        MagicSpawnCamera(g_MagicCameraFar, &g_MagicScene, caster);
    }
    g_BattleStageHideFlags |= STAGE_HIDE_RAIN;
}
