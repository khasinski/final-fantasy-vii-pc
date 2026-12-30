//! PSYQ=3.3 CC1=2.6.3 COMM=true
// The icons of a hit: sprites that follow key frame scripts
#include "battle/battle_private.h"
#include <libetc.h>

static u8 s_ParticleAnim0[] = {
    35, 32, 0, 0, 8, 0, 0, 0, 0, 0, 1, 0, 0, 3, 0, 0, 240, 255, 240, 255, 0, 0, 0, 0, 60, 0, 7, 120, 32, 32, 32, 31,
    0, 0, 1, 0, 0, 3, 0, 0, 240, 255, 240, 255, 32, 0, 0, 0, 60, 0, 7, 120, 32, 32, 32, 31, 0, 0, 1, 0, 0, 3, 0, 0,
    240, 255, 240, 255, 64, 0, 0, 0, 60, 0, 7, 120, 32, 32, 32, 31, 0, 0, 1, 0, 0, 3, 0, 0, 240, 255, 240, 255, 96,
    0, 0, 0, 60, 0, 7, 120, 32, 32, 32, 31, 0, 0, 1, 0, 0, 3, 0, 0, 240, 255, 240, 255, 128, 0, 0, 0, 60, 0, 7, 120,
    32, 32, 32, 31, 0, 0, 1, 0, 0, 3, 0, 0, 240, 255, 240, 255, 160, 0, 0, 0, 60, 0, 7, 120, 32, 32, 32, 31, 0, 0, 1,
    0, 0, 3, 0, 0, 240, 255, 240, 255, 192, 0, 0, 0, 60, 0, 7, 120, 32, 32, 32, 31, 0, 0, 1, 0, 0, 3, 0, 0, 240, 255,
    240, 255, 224, 0, 0, 0, 60, 0, 7, 120, 32, 31, 32, 31,
};
static u8 s_ParticleAnim1[] = {
    35, 32, 0, 0, 8, 0, 0, 0, 0, 0, 1, 0, 0, 3, 0, 0, 240, 255, 240, 255, 0, 0, 32, 0, 60, 0, 7, 120, 32, 32, 32, 31,
    0, 0, 1, 0, 0, 3, 0, 0, 240, 255, 240, 255, 32, 0, 32, 0, 60, 0, 7, 120, 32, 32, 32, 31, 0, 0, 1, 0, 0, 3, 0, 0,
    240, 255, 240, 255, 64, 0, 32, 0, 60, 0, 7, 120, 32, 32, 32, 31, 0, 0, 1, 0, 0, 3, 0, 0, 240, 255, 240, 255, 96,
    0, 32, 0, 60, 0, 7, 120, 32, 32, 32, 31, 0, 0, 1, 0, 0, 3, 0, 0, 240, 255, 240, 255, 128, 0, 32, 0, 60, 0, 7,
    120, 32, 32, 32, 31, 0, 0, 1, 0, 0, 3, 0, 0, 240, 255, 240, 255, 160, 0, 32, 0, 60, 0, 7, 120, 32, 32, 32, 31, 0,
    0, 1, 0, 0, 3, 0, 0, 240, 255, 240, 255, 192, 0, 32, 0, 60, 0, 7, 120, 32, 32, 32, 31, 0, 0, 1, 0, 0, 3, 0, 0,
    240, 255, 240, 255, 224, 0, 32, 0, 60, 0, 7, 120, 32, 31, 32, 31,
};
static u8 s_ParticleAnim2[] = {
    35, 32, 0, 0, 8, 0, 0, 0, 0, 0, 1, 0, 0, 3, 0, 0, 240, 255, 240, 255, 0, 0, 64, 0, 60, 0, 7, 120, 32, 32, 32, 31,
    0, 0, 1, 0, 0, 3, 0, 0, 240, 255, 240, 255, 32, 0, 64, 0, 60, 0, 7, 120, 32, 32, 32, 31, 0, 0, 1, 0, 0, 3, 0, 0,
    240, 255, 240, 255, 64, 0, 64, 0, 60, 0, 7, 120, 32, 32, 32, 31, 0, 0, 1, 0, 0, 3, 0, 0, 240, 255, 240, 255, 96,
    0, 64, 0, 60, 0, 7, 120, 32, 32, 32, 31, 0, 0, 1, 0, 0, 3, 0, 0, 240, 255, 240, 255, 128, 0, 64, 0, 60, 0, 7,
    120, 32, 32, 32, 31, 0, 0, 1, 0, 0, 3, 0, 0, 240, 255, 240, 255, 160, 0, 64, 0, 60, 0, 7, 120, 32, 32, 32, 31, 0,
    0, 1, 0, 0, 3, 0, 0, 240, 255, 240, 255, 192, 0, 64, 0, 60, 0, 7, 120, 32, 32, 32, 31, 0, 0, 1, 0, 0, 3, 0, 0,
    240, 255, 240, 255, 224, 0, 64, 0, 60, 0, 7, 120, 32, 31, 32, 31,
};
u8 s_ParticleAnim3[612]; // from the disc
static u8 s_ParticleAnim4[] = {
    35, 32, 0, 0, 8, 0, 0, 0, 0, 0, 1, 0, 0, 3, 0, 0, 240, 255, 240, 255, 0, 0, 160, 0, 60, 0, 7, 120, 32, 32, 32,
    31, 0, 0, 1, 0, 0, 3, 0, 0, 240, 255, 240, 255, 32, 0, 160, 0, 60, 0, 7, 120, 32, 32, 32, 31, 0, 0, 1, 0, 0, 3,
    0, 0, 240, 255, 240, 255, 64, 0, 160, 0, 60, 0, 7, 120, 32, 32, 32, 31, 0, 0, 1, 0, 0, 3, 0, 0, 240, 255, 240,
    255, 96, 0, 160, 0, 60, 0, 7, 120, 32, 32, 32, 31, 0, 0, 1, 0, 0, 3, 0, 0, 240, 255, 240, 255, 128, 0, 160, 0,
    60, 0, 7, 120, 32, 32, 32, 31, 0, 0, 1, 0, 0, 3, 0, 0, 240, 255, 240, 255, 160, 0, 160, 0, 60, 0, 7, 120, 32, 32,
    32, 31, 0, 0, 1, 0, 0, 3, 0, 0, 240, 255, 240, 255, 192, 0, 160, 0, 60, 0, 7, 120, 32, 32, 32, 31, 0, 0, 1, 0, 0,
    3, 0, 0, 240, 255, 240, 255, 224, 0, 160, 0, 60, 0, 7, 120, 32, 31, 32, 31,
};
static u8 s_ParticleAnim5[] = {
    35, 32, 0, 0, 5, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 12, 0, 220, 255, 0, 0, 192, 0, 60, 0, 7, 120, 24, 24, 24, 24,
    0, 0, 3, 0, 0, 3, 0, 0, 0, 0, 224, 255, 24, 0, 192, 0, 60, 0, 7, 120, 32, 32, 32, 31, 3, 3, 0, 0, 224, 255, 0, 0,
    24, 0, 192, 0, 60, 0, 7, 120, 32, 32, 32, 31, 0, 1, 0, 0, 248, 255, 248, 255, 56, 0, 192, 0, 60, 0, 7, 120, 16,
    16, 16, 16, 0, 0, 3, 0, 0, 1, 0, 0, 230, 255, 2, 0, 72, 0, 192, 0, 60, 0, 7, 120, 24, 24, 24, 24, 0, 1, 0, 0,
    246, 255, 250, 255, 40, 0, 192, 0, 60, 0, 7, 120, 16, 16, 16, 16, 3, 1, 0, 0, 222, 255, 18, 0, 40, 0, 192, 0, 60,
    0, 7, 120, 16, 16, 16, 16, 0, 0, 1, 0, 0, 1, 0, 0, 220, 255, 12, 0, 96, 0, 192, 0, 60, 0, 7, 120, 24, 24, 24, 24,
    0, 0, 1, 0, 0, 1, 0, 0, 218, 255, 22, 0, 120, 0, 192, 0, 60, 0, 7, 120, 16, 16, 16, 16,
};
u8 s_ParticleAnim6[412]; // from the disc
static u8 s_ParticleAnim7[] = {
    35, 32, 0, 0, 8, 0, 0, 0, 0, 0, 1, 0, 0, 3, 0, 0, 240, 255, 240, 255, 64, 0, 224, 0, 60, 0, 7, 120, 32, 32, 32,
    31, 0, 0, 2, 0, 0, 3, 0, 0, 224, 255, 224, 255, 0, 0, 224, 0, 60, 0, 7, 120, 64, 64, 32, 31, 3, 3, 0, 0, 224,
    255, 0, 0, 0, 0, 224, 0, 60, 0, 7, 120, 64, 64, 32, 31, 0, 0, 1, 0, 0, 3, 0, 0, 240, 255, 240, 255, 64, 0, 224,
    0, 60, 0, 7, 120, 32, 32, 32, 31, 0, 0, 1, 0, 0, 3, 0, 0, 240, 255, 240, 255, 96, 0, 224, 0, 60, 0, 7, 120, 32,
    32, 32, 31, 0, 0, 1, 0, 0, 3, 0, 0, 240, 255, 240, 255, 128, 0, 224, 0, 60, 0, 7, 120, 32, 32, 32, 31, 0, 0, 1,
    0, 0, 3, 0, 0, 240, 255, 240, 255, 160, 0, 224, 0, 60, 0, 7, 120, 32, 32, 32, 31, 0, 0, 1, 0, 0, 3, 0, 0, 240,
    255, 240, 255, 192, 0, 224, 0, 60, 0, 7, 120, 32, 32, 32, 31, 0, 0, 1, 0, 0, 3, 0, 0, 240, 255, 240, 255, 224, 0,
    224, 0, 60, 0, 7, 120, 32, 31, 32, 31,
};
SpriteAnim* g_BattleParticleAnims[8] = {(SpriteAnim*)s_ParticleAnim0, (SpriteAnim*)s_ParticleAnim1, (SpriteAnim*)s_ParticleAnim2, (SpriteAnim*)s_ParticleAnim3, (SpriteAnim*)s_ParticleAnim4, (SpriteAnim*)s_ParticleAnim5, (SpriteAnim*)s_ParticleAnim6, (SpriteAnim*)s_ParticleAnim7};
// Key frame scripts, read by BattleKeyframeEffectTick. A key is six bytes: frame, particle animation + 1, x / 8, y / 8,
// scale / 0x100, palette / 64. The frame -1 ends the script. An animation of -2 stands for a sub script, whose number
// follows; its frames count from this key on.
static s8 s_KeySub0[] = {0, 6, 0, 0, 32, 25, -1};
static s8 s_KeySub1[] = {0, 6, 16, 16, 32, 25, 2, 6, -16, -16, 24, 25, -1};
static s8 s_KeySub2[] = {0, 6, 16, 16, 32, 25, 2, 6, 0, 0, 24, 25, 4, 6, -16, -16, 16, 25, -1};
static s8 s_KeySub3[] = {0, 2, 0, 0, 64, 23, -1};
static s8 s_KeySub4[] = {0, 2, 0, 0, 96, 23, -1};
static s8 s_KeySub5[] = {0, 2, -32, 16, 32, 23, 2, 2, 32, 0, 32, 23, 4, 2, 0, -32, 32, 23, 6, 2, 0, 0, 32, 23, -1};
static s8 s_KeySub6[] = {0, 2, -32, 16, 64, 23, 2, 2, 32, 0, 64, 23, 4, 2, 0, -16, 64, 23, -1};
static s8 s_KeySub7[] = {0, 2, -48, 24, 96, 23, 2, 2, 48, 0, 96, 23, 4, 2, 0, -24, 96, 23, -1};
static s8 s_KeySub8[] = {0, 7, 0, 0, 32, 21, -1};
static s8 s_KeySub9[] = {0, 7, 16, 16, 32, 21, 2, 7, -16, -16, 24, 21, -1};
static s8 s_KeySub10[] = {0, 7, 16, 16, 32, 21, 2, 7, -16, -16, 24, 21, 4, 7, -48, -48, 16, 21, -1};
static s8 s_KeySub11[] = {0, 7, 16, 16, 32, 21, 0, 7, -16, -16, 24, 21, -1};
static s8 s_KeySub12[] = {0, 7, 16, 16, 32, 21, 0, 7, -16, -16, 24, 21, 0, 7, -48, -48, 16, 21, -1};
static s8 s_KeySub13[] = {0, 9, 0, 0, 32, 25, -1};
static s8 s_KeySub14[] = {0, 9, 0, -16, 32, 25, 2, 9, 0, 16, 24, 25, -1};
static s8 s_KeySub15[] = {0, 9, 0, -16, 32, 25, 2, 9, 8, 8, 24, 25, 4, 9, 16, 32, 16, 25, -1};
static s8 s_KeySub16[] = {0, 9, 0, 0, 32, 25, 0, 9, 0, -32, 24, 25, 0, 9, 0, 32, 24, 25, -1};
s8* g_BattleKeyframeSubScripts[17] = {
    s_KeySub0, s_KeySub1, s_KeySub2, s_KeySub3, s_KeySub4, s_KeySub5, s_KeySub6, s_KeySub7, s_KeySub8, s_KeySub9,
    s_KeySub10, s_KeySub11, s_KeySub12, s_KeySub13, s_KeySub14, s_KeySub15, s_KeySub16,
};
static s8 s_KeyScript0[] = {0, -2, 0, -1};
static s8 s_KeyScript1[] = {0, -2, 0, 6, -2, 3, -1};
static s8 s_KeyScript2[] = {0, -2, 0, 6, -2, 6, -1};
static s8 s_KeyScript3[] = {0, -2, 1, -1};
static s8 s_KeyScript4[] = {0, -2, 1, 8, -2, 3, -1};
static s8 s_KeyScript5[] = {0, -2, 1, 8, -2, 6, -1};
static s8 s_KeyScript6[] = {0, -2, 2, -1};
static s8 s_KeyScript7[] = {0, -2, 2, 10, -2, 4, -1};
static s8 s_KeyScript8[] = {0, -2, 2, 10, -2, 7, -1};
static s8 s_KeyScript9[] = {0, -2, 8, -1};
static s8 s_KeyScript10[] = {0, -2, 8, 6, -2, 3, -1};
static s8 s_KeyScript11[] = {0, -2, 8, 6, -2, 6, -1};
static s8 s_KeyScript12[] = {0, -2, 9, -1};
static s8 s_KeyScript13[] = {0, -2, 9, 8, -2, 3, -1};
static s8 s_KeyScript14[] = {0, -2, 9, 8, -2, 6, -1};
static s8 s_KeyScript15[] = {0, -2, 10, -1};
static s8 s_KeyScript16[] = {0, -2, 10, 10, -2, 4, -1};
static s8 s_KeyScript17[] = {0, -2, 10, 10, -2, 7, -1};
static s8 s_KeyScript18[] = {0, -2, 11, -1};
static s8 s_KeyScript19[] = {0, -2, 11, 6, -2, 3, -1};
static s8 s_KeyScript20[] = {0, -2, 11, 6, -2, 6, -1};
static s8 s_KeyScript21[] = {0, -2, 12, -1};
static s8 s_KeyScript22[] = {0, -2, 12, 6, -2, 4, -1};
static s8 s_KeyScript23[] = {0, -2, 12, 6, -2, 7, -1};
static s8 s_KeyScript24[] = {0, -2, 13, -1};
static s8 s_KeyScript25[] = {0, -2, 13, 6, -2, 3, -1};
static s8 s_KeyScript26[] = {0, -2, 13, 6, -2, 6, -1};
static s8 s_KeyScript27[] = {0, -2, 14, -1};
static s8 s_KeyScript28[] = {0, -2, 14, 8, -2, 3, -1};
static s8 s_KeyScript29[] = {0, -2, 14, 8, -2, 6, -1};
static s8 s_KeyScript30[] = {0, -2, 15, -1};
static s8 s_KeyScript31[] = {0, -2, 15, 10, -2, 4, -1};
static s8 s_KeyScript32[] = {0, -2, 15, 10, -2, 7, -1};
static s8 s_KeyScript33[] = {0, -2, 16, -1};
static s8 s_KeyScript34[] = {0, -2, 16, 6, -2, 4, -1};
static s8 s_KeyScript35[] = {0, -2, 16, 6, -2, 7, -1};
static s8 s_KeyScript36[] = {0, 1, 0, 0, 32, 24, -1};
static s8 s_KeyScript37[] = {0, 1, 0, 0, 64, 24, -1};
static s8 s_KeyScript38[] = {0, 1, 0, 0, 96, 24, -1};
static s8 s_KeyScript39[] = {0, 1, -32, 16, 32, 24, 2, 1, 32, 0, 32, 24, 4, 1, 0, -32, 32, 24, 6, 1, 0, 0, 32, 24, -1};
static s8 s_KeyScript40[] = {0, 1, -32, 16, 64, 24, 2, 1, 32, 0, 64, 24, 4, 1, 0, -16, 64, 24, -1};
static s8 s_KeyScript41[] = {0, 1, -32, 16, 96, 24, 2, 1, 32, 0, 96, 24, 4, 1, 0, -16, 96, 24, -1};
static s8 s_KeyScript42[] = {0, 2, 0, 0, 32, 23, -1};
static s8 s_KeyScript43[] = {0, -2, 3, -1};
static s8 s_KeyScript44[] = {0, -2, 4, -1};
static s8 s_KeyScript45[] = {0, 2, -32, 16, 32, 23, 2, 2, 32, 0, 32, 23, 4, 2, 0, -32, 32, 23, 6, 2, 0, 0, 32, 23, -1};
static s8 s_KeyScript46[] = {0, 2, -32, 16, 64, 23, 2, 2, 32, 0, 64, 23, 4, 2, 0, -16, 64, 23, -1};
static s8 s_KeyScript47[] = {0, 2, -48, 24, 96, 23, 2, 2, 48, 0, 96, 23, 4, 2, 0, -24, 96, 23, -1};
static s8 s_KeyScript48[] = {0, 3, 0, 0, 32, 22, -1};
static s8 s_KeyScript49[] = {0, 3, 0, 0, 64, 22, -1};
static s8 s_KeyScript50[] = {0, 3, 0, 0, 96, 22, -1};
static s8 s_KeyScript51[] = {0, 3, -32, 16, 32, 22, 2, 3, 32, 0, 32, 22, 4, 3, 0, -32, 32, 22, 6, 3, 0, 0, 32, 22, -1};
static s8 s_KeyScript52[] = {0, 3, -32, 16, 64, 22, 2, 3, 32, 0, 64, 22, 4, 3, 0, -16, 64, 22, -1};
static s8 s_KeyScript53[] = {0, 3, -32, 16, 96, 22, 2, 3, 32, 0, 96, 22, 4, 3, 0, -16, 96, 22, -1};
static s8 s_KeyScript54[] = {0, 4, 0, 0, 32, 20, -1};
static s8 s_KeyScript55[] = {0, 4, 0, 0, 64, 20, -1};
static s8 s_KeyScript56[] = {0, 4, 0, 0, 96, 20, -1};
static s8 s_KeyScript57[] = {0, 4, -32, 16, 32, 20, 2, 4, 32, 0, 32, 20, 4, 4, 0, -32, 32, 20, 6, 4, 0, 0, 32, 20, -1};
static s8 s_KeyScript58[] = {0, 4, -32, 16, 64, 20, 2, 4, 32, 0, 64, 20, 4, 4, 0, -16, 64, 20, -1};
static s8 s_KeyScript59[] = {0, 4, -32, 16, 96, 20, 2, 4, 32, 0, 96, 20, 4, 4, 0, -16, 96, 20, -1};
static s8 s_KeyScript60[] = {0, 5, 0, 0, 32, 19, -1};
static s8 s_KeyScript61[] = {0, 5, 0, 0, 64, 19, -1};
static s8 s_KeyScript62[] = {0, 5, 0, 0, 96, 19, -1};
static s8 s_KeyScript63[] = {0, 5, -32, 16, 32, 19, 2, 5, 32, 0, 32, 19, 4, 5, 0, -32, 32, 19, 6, 5, 0, 0, 32, 19, -1};
static s8 s_KeyScript64[] = {0, 5, -32, 16, 64, 19, 2, 5, 32, 0, 64, 19, 4, 5, 0, -16, 64, 19, -1};
static s8 s_KeyScript65[] = {0, 5, -32, 16, 96, 19, 2, 5, 32, 0, 96, 19, 4, 5, 0, -16, 96, 19, -1};
static s8 s_KeyScript66[] = {0, 8, 0, 0, 32, 26, -1};
static s8 s_KeyScript67[] = {0, 8, 0, 0, 64, 26, -1};
static s8 s_KeyScript68[] = {0, 8, 0, 0, 96, 26, -1};
static s8 s_KeyScript69[] = {0, 8, -32, 16, 32, 26, 2, 8, 32, 0, 32, 26, 4, 8, 0, -32, 32, 26, 6, 8, 0, 0, 32, 26, -1};
static s8 s_KeyScript70[] = {0, 8, -32, 16, 64, 26, 2, 8, 32, 0, 64, 26, 4, 8, 0, -16, 64, 26, -1};
static s8 s_KeyScript71[] = {0, 8, -32, 16, 96, 26, 2, 8, 32, 0, 96, 26, 4, 8, 0, -16, 96, 26, -1};
s8* g_BattleKeyframeScripts[72] = {
    s_KeyScript0, s_KeyScript1, s_KeyScript2, s_KeyScript3, s_KeyScript4, s_KeyScript5, s_KeyScript6, s_KeyScript7,
    s_KeyScript8, s_KeyScript9, s_KeyScript10, s_KeyScript11, s_KeyScript12, s_KeyScript13, s_KeyScript14,
    s_KeyScript15, s_KeyScript16, s_KeyScript17, s_KeyScript18, s_KeyScript19, s_KeyScript20, s_KeyScript21,
    s_KeyScript22, s_KeyScript23, s_KeyScript24, s_KeyScript25, s_KeyScript26, s_KeyScript27, s_KeyScript28,
    s_KeyScript29, s_KeyScript30, s_KeyScript31, s_KeyScript32, s_KeyScript33, s_KeyScript34, s_KeyScript35,
    s_KeyScript36, s_KeyScript37, s_KeyScript38, s_KeyScript39, s_KeyScript40, s_KeyScript41, s_KeyScript42,
    s_KeyScript43, s_KeyScript44, s_KeyScript45, s_KeyScript46, s_KeyScript47, s_KeyScript48, s_KeyScript49,
    s_KeyScript50, s_KeyScript51, s_KeyScript52, s_KeyScript53, s_KeyScript54, s_KeyScript55, s_KeyScript56,
    s_KeyScript57, s_KeyScript58, s_KeyScript59, s_KeyScript60, s_KeyScript61, s_KeyScript62, s_KeyScript63,
    s_KeyScript64, s_KeyScript65, s_KeyScript66, s_KeyScript67, s_KeyScript68, s_KeyScript69, s_KeyScript70,
    s_KeyScript71,
};
MATRIX g_BattleParticleMatrix = {
    {
        {FP12_ONE},
        {0, FP12_ONE},
        {0, 0, FP12_ONE},
    },
    {0},
};

