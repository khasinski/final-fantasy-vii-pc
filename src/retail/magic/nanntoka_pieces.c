//! PSYQ=3.3 CC1=2.6.3
#include "nanntoka.h"
#include "move_prim.h"

// Copies the picture of the screen into the texture page at (0x300, 0), over the pictures of the effect. The page is
// 256 wide, so the right quarter of the screen goes below the rest, in three parts.
void MagicCopyScreen(s32 otz) {
    MagicMovePrim* prim = g_MagicPrimBuffer;
    s16 dispX;
    s16 dispY;

    SET_MOVE_PRIM(&prim[0]);
    SET_MOVE_PRIM(&prim[1]);
    SET_MOVE_PRIM(&prim[2]);
    SET_MOVE_PRIM(&prim[3]);

    dispX = g_CurrentDb->disp.disp.x;
    prim[0].fromX = dispX;
    prim[1].fromX = prim[2].fromX = prim[3].fromX = dispX + 240;

    dispY = g_CurrentDb->disp.disp.y;
    prim[0].to.w = 240;
    prim[1].to.w = prim[2].to.w = prim[3].to.w = 80;
    prim[1].fromY = dispY;
    prim[0].to.h = 168;
    prim[1].to.h = prim[2].to.h = prim[3].to.h = 56;
    prim[0].fromY = dispY;
    {
        s16 baseY = prim[1].fromY;
        prim[2].fromY = baseY + 56;
        prim[3].fromY = baseY + 112;
    }

    prim[1].to.x = 0x300;
    prim[0].to.x = 0x300;
    prim[2].to.x = 0x350;
    prim[3].to.x = 0x3A0;
    prim[1].to.y = prim[2].to.y = prim[3].to.y = 168;
    prim[0].to.y = 0;

    addPrim(&g_CurrentDb->ot[otz], &prim[0]);
    addPrim(&g_CurrentDb->ot[otz], &prim[1]);
    addPrim(&g_CurrentDb->ot[otz], &prim[2]);
    addPrim(&g_CurrentDb->ot[otz], &prim[3]);
    g_MagicPrimBuffer = &prim[4];
}

// Seven rows of the right quarter take their texture from below the rest, from one column of it on.
#define MOVE_TEXTURE(first, end, column)                                                                               \
    for (i = (first), y = 21; i < (end); i++, y++) {                                                                   \
        for (j = 30, x = (column); j < PIECE_COLUMNS; j++, x++) {                                                      \
            g_MagicPieces[i][j].textureLeft = (y << 11) | (x << 3);                                                    \
            g_MagicPieces[i][j].textureRight &= 0xFFFF0000;                                                            \
            g_MagicPieces[i][j].textureRight |= g_MagicPieces[i][j].textureLeft + 8;                                   \
        }                                                                                                              \
    }

// Lays the pieces out as the picture they come from, and gives them their speeds: away from the middle
// column, and the upper ones faster up and towards the camera.
void MagicInitPieces(void) {
    s32 offsetX;
    s32 offsetY;
    s32 depth;
    s32 x; // first the texture page
    s32 y; // first a random number
    s32 i;
    s32 j;
    s32 n;

    x = GetTPage(2, 0, 0x300, 0) << 16;
    depth = ReadGeomScreen() * 4;
    ReadGeomOffset(&offsetX, &offsetY);
    for (i = 0; i < PIECE_ROWS; i++) {
        for (j = 0; j < PIECE_COLUMNS; j++) {
            g_MagicPieces[i][j].pos.vz = depth;
            g_MagicPieces[i][j].pos.vx = j * 8 - (s16)(offsetX - 4);
            g_MagicPieces[i][j].pos.vy = i * 8 - (s16)(offsetY - 4);
            g_MagicPieces[i][j].pos.pad = rand() % PIECE_TURNS;
            y = rand();
            g_MagicPieces[i][j].speed.vy = (i - 24) * 2 - (y & 3);
            g_MagicPieces[i][j].speed.vx = (j - 20) * 2 - ((j - 20) >> 1);
            y %= 5;
            n = (32 - i) * 2;
            g_MagicPieces[i][j].speed.vz = -(n * y);
            g_MagicPieces[i][j].textureLeft = (i << 11) | (j * 8);
            g_MagicPieces[i][j].textureRight = (g_MagicPieces[i][j].textureLeft + 8) | x;
        }
    }
    // The right quarter of the picture lies below the rest of it.
    MOVE_TEXTURE(0, 7, 0)
    MOVE_TEXTURE(7, 14, 10)
    MOVE_TEXTURE(14, PIECE_ROWS, 20)
    for (i = 0; i < PIECE_TURNS; i++) {
        g_MagicPieceAngles[i].vx = g_MagicPieceAngles[i].vy = g_MagicPieceAngles[i].vz = 0;
        n = i * 48 + 72;
        g_MagicPieceTurns[i].vx = rand() % (n * 2) - n;
        g_MagicPieceTurns[i].vy = rand() % (n * 2) - n;
        g_MagicPieceTurns[i].vz = rand() % (n * 2) - n;
    }
}

