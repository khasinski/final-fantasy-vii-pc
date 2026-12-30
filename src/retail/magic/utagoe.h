#ifndef MAGIC_UTAGOE_H
#define MAGIC_UTAGOE_H

#include "effect.h"

// Musical notes that fly from an enemy to its targets and hurt them. No attack uses it: it is number 116 of the
// effects for the enemies, and no attack in SCENE.BIN has that number.

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;      // pad: the last step of the swing
    SVECTOR velocity; // pad: what is added to angle
    s16 scale;
    s16 growth;
    s16 swing;
    s16 angle;
    s16 pad1C[2];
} HOST_SLOT MagicNoteEffect;

// Where the notes fly to: a box around the targets.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 radius; // half the width
    s16 width;
    s16 bottom; // of the box, below pos
    s16 height;
    s16 scale;
    s16 pad16[5];
} HOST_SLOT MagicSongEffect;

extern MagicNoteEffect g_BattleEffectSlots[];

void MagicDrawNote(void);

#endif
