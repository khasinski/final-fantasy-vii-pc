#ifndef RETAIL_MAGIC_CLUB2_H
#define RETAIL_MAGIC_CLUB2_H

#include "effect.h"
#include "card.h"

// The strong form of the Club card: a light over the caster, where the card came from, sends rays to the target, and
// clubs that fly to places around it and burst into rings.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;      // pad holds the frames a club flies
    SVECTOR velocity; // of a ray: its end. pad holds the shape of a club
    s16 pitch;        // of a ring: around the vertical axis
    s16 pitchSpin;
    s16 roll; // of the glow: around the vertical axis
    s16 rollSpin;
    s16 size;   // of the whole: how far from the target things land
    s16 growth; // of a club: in a frame, of a ring: its height
} HOST_SLOT MagicClubEffect;

// card.h declares the slots as those of the card, whose trigger is in the same file.
#define CLUB_EFFECTS ((MagicClubEffect*)g_BattleEffectSlots)

extern s32 g_MagicRingModel[];
extern s32* g_MagicRockModels[6];

void MagicDrawRing(void);
void MagicDrawRock(void);

#endif