void BattleKeyframeParticleTick(void) {
    BattleKeyframeParticleSlot* p;
    SpriteRenderDesc* desc;
    MATRIX* m;
    u8 anim;

    p = &g_BattleDetachedSlots[g_BattleDetachedCursor].keyframeParticle;
    desc = (SpriteRenderDesc*)getScratchAddr(0);
    desc->frameIndex = p->frame | 0x8000;
    desc->clutBias = p->clutBias;
    *(u32*)&desc->color = 0x2C808080;
    g_BattleParticleMatrix.m[0][0] = g_BattleParticleMatrix.m[1][1] = g_BattleParticleMatrix.m[2][2] = p->scale;
    anim = p->animAndFlags;
    if (anim != 8) {
        m = &g_BattleParticleMatrix;
        desc->frames = g_BattleParticleAnims[anim];
    } else {
        m = (MATRIX*)getScratchAddr(8); // 3 in the original; the record in front of it is larger here
        desc->frames = g_BattleParticleAnims[5];
        *m = g_BattleParticleMatrix;
        RotMatrixZ(0x200, m);
    }
    if (p->animAndFlags & KEYFRAME_MIRROR) {
        m->m[0][0] = -m->m[0][0];
        m->m[0][1] = -m->m[0][1];
        m->m[0][2] = -m->m[0][2];
    }
    BattleSetMatrixPosition(&p->pos, p->depthBias, m);
    m->t[0] += p->offsetX;
    m->t[1] += p->offsetY;
    SetRotMatrix(m);
    SetTransMatrix(m);
    g_BattlePrim = BattleSpriteAnimAdd(desc, g_CurrentDb->ot, 12, g_BattlePrim);
    if (g_BattlePaused == 0) {
        if (++p->frame >= desc->frames->frameCount) {
            p->animAndFlags = -1;
        }
    }
}

