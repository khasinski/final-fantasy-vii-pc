//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "draw_model.h"
#include "attack_target.h"
#include "geometry.h"

// Cait Sith throws up to six dice. They bounce off the ground and off each other until each shows the number that the
// engine has rolled for it.
#define DICE_COUNT 6
#define NO_DIE 0xF
#define DIE_HEIGHT 100 // of its center over the ground
#define DIE_WIDTH 150  // closer than this two dice hit each other
#define DIE_FRAMES 50
#define DIE_FADE_FRAME 42
#define THROW_FRAME 9
#define HIT_FRAME 55
#define ATTACK_FRAMES 60
#define FLIPPED 0x200 // at a greater angle to the right face the die turns over once more

enum { DIE_THROWN, DIE_BOUNCING, DIE_SETTLING };

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 size;
    s16 padE[3];
    s16 state;
    s16 index;
    s32 pad18[2];
} HOST_SLOT MagicDiceEffect;

typedef struct {
    SVECTOR velocity; // pad: gravity
    s16 angleX;
    s16 spinX;
    s16 angleZ;
    s16 spinZ;
    s16 tilt; // about the axis that turns the face up
    s16 tiltSpeed;
    s32 face;
    s32 pad18;
    s32 time; // to the next bounce
    VECTOR axis;
    VECTOR direction;
} MagicDie;

extern MagicDiceEffect g_BattleEffectSlots[];
extern s32 g_MagicDieModel[];
extern VECTOR g_MagicDieFaces[];
extern VECTOR g_MagicUp;
MagicDie g_MagicDice[DICE_COUNT];
SVECTOR g_MagicDicePos[DICE_COUNT]; // pad: not thrown

#include "fall_time.c"

// The die goes on in another direction...
#define TURN_DIE(yaw)                                                                                                  \
    rotation.vx = 0;                                                                                                   \
    rotation.vy = yaw;                                                                                                 \
    rotation.vz = 0;                                                                                                   \
    RotMatrix(&rotation, &turn);                                                                                       \
    ApplyMatrixSV(&turn, &die->velocity, &die->velocity)

// ...and at two thirds of its speed.
#define SLOW_DIE()                                                                                                     \
    die->velocity.vx = (s16)(die->velocity.vx / 3) * 2;                                                                \
    die->velocity.vz = (s16)(die->velocity.vz / 3) * 2

