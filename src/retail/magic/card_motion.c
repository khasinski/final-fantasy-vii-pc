//! PSYQ=3.3 CC1=2.6.3

#include "card.h"
#include "draw_model.h"

// A task is still drawn in the frame DRAW_FRAMES, TURN_FRAMES or STRIKE_FRAMES, and ends with it.
#define DRAW_FRAMES 18
#define RISE_FRAME 8 // the card has turned upright and shoots up
#define TURN_FRAMES 48
#define STRIKE_FRAMES 20
#define STRIKE_HIT_FRAME 10
#define STRIKE_FADE_FRAME 12

#define DESCRIBE_CARD(desc)                                                                                            \
    SET_MODEL_DESC(desc, g_MagicCardModel, 0, 128, BLEND_ADD, 0)

// Swing the card from the feet of the caster forwards and up, then accelerate it upwards.
void MagicCardDraw(void) {
    SVECTOR angles;
    SVECTOR facing;
    SVECTOR offset;
    MATRIX transform;
    MATRIX rotation;
    VECTOR scale;
    s32 turn;
    ModelRenderDesc* desc;
    MagicCardEffect* effect = CURRENT_EFFECT;

    turn = effect->frame < RISE_FRAME + 1 ? effect->frame << 7 : 1024;
    facing.vx = 0;
    facing.vy = g_MagicCardOrigin.pad;
    facing.vz = 0;
    RotMatrix(&facing, &transform);
    MagicRotateAboutAxis(-turn, &rotation, &g_MagicCardAxis);
    MulMatrix2(&transform, &rotation);
    offset.vx = 0;
    offset.vy = effect->pos.pad;
    offset.vz = 0;
    ApplyMatrixSV(&rotation, &offset, &offset);
    angles.vx = 0;
    angles.vy = 0;
    angles.vz = 2048;
    RotMatrix(&angles, &transform);
    MulMatrix2(&rotation, &transform);
    transform.t[0] = effect->pos.vx + offset.vx;
    transform.t[1] = effect->pos.vy + offset.vy;
    transform.t[2] = effect->pos.vz + offset.vz;
    scale.vx = scale.vy = scale.vz = effect->scale;
    ScaleMatrix(&transform, &scale);
    CompMatrix(&g_BattleWorldView.m, &transform, &transform);
    SetRotMatrix(&transform);
    SetTransMatrix(&transform);
    desc = SCRATCH_MODEL;
    DESCRIBE_CARD(desc);
    g_MagicPrimBuffer = BattleModelAddPrims(desc, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= DRAW_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame >= RISE_FRAME) {
            effect->pos.vy += effect->velocity.vy;
            effect->velocity.vy += effect->velocity.vy / 6;
        }
        effect->frame++;
    }
}

// Show the card in camera space before launching it at the target: it comes down into the view,
// floats down and up once, makes half a turn and drops out.
void MagicCardTurn(void) {
    SVECTOR tilt;
    SVECTOR facing;
    SVECTOR offset; // unused, like `scale`: left over, MagicCardDraw moves and scales the card by them
    MATRIX transform;
    MATRIX rotation;
    VECTOR scale;
    ModelRenderDesc* desc;
    MagicCardEffect* effect = CURRENT_EFFECT;

    tilt.vx = 1024;
    tilt.vy = 0;
    tilt.vz = 0;
    RotMatrix(&tilt, &transform);
    transform.t[0] = 0;
    transform.t[1] = effect->pos.vy - 40;
    transform.t[2] = 896;
    facing.vx = 0;
    facing.vy = effect->yaw;
    facing.vz = 0;
    RotMatrix(&facing, &rotation);
    MulMatrix2(&rotation, &transform);
    SetRotMatrix(&transform);
    SetTransMatrix(&transform);
    desc = SCRATCH_MODEL;
    DESCRIBE_CARD(desc);
    g_MagicPrimBuffer = BattleModelAddPrims(desc, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= TURN_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame < 8) {
            effect->pos.vy += effect->velocity.vy;
            effect->velocity.vy -= effect->velocity.vy >> 5;
            if (effect->velocity.vy < 2) {
                effect->velocity.vy = 1;
            }
        } else if (effect->frame < 40) {
            effect->pos.vy = (rsin((effect->frame - 8) << 7) * 24) >> 12;
            if (effect->frame >= 22 && effect->frame < 34) {
                effect->yaw -= 170;
            }
        } else {
            effect->pos.vy += effect->velocity.vy;
            effect->velocity.vy += effect->velocity.vy >> 2;
        }
        effect->frame++;
    }
}

