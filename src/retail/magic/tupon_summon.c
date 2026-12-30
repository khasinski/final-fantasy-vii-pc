//! PSYQ=3.3 CC1=2.6.3
#include "tupon.h"

#define SUMMON g_BattleModels[EFFECT_MODEL_SLOT]
#define OT_LENGTH 0x1000

extern TuponEffect g_BattleEffectSlots[];

// Brings the summon down to its place, black and faded out, and fades it in over 10 frames.
void MagicShowSummon(void) {
    TuponEffect* effect = CURRENT_EFFECT;
    s32 frame;
    s32 i;

    if (!g_BattlePaused) {
        if (effect->frame == 0) {
            effect->frame++;
            return;
        }
        frame = effect->frame;
        if (frame == 1) {
            SUMMON.rootTrans.vy = -3000;
            SUMMON.blendAlpha = 0x1000;
            SUMMON.colorR = SUMMON.colorG = SUMMON.colorB = 0;
            SUMMON.scale = 0xC00;
            for (i = 0; i < SUMMON.numBones; i++) {
                SUMMON.boneFlags[i] |= MODEL_SEMI_TRANS;
            }
        }
        if (frame >= 5) {
            SUMMON.blendAlpha = 0x1000 - ((frame - 5) << 12) / 10;
        }
        effect->frame++;
        if (effect->frame >= 15) {
            for (i = 0; i < SUMMON.numBones; i++) {
                SUMMON.boneFlags[i] &= ~MODEL_SEMI_TRANS;
            }
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Draws the summon over the scene, through an ordering table of its own.
void MagicDrawSummonInFront(void) {
    OT_TYPE* ot = g_MagicBoneOts[g_MagicBoneOtFlip];
    BattleModel* model = &SUMMON;
    BattleModelSub* bone;
    s32 i;

    ClearOTagR(ot, OT_LENGTH);
    for (i = 0; i < model->numBones; i++) {
        bone = &model->bones[i];
        RotMatrixYXZ(&bone->rot, g_MagicBoneWork);
        g_MagicBoneWork->t[0] = model->bones[i].trans.vx;
        g_MagicBoneWork->t[1] = model->bones[i].trans.vy;
        g_MagicBoneWork->t[2] = model->bones[i].trans.vz;
        CompMatrix(model->bones[i].parentMatrix, g_MagicBoneWork, &bone->m);
        SetRotMatrix(&bone->m);
        SetTransMatrix(&bone->m);
        g_MagicBoneDesc.model = model->boneModels[i];
        if (g_MagicBoneDesc.model != NULL) {
            g_BattlePrim = BattleModelAddPrims(&g_MagicBoneDesc, (OT_TYPE*)ot, 12, g_BattlePrim);
        }
    }
    AddPrims(&g_CurrentDb->otFront[1], &ot[OT_LENGTH - 1], ot);
    g_MagicBoneOtFlip ^= 1;
}

// The summon crosses the view from the side, always at the same distance: it stops in the middle for ten frames and
// flies on. Nothing in the effect starts it.
void MagicFlySummonPast(void) {
    TuponEffect* effect = CURRENT_EFFECT;
    BattleModel* model = &SUMMON;
    s32 frame;
    s32 progress;
    s32 i;

    if (effect->frame == 0) {
        RotMatrixYXZ(&g_MagicPassAngles, &model->rootMatrix);
    }
    frame = effect->frame;
    if (frame < 10) {
        progress = (frame << 12) / 10;
        // TuponEaseOut, and below TuponEaseIn, but the inline functions give other code
        for (i = 0; i < 1; i++) {
            progress /= 4;
            progress = rsin(progress);
        }
        model->rootMatrix.t[0] =
            g_MagicPassStart.vx + (((g_MagicPassMiddle.vx - g_MagicPassStart.vx) * progress) >> 12);
        model->rootMatrix.t[1] =
            g_MagicPassStart.vy + (((g_MagicPassMiddle.vy - g_MagicPassStart.vy) * progress) >> 12);
        model->rootMatrix.t[2] =
            g_MagicPassStart.vz + (((g_MagicPassMiddle.vz - g_MagicPassStart.vz) * progress) >> 12);
    } else {
        frame -= 10;
        if (frame >= 10) {
            frame -= 10;
            if (frame < 10) {
                progress = (frame << 12) / 10;
                progress = 0x1000 - progress;
                for (i = 0; i < 1; i++) {
                    progress /= 4;
                    progress = rsin(progress);
                }
                progress = 0x1000 - progress;
                model->rootMatrix.t[0] =
                    g_MagicPassMiddle.vx + (((g_MagicPassEnd.vx - g_MagicPassMiddle.vx) * progress) >> 12);
                model->rootMatrix.t[1] =
                    g_MagicPassMiddle.vy + (((g_MagicPassEnd.vy - g_MagicPassMiddle.vy) * progress) >> 12);
                model->rootMatrix.t[2] =
                    g_MagicPassMiddle.vz + (((g_MagicPassEnd.vz - g_MagicPassMiddle.vz) * progress) >> 12);
            } else {
                effect->startFrame = EFFECT_DONE;
                return;
            }
        }
    }
    MagicDrawSummonInFront();
    if (!g_BattlePaused) {
        effect->frame++;
        g_MagicPassAnimPos =
            BattleModelReadAnimStream(model->bones, g_MagicPassAnimPos, model->numBones, g_MagicPassAnim);
    }
}

// Fades the sky to black and then hides the background of the stage.
void MagicBlackenSky(void) {
    TuponEffect* effect = CURRENT_EFFECT;
    s32 progress;

    if (effect->frame < 20) {
        progress = (effect->frame << 12) / 20;
        SetFarColor(255, 255, 255);
        DpqColor(&g_MagicSkyColor, progress, (CVECTOR*)&g_MagicSkyTiles[g_MagicSkyFlip].r0);
        BattleAddDrawModePrim((OT_TYPE*)g_CurrentDb->otBackground, BLEND_ADD);
        AddPrim(g_CurrentDb->otBackground, &g_MagicSkyTiles[g_MagicSkyFlip]);
        BattleAddDrawModePrim((OT_TYPE*)g_CurrentDb->otBackground, BLEND_SUBTRACT);
        g_MagicSkyFlip ^= 1;
    } else {
        effect->startFrame = EFFECT_DONE;
        g_BattleStageHideFlags |= STAGE_HIDE_BACKGROUND;
        return;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}
