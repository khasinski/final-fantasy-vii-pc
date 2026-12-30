//! PSYQ=3.3 CC1=2.6.3
#include "sumi.h"

extern SpriteRenderDesc g_MagicBlot;
extern SpriteAnim* g_MagicBlotFrames[4];

void MagicDrawBlot(void) {
    MagicInkEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, (s16)(effect->size * 200), 0);
    g_MagicBlot.frameIndex = effect->frame;
    g_MagicBlot.frames = g_MagicBlotFrames[effect->kind];
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBlot, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == g_MagicBlotFrames[effect->kind]->frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Grows on the target and shrinks again, with a new blot somewhere around it in every frame.
void MagicDrawSplash(void) {
    MagicInkEffect* effect = CURRENT_EFFECT;
    MagicInkEffect* child;
    MATRIX matrix;
    SVECTOR offset;
    SVECTOR rotation;
    s32 flag;
    s32 depth;
    s32 angle;

    g_MagicSplash.frameIndex = 0;
    effect->size = rsin(effect->frame * 68) * 40 >> 12;
    depth = BattleSetBillboardMatrix(&effect->pos, (s16)(effect->size * 400), 0)->t[2];
    if (depth > 0) {
        // Takes the content of the bucket for its address, a mistake of the original.
        BattleAddDrawModePrim(OT_LAST_PACKET(g_CurrentDb->ot[depth >> 4]), BLEND_ADD);
        g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSplash, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    }
    if (!g_BattlePaused) {
        if (effect->frame < 10) {
            effect->size += 4;
        } else {
            effect->size--;
        }
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBlot)];
        angle = rand() & 0xFFF;
        offset.vx = rcos(angle) * effect->size * 10 >> 12;
        offset.vy = rsin(angle) * effect->size * 10 >> 12;
        offset.vz = 0;
        rotation.vx = rotation.vz = 0;
        rotation.vy = rand() & 0xFFF;
        RotMatrixYXZ(&rotation, &matrix);
        matrix.t[0] = effect->pos.vx;
        matrix.t[1] = effect->pos.vy;
        matrix.t[2] = effect->pos.vz;
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        RotTransSV(&offset, &child->pos, &flag);
        child->kind = rand() % 4;
        child->size = effect->size;
        if (++effect->frame == 30) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
