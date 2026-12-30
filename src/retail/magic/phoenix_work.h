#ifndef MAGIC_PHOENIX_WORK_H
#define MAGIC_PHOENIX_WORK_H

// In the scratchpad
typedef struct {
    SVECTOR point; // of a light: its place; of a spark of the burst: first the angles, then the direction
    VECTOR world;
    MATRIX matrix;
    s32 flag;
} MagicWork;

#define BURST_SPARKS 100

typedef struct {
    SVECTOR pos;
    SVECTOR velocity;
    s32 scale;
} MagicBurstSpark;

MagicBurstSpark* g_MagicBurst; // BURST_SPARKS of them, over g_MagicTextures, which are no longer needed

#endif
