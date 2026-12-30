//! PSYQ=3.3 CC1=2.6.3
#include "nanntoka.h"
#include "draw_model.h"

// Of the scene
#define HIDE_BATTLE_FRAME 23
#define QUESTION_FRAME 90
#define HIT_FRAME 250
#define SCENE_FRAMES 255

#define QUESTION_FRAMES 135
#define ROCK_FRAMES 65
#define STARFIELD_FRAMES 201
#define WIPE_GROW_FRAMES 20
#define WIPE_SHRINK_FRAME 30
#define WIPE_FRAMES 50

extern s32 g_MagicQuestionModel[];
extern s32* g_MagicRockModels[];
extern s32 g_MagicStarfieldModel[];
extern s32 g_MagicWipeFanModel[];

void MagicDrawQuestion(void) {
    SVECTOR angles;
    MATRIX matrix;
    VECTOR scale;
    MagicQuestionEffect* effect = &CURRENT_EFFECT->question;

    angles.vx = 0x400;
    angles.vy = effect->angle;
    angles.vz = 0;
    RotMatrixYXZ(&angles, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    scale.vx = scale.vy = scale.vz = effect->scale;
    ScaleMatrix(&matrix, &scale);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicQuestionModel, MODEL_DEPTH_CUE, 0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= QUESTION_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->pos.vx < 0) {
            effect->pos.vx += 2;
        }
        effect->pos.vy -= 3;
        effect->pos.vz += 80;
        if (effect->frame < 60) {
            effect->angle += effect->turn;
        }
        effect->frame++;
    }
}

void MagicDrawRock(void) {
    SVECTOR angles;
    MATRIX matrix;
    VECTOR scale;
    MagicRockEffect* effect = &CURRENT_EFFECT->rock;

    angles.vx = effect->pitch;
    angles.vy = effect->yaw;
    angles.vz = 0;
    RotMatrix(&angles, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    scale.vx = scale.vy = scale.vz = effect->scale;
    ScaleMatrix(&matrix, &scale);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicRockModels[effect->model], 0, 0x80, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= ROCK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->pitch += effect->pitchTurn;
        effect->yaw += effect->yawTurn;
        effect->frame++;
    }
}

void MagicDrawStarfield(void) {
    SVECTOR angles;
    MATRIX matrix;
    VECTOR scale;
    MagicStarfieldEffect* effect = &CURRENT_EFFECT->starfield;

    angles.vx = 0;
    angles.vy = effect->yaw;
    angles.vz = effect->roll;
    RotMatrix(&angles, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    scale.vx = scale.vy = scale.vz = effect->scale;
    ScaleMatrix(&matrix, &scale);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicStarfieldModel, MODEL_SEMI_TRANS, 0x30, BLEND_ADD, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= STARFIELD_FRAMES) {
        effect->startFrame = EFFECT_DONE;
        if (g_MagicBreakPending != 0) {
            BattleEffectRegister(MagicDrawBreak);
            g_MagicBreakPending = 0;
            MagicCopyScreen(6);
        }
    }
    if (!g_BattlePaused) {
        effect->roll += effect->rollTurn;
        effect->yaw += effect->yawTurn;
        effect->frame++;
    }
}

void MagicDrawWipeFan(void) {
    SVECTOR angles;
    MATRIX matrix;
    VECTOR scale;
    MagicWipeFanEffect* effect = &CURRENT_EFFECT->wipe;

    angles.vx = 0;
    angles.vy = 0;
    angles.vz = 0;
    RotMatrix(&angles, &matrix);
    matrix.t[0] = -170;
    matrix.t[1] = -130;
    matrix.t[2] = 0x200;
    scale.vx = scale.vy = scale.vz = effect->scale;
    ScaleMatrix(&matrix, &scale);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicWipeFanModel, MODEL_DEPTH_CUE | MODEL_SEMI_TRANS, 0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= WIPE_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame < WIPE_GROW_FRAMES) {
            effect->scale += effect->growth;
        }
        if (effect->frame == WIPE_SHRINK_FRAME) {
            effect->growth = effect->scale / WIPE_GROW_FRAMES;
        }
        if (effect->frame > WIPE_SHRINK_FRAME) {
            effect->scale -= effect->growth;
        }
        effect->frame++;
    }
}

