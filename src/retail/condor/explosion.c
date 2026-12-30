//! PSYQ=3.3
#include "condor.h"

// The tables of the frames have three numbers for each one: how it is drawn, its time in frames of the screen and its
// image. The step goes up before its row is read, so nothing reads the first row. With an array of rows or of a struct
// the code differs.
#define CONDOR_FRAME_NUMBERS 3
#define CONDOR_SOLID 0
#define CONDOR_ADDED 1      // to the background
#define CONDOR_ADDED_THIN 4 // a quarter of it

// The images stand in two rows of four, 64 by 32.
#define CONDOR_PUT_BLAST(poly, explosion, top)                                                     \
    (poly)->u0 = ((explosion)->image & 3) << 6;                                                    \
    (poly)->v0 = ((explosion)->image & 4) * 8 + (top);                                             \
    (poly)->u1 = (((explosion)->image & 3) << 6) + 63;                                             \
    (poly)->v1 = ((explosion)->image & 4) * 8 + (top);                                             \
    (poly)->u2 = ((explosion)->image & 3) << 6;                                                    \
    (poly)->v2 = ((explosion)->image & 4) * 8 + (top) + 31;                                        \
    (poly)->u3 = (((explosion)->image & 3) << 6) + 63;                                             \
    (poly)->v3 = ((explosion)->image & 4) * 8 + (top) + 31;                                        \
    (poly)->x0 = (explosion)->x + CONDOR_GEOM_X - 32;                                              \
    (poly)->y0 = (explosion)->y + CONDOR_GEOM_Y - 16;                                              \
    (poly)->x1 = (explosion)->x + CONDOR_GEOM_X + 32;                                              \
    (poly)->y1 = (explosion)->y + CONDOR_GEOM_Y - 16;                                              \
    (poly)->x2 = (explosion)->x + CONDOR_GEOM_X - 32;                                              \
    (poly)->y2 = (explosion)->y + CONDOR_GEOM_Y + 16;                                              \
    (poly)->x3 = (explosion)->x + CONDOR_GEOM_X + 32;                                              \
    (poly)->y3 = (explosion)->y + CONDOR_GEOM_Y + 16

// Goes on with the frames of an explosion and draws it. An inline function gives other code.
#define CONDOR_STEP_BLAST(poly, explosion, clutY, top)                                             \
    step = explosion->step;                                                                        \
    if (step >= 0x40) {                                                                            \
        explosion->step = CONDOR_NO_EXPLOSION;                                                     \
        explosion->timer = 0;                                                                      \
    } else if (step < 11) {                                                                        \
        if (explosion->timer == 0) {                                                               \
            explosion->step++;                                                                     \
            explosion->timer = frames[explosion->step * CONDOR_FRAME_NUMBERS + 1] - 1;             \
            explosion->image = frames[explosion->step * CONDOR_FRAME_NUMBERS + 2];                 \
            poly->clut = GetClut(CONDOR_FX_VRAM_X, clutY);                                         \
        } else {                                                                                   \
            explosion->timer--;                                                                    \
        }                                                                                          \
        blend = frames[explosion->step * CONDOR_FRAME_NUMBERS];                                    \
        if (blend == CONDOR_SOLID) {                                                               \
            SetSemiTrans(poly, 0);                                                                 \
        }                                                                                          \
        if (blend == CONDOR_ADDED) {                                                               \
            SetSemiTrans(poly, 1);                                                                 \
            poly->tpage = GetTPage(0, 1, CONDOR_FX_VRAM_X, 0);                                     \
        }                                                                                          \
        if (blend == CONDOR_ADDED_THIN) {                                                          \
            SetSemiTrans(poly, 1);                                                                 \
            poly->tpage = GetTPage(0, 3, CONDOR_FX_VRAM_X, 0);                                     \
        }                                                                                          \
        CONDOR_PUT_BLAST(poly, explosion, top);                                                    \
        AddPrim(&g_CondorDrawBuf->ot[0], poly);                                                    \
    } else {                                                                                       \
        explosion->step++;                                                                         \
    }

