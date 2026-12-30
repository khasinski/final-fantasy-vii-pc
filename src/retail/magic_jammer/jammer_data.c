//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect jammer, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/jammer.h"
#include "../magic/jammer_anims.h"

extern s32 g_JammerPulseModel[];

SpriteRenderDesc g_MagicPuff = {NULL, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteAnim* g_MagicPuffAnims[PUFF_KINDS] = {
    (SpriteAnim*)&s_GlintAnim0,
    (SpriteAnim*)&s_GlintAnim1,
    (SpriteAnim*)&s_GlintAnim2,
};
ModelRenderDesc g_MagicPulseModel = {
    g_JammerPulseModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicPulseRotation = {-0x400, 0, 0};
SpriteRenderDesc g_MagicRing = {NULL, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteAnim* g_MagicRingFrames[RING_KINDS] = {
    (SpriteAnim*)&s_RingAnim0,
    (SpriteAnim*)&s_RingAnim1,
    (SpriteAnim*)&s_RingAnim2,
    (SpriteAnim*)&s_RingAnim3,
    (SpriteAnim*)&s_RingAnim4,
    (SpriteAnim*)&s_RingAnim5,
    (SpriteAnim*)&s_RingAnim6,
};
