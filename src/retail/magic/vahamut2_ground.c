//! PSYQ=3.3 CC1=2.6.3
#include "vahamut2.h"
#include "model_prims.h"

Vahamut2GroundPiece g_MagicGroundPieces[GROUND_FACES];
MATRIX g_MagicGroundPieceMatrices[GROUND_FACES];
extern MATRIX* g_MagicPieceWork;
extern ModelRenderDesc g_MagicGroundDesc;
MATRIX g_MagicGroundMatrix;
extern TurnWork* g_MagicGroundWork;

// Gives a piece its way from the middle of the ground outwards. The pieces nearest to the dragon start first.
#define START_PIECE(piece)                                                                                             \
    speed = rand() % 256 + 0x200;                                                                                      \
    piece->velocity.vx = (piece->pos.vx * speed) >> 12;                                                                \
    piece->velocity.vy = ((piece->pos.vy - 1000) * speed) >> 12;                                                       \
    piece->velocity.vz = rand() % 100;                                                                                 \
    piece->delay = (piece->pos.vz + 4500) / 200;                                                                       \
    piece->startFrame = 0;                                                                                             \
    piece->rotation.vx = 0;                                                                                            \
    piece->rotation.vy = 0;                                                                                            \
    piece->rotation.vz = 0

// Makes a piece of every face of the ground.
void MagicBreakGround(void) {
    Vahamut2GroundPiece* piece = g_MagicGroundPieces;
    u8* pool = MODEL_POOL(g_MagicGroundModel);
    ModelFacePtr face;
    SVECTOR* v0;
    SVECTOR* v1;
    SVECTOR* v2;
    SVECTOR* v3;
    s32 count;
    s32 speed;
    s32 i;

    face.list = (s16*)(pool + g_MagicGroundModel[0]);
    count = *face.list;
    face.list += 2;
    for (i = 0; i < count; i++) {
        v0 = MODEL_VERTEX(pool, face.ft3->v0);
        v1 = MODEL_VERTEX(pool, face.ft3->v1);
        v2 = MODEL_VERTEX(pool, face.ft3->v2);
        piece->pos.vx = (v0->vx + v1->vx + v2->vx) / 3;
        piece->pos.vy = (v0->vy + v1->vy + v2->vy) / 3;
        piece->pos.vz = (v0->vz + v1->vz + v2->vz) / 3;
        START_PIECE(piece);
        piece++;
        face.ft3++;
    }

    count = *face.list;
    face.list += 2;
    for (i = 0; i < count; i++) {
        v0 = MODEL_VERTEX(pool, face.ft4->v0);
        v1 = MODEL_VERTEX(pool, face.ft4->v1);
        v2 = MODEL_VERTEX(pool, face.ft4->v2);
        v3 = MODEL_VERTEX(pool, face.ft4->v3);
        piece->pos.vx = (v0->vx + v1->vx + v2->vx + v3->vx) / 4;
        piece->pos.vy = (v0->vy + v1->vy + v2->vy + v3->vy) / 4;
        piece->pos.vz = (v0->vz + v1->vz + v2->vz + v3->vz) / 4;
        START_PIECE(piece);
        piece++;
        face.ft4++;
    }
}

// Moves the pieces along the beam, away from the dragon, and works out their matrices.
void MagicMoveGroundPieces(MATRIX* view) {
    Vahamut2GroundPiece* piece = g_MagicGroundPieces;
    MATRIX* matrix = g_MagicGroundPieceMatrices;
    s32 i;

    for (i = 0; i < GROUND_FACES; i++) {
        if (!g_BattlePaused) {
            if (piece->delay > 0) {
                piece->delay--;
            } else {
                if (piece->pos.vz >= 25000) {
                    // Far enough: without a size the piece is not seen.
                    matrix->m[0][0] = matrix->m[0][1] = matrix->m[0][2] = matrix->m[1][0] = matrix->m[1][1] =
                        matrix->m[1][2] = matrix->m[2][0] = matrix->m[2][1] = matrix->m[2][2] = 0;
                    piece++;
                    matrix++;
                    continue;
                }
                piece->pos.vx += piece->velocity.vx;
                piece->pos.vy += piece->velocity.vy;
                piece->pos.vz += piece->velocity.vz;
                piece->velocity.vx = (piece->velocity.vx * 31) >> 5;
                piece->velocity.vy = (piece->velocity.vy * 31) >> 5;
                piece->velocity.vz = ((piece->velocity.vz * 31) >> 5) + 50;
                piece->rotation.vx += 18;
                piece->rotation.vy += 564;
                piece->rotation.vz += 1110;
            }
        }
        RotMatrixYXZ(&piece->rotation, g_MagicPieceWork);
        g_MagicPieceWork->t[0] = piece->pos.vx;
        g_MagicPieceWork->t[1] = piece->pos.vy;
        g_MagicPieceWork->t[2] = piece->pos.vz;
        CompMatrix(view, g_MagicPieceWork, matrix);
        piece++;
        matrix++;
    }
}

