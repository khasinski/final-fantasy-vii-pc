#ifndef MAGIC_ITO_H
#define MAGIC_ITO_H

#include "effect.h"

// Threads are spat at the target and wind around it.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of a thread; of the attack: where the target is; of the spit: its rotation
    s16 angle;
    s16 kind;   // of a thread: how fast it turns; of a web: its animation
    s16 radius; // of a thread, around pos
    s16 swing;  // the largest radius on the way
    s16 target;
    s16 pad1E;
} HOST_SLOT MagicThreadEffect;

#define LINE_COUNT 200
#define LINE_FRAMES 10
#define THREAD_COUNT 20
#define THREAD_FRAMES 40
#define THREAD_FLIGHT 10 // frames until a thread reaches the target and begins to wind

extern MagicThreadEffect g_BattleEffectSlots[];
extern SpriteAnim* g_MagicWebFrames[3]; // the first two are used
MagicTrailPiece g_MagicLines[LINE_COUNT];
extern s16 g_MagicTurn;
extern SpriteRenderDesc g_MagicSpit;
extern SpriteRenderDesc g_MagicWeb;

void MagicDrawSpit(void);
void MagicDrawWeb(void);
MagicTrailPiece* MagicAddLine(void);
void MagicUpdateLines(void);

#endif
