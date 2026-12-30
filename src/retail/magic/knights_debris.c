//! PSYQ=3.3 CC1=2.6.3
#include "knights.h"
#include "effect_data.h"

#define DEBRIS_TPAGE TPAGE(2, 1, 832, 0)
#define GROUND_RADIUS 0x1200
#define GROUND_TEXTURE_SIZE 189

typedef struct {
    s16 size; // in pixels; EFFECT_DONE at the end, in the place of startFrame
    s16 frame;
    SVECTOR pos;
    SVECTOR vel;
    u8 pad14[0xA];
    u8 u;
    u8 v;
} HOST_SLOT KnightDebrisEffect;

extern KnightDebrisEffect g_BattleEffectSlots[];
extern ProjectWork* g_MagicDebrisWork;
extern s32 g_MagicDebrisAmount;

// The height of the sunken ground at a distance from its centre. Original bug: MagicUpdateFallingTarget has divided the
// distance by 48 already, so that every target sinks as if it stood in the middle.
s32 MagicGetGroundHeight(s32 distance) {
    s32 ring;
    s32 inner;
    s32 outer;

    distance /= 48; // a ring is six of these units wide
    ring = distance / 6;
    if (ring < PORTAL_RINGS) {
        inner = g_MagicPortalMesh->verts[ring][0].vy;
        outer = g_MagicPortalMesh->verts[ring + 1][0].vy;
        return LERP(inner, outer, ((distance - ring * 6) << 12) / 6);
    }
    return 0;
}

// A bit of the ground, with a texture from the stage picture. The original takes it from the place of the spawner, so
// that all bits look the same.
void MagicDrawDebris(void) {
    KnightDebrisEffect* effect = CURRENT_EFFECT;
    POLY_FT4* poly = g_BattlePrim;
    s32 frame = effect->frame;
    s32 grey;
    s32 size;
    u16 x;
    u16 y;
    u8 u;
    u8 v;

    if (frame < 5) {
        PRIM_WORD(poly->r0) = FT4_GREY;
    } else if ((frame -= 5) < 5) {
        grey = ((FP12_ONE - (frame << 12) / 5) * 0x80) >> 12;
        PRIM_WORD(poly->r0) = FT4_CODE_TRANS | grey | grey << 8 | grey << 16;
    } else {
        effect->size = EFFECT_DONE;
        return;
    }

    SetRotMatrix(&g_MagicView);
    SetTransMatrix(&g_MagicView);
    g_MagicDebrisWork->otz =
        RotTransPers(&effect->pos, (s32*)&poly->x0, &g_MagicDebrisWork->p, &g_MagicDebrisWork->flag);
    if (!(g_MagicDebrisWork->flag & GTE_CLIP_FLAGS)) {
        size = effect->size;
        setlen(poly, 9);
        poly->x2 = x = poly->x0;
        poly->x1 = poly->x3 = x + size;
        poly->y1 = y = poly->y0;
        poly->y2 = poly->y3 = y + size;
        poly->u0 = poly->u2 = u = effect->u;
        poly->u1 = poly->u3 = u + size;
        poly->v0 = poly->v1 = v = effect->v;
        poly->v2 = poly->v3 = v + size;
        poly->tpage = DEBRIS_TPAGE;
        AddPrim(&g_CurrentDb->ot[g_MagicDebrisWork->otz >> 2], poly);
        g_BattlePrim = poly + 1;
    }

    if (!g_BattlePaused) {
        effect->frame++;
        effect->pos.vx += effect->vel.vx;
        effect->pos.vy += effect->vel.vy;
        effect->pos.vz += effect->vel.vz;
        effect->vel.vx = (effect->vel.vx * 13) >> 4;
        effect->vel.vy = (effect->vel.vy * 13) >> 4;
        effect->vel.vz = (effect->vel.vz * 13) >> 4;
    }
}

// Original quirk: g_MagicDebrisAmount is accumulated but never read; the loop drains rate directly, dropping the
// fractional remainder (rate & 0xFF) each frame.
void MagicSpawnDebris(void) {
    KnightDebrisEffect* effect = CURRENT_EFFECT;
    KnightDebrisEffect* debris;
    s32 frame;
    s32 rate;
    s32 angle;
    s32 radius;
    s32 z;

    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame < 10) {
            rate = 0x700;
        } else if ((frame -= 10) < 30) {
            rate = ((FP12_ONE - (frame << 12) / 30) * 0x700) >> 12;
        } else {
            effect->size = EFFECT_DONE;
            return;
        }
        g_MagicDebrisAmount += rate;
        while (rate >= ONE_PIECE) {
            rate -= ONE_PIECE;
            debris = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDebris)];
            debris->size = (rand() & 1) + 1;
            angle = rand() & 0x7FF; // original quirk: half a turn, so all bits start on the side of positive x
            radius = ((MagicEaseCamera(rand() & 0xFFF, 0x1FF) * 0x800) >> 12) + 0x800;
            radius = (radius * GROUND_RADIUS) >> 12;
            debris->pos.vx = (rsin(angle) * radius) >> 12;
            debris->pos.vy = MagicGetGroundHeight(radius);
            z = (rcos(angle) * radius) >> 12;
            debris->vel.vx = (debris->pos.vx * 0x40) >> 12;
            debris->pos.vz = z;
            debris->vel.vy = -(rand() % 100 + 200);
            debris->vel.vz = (debris->pos.vz * 0x40) >> 12;
            debris->u = ((effect->pos.vx + GROUND_RADIUS) * GROUND_TEXTURE_SIZE) / (GROUND_RADIUS * 2);
            debris->v = ((effect->pos.vz + GROUND_RADIUS) * GROUND_TEXTURE_SIZE) / (GROUND_RADIUS * 2);
        }
        effect->frame++;
    }
}