// Fly from the camera through the target, and fade out behind it.
void MagicCardStrike(void) {
    SVECTOR angles;
    SVECTOR facing; // unused, like `offset` and `rotation`: left over, MagicCardDraw swings the card with them
    SVECTOR offset;
    MATRIX transform;
    MATRIX rotation;
    VECTOR scale;
    s32 pan;
    ModelRenderDesc* desc;
    MagicCardEffect* effect = CURRENT_EFFECT;

    angles.vx = 0;
    angles.vy = effect->yaw;
    angles.vz = 2048;
    PLACE_MODEL(angles, transform, scale, effect->pos, effect->scale);
    desc = SCRATCH_MODEL;
    DESCRIBE_CARD(desc);
    if (effect->frame >= STRIKE_FADE_FRAME) {
        desc->flags = MODEL_SEMI_TRANS;
        desc->color = 128 - (effect->frame - STRIKE_FADE_FRAME) * 16;
    }
    g_MagicPrimBuffer = BattleModelAddPrims(desc, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= STRIKE_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame == STRIKE_HIT_FRAME) {
            pan = BattlePositionToStereoPan(&effect->pos);
            if (pan > AKAO_PAN_CENTER) {
                BattleSpawnKeyframeEffectOnUnit(g_MagicFirstTarget, KEYFRAME_MIRROR | 0x18);
            } else {
                BattleSpawnKeyframeEffectOnUnit(g_MagicFirstTarget, 0x18);
            }
            BattleAkaoCommand(AKAO_PLAY_SOUND, pan, 0x1D8);
        }
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vz += effect->velocity.vz;
        effect->frame++;
        effect->velocity.vx += effect->velocity.vx >> 4;
        effect->velocity.vz += effect->velocity.vz >> 4;
    }
}

// The card is drawn, shown to the camera and thrown at the target; each of these is a task of its own.
void MagicCardSequence(void) {
    SVECTOR unused; // the original reserves this space
    MATRIX rotation;
    VECTOR direction;
    VECTOR axis;
    s32 distance;
    s32 angle;
    MagicCardEffect* child;
    MagicCardEffect* effect = CURRENT_EFFECT;

    if (!g_BattlePaused) {
        if (effect->frame == CARD_DRAW_FRAME) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicCardDraw)];
            child->pos = g_MagicCardOrigin;
            distance = g_BattleModels[g_MagicCaster].rootTrans.vy - g_MagicCardOrigin.vy;
            if (distance < 0) {
                distance = -distance;
            }
            child->pos.pad = distance;
            child->velocity.vy = -300;
            child->scale = 0x2000;
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&g_MagicCardOrigin), 0x1D5);
        }
        if (effect->frame == CARD_TURN_FRAME) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicCardTurn)];
            child->pos.vy = -266;
            child->velocity.vy = 33;
            child->yaw = 0;
            BattleAkaoCommand(AKAO_PLAY_SOUND, AKAO_PAN_CENTER, 0x1D6);
        }
        if (effect->frame == CARD_STRIKE_FRAME) {
            BattleGetPartPosition(g_MagicFirstTarget, FIRST_BONE(g_MagicFirstTarget), &effect->pos);
            direction.vx = effect->pos.vx - g_BattleCameraPos.vx;
            direction.vy = 0;
            direction.vz = effect->pos.vz - g_BattleCameraPos.vz;
            distance = SquareRoot0(VectorNormal(&direction, &direction)) / 12;
            angle = MagicGetRotationAxis(&g_MagicCardForward, &direction, &axis);
            MagicRotateAboutAxis(angle, &rotation, &axis);
            ApplyMatrixLV(&rotation, &g_MagicCardForward, &direction);
            if (axis.vy < 0) {
                angle = -angle;
            }
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicCardStrike)];
            child->pos.vx = g_BattleCameraPos.vx;
            child->pos.vy = effect->pos.vy;
            child->pos.vz = g_BattleCameraPos.vz;
            child->velocity.vx = (distance * direction.vx) >> 12;
            child->velocity.vy = 0;
            child->velocity.vz = (distance * direction.vz) >> 12;
            child->yaw = angle;
            child->scale = 0x2666;
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x1D7);
        }
        if (effect->frame >= CARD_RESOLVE_FRAME) {
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
}

// The point the card swings about lies above the head of the caster. The card faces the same way as the caster.
void MagicCardSetOrigin(void) {
    SVECTOR angles;
    MATRIX rotation;

    BattleGetPartPosition(g_MagicCaster, g_BattleModels[g_MagicCaster].boneIndices[PART_HEAD], &g_MagicCardOrigin);
    g_MagicCardOrigin.vy -= 224;
    g_MagicCardOrigin.pad = g_BattleModels[g_MagicCaster].rootRot.vy;
    angles.vx = 0;
    angles.vy = g_MagicCardOrigin.pad;
    angles.vz = 0;
    RotMatrix(&angles, &rotation);
    ApplyMatrixLV(&rotation, &g_MagicCardForward, &g_MagicCardWorldForward);
    ApplyMatrixLV(&rotation, &g_MagicCardAxis, &g_MagicCardWorldAxis);
}