// The ground with the targets on it. It rises, climbs to the sky, stands high above the land before Neo Bahamut and
// shakes in the beam. Then it breaks into its faces while it tilts; the last pieces are seen small where the fall
// begins.
void MagicDrawGround(void) {
    Vahamut2Effect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 t;

    if (frame < FLIGHT_FRAMES) {
        if (frame < RISE_FRAMES) {
            t = (frame << 12) / RISE_FRAMES;
            g_MagicGroundDesc.color = g_BattleStageTint.level + ((-g_BattleStageTint.level * t) >> 12);
            if (!g_BattlePaused) {
                g_MagicGroundMatrix.t[1] -= 111;
            }
        } else {
            frame -= RISE_FRAMES;
            if (frame < CLIMB_FRAMES) {
                if (frame == 0) {
                    g_MagicGroundMatrix.t[1] = 0;
                    g_MagicGroundDesc.color = 0;
                }
                if (!g_BattlePaused) {
                    g_MagicGroundMatrix.t[1] -= 200;
                }
            } else {
                frame -= CLIMB_FRAMES;
                if (frame < SKY_FRAMES) {
                    if (frame == 0) {
                        g_MagicGroundMatrix.t[1] = 0;
                    }
                    if (frame >= 275) {
                        g_MagicGroundMatrix.t[0] = (frame & 1) ? 30 : -30;
                    }
                }
            }
        }
        CompMatrix(&g_MagicView, &g_MagicGroundMatrix, &g_MagicGroundWork->matrix);
        SetRotMatrix(&g_MagicGroundWork->matrix);
        SetTransMatrix(&g_MagicGroundWork->matrix);
        SetFarColor(g_BattleStageTint.color.r, g_BattleStageTint.color.g, g_BattleStageTint.color.b);
        g_BattlePrim = BattleModelAddPrims(&g_MagicGroundDesc, g_CurrentDb->ot, 12, g_BattlePrim);
    } else {
        frame -= FLIGHT_FRAMES;
        if (frame < 75) {
            if (frame == 0) {
                MagicBreakGround();
            }
            if (frame < BREAK_FRAMES) {
                t = (frame << 12) / BREAK_FRAMES;
                g_MagicGroundWork->rotation.vx = -(t * 64) >> 12;
                g_MagicGroundWork->rotation.vy = 0;
                g_MagicGroundWork->rotation.vz = (t * 128) >> 12;
                RotMatrixYXZ(&g_MagicGroundWork->rotation, &g_MagicGroundWork->matrix);
                g_MagicGroundWork->matrix.t[0] = (frame & 1) ? 50 : -50;
                g_MagicGroundWork->matrix.t[1] = g_MagicGroundWork->matrix.t[2] = frame * 30;
                CompMatrix(&g_MagicView, &g_MagicGroundWork->matrix, &g_MagicGroundWork->matrix);
            } else {
                if (frame == BREAK_FRAMES) {
                    g_MagicGroundMatrix.m[0][0] = g_MagicGroundMatrix.m[1][1] = g_MagicGroundMatrix.m[2][2] = 0x100;
                    g_MagicGroundMatrix.t[0] = -FALL_WAY;
                    g_MagicGroundMatrix.t[1] = -FALL_HEIGHT;
                    g_MagicGroundMatrix.t[2] = 0;
                }
                CompMatrix(&g_MagicView, &g_MagicGroundMatrix, &g_MagicGroundWork->matrix);
            }
            MagicMoveGroundPieces(&g_MagicGroundWork->matrix);
            g_BattlePrim =
                MagicAddGroundFaces(&g_MagicGroundDesc, g_CurrentDb->ot, 12, g_BattlePrim, g_MagicGroundPieceMatrices);
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}
