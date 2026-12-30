//! PSYQ=3.3 CC1=2.6.3
#include "brizag2.h"

#define FLARE_FRAMES 18

extern BattleSpriteDesc g_MagicFlareSprites[];
extern MagicIceEffect g_BattleEffectSlots[];

// A row of sprites on the line between two points, as in a lens.
void MagicAddFlare(SVECTOR* from, SVECTOR* to, u8 level) {
    SVECTOR pos;
    VECTOR delta;
    s32 part; // where a part stands on the line, then its size
    s32 length;
    s32 i;

    delta.vx = to->vx - from->vx;
    delta.vy = to->vy - from->vy;
    delta.vz = to->vz - from->vz;
    length = VectorNormal(&delta, &delta);
    length = SquareRoot0(length);
    for (i = 0; i < FLARE_PARTS * 3; i += 3) {
        part = (length * g_MagicFlareParts[i + 1]) >> 12;
        pos.vx = from->vx + ((part * delta.vx) >> 12);
        pos.vy = from->vy + ((part * delta.vy) >> 12);
        pos.vz = from->vz + ((part * delta.vz) >> 12);
        g_MagicFlareSprites[g_MagicFlareParts[i]].r = g_MagicFlareSprites[g_MagicFlareParts[i]].g =
            g_MagicFlareSprites[g_MagicFlareParts[i]].b = level;
        part = g_MagicFlareParts[i + 2];
        // the cast is needed by the compiler
        BattleSetBillboardMatrix(&pos, (s16)part, -(part >> 4));
        g_MagicPrimBuffer =
            BattleEffectSpriteAdd(&g_MagicFlareSprites[g_MagicFlareParts[i]], g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    }
}

// From the middle of the targets towards the camera. The far end of the line swings round and rises.
void MagicDrawFlare(void) {
    SVECTOR angles;
    SVECTOR to;
    MATRIX matrix;
    VECTOR delta;
    MagicIceEffect* effect = CURRENT_EFFECT;
    s32 reach;
    s32 rise;
    s32 frame;
    u8 level;

    delta.vx = g_BattleCameraPos.vx - effect->pos.vx;
    delta.vy = 0;
    delta.vz = g_BattleCameraPos.vz - effect->pos.vz;
    reach = SquareRoot0(VectorNormal(&delta, &delta)) / 3 * 2;
    angles.vx = 0;
    angles.vy = -(effect->frame << 2) - 20;
    angles.vz = 0;
    RotMatrix(&angles, &matrix);
    ApplyMatrixLV(&matrix, &delta, &delta);
    to.vx = effect->pos.vx + ((reach * delta.vx) >> 12);
    rise = effect->frame * 18 - 224;
    to.vy = effect->pos.vy - rise;
    to.vz = effect->pos.vz + ((reach * delta.vz) >> 12);
    frame = effect->frame;
    if (frame < 6) {
        level = frame * 21;
    } else if (frame >= 10) {
        level = 0x80 - (frame - 10) * 16;
    } else {
        level = 0x80;
    }
    MagicAddFlare(&effect->pos, &to, level);
    if (effect->frame >= FLARE_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}
