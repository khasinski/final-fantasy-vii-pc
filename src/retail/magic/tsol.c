//! PSYQ=3.3 CC1=2.6.3
#include "tsol.h"
#include "attack_target.h"

#define SPARK_COUNT 6 // one for each soldier
#define MARCH_START 26
#define MARCH_FRAMES 13
#define SHOT_FRAME 58

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos; // pad: the way the soldiers face
    s16 speedX;
    s16 pad0E;
    s16 speedZ;
    s16 pad12[7];
} HOST_SLOT MagicSoldiersEffect;

extern MagicSoldiersEffect g_BattleEffectSlots[];
extern s32 g_MagicSparkStates[SPARK_COUNT]; // 0: over, 1: not begun, else the column of the texture and the frame
extern s32 g_MagicSparkOffsets[SPARK_COUNT];

// A spark at the gun of each soldier: it begins by chance, in frame 3 at the latest, and shows one picture for two
// frames. One that begins in frame 3 is cut off after the first.
void MagicDrawSparks(void) {
    MagicSoldiersEffect* effect = CURRENT_EFFECT;
    MATRIX matrix;
    s32 chance;
    s32 i;

    CompMatrix(&g_BattleWorldView.m, &g_MagicMatrix, &g_MagicView);
    for (i = 0; i < SPARK_COUNT; i++) {
        if (g_MagicSparkStates[i] == 0) {
            continue;
        }
        if (g_MagicSparkStates[i] == 1) {
            chance = rand() % 2;
            if (chance || effect->frame >= 3) {
                g_MagicSparkStates[i] = (rand() % 6 + 1) << 5;
            }
            continue;
        }
        g_MagicSpark.u = g_MagicSparkStates[i] & 0xF0;
        g_MagicSparkMatrix.t[0] = g_MagicSparkOffsets[i];
        g_MagicSparkMatrix.t[1] = -50;
        g_MagicSparkMatrix.t[2] = -110;
        CompMatrix(&g_MagicView, &g_MagicSparkMatrix, &matrix);
        SetRotMatrix(&g_MagicSparkMatrix);
        SetTransMatrix(&matrix);
        g_MagicPrimBuffer = BattleEffectSpriteAdd(&g_MagicSpark, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
        if (!g_BattlePaused) {
            g_MagicSparkStates[i]++;
        }
        if ((g_MagicSparkStates[i] & 0xF) >= 2) {
            g_MagicSparkStates[i] = 0;
        }
    }
    if (effect->frame >= 4) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// The six toy soldiers, one model, march three steps towards the targets and shoot.
void MagicUpdateSoldiers(void) {
    MagicSoldiersEffect* effect;
    BattleEvent* event;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame == 4) {
        event = BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_START);
        event->pos = effect->pos;
        event->u.rotY = effect->pos.pad;
    }
    if (effect->frame >= MARCH_START && effect->frame < MARCH_START + MARCH_FRAMES) {
        g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vx += effect->speedX;
        g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vz += effect->speedZ;
        g_MagicMatrix.t[0] = g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vx;
        g_MagicMatrix.t[1] = 0;
        g_MagicMatrix.t[2] = g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vz;
    }
    if (effect->frame == 28 || effect->frame == 33 || effect->frame == 38) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(MODEL_POS(EFFECT_MODEL_SLOT)), 0xCC);
    }
    if (effect->frame == SHOT_FRAME) {
        BattleEffectRegister(MagicDrawSparks);
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(MODEL_POS(EFFECT_MODEL_SLOT)), 0x1C6);
    }
    if (effect->frame == 70) {
        BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_END);
    }
    if (effect->frame == SHOT_FRAME + 2) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((1 << i) & g_MagicTargets) {
                BattleQueueTargetImpact(i);
                BattleSpawnKeyframeEffectOnUnit(i, (rand() % 2) * KEYFRAME_MIRROR | 0x29);
            }
        }
    }
    if (effect->frame >= 75) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

// Puts the soldiers in front of the caster, facing the targets.
void MagicBeginAnimation(void) {
    MagicSoldiersEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    VECTOR scale;
    s32 angle;
    s32 yaw;

    effect->startFrame = EFFECT_DONE;
    BattleGetPartPosition(g_MagicCaster, FIRST_BONE(g_MagicCaster), &g_MagicCasterPos);
    BattleEntityGetCenter(g_MagicTargets, &g_MagicTargetPos);
    angle = ratan2(g_MagicCasterPos.vx - g_MagicTargetPos.vx, g_MagicCasterPos.vz - g_MagicTargetPos.vz);
    angle = 0x800 - angle;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSoldiers)];
    effect->pos = g_MagicCasterPos;
    effect->pos.vx -= (rsin(angle) * 330) >> 12;
    effect->pos.vy = 0;
    effect->pos.vz += (rcos(angle) * 330) >> 12;
    yaw = 0x800 - angle;
    effect->pos.pad = yaw;
    effect->speedX = -((rsin(angle) * 45) >> 12);
    effect->speedZ = (rcos(angle) * 45) >> 12;
    rotation.vx = 0;
    rotation.vy = yaw;
    rotation.vz = 0;
    RotMatrix(&rotation, &g_MagicMatrix);
    scale.vx = scale.vy = scale.vz = 0x4000;
    ScaleMatrix(&g_MagicMatrix, &scale);
}

void MagicStart(s32 targets, s32 caster) {
    START_PAGE_TASK();
    BattleEffectRegister(MagicBeginAnimation);
    g_MagicTargets = targets;
    g_MagicCaster = caster;
}