// The course of the attack: the wipe fan, then space with its starfields, rocks and the question mark, and back to the
// battle.
void MagicUpdateScene(void) {
    MagicSceneEffect* effect = &CURRENT_EFFECT->scene;
    MagicPart* part;
    s32 i;

    if (!g_BattlePaused) {
        switch (effect->step) {
        case SCENE_WIPE:
            part = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawWipeFan)];
            part->wipe.scale = 0;
            part->wipe.growth = 163;
            effect->step++;
            break;
        case SCENE_LEAVE_BATTLE:
            if (effect->frame == HIDE_BATTLE_FRAME) {
                g_BattleStageHideFlags |= STAGE_HIDE_SCENE;
                for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                    g_BattleModels[i].specialFlags |= BATTLE_MODEL_INACTIVE;
                }
            }
            if (effect->frame == HIDE_BATTLE_FRAME + 1) {
                part = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawStarfield)];
                part->starfield.pos.vx = 0;
                part->starfield.pos.vy = -1140;
                part->starfield.pos.vz = 19400;
                part->starfield.roll = 0x100;
                part->starfield.rollTurn = 4;
                part->starfield.yaw = 0;
                part->starfield.yawTurn = 6;
                part->starfield.scale = 0xE66;
                part = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawStarfield)];
                part->starfield.pos.vx = 0;
                part->starfield.pos.vy = -1120;
                part->starfield.pos.vz = 19100;
                part->starfield.roll = 0;
                part->starfield.rollTurn = 3;
                part->starfield.yaw = 0;
                part->starfield.yawTurn = 4;
                part->starfield.scale = 0xD99;
                effect->step++;
            }
            break;
        case SCENE_ROCKS:
            if (effect->frame == 34) {
                part = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRock)];
                part->rock.pos.vx = -1300;
                part->rock.pos.vy = 100;
                part->rock.pos.vz = 2000;
                part->rock.velocity.vx = 63;
                part->rock.velocity.vy = -11;
                part->rock.velocity.vz = -34;
                part->rock.pitch = 0;
                part->rock.pitchTurn = 32;
                part->rock.yaw = 0;
                part->rock.yawTurn = 24;
                part->rock.scale = 0x200;
                part->rock.model = 0;
            }
            if (effect->frame == 35) {
                part = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRock)];
                part->rock.pos.vx = -1300;
                part->rock.pos.vy = -100;
                part->rock.pos.vz = 2200;
                part->rock.velocity.vx = 52;
                part->rock.velocity.vy = 3;
                part->rock.velocity.vz = -64;
                part->rock.pitch = 0;
                part->rock.pitchTurn = 20;
                part->rock.yaw = 0;
                part->rock.yawTurn = 38;
                part->rock.scale = 500;
                part->rock.model = 1;
            }
            if (effect->frame == 37) {
                part = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRock)];
                part->rock.pos.vx = 1300;
                part->rock.pos.vy = 80;
                part->rock.pos.vz = 1800;
                part->rock.velocity.vx = -39;
                part->rock.velocity.vy = -4;
                part->rock.velocity.vz = -22;
                part->rock.pitch = 0;
                part->rock.pitchTurn = 28;
                part->rock.yaw = 0;
                part->rock.yawTurn = 36;
                part->rock.scale = 409;
                part->rock.model = 2;
                effect->step++;
            }
            break;
        case SCENE_QUESTION:
            if (effect->frame == QUESTION_FRAME) {
                part = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawQuestion)];
                part->question.pos.vx = -200;
                part->question.pos.vy = -40;
                part->question.pos.vz = 0x200;
                part->question.angle = -0x400;
                part->question.turn = 17;
                part->question.scale = 0xB60;
                effect->step++;
            }
            break;
        case SCENE_RETURN:
            if (effect->frame == RETURN_FRAME) {
                g_BattleStageHideFlags &= ~STAGE_HIDE_SCENE;
                for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                    g_BattleModels[i].specialFlags &= ~BATTLE_MODEL_INACTIVE;
                }
                effect->step++;
            }
            break;
        case SCENE_END:
            break;
        }
        if (effect->frame == HIT_FRAME) {
            for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                if ((1 << i) & g_MagicHitTargets) {
                    BattleQueueTargetImpact(i);
                }
            }
        }
        if (effect->frame >= SCENE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
}