// Every piece moves on its own and turns like all others of its kind.
void MagicAddPieces(MagicSceneWork* work) {
    POLY_FT4* poly;
    s32 n;
    s32 i;
    s32 j;

    work->vertices[0].vx = -16;
    work->vertices[0].vy = -16;
    work->vertices[0].vz = 0;
    work->vertices[1].vx = 16;
    work->vertices[1].vy = -16;
    work->vertices[1].vz = 0;
    work->vertices[2].vx = -16;
    work->vertices[2].vy = 16;
    work->vertices[2].vz = 0;
    work->vertices[3].vx = 16;
    work->vertices[3].vy = 16;
    work->vertices[3].vz = 0;
    for (i = 0; i < PIECE_TURNS; i++) {
        RotMatrix(&g_MagicPieceAngles[i], &work->turns[i]);
        if (!g_BattlePaused) {
            g_MagicPieceAngles[i].vx += g_MagicPieceTurns[i].vx;
            g_MagicPieceAngles[i].vy += g_MagicPieceTurns[i].vy;
            g_MagicPieceAngles[i].vz += g_MagicPieceTurns[i].vz;
        }
    }
    poly = g_MagicPrimBuffer;
    for (i = 0; i < PIECE_ROWS; i++) {
        for (j = 0; j < PIECE_COLUMNS; j++) {
            work->matrix.t[0] = g_MagicPieces[i][j].pos.vx * 4;
            work->matrix.t[1] = g_MagicPieces[i][j].pos.vy * 4;
            work->matrix.t[2] = g_MagicPieces[i][j].pos.vz;
            gte_SetRotMatrix(&work->turns[g_MagicPieces[i][j].pos.pad]);
            gte_SetTransMatrix(&work->matrix);
            gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
            gte_rtpt();
            if (!g_BattlePaused) {
                n = g_MagicPieces[i][j].speed.vz;
                g_MagicPieces[i][j].pos.vx += g_MagicPieces[i][j].speed.vx;
                g_MagicPieces[i][j].pos.vz += n;
                g_MagicPieces[i][j].pos.vy += g_MagicPieces[i][j].speed.vy;
                g_MagicPieces[i][j].speed.vy += 5;
                n -= n >> 4;
                g_MagicPieces[i][j].speed.vz = n;
            }
            gte_stflg(&work->flag);
            if (!(work->flag & GTE_CLIP_FLAGS)) {
                gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
                gte_ldv0(&work->vertices[3]);
                gte_rtps();
                n = g_MagicPieces[i][j].textureLeft;
                PRIM_WORD(poly->r0) = 0x808080;
                PRIM_WORD(poly->u0) = n;
                PRIM_WORD(poly->u1) = g_MagicPieces[i][j].textureRight;
                PRIM_WORD(poly->u2) = n + UV(0, 8);
                PRIM_WORD(poly->u3) = n + UV(8, 8);
                gte_stsxy(&poly->x3);
                setlen(poly, 9);
                setcode(poly, PRIM_POLY_FT4);
                addPrim(&g_CurrentDb->ot[4], poly);
                poly++;
            }
        }
    }
    g_MagicPrimBuffer = poly;
}

// The picture of space breaks when the battle comes back.
void MagicDrawBreak(void) {
    MagicSceneEffect* effect = &CURRENT_EFFECT->scene;

    MagicAddPieces(SCENE_WORK);
    if (effect->frame >= 30) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}
