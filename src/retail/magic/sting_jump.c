//! PSYQ=3.6 CC1=2.6.3
#include "dispatch.h"
#include "sting.h"
#include "draw_model.h"
#include "summon_camera.h"

// Ruby WEAPON is the first enemy, its two tentacles are the next ones.
#define TENTACLES (1 << (START_ENEMY + 1) | 1 << (START_ENEMY + 2))
#define HIDDEN_DEPTH 5000 // where they start below the ground

MATRIX g_MagicScene;
SVECTOR g_MagicSceneAngles;
s32 g_MagicEmergingDustRest; // of the clouds that are due, for the next frame
s32 g_MagicSinkingDustRest;
s32 g_MagicFirstDustRest;
s32 g_MagicSecondDustRest;
extern s16 g_MagicCameraScript[];

// A unit that stands in the ground: everything below the ground is pressed flat on it.
void* MagicAddGroundedActor(s32 actor, OT_TYPE* ot, s32 shift, void* prim) {
    BattleModel* model = &g_BattleModels[actor];
    ModelRenderDesc desc;
    MATRIX matrix;
    s32 i;

    for (i = 0; i < model->numBones; i++) {
        if (model->boneModels[i] != NULL) {
            BattleComputeRelativeMatrix(&g_BattleWorldView.m, &model->bones[i].m, &matrix);
            SET_MODEL_DESC(&desc, model->boneModels[i], MODEL_DEPTH_CUE, 0, BLEND_ADD, model->clutOffset);
            prim = MagicAddGroundedPrims(&desc, ot, shift, prim, &matrix, &g_BattleWorldView.m);
        }
    }
    return prim;
}

// Returns what is left for the next frame.
s32 MagicAddDust(SVECTOR* pos, s32 rate) {
    MagicStingEffect* dust;
    s32 angle;
    s32 radius;

    while (rate >= ONE_PIECE) {
        angle = rand() & 0xFFF;
        radius = rand() % 500 + 300;
        dust = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDust)];
        dust->pos.vx = pos->vx + (rsin(angle) * radius >> 12);
        dust->pos.vy = 0;
        dust->pos.vz = pos->vz + (rcos(angle) * radius >> 12);
        dust->scale = rand() % 2048 + 6144;
        rate -= ONE_PIECE;
    }
    return rate;
}

