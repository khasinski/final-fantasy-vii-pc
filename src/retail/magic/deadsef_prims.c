//! PSYQ=3.3 CC1=2.6.3
#include "model_prims.h"
#include "deadsef.h"
#include "effect_prims.h"
#include <inline_o.h>

extern SVECTOR* g_MagicCorners;

#define ADD_CORNER(out, corner, pos)                                                                                   \
    (out).vx = (corner).vx + (pos)->vx;                                                                                \
    (out).vy = (corner).vy + (pos)->vy;                                                                                \
    (out).vz = (corner).vz + (pos)->vz

// Draws the faces of a model like BattleModelAddPrims, but every face has its own corners,
// place and brightness. The three lists run on from model to model.
void* MagicAddShardPrims(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* buffer, MagicShard** shards,
                         SVECTOR** places, s16** fades) {
    s32 flag;
    s32 otz;
    u32 rgb;
    s32 i;
    s32 count;
    ModelFacePtr face;
    POLY_FT3* ft3;
    POLY_FT4* ft4;
    POLY_G3* g3;
    POLY_G4* g4;
    MagicShard* shard;
    SVECTOR* pos;
    s16* fade;
    SVECTOR* corners;
    u8* pool;
    u16 tpage;

    shard = *shards;
    pos = *places;
    fade = *fades;
    pool = MODEL_POOL(desc->model);
    face.list = (s16*)(pool + desc->model[0]);
    count = *face.list++;
    tpage = desc->tpage | (*face.list++ & MODEL_TPAGE_MASK);

    ft3 = buffer;
    for (i = 0; i < count; i++) {
        corners = g_MagicCorners;
        ADD_CORNER(corners[0], shard->corners[0], pos);
        ADD_CORNER(corners[1], shard->corners[1], pos);
        ADD_CORNER(corners[2], shard->corners[2], pos);
        gte_ldv3(&g_MagicCorners[0], &g_MagicCorners[1], &g_MagicCorners[2]);
        gte_rtpt();
        shard++;
        pos++;
        gte_stflg(&flag);
        if (!(flag & GTE_CLIP_FLAGS)) {
            gte_avsz3();
            setlen(ft3, 7);
            gte_stotz(&otz);
            addPrim(&ot[otz >> (14 - shift)], ft3);
            gte_stsxy3(&ft3->x0, &ft3->x1, &ft3->x2);
            PRIM_WORD(ft3->u0) = face.ft3->uv0;
            PRIM_HALF(ft3->u1) = face.ft3->uv1;
            PRIM_HALF(ft3->u2) = face.ft3->uv2;
            ft3->tpage = tpage;
            if (desc->flags & MODEL_DEPTH_CUE) {
                rgb = PRIM_HALF(face.ft3->grey) & 0xFF; // read together with attr
                rgb = MODEL_GREY(PRIM_POLY_FT3, rgb);
                if (*fade != 0) {
                    gte_ldrgb(&rgb);
                    gte_lddp(*fade);
                    gte_dpcs();
                    gte_strgb(&ft3->r0);
                    ft3->code = PRIM_POLY_FT3;
                } else {
                    PRIM_WORD(ft3->r0) = rgb;
                }
            } else {
                // Not set here, unlike below.
                PRIM_WORD(ft3->r0) = MODEL_GREY(PRIM_POLY_FT3, rgb);
            }
            if (desc->flags & MODEL_SEMI_TRANS) {
                ft3->code |= PRIM_TRANS;
            }
            ft3++;
        }
        fade++;
        face.ft3++;
    }

    count = *face.list;
    face.list += 2;
    ft4 = (POLY_FT4*)ft3;
    for (i = 0; i < count; i++) {
        corners = g_MagicCorners;
        ADD_CORNER(corners[0], shard->corners[0], pos);
        ADD_CORNER(corners[1], shard->corners[1], pos);
        ADD_CORNER(corners[2], shard->corners[2], pos);
        gte_ldv3(&g_MagicCorners[0], &g_MagicCorners[1], &g_MagicCorners[2]);
        gte_rtpt();
        gte_stflg(&flag);
        if (!(flag & GTE_CLIP_FLAGS)) {
            gte_stsxy3(&ft4->x0, &ft4->x1, &ft4->x2);
            corners = g_MagicCorners;
            ADD_CORNER(corners[2], shard->corners[3], pos);
            corners += 2;
            gte_ldv0(corners);
            gte_rtps();
            gte_stsxy(&ft4->x3);
            gte_avsz4();
            gte_stotz(&otz);
            setlen(ft4, 9);
            addPrim(&ot[otz >> (14 - shift)], ft4);
            PRIM_WORD(ft4->u0) = face.ft4->uv0;
            PRIM_HALF(ft4->u1) = face.ft4->uv1;
            PRIM_HALF(ft4->u2) = face.ft4->uv2;
            PRIM_HALF(ft4->u3) = face.ft4->uv3;
            ft4->tpage = tpage;
            if (desc->flags & MODEL_DEPTH_CUE) {
                rgb = face.ft4->grey;
                rgb = MODEL_GREY(PRIM_POLY_FT4, rgb);
                if (*fade != 0) {
                    gte_ldrgb(&rgb);
                    gte_lddp(*fade);
                    gte_dpcs();
                    gte_strgb(&ft4->r0);
                    ft4->code = PRIM_POLY_FT4;
                } else {
                    PRIM_WORD(ft4->r0) = rgb;
                }
            } else {
                rgb = (u8)desc->color;
                PRIM_WORD(ft4->r0) = MODEL_GREY(PRIM_POLY_FT4, rgb);
            }
            if (desc->flags & MODEL_SEMI_TRANS) {
                ft4->code |= PRIM_TRANS;
            }
            ft4++;
        }
        shard++;
        pos++;
        fade++;
        face.ft4++;
    }

    count = *face.list;
    face.list += 2;
    g3 = (POLY_G3*)ft4;
    for (i = 0; i < count; i++) {
        corners = g_MagicCorners;
        ADD_CORNER(corners[0], shard->corners[0], pos);
        ADD_CORNER(corners[1], shard->corners[1], pos);
        ADD_CORNER(corners[2], shard->corners[2], pos);
        gte_ldv3(&g_MagicCorners[0], &g_MagicCorners[1], &g_MagicCorners[2]);
        gte_rtpt();
        shard++;
        pos++;
        gte_stflg(&flag);
        if (!(flag & GTE_CLIP_FLAGS)) {
            gte_avsz3();
            setlen(g3, 6);
            gte_stotz(&otz);
            addPrim(&ot[otz >> (14 - shift)], g3);
            gte_stsxy3(&g3->x0, &g3->x1, &g3->x2);
            if (*fade != 0) {
                gte_ldrgb3(&face.g3->rgb0, &face.g3->rgb1, &face.g3->rgb2);
                gte_lddp(*fade);
                gte_dpct();
                gte_strgb3(&g3->r0, &g3->r1, &g3->r2);
                g3->code = PRIM_POLY_G3;
            } else {
                PRIM_WORD(g3->r0) = face.g3->rgb0;
                PRIM_WORD(g3->r1) = face.g3->rgb1;
                PRIM_WORD(g3->r2) = face.g3->rgb2;
            }
            if (desc->flags & MODEL_SEMI_TRANS) {
                g3->code |= PRIM_TRANS;
            }
            g3++;
        }
        fade++;
        face.g3++;
    }

    count = *face.list;
    face.list += 2;
    g4 = (POLY_G4*)g3;
    for (i = 0; i < count; i++) {
        corners = g_MagicCorners;
        ADD_CORNER(corners[0], shard->corners[0], pos);
        ADD_CORNER(corners[1], shard->corners[1], pos);
        ADD_CORNER(corners[2], shard->corners[2], pos);
        gte_ldv3(&g_MagicCorners[0], &g_MagicCorners[1], &g_MagicCorners[2]);
        gte_rtpt();
        gte_stflg(&flag);
        if (!(flag & GTE_CLIP_FLAGS)) {
            gte_stsxy3(&g4->x0, &g4->x1, &g4->x2);
            corners = g_MagicCorners;
            ADD_CORNER(corners[2], shard->corners[3], pos);
            corners += 2;
            gte_ldv0(corners);
            gte_rtps();
            gte_stsxy(&g4->x3);
            gte_avsz4();
            gte_stotz(&otz);
            setlen(g4, 8);
            addPrim(&ot[otz >> (14 - shift)], g4);
            if (*fade != 0) {
                gte_ldrgb3(&face.g4->rgb0, &face.g4->rgb1, &face.g4->rgb2);
                gte_lddp(*fade);
                gte_dpct();
                gte_strgb3(&g4->r0, &g4->r1, &g4->r2);
                gte_ldrgb(&face.g4->rgb3);
                gte_lddp(*fade);
                gte_dpcs();
                gte_strgb(&g4->r3);
                g4->code = PRIM_POLY_G4;
            } else {
                PRIM_WORD(g4->r0) = face.g4->rgb0;
                PRIM_WORD(g4->r1) = face.g4->rgb1;
                PRIM_WORD(g4->r2) = face.g4->rgb2;
                PRIM_WORD(g4->r3) = face.g4->rgb3;
            }
            if (desc->flags & MODEL_SEMI_TRANS) {
                g4->code |= PRIM_TRANS;
            }
            g4++;
        }
        shard++;
        pos++;
        fade++;
        face.g4++;
    }
    *shards = shard;
    *places = pos;
    *fades = fade;
    return g4;
}
