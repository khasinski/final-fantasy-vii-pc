//! PSYQ=3.3 CC1=2.6.3
#include "odin2.h"
#include "move_prim.h"
#include "summon_camera.h"

MagicMovePrim g_MagicPaletteMove;
extern RECT g_MagicPalettesFrom; // the palettes of the stage
extern RECT g_MagicPalettesTo;   // their copies, the inverted ones below the others
extern u32 g_MagicTim[];
extern s16 g_MagicCameraScriptB[];
extern s16 g_MagicCameraScriptA[];

// The palettes of the stage, grey and inverted.
void MagicInvertPalettes(void) {
    s32 i;
    u16 mask;
    u16 r;
    u16 g;
    u16 b;
    s32 level;
    u16 grey;

    for (i = 0; i < PALETTE_PIXELS; i++) {
        mask = g_MagicPalettes[i] & 0x8000;
        r = g_MagicPalettes[i] & 0x1F;
        g = (g_MagicPalettes[i] >> 5) & 0x1F;
        b = (g_MagicPalettes[i] >> 10) & 0x1F;
        grey = level = (r * 3 + g * 4 + b + 4) / 8;
        if (grey != 0) {
            grey = 0x1F - level;
        } else if (mask) {
            grey = 0x1F;
        }
        g_MagicPalettes[i] = grey | (mask | (grey << 10) | (grey << 5));
    }
}

