//! PSYQ=3.3 CC1=2.6.3
#include "world_camera.h"
#include "world_light.h"
#include "world_math.h"
#include "world_render.h"
#include "world_terrain.h"
#include <inline_o.h>

#define SCREEN_WIDTH 320
#define TEXTURE_WIDTH 256
#define HORIZON_DISTANCE 0x4000

// Upper corners of the quads, the lower one follows each. The horizon draws two quads, or a third when the texture
// wraps twice on screen
enum { LEFT = 0, REPEAT = 2, MIDDLE = 4, RIGHT = 6, METEOR_LEFT = 8, METEOR_RIGHT = 10, NUM_CORNERS = 12 };

#define SET_CORNERS(poly, left, right)                                                                                 \
    (poly)->x0 = out[left].vx;                                                                                         \
    (poly)->x2 = out[(left) + 1].vx;                                                                                   \
    (poly)->x1 = out[right].vx;                                                                                        \
    (poly)->x3 = out[(right) + 1].vx;                                                                                  \
    (poly)->y0 = out[left].vy;                                                                                         \
    (poly)->y2 = out[(left) + 1].vy;                                                                                   \
    (poly)->y1 = out[right].vy;                                                                                        \
    (poly)->y3 = out[(right) + 1].vy

void WorldCreateSkyboxOverlayRenderBuffers(void) {
    POLY_G4* sky;
    s32 i;

    for (i = 0; i < 2; i++) {
        sky = &g_WorldSky[i];
        sky->r0 = sky->r1 = g_WorldSkyTop.r;
        sky->g0 = sky->g1 = g_WorldSkyTop.g;
        sky->b0 = sky->b1 = g_WorldSkyTop.b;
        sky->r2 = sky->r3 = g_WorldSkyBottom.r;
        sky->g2 = sky->g3 = g_WorldSkyBottom.g;
        sky->b2 = sky->b3 = g_WorldSkyBottom.b;
        setPolyG4(sky);
        SetDrawMode(&g_WorldSkyModes[i], 0, 1, 0, NULL);
    }
    g_WorldHorizonY = 0;
}

POLY_G4* WorldGetSkyboxOverlayCurrRenderBuffer(void) { return &g_WorldSky[WorldGetCurrRenderBufferId()]; }

DR_MODE* WorldGetSkyDrawMode(void) { return &g_WorldSkyModes[WorldGetCurrRenderBufferId()]; }

s32 WorldGetHorizonY(void) { return g_WorldHorizonY; }

void WorldUpdateSkyboxOverlayVertexes(s16 angle) {
    SVECTOR v;
    SVECTOR rotation;
    VECTOR out;
    MATRIX m;
    s32 y;
    POLY_G4* sky;

    sky = &g_WorldSky[WorldGetCurrRenderBufferId()];
    v.vx = 0;
    v.vz = -HORIZON_DISTANCE;
    v.vy = -g_WorldCameraTargetHeight;
    WorldRotateVectorByYAngle(&v, -angle);
    WorldSetTranslationVectorInViewSpace(&v);
    v.vx = v.vy = v.vz = 0;
    gte_ldv0(&v);
    gte_rtps();
    gte_stsxy2(&y);
    rotation.vx = rotation.vy = 0;
    y = (u16)(y >> 16) + 26;
    g_WorldHorizonY = y;
    rotation.vz = WorldGetCameraRoll();
    RotMatrix(&rotation, &m);
    SetRotMatrix(&m);
    out.vx = SCREEN_WIDTH / 2;
    out.vz = 0;
    out.vy = y;
    TransMatrix(&m, &out);
    SetTransMatrix(&m);
    v.vz = 0;
    v.vx = -180;
    v.vy = -y - 24;
    gte_ldv0(&v);
    gte_rt();
    gte_stlvnl(&out);
    sky->x0 = out.vx;
    sky->y0 = out.vy;
    v.vx = 180;
    v.vy = -y - 24;
    gte_ldv0(&v);
    gte_rt();
    gte_stlvnl(&out);
    sky->x1 = out.vx;
    sky->y1 = out.vy;
    v.vx = -180;
    v.vy = 0;
    gte_ldv0(&v);
    gte_rt();
    gte_stlvnl(&out);
    sky->x2 = out.vx;
    sky->y2 = out.vy;
    v.vx = 180;
    v.vy = 0;
    gte_ldv0(&v);
    gte_rt();
    gte_stlvnl(&out);
    sky->x3 = out.vx;
    sky->y3 = out.vy;
}

void WorldInitOverlayTexturePrims(void) {
    POLY_FT4* poly;
    s32 i;

    for (i = 0; i < 2; i++) {
        for (poly = g_WorldHorizon[i]; poly < g_WorldHorizon[i + 1]; poly++) {
            setPolyFT4(poly);
            poly->v1 = 192;
            poly->r0 = poly->g0 = poly->b0 = 64;
            poly->v0 = 192;
            poly->v3 = 255;
            poly->v2 = 255;
            poly->clut = getClut(240, 492);
            setSemiTrans(poly, 1);
            poly->tpage = getTPage(0, 1, 576, 256);
        }
        setPolyFT4(&g_WorldMeteor[i]);
        setSemiTrans(&g_WorldMeteor[i], 1);
        g_WorldMeteor[i].tpage = getTPage(0, 1, 704, 256);
    }
    g_WorldMeteorVisible = 0;
}

