//! PSYQ=3.3 CC1=2.6.3
#include "kyogiri.h"

extern SpriteAnim g_MagicFirstCut;
extern SpriteAnim g_MagicSecondCut;
extern SpriteAnim g_MagicThirdCut;

// One of the pictures a cut leaves when it bursts: the later ones are larger, turned further and gone sooner.
void MagicDrawFlash(void) {
    MagicSlashEffect* effect = CURRENT_EFFECT;
    SpriteRenderDesc sprite;
    VECTOR scale;
    MATRIX matrix;
    SVECTOR rotation;

    sprite.frames = effect->frames;
    sprite.frameIndex = 0;
    sprite.color.r = sprite.color.g = sprite.color.b = -(effect->frame << 7) / FLASH_FRAMES + 0x80;
    sprite.color.cd = PRIM_POLY_FT4 | PRIM_TRANS;
    scale.vx = scale.vy = scale.vz = effect->startFrame * 0x6FFF / FLASH_COUNT + 0x1000;
    rotation.vx = rotation.vy = 0;
    rotation.vz = effect->startFrame * 256;
    RotMatrixYXZ(&rotation, &matrix);
    ScaleMatrix(&matrix, &scale);
    BattleSetMatrixPosition(&effect->pos, effect->depth, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&sprite, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame >= FLASH_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A cut comes down on the target from four times its size. The three stay there, as the character for "kyo", and burst
// together.
void MagicDrawCut(void) {
    MagicSlashEffect* effect = CURRENT_EFFECT;
    MagicSlashEffect* flash;
    SpriteRenderDesc sprite;
    VECTOR scale; // unused, like the two below: left over, MagicDrawFlash turns and scales its sprite with them
    MATRIX matrix;
    SVECTOR rotation;
    s32 frame;

    sprite.frames = effect->frames;
    sprite.frameIndex = 0;
    if (effect->frame < 4) {
        sprite.color.r = sprite.color.g = sprite.color.b = effect->frame * 32;
        sprite.color.cd = PRIM_POLY_FT4 | PRIM_TRANS;
        // the cast is needed by the compiler
        BattleSetBillboardMatrix(&effect->pos, (s16)(-(effect->frame * 0x3000) / 4 + 0x4000), effect->depth);
        g_MagicPrimBuffer = BattleSpriteAnimAdd(&sprite, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    } else {
        frame = effect->frame + effect->startFrame;
        if (frame < CUT_FRAMES) {
            sprite.color.r = sprite.color.g = sprite.color.b = 0x80;
            sprite.color.cd = PRIM_POLY_FT4 | PRIM_TRANS;
            BattleSetBillboardMatrix(&effect->pos, 0x1000, effect->depth);
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&sprite, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
        } else {
            frame -= CUT_FRAMES;
            if (frame < FLASH_COUNT) {
                if (!g_BattlePaused) {
                    flash = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlash)];
                    flash->frame = frame * 3 / 4;
                    flash->pos = effect->pos;
                    flash->frames = effect->frames;
                    flash->startFrame = frame;
                    flash->depth = effect->depth;
                }
            } else {
                effect->startFrame = EFFECT_DONE;
                return;
            }
        }
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

#define SPAWN_CUT(anim)                                                                                                \
    cut = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCut)];                                                    \
    cut->frames = &anim;                                                                                               \
    cut->startFrame = effect->frame;                                                                                   \
    cut->pos = effect->pos;                                                                                            \
    cut->depth = effect->depth

void MagicUpdateCuts(void) {
    MagicSlashEffect* effect = CURRENT_EFFECT;
    MagicSlashEffect* cut;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == FIRST_CUT) {
        SPAWN_CUT(g_MagicFirstCut);
    }
    if (effect->frame == FIRST_CUT + CUT_SOUND_DELAY) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), SFX_SWORD_HIT);
    }
    if (effect->frame == SECOND_CUT) {
        SPAWN_CUT(g_MagicSecondCut);
    }
    if (effect->frame == SECOND_CUT + CUT_SOUND_DELAY) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), SFX_SWORD_HIT);
    }
    if (effect->frame == THIRD_CUT) {
        SPAWN_CUT(g_MagicThirdCut);
    }
    if (effect->frame == THIRD_CUT + CUT_SOUND_DELAY) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), SFX_SWORD_CRIT);
    }
    if (effect->frame == CUT_FRAMES) {
        BattleQueueTargetImpact(effect->target);
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x21);
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicSpawnCuts(s32 target, s32 caster) {
    MagicSlashEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateCuts)];

    effect->target = target;
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->pos);
    effect->depth = -g_BattleModels[target].collisionRadius;
}