// Hurts the enemies in a box around an explosion, with a unit that is there only for this and a u16 of the name z.
// An inline function gives other code.
#define CONDOR_HURT_AROUND(blast, explosion, boxWidth)                                             \
    (blast).pos.vx = (explosion)->x + CONDOR_MIDDLE_X;                                             \
    (blast).pos.vy = (explosion)->y + CONDOR_MIDDLE_Y + 16;                                        \
    z = (explosion)->z;                                                                            \
    (blast).width = boxWidth;                                                                      \
    (blast).height = 32;                                                                           \
    (blast).pos.vz = z;                                                                            \
    (blast).attack = (explosion)->attack;                                                          \
    (blast).unitClass = (explosion)->unitClass;                                                    \
    CondorHitEnemies(&(blast))

// Draws an explosion, which hurts the enemies around it once, after its last row.
void CondorDrawExplosion(POLY_FT4* poly, CondorExplosion* explosion) {
    CondorUnit blast;
    s16 frames[] = {
        CONDOR_ADDED_THIN, 1, 0,
        CONDOR_ADDED, 1, 0,
        CONDOR_SOLID, 1, 0,
        CONDOR_SOLID, 2, 1,
        CONDOR_SOLID, 2, 2,
        CONDOR_SOLID, 2, 3,
        CONDOR_SOLID, 4, 4,
        CONDOR_SOLID, 6, 5,
        CONDOR_SOLID, 6, 6,
        CONDOR_ADDED, 6, 7,
        CONDOR_ADDED_THIN, 6, 7,
        CONDOR_ADDED_THIN, 1, 7,
    };
    s16 blend;
    u32 step;
    u16 z;

    CONDOR_STEP_BLAST(poly, explosion, CONDOR_UI_CLUT_Y + 1, 0);
    if (explosion->step == 12) {
        CONDOR_HURT_AROUND(blast, explosion, 64);
    }
}

// The same for a plain catapult, with other images and colors. It hurts in a box of half the width, during the last row
// but one, which takes two frames.
void CondorDrawSmallExplosion(POLY_FT4* poly, CondorExplosion* explosion) {
    CondorUnit blast;
    s16 frames[] = {
        CONDOR_ADDED_THIN, 1, 0,
        CONDOR_SOLID, 1, 0,
        CONDOR_SOLID, 1, 0,
        CONDOR_SOLID, 2, 1,
        CONDOR_ADDED_THIN, 2, 2,
        CONDOR_ADDED_THIN, 2, 3,
        CONDOR_ADDED_THIN, 4, 4,
        CONDOR_ADDED_THIN, 6, 5,
        CONDOR_ADDED_THIN, 6, 6,
        CONDOR_ADDED_THIN, 3, 7,
        CONDOR_ADDED_THIN, 2, 7,
        CONDOR_ADDED_THIN, 1, 7,
    };
    s16 blend;
    u32 step;
    u16 z;

    CONDOR_STEP_BLAST(poly, explosion, CONDOR_UI_CLUT_Y + 3, 0x40);
    if (explosion->step == 10) {
        CONDOR_HURT_AROUND(blast, explosion, 32);
    }
}

// Starts an explosion where a bomb or a shell is. The result is 0 when there is no place for one.
s32 CondorAddExplosion(CondorUnit* unit) {
    s16 i;
    u16 x;
    CondorExplosion* explosion;

    explosion = g_CondorExplosions;
    for (i = 0; i < CONDOR_EXPLOSIONS; i++, explosion++) {
        if (explosion->step == CONDOR_NO_EXPLOSION) {
            x = unit->pos.vx;
            CONDOR_STOP_SOUND_CHANNEL(CONDOR_SOUND_CHANNEL2);
            g_CondorSoundCmd = CONDOR_SOUND_CHANNEL2;
            g_CondorSoundId = CONDOR_SOUND_EXPLOSION;
            g_CondorSoundParam1 = CONDOR_PAN(x);
            AkaoExec();
            g_CondorExplosions[i].step = 0;
            g_CondorExplosions[i].x = unit->view.vx;
            g_CondorExplosions[i].y = unit->view.vy;
            g_CondorExplosions[i].z = unit->view.vz;
            g_CondorExplosions[i].attack = unit->attack;
            g_CondorExplosions[i].unitClass = unit->unitClass;
            return 1;
        }
    }
    return 0;
}