// Draws the clouds on the horizon and Meteor
void WorldHorizonDraw(s16 angle) {
    SVECTOR v[NUM_CORNERS];
    SVECTOR rotation;
    VECTOR out[NUM_CORNERS];
    MATRIX m;
    POLY_FT4* poly;
    POLY_FT4* meteor;
    OT_TYPE* ot;
    s32 buffer;
    s32 distance;
    s32 moved;
    s32 x;
    s32 y;
    s32 lift;
    s32 i;
    s16 turned;

    turned = angle;
    buffer = WorldGetCurrRenderBufferId();
    poly = g_WorldHorizon[buffer];
    ot = WorldGetSkyOt();
    if (ot == NULL) {
        return;
    }
    distance = WorldGetFogDistance();
    if (distance == 0) {
        distance = 1;
    }
    y = WorldGetHorizonY();
    lift = (distance >> 8) + 44;
    y -= lift;
    if (angle - g_WorldHorizonAngle > HALF_TURN) {
        turned = angle - FULL_TURN;
    } else if (g_WorldHorizonAngle - angle > HALF_TURN) {
        turned = angle + FULL_TURN;
    }
    moved = (turned - g_WorldHorizonAngle) * distance / 10000;
    g_WorldHorizonScroll -= moved;
    if (g_WorldHorizonScroll < 0) {
        g_WorldHorizonScroll += TEXTURE_WIDTH;
    } else if (g_WorldHorizonScroll >= TEXTURE_WIDTH) {
        g_WorldHorizonScroll -= TEXTURE_WIDTH;
    }
    g_WorldHorizonAngle = (moved * 10000 / distance + g_WorldHorizonAngle) & (FULL_TURN - 1);

    v[LEFT].vx = v[LEFT + 1].vx = -SCREEN_WIDTH / 2;
    v[RIGHT].vx = v[RIGHT + 1].vx = SCREEN_WIDTH / 2;
    v[LEFT + 1].vy = v[REPEAT + 1].vy = v[MIDDLE + 1].vy = v[RIGHT + 1].vy = y;
    v[LEFT].vy = v[REPEAT].vy = v[MIDDLE].vy = v[RIGHT].vy = y - 64;
    v[REPEAT].vx = v[REPEAT + 1].vx = g_WorldHorizonScroll - 352;
    v[MIDDLE].vx = v[MIDDLE + 1].vx = g_WorldHorizonScroll - 96;
    x = (-(turned << 20) >> 20) * (distance - 500) / 10000;
    v[METEOR_LEFT].vx = v[METEOR_LEFT + 1].vx = x - 72;
    v[METEOR_RIGHT].vx = v[METEOR_RIGHT + 1].vx = x + 72;
    v[METEOR_LEFT].vy = v[METEOR_RIGHT].vy = y - 112;
    v[METEOR_LEFT + 1].vy = v[METEOR_RIGHT + 1].vy = y - 48;
    rotation.vx = rotation.vy = 0;
    rotation.vz = WorldGetCameraRoll();
    RotMatrix(&rotation, &m);
    SetRotMatrix(&m);
    m.t[0] = SCREEN_WIDTH / 2;
    m.t[1] = 40;
    SetTransMatrix(&m);
    for (i = 0; i < NUM_CORNERS; i++) {
        gte_ldv0(&v[i]);
        gte_rt();
        gte_stlvnl(&out[i]);
    }

    if (g_WorldHorizonScroll < 192) {
        SET_CORNERS(poly, LEFT, MIDDLE);
        poly->u0 = poly->u2 = -64 - g_WorldHorizonScroll;
        poly->u1 = poly->u3 = 255;
        addPrim(ot, poly);
    } else {
        SET_CORNERS(poly, LEFT, REPEAT);
        poly->u0 = poly->u2 = -65 - g_WorldHorizonScroll;
        poly->u1 = poly->u3 = 255;
        addPrim(ot, poly);
        poly++;
        SET_CORNERS(poly, REPEAT, MIDDLE);
        poly->u0 = poly->u2 = 0;
        poly->u1 = poly->u3 = 255;
        addPrim(ot, poly);
    }
    poly++;
    SET_CORNERS(poly, MIDDLE, RIGHT);
    poly->u0 = poly->u2 = 0;
    poly->u1 = poly->u3 = 255 - g_WorldHorizonScroll;
    addPrim(ot, poly);
    if (g_WorldMeteorVisible && out[METEOR_RIGHT].vx > 0 && out[METEOR_LEFT].vx < SCREEN_WIDTH) {
        meteor = &g_WorldMeteor[buffer];
        meteor->x0 = out[METEOR_LEFT].vx;
        meteor->y0 = out[METEOR_LEFT].vy;
        meteor->x2 = out[METEOR_LEFT + 1].vx;
        meteor->y2 = out[METEOR_LEFT + 1].vy;
        meteor->x1 = out[METEOR_RIGHT].vx;
        meteor->y1 = out[METEOR_RIGHT].vy;
        meteor->x3 = out[METEOR_RIGHT + 1].vx;
        meteor->y3 = out[METEOR_RIGHT + 1].vy;
        addPrim(ot, meteor);
    }
}

void WorldSetMeteorVisible(s32 visible) { g_WorldMeteorVisible = visible; }

void WorldLightInit(void) {
    s32 i;

    for (i = 0; i < NUM_WORLD_LIGHTS; i++) {
        g_WorldLights[i].color.cd = 0;
        g_WorldLights[i].position.vy = 0;
    }
    g_WorldActiveLight = NULL;
    WorldSetGteColourSettings();
}
