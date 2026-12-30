#ifndef MAGIC_ALTEMA_H
#define MAGIC_ALTEMA_H

#include "effect.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    union {
        struct {
            SVECTOR pos;
            SVECTOR velocity; // pad: size
            s16 pad14;
            s16 backwards; // the order of its pictures
        } star;
        struct {
            SVECTOR pad4;
            s16 size;
            s16 depth;
            s16 x;
            s16 speed;
            s16 spacing;
            s16 last; // nothing follows it yet
        } tube;
        struct {
            SVECTOR pad4;
            s16 size;
            s16 growth;
            s16 pad10[2];
            s16 pad14;
            s16 unused16; // cleared, never read
        } glow;
        struct {
            s32 color;
            s32 colorStep;
        } bands;
        struct {
            SVECTOR pad4;
            SVECTOR padC;
            s16 pad14;
            s16 next; // star of the pattern
        } main;
        s32 pad[7];
    } u;
} HOST_SLOT MagicAltemaEffect;

// Scratchpad work area for the bands that cover the screen
typedef struct {
    OT_TYPE* ot;
    s32 pad4;
    POLY_G4* prim;
    s32 padC[12];
    s32 height;
    s32 count;
    s32 color;
} MagicBandWork;

#define FLASH_FRAMES 32 // the light fills the screen, then it clears from the horizon outwards
#define HORIZON_Y -30   // of the stars, the tubes and the glow
#define WHITE 0xFFFFFF

#define BAND_WORK ((MagicBandWork*)PSX_SCRATCHPAD(0x000))

extern MagicAltemaEffect g_BattleEffectSlots[];

void MagicDrawStar(void);
void MagicDrawTube(void);
void MagicDrawGlow(void);

#endif
