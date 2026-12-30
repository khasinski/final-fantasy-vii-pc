//! PSYQ=3.3 CC1=2.6.3
#include "scope.h"

extern SpriteRenderDesc g_MagicFlash;
extern s32 g_MagicBeamModel[];

extern s32 g_ScopeFlashStartAnim[];
extern s32 g_ScopeFlashEndAnim[];
#define FLASH_START_FRAMES ((SpriteAnim*)g_ScopeFlashStartAnim)
#define FLASH_END_FRAMES ((SpriteAnim*)g_ScopeFlashEndAnim)

// A flash at the end of an inner beam, which leaves one there in every frame: one animation after the other.
void MagicDrawImpact(void) {
    SpriteAnim* animations[2] = {FLASH_START_FRAMES, FLASH_END_FRAMES};
    MagicSightEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x2400, 0);
    g_MagicFlash.frames = animations[effect->animation];
    g_MagicFlash.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicFlash, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame >= animations[effect->animation]->frameCount) {
            if (effect->animation == 0) {
                effect->animation = 1;
                effect->frame = 0;
            } else {
                effect->startFrame = EFFECT_DONE;
            }
        }
    }
}

// The beams of search, but wider and with twice the swing to the side. The odd ones are the wide outer beams.
#define BEAM_WIDTH(index) (!((index) & 1) ? 0x3000 : 0x4000)
#define BEAM_YAW_SHIFT 4
#define SPARK_START(spark) ((spark)->animation = 0)
#include "search_sight.c"
