//! PSYQ=3.3 CC1=2.6.3
#include "gospel.h"
#include "effect_prims.h"

extern MATRIX g_MagicSplashPlace;
extern MATRIX* g_MagicSplashMatrix;
extern SpriteRenderDesc g_MagicSplash;

#define RAIN_RATE (16 * ONE_PIECE) // drops a frame
#define GROW_FRAMES 22
#define RAIN_FRAMES 18
#define STOP_FRAMES 20

typedef struct {
    SVECTOR next;
    s32 otz;
    s32 p;
    s32 flag;
} MagicDropWork;

extern MagicDropWork* g_MagicDropWork;

void MagicDrawSplash(MagicParticle* splash) {
    g_MagicSplashPlace.t[0] = splash->pos.vx;
    g_MagicSplashPlace.t[2] = splash->pos.vz;
    CompMatrix(&g_MagicView, &g_MagicSplashPlace, g_MagicSplashMatrix);
    SetRotMatrix(g_MagicSplashMatrix);
    SetTransMatrix(g_MagicSplashMatrix);
    g_MagicSplash.frameIndex = splash->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSplash, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        splash->frame++;
        if (splash->frame >= (u8)g_MagicSplashFrames.frameCount) {
            splash->startFrame = EFFECT_DONE;
        }
    }
}

// A line from this place to the next; on the ground it turns into a splash.
void MagicDrawDrop(MagicParticle* drop) {
    MagicParticle* splash;
    LINE_G2* prim;

    g_MagicDropWork->next.vx = drop->pos.vx + drop->velocity.vx;
    g_MagicDropWork->next.vy = drop->pos.vy + drop->velocity.vy;
    g_MagicDropWork->next.vz = drop->pos.vz + drop->velocity.vz;
    if (g_MagicDropWork->next.vy > 0) {
        splash = MagicAddParticle(MagicDrawSplash);
        splash->pos.vx = g_MagicDropWork->next.vx;
        splash->pos.vy = 0;
        splash->pos.vz = g_MagicDropWork->next.vz;
        drop->startFrame = EFFECT_DONE;
        return;
    }
    SetRotMatrix(&g_MagicView);
    SetTransMatrix(&g_MagicView);
    prim = g_MagicPrimBuffer;
    g_MagicDropWork->otz =
        RotTransPers3(&drop->pos, &g_MagicDropWork->next, &g_MagicDropWork->next, (s32*)&prim->x0, (s32*)&prim->x1,
                      (s32*)&prim->x1, &g_MagicDropWork->p, &g_MagicDropWork->flag);
    if (!(g_MagicDropWork->flag & GTE_CLIP_FLAGS)) {
        setlen(prim, 4);
        PRIM_WORD(prim->r0) = G2_CODE_TRANS | 0x202020;
        PRIM_WORD(prim->r1) = 0x606060;
        AddPrim(&g_CurrentDb->ot[g_MagicDropWork->otz >> 2], prim);
        g_MagicPrimBuffer = prim + 1;
    }
    if (!g_BattlePaused) {
        drop->pos.vx = g_MagicDropWork->next.vx;
        drop->pos.vy = g_MagicDropWork->next.vy;
        drop->pos.vz = g_MagicDropWork->next.vz;
    }
}

// The rain grows, stays and stops again. While it stops, it falls closer to the middle.
void MagicAddRain(void) {
    MagicGospelEffect* effect = CURRENT_EFFECT;
    MagicParticle* drop;
    s32 frame;
    s32 rate;
    s32 shift;

    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame < GROW_FRAMES) {
            shift = 0;
            frame = frame * 0x1000 / GROW_FRAMES;
            rate = frame * RAIN_RATE >> 12;
        } else if ((frame -= GROW_FRAMES) < RAIN_FRAMES) {
            rate = RAIN_RATE;
            shift = 0;
        } else {
            frame -= RAIN_FRAMES;
            if (frame >= STOP_FRAMES) {
                effect->startFrame = EFFECT_DONE;
                return;
            }
            shift = 1;
            frame = frame * 0x1000 / STOP_FRAMES;
            rate = (FP12_ONE - frame) * RAIN_RATE >> 12;
        }
        for (ADD_FRACTION(rate, effect->frame); rate >= ONE_PIECE;) {
            rate -= ONE_PIECE;
            drop = MagicAddParticle(MagicDrawDrop);
            drop->pos.vx = (rand() % 4000 - 2000) >> shift;
            drop->pos.vy = rand() % 500 - 5000;
            drop->pos.vz = (rand() % 4000 - 2000) >> shift;
            drop->velocity.vx = 0;
            drop->velocity.vy = 500;
            drop->velocity.vz = -50;
        }
        effect->frame++;
    }
}
