//! PSYQ=3.3 CC1=2.6.3
#include "kaeru.h"
#include "geometry.h"

#define PUFFS_START 18
#define PUFFS_END 54
#define PUFF_LAST_FRAME 11
#define HIT_FRAME 30
#define SMOKE_LAST_FRAME 60
#define NOTES_END 21
#define NOTE_FADE 8 // after this frame a note gets darker, it is black in its last one
#define NOTE_LAST_FRAME 12

extern SpriteRenderDesc g_MagicPuff;
extern SpriteRenderDesc g_MagicNote;
SVECTOR g_MagicPuffs[PUFF_COUNT]; // pad: the scale
MATRIX g_MagicFacing;

// Four puffs born in the same frame.
void MagicDrawPuffs(void) {
    MagicFrogEffect* effect = CURRENT_EFFECT;
    s32 index;
    s32 i;

    g_MagicPuff.frameIndex = effect->frame;
    index = effect->firstPuff;
    for (i = 0; i < PUFFS_PER_FRAME; i++) {
        BattleSetBillboardMatrix(&g_MagicPuffs[index], g_MagicPuffs[index].pad, -(g_MagicPuffs[index].pad >> 2));
        g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicPuff, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
        index++;
        if (index >= PUFF_COUNT) {
            index = 0;
        }
    }
    if (effect->frame >= PUFF_LAST_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicUpdatePuffs(void) {
    MagicFrogEffect* effect;
    MagicFrogEffect* puffs;
    s32 index;
    s32 scale;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame >= PUFFS_START && effect->frame < PUFFS_END) {
        index = g_MagicNextPuff;
        puffs = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuffs)];
        puffs->firstPuff = index;
        for (i = 0; i < PUFFS_PER_FRAME; i++) {
            scale = rand() % 0x1000 + 0x800;
            g_MagicPuffs[index].vx = effect->pos.vx + rand() % effect->width - effect->radius;
            g_MagicPuffs[index].vy = -(rand() % effect->height);
            g_MagicPuffs[index].vz = effect->pos.vz + rand() % effect->width - effect->radius;
            g_MagicPuffs[index].pad = FIXED_MUL(effect->scale, scale);
            index++;
            if (index >= PUFF_COUNT) {
                index = 0;
            }
        }
        g_MagicNextPuff = index;
    }
    if (effect->frame == PUFFS_START - 1) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x134);
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(g_MagicTarget);
    }
    if (effect->frame >= SMOKE_LAST_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicDrawNote(void) {
    MagicNoteEffect* effect = (MagicNoteEffect*)CURRENT_EFFECT;
    SVECTOR rotation;
    SVECTOR pos;
    MATRIX matrix;
    s32 frame;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = effect->angle;
    pos.vx = 0;
    pos.vy = -effect->distance;
    pos.vz = 0;
    RotMatrix(&rotation, &matrix);
    ApplyMatrixSV(&matrix, &pos, &pos);
    ApplyMatrixSV(&g_MagicFacing, &pos, &pos);
    pos.vx += effect->pos.vx;
    pos.vy += effect->pos.vy;
    pos.vz += effect->pos.vz;
    frame = effect->frame;
    if (frame >= NOTE_FADE) {
        g_MagicNote.color.r = g_MagicNote.color.g = g_MagicNote.color.b = 0x80 - (frame - NOTE_FADE) * 32;
    }
    BattleSetBillboardMatrix(&pos, effect->scale, -(effect->scale >> 2));
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicNote, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= NOTE_LAST_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->angle += effect->spin;
        effect->distance += effect->distanceStep;
        effect->frame++;
    }
}

// Musical notes fly outwards in a spiral, in an upright plane that faces the camera.
void MagicUpdateNotes(void) {
    MagicFrogEffect* effect = CURRENT_EFFECT;
    MagicNoteEffect* note;
    VECTOR direction;
    VECTOR toCamera;
    VECTOR axis;

    direction.vx = g_BattleCameraPos.vx - effect->pos.vx;
    direction.vy = 0;
    direction.vz = g_BattleCameraPos.vz - effect->pos.vz;
    VectorNormal(&direction, &toCamera);
    MagicRotateAboutAxis(MagicGetRotationAxis(&g_MagicForward, &toCamera, &axis), &g_MagicFacing, &axis);
    if (!g_BattlePaused) {
        if (effect->frame > 0 && effect->frame < NOTES_END) {
            note = (MagicNoteEffect*)&g_BattleEffectSlots[BattleEffectRegister(MagicDrawNote)];
            note->pos = effect->pos;
            note->scale = effect->radius;
            note->angle = (7 - (effect->frame & 7)) << 9;
            note->spin = 0x60;
            note->distance = note->distanceStep = effect->width >> 2;
        }
        if (effect->frame >= NOTES_END) {
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
}
