#ifndef RETAIL_MAGIC_SNOVA_H
#define RETAIL_MAGIC_SNOVA_H

#include "effect.h"

#define SKY_STARS 200

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR rotation;
    s16 duration;
    s16 variant;
    s16 scale;
    s16 pad1A;
    s16 pad1C[2];
} HOST_SLOT SuperNovaObject;

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 duration;
    s16 variant;
    s16 scale;
    s16 age;
    s16 pad1C[2];
} HOST_SLOT SuperNovaParticle;

typedef struct {
    s16 active;
    s16 frame;
    SVECTOR pos;
} SuperNovaStar;

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR rotation;
    s16 pad14;
    s16 variant;
    s16 scale;
    s16 duration;
    s16 pad1C[2];
} HOST_SLOT SuperNovaFragment;

extern SVECTOR g_SuperNovaSky[SKY_STARS];
extern s16 g_SuperNovaStarStyle[SKY_STARS];
extern s16 g_SuperNovaSkyActive;
extern BattleModelSub g_BattleStageBones[10];
extern s16 g_SuperNovaFaceCount;
extern s16* g_SuperNovaFaceOrder;
extern s16* g_SuperNovaFaceAge;
extern SVECTOR* g_SuperNovaFaceOffset;
extern SVECTOR* g_SuperNovaFaceVelocity;

void MagicSetViewScale(SVECTOR* pos, SVECTOR* angles, VECTOR* scale, s32 depthBias);
void MagicSetSuperNovaFaceVelocities(s32* model, s16 divisor);
void MagicDampSuperNovaFaces(void);
void* MagicAddSuperNovaFragments(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* prim, SVECTOR* offsets, s16* age,
                                 MATRIX* view);
void MagicDrawSuperNovaParticle(void);
void MagicWaitForSuperNova(void);
void MagicRunSuperNova(void);
void MagicStartSuperNovaSort(s32* model, SVECTOR* origin);
void MagicBreakSuperNovaRings(void);
void MagicSeedSuperNovaSky(void);
void MagicDrawSuperNovaSky(void);
void MagicDrawSuperNovaBackdrop(void);
void* MagicAddRingFaces(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* prim, SVECTOR* offsets, s16* age,
                        BattleModelSub* bone);

#endif