void BattleSpawnKeyframeParticle(s8* key, SVECTOR* pos, BattleKeyframeEffectSlot* parent) {
    BattleKeyframeParticleSlot* p;
    s32 scale;

    p = &g_BattleDetachedSlots[BattleDetachedRegister(BattleKeyframeParticleTick)].keyframeParticle;
    p->pos = *pos;
    p->animAndFlags = (*key++ - 1) | parent->flags;
    if (parent->flags & KEYFRAME_MIRROR) {
        p->offsetX = (-(*key++ << 3) * parent->scale) >> 12;
    } else {
        p->offsetX = ((*key++ << 3) * parent->scale) >> 12;
    }
    p->offsetY = ((*key++ << 3) * parent->scale) >> 12;
    p->depthBias = parent->depthBias;
    scale = ((*key++ << 8) * parent->scale) >> 12;
    if (scale > 0x7FFF) {
        scale = 0x7FFF;
    }
    p->scale = scale;
    p->clutBias = *key << 6;
}

void BattleKeyframeEffectTick(void) {
    BattleKeyframeEffectSlot* slot;
    s8* key;
    s8* sub;
    s32 alive;
    s8 frame;
    s8 subFrame;

    slot = &g_BattleDetachedSlots[g_BattleDetachedCursor].keyframeEffect;
    if (g_BattlePaused == 0) {
        alive = 0;
        key = slot->script;
        while ((frame = *key++) != -1) {
            if (*key != -2) {
                if (frame == slot->frame) {
                    BattleSpawnKeyframeParticle(key, &slot->pos, slot);
                } else if (slot->frame < frame) {
                    alive = 1;
                }
                key += 5;
            } else {
                sub = g_BattleKeyframeSubScripts[key[1]];
                key += 2;
                while ((subFrame = *sub++) != -1) {
                    if (frame + subFrame == slot->frame) {
                        BattleSpawnKeyframeParticle(sub, &slot->pos, slot);
                    } else if (slot->frame < frame + subFrame) {
                        alive = 1;
                    }
                    sub += 5;
                }
            }
        }
        if (alive == 0) {
            slot->flags = -1;
        }
        slot->frame++;
    }
}