// The unit comes up out of the ground in a cloud of dust. Original bug, also in MagicDrawSinking: in the last frame
// EFFECT_DONE is already in startFrame, so the model in front of g_BattleModels is drawn.
void MagicDrawEmerging(void) {
    MagicStingEffect* effect = CURRENT_EFFECT;

    if (!g_BattlePaused) {
        if (effect->frame == 0) {
            g_BattleModels[effect->startFrame].rootTrans.vy = HIDDEN_DEPTH;
            effect->frame++;
            return;
        }
        if (effect->frame < 15) {
            g_BattleModels[effect->startFrame].rootTrans.vy -= HIDDEN_DEPTH / 15;
            if (effect->frame == 14) {
                g_BattleModels[effect->startFrame].specialFlags &= ~BATTLE_MODEL_HIDDEN;
                g_BattleModels[effect->startFrame].rootTrans.vy = 0;
            }
            g_MagicEmergingDustRest += ONE_PIECE;
            g_MagicEmergingDustRest = MagicAddDust(MODEL_POS(effect->startFrame), g_MagicEmergingDustRest);
        } else {
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
    g_BattlePrim = MagicAddGroundedActor(effect->startFrame, g_CurrentDb->ot, 12, g_BattlePrim);
}

// The unit sinks into the ground again.
void MagicDrawSinking(void) {
    MagicStingEffect* effect = CURRENT_EFFECT;

    if (!g_BattlePaused) {
        if (effect->frame == 0) {
            g_BattleModels[effect->startFrame].specialFlags |= BATTLE_MODEL_HIDDEN;
            effect->frame++;
            return;
        }
        if (effect->frame < 30) {
            g_BattleModels[effect->startFrame].rootTrans.vy += HIDDEN_DEPTH / 30;
            g_MagicSinkingDustRest += ONE_PIECE;
            g_MagicSinkingDustRest = MagicAddDust(MODEL_POS(effect->startFrame), g_MagicSinkingDustRest);
        } else {
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
    g_BattlePrim = MagicAddGroundedActor(effect->startFrame, g_CurrentDb->ot, 12, g_BattlePrim);
}

void MagicStartEmerging(s32 target, s32 caster) {
    g_BattleEffectSlots[BattleEffectRegister(MagicDrawEmerging)].startFrame = target;
}

void MagicStartSinking(s32 target, s32 caster) {
    g_BattleEffectSlots[BattleEffectRegister(MagicDrawSinking)].startFrame = target;
}

void MagicUpdateFirstDust(void) {
    MagicStingEffect* effect = CURRENT_EFFECT;
    MagicStingEffect* dust;
    s32 angle;
    s32 radius;

    if (!g_BattlePaused) {
        g_MagicFirstDustRest += 2 * ONE_PIECE;
        while (g_MagicFirstDustRest >= ONE_PIECE) {
            angle = rand() & 0xFFF;
            radius = rand() % 500 + 500;
            dust = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDust)];
            dust->pos.vx = effect->pos.vx + (rsin(angle) * radius >> 12);
            dust->pos.vy = 0;
            dust->pos.vz = effect->pos.vz + (rcos(angle) * radius >> 12);
            dust->scale = rand() % 4096 + 6144;
            g_MagicFirstDustRest -= ONE_PIECE;
        }
        effect->frame++;
        if (effect->frame >= 10) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdateSecondDust(void) {
    MagicStingEffect* effect = CURRENT_EFFECT;
    MagicStingEffect* dust;
    s32 angle;
    s32 radius;

    if (!g_BattlePaused) {
        g_MagicSecondDustRest += ONE_PIECE;
        while (g_MagicSecondDustRest >= ONE_PIECE) {
            angle = rand() & 0xFFF;
            radius = rand() % 500 + 500;
            dust = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDust)];
            dust->pos.vx = effect->pos.vx + (rsin(angle) * radius >> 12);
            dust->pos.vy = 0;
            dust->pos.vz = effect->pos.vz + (rcos(angle) * radius >> 12);
            dust->scale = rand() % 4096 + 6144;
            g_MagicSecondDustRest -= ONE_PIECE;
        }
        effect->frame++;
        if (effect->frame >= 40) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdateArrival(void) {
    MagicStingEffect* effect = CURRENT_EFFECT;
    MagicStingEffect* dust;
    s32 frame;

    CompMatrix(&g_BattleWorldView.m, &g_MagicScene, &g_MagicView);
    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame < 1) {
            if (frame == 0) {
                MagicDrawPicture();
            }
        } else if ((frame -= 1) < 10) {
            if (frame == 0) {
                MagicSpawnShake(50, 0, 10, 0);
                dust = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateFirstDust)];
                dust->pos.vx = 2500;
                dust->pos.vz = -3500;
                dust = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateFirstDust)];
                dust->pos.vx = -2500;
                dust->pos.vz = -3500;
                BattleAkaoCommand(AKAO_PLAY_SOUND, AKAO_PAN_CENTER, 0x14C);
            }
        } else if ((frame -= 10) < 28) {
            if (frame == 0) {
                BattleEffectRegister(MagicDrawRidges);
                MagicSpawnShake(20, 0, 28, 15);
            }
        } else if ((frame -= 28) < 15) {
            if (frame == 0) {
                MagicAnimationRegister(TENTACLES, 0, 0, MagicStartEmerging);
                BattleAkaoCommand(AKAO_PLAY_SOUND, AKAO_PAN_CENTER, 0x152);
            }
        } else if ((frame -= 15) >= 30) {
            effect->startFrame = EFFECT_DONE;
            g_BattleMenuLocked = 0;
            g_BattleCameraPlacement = 1;
            return;
        }
        effect->frame++;
    }
}

void MagicUpdateDeparture(void) {
    MagicStingEffect* effect = CURRENT_EFFECT;
    MagicStingEffect* dust;

    CompMatrix(&g_BattleWorldView.m, &g_MagicScene, &g_MagicView);
    if (!g_BattlePaused) {
        if (effect->frame == 0) {
            MagicSpawnShake(20, 0, 30, 10);
            dust = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSecondDust)];
            dust->pos.vx = 2500;
            dust->pos.vz = -3500;
            dust = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSecondDust)];
            dust->pos.vx = -2500;
            dust->pos.vz = -3500;
            MagicAnimationRegister(TENTACLES, 0, 0, MagicStartSinking);
            BattleAkaoCommand(AKAO_PLAY_SOUND, AKAO_PAN_CENTER, 0x278);
        }
        if (effect->frame >= 46) {
            effect->startFrame = EFFECT_DONE;
        } else {
            effect->frame++;
        }
    }
}

void MagicStart(s32 targets, s32 caster) {
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    RotMatrixYXZ(&g_MagicSceneAngles, &g_MagicScene);
    rand();
    MagicSpawnCamera(g_MagicCameraScript, &g_MagicScene, caster);
    BattleEffectRegister(MagicUpdateArrival);
    g_BattleMenuLocked = 1;
}

void MagicStartAlternate(s32 unusedTargets, s32 unusedCaster) {
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    RotMatrixYXZ(&g_MagicSceneAngles, &g_MagicScene);
    BattleEffectRegister(MagicUpdateDeparture);
}
