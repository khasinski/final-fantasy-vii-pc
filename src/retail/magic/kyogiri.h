#ifndef MAGIC_KYOGIRI_H
#define MAGIC_KYOGIRI_H

#include "effect.h"

// Frames of the attack
#define FIRST_CUT 5
#define SECOND_CUT 15
#define THIRD_CUT 26
#define CUT_SOUND_DELAY 4 // when it has come down to its size
#define CUT_FRAMES 37     // until the cuts burst
#define FLASH_COUNT 8     // in the burst of a cut, one a frame
#define FLASH_FRAMES 8

typedef struct {
    s16 startFrame; // of a cut: when it was made. Of a flash: its place in the burst
    s16 frame;
    s16 target;
    s16 pad06;
    SVECTOR pos;
    SpriteAnim* frames;
    s16 depth;
    s16 pad16[5];
} HOST_SLOT MagicSlashEffect;

extern MagicSlashEffect g_BattleEffectSlots[];

void MagicSpawnCuts(s32 target, s32 caster);

#endif
