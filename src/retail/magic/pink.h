#ifndef RETAIL_MAGIC_PINK_H
#define RETAIL_MAGIC_PINK_H

#include "spark_beam.h"

#define DROP_COUNT 150

// Frames of the attack: the beam reaches the targets, discs of light widen at them, then they are hit.
#define DISCS_FRAME 48
#define HIT_FRAME 80
#define ATTACK_FRAMES 110
#define FLASH_FADE_FRAMES 16 // the screen turns pink in this time
#define FLASH_OUT_FRAME 95

#define DROP_FRAMES 30
#define DROP_FADE_FRAMES 8
#define DISC_FRAMES 40
#define DISC_DROP_FRAMES 20 // a drop leaps out in each

// The "drops" are discs with a dark core and hearts. They have slots of their own, laid out like those of the effects.
typedef struct {
    s16 startFrame; // 1 while in use, EFFECT_DONE at its end
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 pad14;
    s16 kind; // 0: a disc, 1: a heart, twice as large
    s16 pad18[2];
    s16 pad1C[2];
} MagicDrop;

MagicDrop g_MagicDrops[DROP_COUNT];
s16 g_MagicDropIndex;

s16 MagicAddDrop(void);
void MagicDrawDrop(void);
void MagicDrawDisc(void);

#endif