// For six frames the stage is bright and has its inverted palettes, then it is half dark and has its own again. The
// places are those of g_MagicPalettesFrom and g_MagicPalettesTo.
void MagicDrawFlash(void) {
    MagicOdinEffect* effect = CURRENT_EFFECT;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        g_BattleStageTint.color.r = 0x80;
        g_BattleStageTint.color.g = 0x80;
        g_BattleStageTint.color.b = 0x80;
        g_BattleStageTint.level = 0x1000;
        SET_MOVE_PRIM(&g_MagicPaletteMove);
        g_MagicPaletteMove.to.x = 0x140;
        g_MagicPaletteMove.to.y = 0x1F8;
        g_MagicPaletteMove.to.w = 0x100;
        g_MagicPaletteMove.to.h = 8;
        g_MagicPaletteMove.fromX = 0x300;
        g_MagicPaletteMove.fromY = 8;
        AddPrim(&g_CurrentDb->otFront[1], &g_MagicPaletteMove);
    } else if (effect->frame == 6) {
        g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
        g_BattleStageTint.level = 0x800;
        SET_MOVE_PRIM(&g_MagicPaletteMove);
        g_MagicPaletteMove.to.x = 0x140;
        g_MagicPaletteMove.to.y = 0x1F8;
        g_MagicPaletteMove.to.w = 0x100;
        g_MagicPaletteMove.to.h = 8;
        g_MagicPaletteMove.fromX = 0x300;
        g_MagicPaletteMove.fromY = 0;
        AddPrim(&g_CurrentDb->otFront[1], &g_MagicPaletteMove);
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

#define DARKEN_LENGTH 10

// The stage, the sounds and the cuts. From the wait on, the phases are as long as those of MagicUpdateRide.
void MagicUpdateAttack(void) {
    MagicOdinEffect* effect = CURRENT_EFFECT;
    MagicOdinEffect* child;
    s32 frame;

    CompMatrix(&g_BattleWorldView.m, &g_MagicStageMatrix, &g_MagicView);
    if (g_BattlePaused) {
        return;
    }
    frame = effect->frame;
    if (frame < DARKEN_LENGTH) {
        if (frame == 0) {
            g_BattleStageTint.color.r = 0;
            g_BattleStageTint.color.g = 0;
            g_BattleStageTint.color.b = 0;
            BattleStartStageFade(0x1000, DARKEN_LENGTH);
            BattleEnqueueStoreImage(&g_MagicPalettesFrom, (u32*)g_MagicPalettes);
        }
        if (frame == DARKEN_LENGTH - 1) {
            g_BattleStageHideFlags |= STAGE_HIDE_SCENE | STAGE_HIDE_RAIN;
        }
    } else if ((frame -= DARKEN_LENGTH) < 50) {
        if (frame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawClouds)];
            child->pos.vx = 0;
            child->pos.vy = 0;
            child->pos.vz = -5000;
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawMoon)];
            child->pos.vx = 0;
            child->pos.vy = 0;
            child->pos.vz = -5000;
            BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x239, 0x23A, 0x23B);
        }
    } else if ((frame -= 50) < 25) {
        // wait
    } else if ((frame -= 25) < 40) {
        if (frame == 0) {
            BattleEffectRegister(MagicDrawHorizon);
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFog)];
            child->pos.vx = 0;
            child->pos.vy = -70;
            child->pos.vz = -904;
        }
    } else if ((frame -= 40) < 20) {
        // wait
    } else if ((frame -= 20) < WAIT_LENGTH) {
        if (frame == 0) {
            BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x23C, 0x23D, 0x23E);
        }
    } else if ((frame -= WAIT_LENGTH) < RISE_LENGTH) {
        if (frame == 0) {
            g_BattleStageHideFlags &= ~(STAGE_HIDE_SCENE | STAGE_HIDE_RAIN);
            BattleStartStageFade(0, RISE_LENGTH);
            BattleEnqueueLoadImage(&g_MagicPalettesTo, (u32*)g_MagicPalettes);
        }
        if (frame == 5) {
            MagicInvertPalettes();
            g_MagicPalettesTo.y += g_MagicPalettesTo.h;
            BattleEnqueueLoadImage(&g_MagicPalettesTo, (u32*)g_MagicPalettes);
        }
    } else if ((frame -= RISE_LENGTH) < RUN_LENGTH) {
        if (frame == 18) {
            BattleEffectRegister(MagicDrawFlash);
            MagicToggleTargets();
        }
        if (frame == RUN_LENGTH - 1) {
            MagicToggleTargets();
        }
        if (frame == 10) {
            BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x247, 0x248, 0x249);
        }
    } else if ((frame -= RUN_LENGTH) < STROKE_LENGTH) {
        if (frame == 8) {
            BattleEffectRegister(MagicDrawFlash);
            MagicToggleTargets();
        }
        if (frame == STROKE_LENGTH - 1) {
            MagicToggleTargets();
        }
        if (frame == 0) {
            BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x247, 0x248, 0x249);
        }
    } else if ((frame -= STROKE_LENGTH) < STROKE_LENGTH) {
        if (frame == 8) {
            BattleEffectRegister(MagicDrawFlash);
            MagicToggleTargets();
        }
        if (frame == STROKE_LENGTH - 1) {
            g_BattleStageTint.color.r = 0;
            g_BattleStageTint.color.g = 0;
            g_BattleStageTint.color.b = 0;
            g_BattleStageTint.level = 0x800;
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicCutTargets)];
            child->startFrame = 0;
            MagicToggleTargets();
        }
        if (frame == 0) {
            BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x247, 0x248, 0x249);
        }
    } else if ((frame -= STROKE_LENGTH) < 0) {
        // never: every shorter time belongs to an act above
    } else if (frame < g_MagicCutLength) {
        if (frame == g_MagicCutLength - 1) {
            g_BattleStageTint.level = 0;
        }
    } else if ((frame -= g_MagicCutLength) < LEAVE_LENGTH) {
        if (frame == 0) {
            BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x24A, 0x24B, 0x24C);
        }
    } else {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicStart(s32 targets, s32 caster) {
    SVECTOR center;

    BattleSetLoadTimToVram(g_MagicTim, 0, 0, 0);
    g_MagicCutLength = BattleCountSetBits(targets) * CUT_FRAMES;
    g_MagicCameraVars[0] = g_MagicCutLength;
    g_MagicTargets = targets;
    BattleEntityGetCenter(targets, &center);
    if (center.vz > g_BattleModels[caster].rootTrans.vz) {
        g_MagicStageMatrix.t[2] = center.vz - 5000;
    } else {
        g_MagicStageRotation.vy = 0x800;
        g_MagicStageMatrix.t[2] = center.vz + 5000;
    }
    RotMatrixYXZ(&g_MagicStageRotation, &g_MagicStageMatrix);
    g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)].startFrame = 0;
    BattleEffectRegister(MagicUpdateRide);
    if (rand() & 0x100) {
        MagicSpawnCamera(g_MagicCameraScriptA, &g_MagicStageMatrix, caster);
    } else {
        MagicSpawnCamera(g_MagicCameraScriptB, &g_MagicStageMatrix, caster);
    }
}
