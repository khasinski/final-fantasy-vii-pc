//! PSYQ=3.3 CC1=2.6.3
#include "rakuseki.h"

#define PIECE_FRAMES 20
#define FADE_START 12

extern VECTOR g_MagicPieceScale;
extern ModelRenderDesc g_MagicPiece;
extern s32* g_MagicPieceModels[4];
extern SpriteRenderDesc g_MagicShadow;

// A quarter of the boulder bounces on the ground above its shadow and fades away.
void MagicDrawPiece(void) {
    MagicRockEffect* effect = CURRENT_EFFECT;
    MATRIX matrix;
    MATRIX view; // unused: the view replaces the matrix in place
    SVECTOR rotation;
    SVECTOR ground;
    s16 level = 8;
    s32 strength; // of the shadow: more the nearer the ground is
    s32 depth;

    if (effect->frame >= FADE_START) {
        level = PIECE_FRAMES - effect->frame;
    }
    rotation.vx = rotation.vy = 0;
    rotation.vz = effect->angle;
    SET_MODEL_TRANSFORM(g_MagicPieceScale);
    g_MagicPiece.flags = level != 8 ? MODEL_SEMI_TRANS : 0;
    g_MagicPiece.color = level << 4;
    g_MagicPiece.model = g_MagicPieceModels[effect->kind];
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicPiece, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    strength = 0x80 - (-effect->pos.vy >> 4);
    if (strength > 0) {
        rotation.vx = 0x400;
        rotation.vy = rotation.vz = 0;
        ground.vx = effect->pos.vx;
        ground.vz = effect->pos.vz;
        ground.vy = 0;
        depth = MagicSetView(&ground, &rotation, 0x2000)->t[2];
        if (depth > 0) {
            // Takes the content of the bucket for its address, a mistake of the original.
            BattleAddDrawModePrim(OT_LAST_PACKET(g_CurrentDb->ot[depth >> 4]), BLEND_ADD);
            g_MagicShadow.color.r = g_MagicShadow.color.g = g_MagicShadow.color.b = (u32)(strength * level) >> 3;
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicShadow, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
        }
    }
    if (!g_BattlePaused) {
        effect->velocity.vy += 80;
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (effect->pos.vy > -100) {
            effect->pos.vy = -100;
            effect->velocity.vy = -effect->velocity.vy;
        }
        effect->angle += effect->spin;
        if (effect->frame >= FADE_START) {
            level--; // without effect: every frame sets it anew
        }
        if (++effect->frame == PIECE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
