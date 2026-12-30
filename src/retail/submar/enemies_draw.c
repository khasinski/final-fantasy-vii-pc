//! PSYQ=3.3 CC1=2.7.2 COMM=true FORCE_ADDR=true

#include "submar.h"
#include "gte.h"

// Draws the enemies that the sonar has found and those that sink.
void SubDrawEnemies(void) {
    SubEnemy* enemy;
    POLY_G3* poly;

    poly = g_SubModelPrims[g_SubBuffer];
    enemy = g_SubEnemies;
    do {
        if ((enemy->flags & SUB_ENEMY_SINKING) ||
            ((enemy->flags & SUB_ENEMY_PRESENT) && (enemy->flags & SUB_ENEMY_SEEN) &&
             (enemy->lockState & SUB_LOCK_MASK))) {
            g_SubDrawPos.vx = enemy->pos.vx >> 12;
            g_SubDrawPos.vy = enemy->pos.vy >> 12;
            g_SubDrawPos.vz = enemy->pos.vz >> 12;
            g_SubDrawRot.vx = enemy->rot.vx;
            g_SubDrawRot.vy = enemy->rot.vy;
            g_SubDrawRot.vz = enemy->rot.vz;
            poly = SubDrawModel(poly, enemy->model);
        }
        enemy++;
    } while (enemy < &g_SubEnemies[SUB_ENEMIES]);

    gte_SetRotMatrix(&g_SubViewMatrix);
    gte_SetTransMatrix(&g_SubViewMatrix);
}

// Draws a line from the sea floor up to every enemy that the sonar has found, with a tick of two pixels every 64 units
// of depth. Its colour shows the state of the lock, or blue for an enemy behind the player. The Japanese version starts
// at the greatest depth, whatever the floor is, and has blue lines only.
void SubDrawDepthLines(void) {
    SubEnemy* enemy;
    OT_TYPE* ot;
    u8* prim;
    u32 x;
    u32 z;
    u32 y;
    u32 depth;
    u32 color;
    s32 xy;
    u32 corner;
    s32 flag;
    s32 otz;
    s32 far;

    enemy = g_SubEnemies;
    ot = g_SubOt[g_SubBuffer];
    prim = (u8*)g_SubDepthPrims[g_SubBuffer];
    do {
        if ((enemy->flags & SUB_ENEMY_PRESENT) && (enemy->flags & SUB_ENEMY_SEEN) &&
            (enemy->lockState & SUB_LOCK_MASK)) {
            y = enemy->pos.vy >> 12;
            z = enemy->pos.vz;
            z >>= 12;
#ifdef RETAIL_JP
            depth = SUB_SEA_DEPTH;
#else
            depth = g_SubMapCells[enemy->cell].floorY;
#endif
            gte_mtc2(z, 1);
            gte_mtc2(z, 3);
            gte_mtc2(z, 5);
            x = enemy->pos.vx >> 12;
            while (y < depth) {
                gte_mtc2((depth << 16) | (x & 0xFFFF), 0);
                depth -= SUB_DEPTH_TICK;
                if (y >= depth) {
                    depth = y;
                }
                corner = (depth << 16) | (x & 0xFFFF);
                gte_mtc2(corner, 2);
                gte_mtc2(corner, 4);
                gte_rtpt();
#ifndef RETAIL_JP
                color = (depth >> 2) & 0xFF;
                if (enemy->fwdDot <= 0) {
                    color = ((color >> 1) + (color >> 2)) << 16;
                } else {
                    switch (enemy->lockState) {
                    case SUB_LOCK_ON:
                        color = (color >> 1) + (color >> 2);
                        break;
                    case SUB_LOCK_READY:
                        color = (color >> 1) | ((color >> 1) << 8);
                        break;
                    case SUB_LOCK_SEEN:
                        color = (color >> 2) | ((color >> 2) << 8);
                        break;
                    case SUB_LOCK_FOUND:
                        color = (color >> 1) << 8;
                        break;
                    }
                }
#endif
                if (depth != y) {
#ifdef RETAIL_JP
                    u32 shade = (((depth >> 2) & 0xFF) << 16) | SUB_CODE_LINE_F3;
                    WORD(((LINE_F3*)prim)->r0) = shade;
                    shade = SUB_LINE_END;
                    ((LINE_F3*)prim)->pad = shade;
#else
                    color |= SUB_CODE_LINE_F3;
                    WORD(((LINE_F3*)prim)->r0) = color;
                    color = SUB_LINE_END;
                    ((LINE_F3*)prim)->pad = color;
#endif
                } else {
#ifdef RETAIL_JP
                    u32 shade = ((depth >> 2) & 0xFF) << 16;

                    shade |= SUB_CODE_LINE_F2;
                    WORD(((LINE_F2*)prim)->r0) = shade;
#else
                    color |= SUB_CODE_LINE_F2;
                    WORD(((LINE_F2*)prim)->r0) = color;
#endif
                }
                gte_readflg(flag);
                if (flag >= 0) {
                    if (depth != y) {
                        OT_TYPE* entry;

                        gte_stline0(prim);
                        gte_readsxy1(xy);
                        WORD(((LINE_F3*)prim)->x1) = xy;
                        xy = (((u32)xy >> 16) << 16) | (((s16)xy + 2) & 0xFFFF);
                        WORD(((LINE_F3*)prim)->x2) = xy;
                        gte_readsz12(otz, far);
                        if (otz < far) {
                            far = otz;
                        }
                        far >>= 2;
                        if (far >= SUB_OT_LENGTH) {
                            break;
                        }
                        entry = &ot[far];
                        SUB_LINK(entry, prim, LINE_F3);
                        prim += sizeof(LINE_F3);
                    } else {
                        OT_TYPE* entry;

                        gte_stline01(prim);
                        gte_readsz12(otz, far);
                        if (otz < far) {
                            far = otz;
                        }
                        far >>= 2;
                        if (far >= SUB_OT_LENGTH) {
                            break;
                        }
                        entry = &ot[far];
                        SUB_LINK(entry, prim, LINE_F2);
                        prim += sizeof(LINE_F2);
                    }
                }
            }
        }
        enemy++;
    } while (enemy < &g_SubEnemies[SUB_ENEMIES]);
}