void BattleSpawnKeyframeEffect(SVECTOR* pos, s32 scriptAndFlags, s32 scale, s32 depthBias) {
    BattleKeyframeEffectSlot* slot;

    slot = &g_BattleDetachedSlots[BattleDetachedRegister(BattleKeyframeEffectTick)].keyframeEffect;
    slot->flags = scriptAndFlags & 0xFF00;
    slot->script = g_BattleKeyframeScripts[scriptAndFlags & 0xFF];
    slot->pos = *pos;
    slot->scale = scale;
    slot->depthBias = depthBias;
}

void BattleSpawnKeyframeEffectOnUnitScaled(s32 actor, s32 scriptAndFlags, s32 scale) {
    SVECTOR pos;

    BattleGetPartPosition(actor, g_BattleModels[actor].boneIndices[0], &pos);
    BattleSpawnKeyframeEffect(&pos, scriptAndFlags, scale, -g_BattleModels[actor].collisionRadius);
}

void BattleSpawnKeyframeEffectOnUnit(s32 actor, s32 scriptAndFlags) {
    BattleSpawnKeyframeEffectOnUnitScaled(actor, scriptAndFlags, FP12_ONE);
}

void BattleSpawnKeyframeEffectAt(SVECTOR* pos, s32 scriptAndFlags, s32 depthBias) {
    BattleSpawnKeyframeEffect(pos, scriptAndFlags, FP12_ONE, depthBias);
}
