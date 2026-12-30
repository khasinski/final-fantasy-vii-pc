//! PSYQ=3.3 CC1=2.6.3
#include "dispatch.h"
#include "altema.h"

#define PATTERN_STARS 24
#define BANDS 30
#define SHOW_STAGE_FRAME 74
#define HIT_FRAME 78
#define ATTACK_FRAMES 84

s32 g_MagicTargets;
extern s16 g_MagicStageFade;
extern s16 g_MagicPatternX[];
extern s16 g_MagicPatternY[];
extern s16 g_MagicPatternZ[];

POLY_G4* MagicAddFlashBands();   // called without a prototype
POLY_G4* MagicAddHorizonBands(); // called without a prototype

// The light that covers the screen. Behind it two tubes that flow to the right replace the stage, which
// comes back at the end.
void MagicUpdateBands(void) {
    MagicAltemaEffect* effect = CURRENT_EFFECT;
    MagicAltemaEffect* tube;
    s32 i;

    if (effect->frame < FLASH_FRAMES) {
        BAND_WORK->height = 6;
        BAND_WORK->count = BANDS;
        BAND_WORK->ot = g_CurrentDb->ot;
        BAND_WORK->prim = g_MagicPrimBuffer;
        BAND_WORK->color = effect->u.bands.color;
        g_MagicPrimBuffer = MagicAddFlashBands(BAND_WORK, effect->frame);
    } else {
        BAND_WORK->height = 3;
        BAND_WORK->count = BANDS;
        BAND_WORK->ot = g_CurrentDb->ot;
        BAND_WORK->prim = g_MagicPrimBuffer;
        BAND_WORK->color = effect->u.bands.colorStep;
        g_MagicPrimBuffer = MagicAddHorizonBands(BAND_WORK, effect->frame - FLASH_FRAMES);
    }
    // An error of the original: while the game is paused on this frame, two more tubes start each time.
    if (effect->frame == FLASH_FRAMES) {
        tube = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawTube)];
        tube->u.tube.size = 182;
        tube->u.tube.depth = 0x200;
        tube->u.tube.speed = 10;
        tube->u.tube.x = 0;
        tube->u.tube.spacing = 263;
        tube->u.tube.last = 1;
        tube = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawTube)];
        tube->u.tube.size = 218;
        tube->u.tube.depth = 552;
        tube->u.tube.speed = 4;
        tube->u.tube.x = 0;
        tube->u.tube.spacing = 315;
        tube->u.tube.last = 1;
        g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
        g_MagicStageFade = 0x1000;
        g_BattleStageHideFlags |= STAGE_HIDE_SCENE;
    }
    if (effect->frame >= SHOW_STAGE_FRAME) {
        if (effect->frame == SHOW_STAGE_FRAME + 1) {
            g_BattleStageHideFlags &= ~STAGE_HIDE_SCENE;
        }
        g_MagicStageFade = 0x1000 - (effect->frame - SHOW_STAGE_FRAME) * 409;
        if (g_MagicStageFade < 0) {
            g_MagicStageFade = 0;
        }
    }
    if (effect->frame >= ATTACK_FRAMES) {
        g_MagicStageFade = 0;
        effect->startFrame = EFFECT_DONE;
    }
    g_BattleStageTint.level = g_MagicStageFade;
    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == HIT_FRAME) {
        HIT_TARGETS();
    }
    if (effect->frame < FLASH_FRAMES) {
        effect->u.bands.color += 0x080808;
        if (effect->u.bands.color > WHITE) {
            effect->u.bands.color = WHITE;
        }
    } else {
        effect->u.bands.colorStep -= 0x020202;
        if (effect->u.bands.colorStep <= 0x010100) {
            effect->u.bands.colorStep = 0x010101;
        }
    }
    effect->frame++;
}

// Stars fly out of the horizon: a fixed pattern on the first frame, then two frames of random ones.
void MagicUpdateAttack(void) {
    MagicAltemaEffect* effect;
    MagicAltemaEffect* child;
    MagicAltemaEffect* bands;
    s32 index;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame <= 0) {
        index = effect->u.main.next;
        for (i = 0; i < PATTERN_STARS; i++, index++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawStar)];
            child->u.star.pos.vy = HORIZON_Y;
            child->u.star.pos.vx = 0;
            child->u.star.pos.vz = 0x1000;
            child->u.star.velocity.vx = g_MagicPatternX[index] << 1;
            child->u.star.velocity.vy = g_MagicPatternY[index] << 1;
            child->u.star.velocity.vz = g_MagicPatternZ[index] << 2;
            child->u.star.velocity.pad = rand() % 0x1000 + 0x800;
            child->u.star.backwards = (child->u.star.velocity.pad >> 3) & 1;
        }
        effect->u.main.next = index;
    } else if (effect->frame < 3) {
        for (i = 0; i < PATTERN_STARS; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawStar)];
            child->u.star.pos.vy = HORIZON_Y;
            child->u.star.pos.vx = 0;
            child->u.star.pos.vz = 0x1000;
            child->u.star.velocity.vx = (rand() % 0x80 - 0x40) * 2;
            child->u.star.velocity.vy = (rand() % 0x80 - 0x40) * 2;
            child->u.star.velocity.vz = ((child->u.star.velocity.vx & 0xF) + 10) * 4;
            child->u.star.velocity.pad = rand() % 0x1000 + 0x800;
            child->u.star.backwards = (child->u.star.velocity.pad >> 3) & 1;
        }
    }
    if (effect->frame >= 2) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawGlow)];
        child->u.glow.size = 0;
        child->u.glow.growth = 18;
        child->u.glow.unused16 = 0;
        bands = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateBands)];
        bands->u.bands.color = 0;
        bands->u.bands.colorStep = 0x242424;
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicBeginAnimation(void) {
    CURRENT_EFFECT->startFrame = EFFECT_DONE;
    BattleEffectRegister(MagicUpdateAttack);
}

void MagicStart(s32 targets, s32 unusedCaster) {
    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicBeginAnimation);
    g_MagicTargets = targets;
    BattleAkaoCommand(AKAO_PLAY_TWO_SOUNDS, AKAO_PAN_CENTER, 0x136, 0x137);
}