// Draws a frame around every enemy that the sonar has found. Its colour shows the state of the lock. In the later
// versions the colour is blue for an enemy behind the player, and the frame is smaller for a far one.
void SubDrawMarkers(void) {
    SubEnemy* enemy;
    LINE_F3* prim;
    LINE_F3* last;
    u32 state;
    s32 xy;
    s32 color; // first the Z coordinate of the enemy
    s32 flag;
    s16 x;
    s16 y;
#ifndef RETAIL_JP
    s32 dist;
#endif
    s16 size;

    enemy = g_SubEnemies;
    last = prim = g_SubMarkerPrims[g_SubBuffer];
    do {
        state = enemy->lockState;
        if (state != 0) {
            xy = ((enemy->pos.vx >> 12) & 0xFFFF) | ((enemy->pos.vy >> 12) << 16);
            gte_mtc2(xy, 0);
            color = (enemy->pos.vz >> 12) & 0xFFFF;
            gte_mtc2(color, 1);
            gte_rtps();
            gte_nop();
#ifdef RETAIL_JP
            color = SUB_CODE_LINE_F3;
            switch (state) {
            case SUB_LOCK_ON:
                color = SUB_CODE_LINE_F3 | 0x0000FF;
                break;
            case SUB_LOCK_READY:
                color = SUB_CODE_LINE_F3 | 0x00C0C0;
                break;
            case SUB_LOCK_SEEN:
                color = SUB_CODE_LINE_F3 | 0x004040;
                break;
            case SUB_LOCK_FOUND:
                color = SUB_CODE_LINE_F3 | 0x00FF00;
                break;
            case 0: // never here, but without it the code differs
                break;
            }
#else
            switch (state) {
            case SUB_LOCK_ON:
                color = 0x0000C0;
                break;
            case SUB_LOCK_READY:
                color = 0x008080;
                break;
            case SUB_LOCK_SEEN:
                color = 0x004040;
                break;
            case SUB_LOCK_FOUND:
                color = 0x008000;
                break;
            }
            if (enemy->fwdDot <= 0) {
                color = 0xC00000;
            }
            color |= SUB_CODE_LINE_F3;
#endif
            WORD(prim[0].r0) = color;
#ifdef RETAIL_JP
            prim[0].pad = SUB_LINE_END;
            WORD(prim[1].r0) = color;
#else
            WORD(prim[1].r0) = color;
            prim[0].pad = SUB_LINE_END;
#endif
            WORD(prim[1].pad) = SUB_LINE_END; // without the cast the code differs
            gte_readflg(flag);
            if (flag >= 0) {
                gte_readsxy2(xy);
                x = (xy << 16) >> 16;
                y = xy >> 16;
#ifdef RETAIL_JP
                size = 8;
#else
                dist = enemy->dist;
                size = dist / 64;
                if (size > SUB_MARKER_SIZES - 1) {
                    size = SUB_MARKER_SIZES - 1;
                }
                if (size < 0) {
                    size = 0;
                }
                size = g_SubMarkerSizes[size];
#endif
                prim->x0 = x - size;
                prim->y0 = y - size;
#ifdef RETAIL_JP
                prim->x1 = x + size;
                prim->y1 = y - size;
#else
                prim->y1 = y - size;
                prim->x1 = x + size;
#endif
                prim->x2 = x + size;
                prim->y2 = y + size;
                setlen(prim, SUB_LENGTH(LINE_F3));
                setaddr(last, prim);
                last = prim;
                prim++;
                prim->x0 = x - size;
                prim->y0 = y - size;
                prim->x1 = x - size;
                prim->y1 = y + size;
                prim->x2 = x + size;
                prim->y2 = y + size;
                setlen(prim, SUB_LENGTH(LINE_F3));
                setaddr(last, prim);
                last = prim;
                prim++;
            }
        }
        enemy++;
    } while (enemy < &g_SubEnemies[SUB_ENEMIES]);
    setaddr(last, SUB_LIST_END);
}