// While the battle is paused the dice still push each other away and settle, a mistake of the original.
void MagicDrawDie(void) {
    SVECTOR rotation;
    MATRIX matrix;
    MATRIX turn;
    VECTOR scale;
    VECTOR direction;
    VECTOR axis;
    MagicDiceEffect* effect = CURRENT_EFFECT;
    MagicDie* die;
    s32 angle;
    s32 yaw;
    s32 time;
    s32 level;
    s32 index;
    s32 i;

    index = effect->index;
    g_MagicDicePos[index] = effect->pos;
    die = &g_MagicDice[index];
    if (effect->frame >= 8) {
        for (i = 0; i < DICE_COUNT; i++) {
            if (g_MagicDicePos[i].pad == 0 && i != effect->index) {
                direction.vx = g_MagicDicePos[i].vx - effect->pos.vx;
                direction.vy = g_MagicDicePos[i].vy - effect->pos.vy;
                direction.vz = g_MagicDicePos[i].vz - effect->pos.vz;
                if (SquareRoot0(VectorNormal(&direction, &direction)) <= DIE_WIDTH) {
                    direction.vy = 0;
                    VectorNormal(&direction, &direction);
                    MagicGetRotationAxis(&die->direction, &direction, &axis);
                    MagicRotateAboutAxis(-(rand() % 200 + 400), &turn, &axis);
                    direction.vx = die->velocity.vx;
                    direction.vy = 0;
                    direction.vz = die->velocity.vz;
                    ApplyMatrixLV(&turn, &direction, &direction);
                    die->velocity.vx = direction.vx;
                    die->velocity.vz = direction.vz;
                    VectorNormal(&direction, &direction);
                    die->direction = direction;
                    effect->pos.vx += die->velocity.vx + (die->velocity.vx >> 1);
                    effect->pos.vz += die->velocity.vz + (die->velocity.vz >> 1);
                }
            }
        }
    }
    rotation.vx = die->angleX;
    rotation.vy = 0;
    rotation.vz = die->angleZ;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    switch (effect->state) {
    case DIE_THROWN:
        if (g_BattlePaused) {
            break;
        }
        if (effect->pos.vy < -DIE_HEIGHT) {
            effect->pos.vx += die->velocity.vx;
            effect->pos.vy += die->velocity.vy;
            effect->pos.vz += die->velocity.vz;
            die->velocity.vy += die->velocity.pad;
            die->velocity.pad -= die->velocity.pad >> 4;
            die->angleX += die->spinX;
            die->angleZ += die->spinZ;
            if (effect->pos.vy > -DIE_HEIGHT) {
                effect->pos.vy = -DIE_HEIGHT;
            }
        } else {
            ApplyMatrixLV(&matrix, &g_MagicDieFaces[die->face], &direction);
            angle = MagicGetRotationAxis(&direction, &g_MagicUp, &die->axis);
            if (angle > FLIPPED) {
                effect->state = DIE_BOUNCING;
                if (angle & 1) {
                    yaw = rand() % 0x1000;
                    TURN_DIE(yaw);
                    SLOW_DIE();
                    die->velocity.vy = -(rand() % 40 + 100);
                    die->velocity.pad = rand() % 16 + 32;
                    time = MagicGetFallTime(0, die->velocity.vy, die->velocity.pad, 0);
                    die->tilt = 0;
                    if (angle > 0x400) {
                        angle = 0x400;
                    }
                    die->tiltSpeed = (angle + 0x1000) / time;
                    die->time = time;
                    effect->pos.vy += die->velocity.vy;
                    die->velocity.vy += die->velocity.pad;
                    die->velocity.pad -= die->velocity.pad >> 4;
                } else {
                    yaw = rand() % 600 - 300;
                    TURN_DIE(yaw);
                    SLOW_DIE();
                    effect->pos.vy = -DIE_HEIGHT - 1;
                    die->velocity.vy = die->velocity.pad = 0;
                    time = rand() % 4 + 6;
                    die->tilt = 0;
                    die->tiltSpeed = (angle + 0x2000) / time;
                    die->time = time;
                    effect->pos.vx += die->velocity.vx;
                    effect->pos.vz += die->velocity.vz;
                    BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x226);
                }
            } else {
                effect->state = DIE_SETTLING;
                die->tilt = angle;
                die->tiltSpeed = 0;
                die->time = 1;
            }
        }
        break;
    case DIE_BOUNCING:
        if (!g_BattlePaused) {
            if (effect->pos.vy < -DIE_HEIGHT && die->time > 0) {
                effect->pos.vx += die->velocity.vx;
                effect->pos.vy += die->velocity.vy;
                effect->pos.vz += die->velocity.vz;
                die->velocity.vy += die->velocity.pad;
                die->velocity.pad -= die->velocity.pad >> 4;
                if (effect->pos.vy > -DIE_HEIGHT) {
                    effect->pos.vy = -DIE_HEIGHT;
                }
            } else {
                effect->state = DIE_SETTLING;
            }
        }
    case DIE_SETTLING:
        MagicRotateAboutAxis(die->tilt, &turn, &die->axis);
        MulMatrix2(&turn, &matrix);
        if (die->time > 0) {
            die->tilt += die->tiltSpeed;
            die->time--;
        } else {
            ApplyMatrixLV(&matrix, &g_MagicDieFaces[die->face], &direction);
            angle = MagicGetRotationAxis(&direction, &g_MagicUp, &axis);
            if (angle > FLIPPED) {
                yaw = rand() % 0x1000;
                TURN_DIE(yaw);
                effect->state = DIE_BOUNCING;
                SLOW_DIE();
                die->velocity.vy = -(rand() % 30 + 80);
                die->velocity.pad = rand() % 10 + 26;
                time = MagicGetFallTime(0, die->velocity.vy, die->velocity.pad, 0);
                die->tiltSpeed = angle / time;
                die->time = time;
                effect->pos.vy += die->velocity.vy;
                die->velocity.vy += die->velocity.pad;
                die->velocity.pad -= die->velocity.pad >> 4;
            } else {
                die->tilt += angle;
                die->tiltSpeed = 0;
                die->time = 1;
                effect->pos.vy = -DIE_HEIGHT;
            }
        }
        break;
    }
    scale.vx = scale.vy = scale.vz = effect->size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicDieModel, 0, 0x80, BLEND_ADD, 0);
    level = 0x80;
    if (effect->frame >= DIE_FADE_FRAME) {
        SCRATCH_MODEL->flags = MODEL_SEMI_TRANS;
        SCRATCH_MODEL->color = level - (effect->frame - DIE_FADE_FRAME) * 16;
    }
    if (die->face >= 7) { // the engine rolls 0 to 5
        SCRATCH_MODEL->color = 0;
    }
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= DIE_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicUpdateAttack(void) {
    SVECTOR rotation;
    MATRIX matrix;
    SVECTOR hand;
    VECTOR direction;
    MagicDiceEffect* effect;
    MagicDiceEffect* child;
    s32 yaw;
    s32 rolls;
    s32 roll;
    s32 speed;
    s32 index;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame == THROW_FRAME) {
        BattleGetPartPosition(g_MagicCaster, g_BattleModels[g_MagicCaster].boneIndices[PART_HAND], &hand);
        yaw = g_BattleModels[g_MagicCaster].rootRot.vy - 350;
        rolls = *(s32*)g_BattleData.caitSithRolls; // all at once, four bits for each die
        for (index = i = 0; i < DICE_COUNT; i++) {
            roll = rolls & 0xF;
            rolls >>= 4;
            if (roll != NO_DIE) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDie)];
                child->pos = hand;
                child->pos.vx += rand() % 200 - 100;
                child->pos.vz += rand() % 200 - 100;
                child->size = 0x5D1;
                child->pos.pad = 0;
                child->state = DIE_THROWN;
                child->index = index;
                rotation.vy = yaw + rand() % 700;
                rotation.vx = rotation.vz = 0;
                RotMatrix(&rotation, &matrix);
                ApplyMatrixLV(&matrix, &g_MagicForward, &direction);
                speed = rand() % 30 + 80;
                g_MagicDice[index].velocity.vx = (speed * direction.vx) >> 12;
                g_MagicDice[index].velocity.vy = -(rand() % 90 + 320);
                g_MagicDice[index].velocity.vz = (speed * direction.vz) >> 12;
                g_MagicDice[index].velocity.pad = rand() % 20 + 80;
                g_MagicDice[index].angleX = g_MagicDice[index].angleZ = g_MagicDice[index].tilt =
                    g_MagicDice[index].tiltSpeed = 0;
                g_MagicDice[index].spinX = rand() % 100 + 400;
                g_MagicDice[index].spinZ = rand() % 90 + 340;
                g_MagicDice[index].direction = direction;
                g_MagicDice[index].face = roll;
                index++;
            }
        }
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&hand), SFX_ITEM_THROW);
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(g_MagicFirstTarget);
    }
    if (effect->frame >= ATTACK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicBeginAnimation(void) {
    MagicDiceEffect* effect = CURRENT_EFFECT;
    MagicDiceEffect* child;
    s32 i;

    effect->startFrame = EFFECT_DONE;
    child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)];
    child->state = 0; // not read
    for (i = 0; i < DICE_COUNT; i++) {
        g_MagicDicePos[i].pad = 1;
    }
}
