//! PSYQ=3.3 CC1=2.6.3
#include "dispatch.h"
#include "escape.h"

// The party flees: the picture on the screen swells in rings, then breaks into tiles that tumble towards the camera,
// apart and down. The tiles take their texture from a copy of the screen, made when the effect starts.
#define SCREEN_HEIGHT 168
#define FADE_HEIGHT 166
#define TILE_SIZE 8
#define TILES_X (VIEW_WIDTH / TILE_SIZE)
#define TILES_Y (SCREEN_HEIGHT / TILE_SIZE)
#define TILE_COUNT (TILES_X * TILES_Y)
#define MIDDLE_X 160
#define MIDDLE_Y 120
#define HALF_X (TILES_X / 2)
#define GRID_X(x) ((x) * TILE_SIZE - MIDDLE_X) // a corner of a tile, from the middle of the screen
#define GRID_Y(y) ((y) * TILE_SIZE - MIDDLE_Y)

// Places of the two halves of the copy in the video memory.
#define LEFT_X 0x300
#define LEFT_Y 0
#define RIGHT_X 0x280
#define RIGHT_Y 0x100

#define WAVE_FRAMES 30
#define BREAK_FRAMES 30
#define WAIT_FRAMES 5

typedef struct EscapeGridPt {
    DVECTOR pos;
    s32 distance; // from the middle of the screen
    s32 pad;
} EscapeGridPt;

typedef struct EscapeTile {
    POLY_FT4 poly[2];
    EscapeGridPt* v[4];
    SVECTOR pos;
    SVECTOR vel;
    SVECTOR rot;
    SVECTOR rotVel;
} EscapeTile;

EscapeGridPt g_MagicEscapeGrid[TILES_Y + 1][TILES_X + 1];
EscapeTile g_MagicEscapeTiles[TILE_COUNT];
POLY_F4 g_MagicEscapeFadePoly[2];
extern EffectSlot g_BattleEffectSlots[];

void MagicCopyScreen(void) {
    RECT left;
    RECT right;

    left.x = g_CurrentDb->disp.disp.x;
    right.x = left.x + VIEW_WIDTH / 2;
    left.y = right.y = g_CurrentDb->disp.disp.y;
    left.w = right.w = VIEW_WIDTH / 2;
    left.h = right.h = SCREEN_HEIGHT;

    MoveImage(&left, LEFT_X, LEFT_Y);
    MoveImage(&right, RIGHT_X, RIGHT_Y);
    DrawSync(0);
}

// Takes the units out of the picture, measures the grid over the screen, gives each tile its texture and flight, and
// prepares a black cover that nothing draws.
void MagicInitEscape(void) {
    s32 y;
    s32 x;
    s32 idx;
    s32 vx;
    s32 vy;

    for (y = 0; y < NUM_BATTLE_ACTOR; y++) {
        g_BattleModels[y].specialFlags =
            (g_BattleModels[y].specialFlags & ~BATTLE_MODEL_LOADED) | BATTLE_MODEL_INACTIVE;
    }

    for (y = 0; y < TILES_Y + 1; y++) {
        for (x = 0; x < TILES_X + 1; x++) {
            g_MagicEscapeGrid[y][x].distance = SquareRoot0(GRID_X(x) * GRID_X(x) + GRID_Y(y) * GRID_Y(y));
        }
    }

    for (y = 0, idx = 0; y < TILES_Y; y++) {
        for (x = 0; x < TILES_X; x++) {
            // The tiles fly away from the middle of the screen.
            vx = (x - HALF_X) * 2 - 2;
            vy = (y - MIDDLE_Y / TILE_SIZE) * 2 - 2;
            g_MagicEscapeTiles[idx].rot.vx = g_MagicEscapeTiles[idx].rot.vy = g_MagicEscapeTiles[idx].rot.vz = 0;
            g_MagicEscapeTiles[idx].rotVel.vx = (rand() & 0x3FF) - 512;
            g_MagicEscapeTiles[idx].rotVel.vy = (rand() & 0x3FF) - 512;
            g_MagicEscapeTiles[idx].rotVel.vz = (rand() & 0x3FF) - 512;

            g_MagicEscapeTiles[idx].pos.vx = g_MagicEscapeTiles[idx].pos.vy = g_MagicEscapeTiles[idx].pos.vz = 0;
            g_MagicEscapeTiles[idx].vel.vx = vx + (rand() & 3);
            g_MagicEscapeTiles[idx].vel.vy = vy + (rand() & 3);
            g_MagicEscapeTiles[idx].vel.vz = rand() | 0xFF80;

            SetPolyFT4(&g_MagicEscapeTiles[idx].poly[0]);
            setRGB0(&g_MagicEscapeTiles[idx].poly[0], 128, 128, 128);
            SetPolyFT4(&g_MagicEscapeTiles[idx].poly[1]);
            setRGB0(&g_MagicEscapeTiles[idx].poly[1], 128, 128, 128);

            if (x < HALF_X) {
                g_MagicEscapeTiles[idx].poly[0].u0 = g_MagicEscapeTiles[idx].poly[1].u0 =
                    g_MagicEscapeTiles[idx].poly[0].u2 = g_MagicEscapeTiles[idx].poly[1].u2 = x * TILE_SIZE;
                g_MagicEscapeTiles[idx].poly[0].u1 = g_MagicEscapeTiles[idx].poly[1].u1 =
                    g_MagicEscapeTiles[idx].poly[0].u3 = g_MagicEscapeTiles[idx].poly[1].u3 = x * TILE_SIZE + TILE_SIZE;
                g_MagicEscapeTiles[idx].poly[0].tpage = GetTPage(2, 0, LEFT_X, LEFT_Y);
                g_MagicEscapeTiles[idx].poly[1].tpage = GetTPage(2, 0, LEFT_X, LEFT_Y);
            } else {
                g_MagicEscapeTiles[idx].poly[0].u0 = g_MagicEscapeTiles[idx].poly[1].u0 =
                    g_MagicEscapeTiles[idx].poly[0].u2 = g_MagicEscapeTiles[idx].poly[1].u2 = (x - HALF_X) * TILE_SIZE;
                g_MagicEscapeTiles[idx].poly[0].u1 = g_MagicEscapeTiles[idx].poly[1].u1 =
                    g_MagicEscapeTiles[idx].poly[0].u3 = g_MagicEscapeTiles[idx].poly[1].u3 =
                        (x - HALF_X) * TILE_SIZE + TILE_SIZE;
                g_MagicEscapeTiles[idx].poly[0].tpage = GetTPage(2, 0, RIGHT_X, RIGHT_Y);
                g_MagicEscapeTiles[idx].poly[1].tpage = GetTPage(2, 0, RIGHT_X, RIGHT_Y);
            }

            g_MagicEscapeTiles[idx].poly[0].v0 = g_MagicEscapeTiles[idx].poly[1].v0 =
                g_MagicEscapeTiles[idx].poly[0].v1 = g_MagicEscapeTiles[idx].poly[1].v1 = y * TILE_SIZE;
            g_MagicEscapeTiles[idx].poly[0].v2 = g_MagicEscapeTiles[idx].poly[1].v2 =
                g_MagicEscapeTiles[idx].poly[0].v3 = g_MagicEscapeTiles[idx].poly[1].v3 = y * TILE_SIZE + TILE_SIZE;
            g_MagicEscapeTiles[idx].v[0] = &g_MagicEscapeGrid[y][x];
            g_MagicEscapeTiles[idx].v[1] = &g_MagicEscapeGrid[y][x + 1];
            g_MagicEscapeTiles[idx].v[2] = &g_MagicEscapeGrid[y + 1][x];
            g_MagicEscapeTiles[idx].v[3] = &g_MagicEscapeGrid[y + 1][x + 1];
            if (idx != 0) {
                CatPrim(&g_MagicEscapeTiles[idx - 1].poly[0], &g_MagicEscapeTiles[idx].poly[0]);
                CatPrim(&g_MagicEscapeTiles[idx - 1].poly[1], &g_MagicEscapeTiles[idx].poly[1]);
            }
            idx++;
        }
    }

    SetPolyF4(&g_MagicEscapeFadePoly[0]);
    setRGB0(&g_MagicEscapeFadePoly[0], 0, 0, 0);
    setXY4(&g_MagicEscapeFadePoly[0], 0, 0, VIEW_WIDTH, 0, 0, FADE_HEIGHT, VIEW_WIDTH, FADE_HEIGHT);

    SetPolyF4(&g_MagicEscapeFadePoly[1]);
    setRGB0(&g_MagicEscapeFadePoly[1], 0, 0, 0);
    setXY4(&g_MagicEscapeFadePoly[1], 0, 0, VIEW_WIDTH, 0, 0, FADE_HEIGHT, VIEW_WIDTH, FADE_HEIGHT);
}

// The picture swells in rings, then its tiles fly apart.
void MagicUpdateEscape(void) {
    TurnedFaceWork* work = (TurnedFaceWork*)PSX_SCRATCHPAD(0x000);
    MATRIX* matrix = &work->matrix;
    EffectSlot* effect = CURRENT_EFFECT;
    s32 p;
    s32 flag;
    s32 frame;
    s32 depth;
    s32 scale;
    s32 left;
    s32 top;
    s32 x;
    s32 i;

    frame = effect->frame;
    if (frame < WAVE_FRAMES) {
        g_MagicEscapeWave += 24;
        for (i = 0; i < TILES_Y + 1; i++) {
            for (x = 0; x < TILES_X + 1; x++) {
                left = GRID_X(x);
                top = GRID_Y(i);
                scale = rsin(g_MagicEscapeGrid[i][x].distance * 100 - frame * 500);
                scale = ((scale * g_MagicEscapeWave) >> 12) + 0x1000;
                scale += g_MagicEscapeWave;
                g_MagicEscapeGrid[i][x].pos.vx = ((left * scale) >> 12) + MIDDLE_X;
                g_MagicEscapeGrid[i][x].pos.vy = ((top * scale) >> 12) + MIDDLE_Y;
            }
        }
        for (i = 0; i < TILE_COUNT; i++) {
            *(DVECTOR*)&g_MagicEscapeTiles[i].poly[g_MagicEscapeBuffer].x0 = g_MagicEscapeTiles[i].v[0]->pos;
            *(DVECTOR*)&g_MagicEscapeTiles[i].poly[g_MagicEscapeBuffer].x1 = g_MagicEscapeTiles[i].v[1]->pos;
            *(DVECTOR*)&g_MagicEscapeTiles[i].poly[g_MagicEscapeBuffer].x2 = g_MagicEscapeTiles[i].v[2]->pos;
            *(DVECTOR*)&g_MagicEscapeTiles[i].poly[g_MagicEscapeBuffer].x3 = g_MagicEscapeTiles[i].v[3]->pos;
        }
    } else if ((frame -= WAVE_FRAMES) < BREAK_FRAMES) {
        depth = ReadGeomScreen() * 4;
        for (i = 0; i < TILE_COUNT; i++) {
            work->corners[0].vx = g_MagicEscapeTiles[i].v[0]->pos.vx - MIDDLE_X;
            work->corners[0].vy = g_MagicEscapeTiles[i].v[0]->pos.vy - MIDDLE_Y;
            work->corners[0].vz = 0;
            work->corners[1].vx = g_MagicEscapeTiles[i].v[1]->pos.vx - MIDDLE_X;
            work->corners[1].vy = g_MagicEscapeTiles[i].v[1]->pos.vy - MIDDLE_Y;
            work->corners[1].vz = 0;
            work->corners[2].vx = g_MagicEscapeTiles[i].v[2]->pos.vx - MIDDLE_X;
            work->corners[2].vy = g_MagicEscapeTiles[i].v[2]->pos.vy - MIDDLE_Y;
            work->corners[2].vz = 0;
            work->corners[3].vx = g_MagicEscapeTiles[i].v[3]->pos.vx - MIDDLE_X;
            work->corners[3].vy = g_MagicEscapeTiles[i].v[3]->pos.vy - MIDDLE_Y;
            work->corners[3].vz = 0;
            work->center.vx =
                (work->corners[0].vx + work->corners[1].vx + work->corners[2].vx + work->corners[3].vx) >> 2;
            work->center.vy =
                (work->corners[0].vy + work->corners[1].vy + work->corners[2].vy + work->corners[3].vy) >> 2;
            work->corners[0].vx -= work->center.vx;
            work->corners[0].vy -= work->center.vy;
            work->corners[1].vx -= work->center.vx;
            work->corners[1].vy -= work->center.vy;
            work->corners[2].vx -= work->center.vx;
            work->corners[2].vy -= work->center.vy;
            work->corners[3].vx -= work->center.vx;
            work->corners[3].vy -= work->center.vy;
            g_MagicEscapeTiles[i].pos.vx += g_MagicEscapeTiles[i].vel.vx;
            g_MagicEscapeTiles[i].pos.vy += g_MagicEscapeTiles[i].vel.vy;
            g_MagicEscapeTiles[i].pos.vz += g_MagicEscapeTiles[i].vel.vz;
            g_MagicEscapeTiles[i].vel.vz -= g_MagicEscapeTiles[i].vel.vz >> 4;
            g_MagicEscapeTiles[i].vel.vy += 4;
            RotMatrixYXZ(&g_MagicEscapeTiles[i].rot, matrix);
            ScaleMatrix(matrix, &g_MagicEscapeScale);
            matrix->t[0] = work->center.vx * 4 + g_MagicEscapeTiles[i].pos.vx;
            matrix->t[1] = work->center.vy * 4 + g_MagicEscapeTiles[i].pos.vy;
            matrix->t[2] = depth + g_MagicEscapeTiles[i].pos.vz;
            SetRotMatrix(matrix);
            SetTransMatrix(matrix);
            RotTransPers4(&work->corners[0], &work->corners[1], &work->corners[2], &work->corners[3],
                          (s32*)&g_MagicEscapeTiles[i].poly[g_MagicEscapeBuffer].x0,
                          (s32*)&g_MagicEscapeTiles[i].poly[g_MagicEscapeBuffer].x1,
                          (s32*)&g_MagicEscapeTiles[i].poly[g_MagicEscapeBuffer].x2,
                          (s32*)&g_MagicEscapeTiles[i].poly[g_MagicEscapeBuffer].x3, &p, &flag);
            g_MagicEscapeTiles[i].rot.vx += g_MagicEscapeTiles[i].rotVel.vx;
            g_MagicEscapeTiles[i].rot.vy += g_MagicEscapeTiles[i].rotVel.vy;
            g_MagicEscapeTiles[i].rot.vz += g_MagicEscapeTiles[i].rotVel.vz;
        }
    } else if ((frame -= BREAK_FRAMES) >= WAIT_FRAMES) {
        effect->startFrame = EFFECT_DONE;
        return;
    } else {
        // The tiles are gone, the last frames only wait.
        g_MagicEscapeBuffer ^= 1;
        effect->frame++;
        return;
    }
    AddPrims(&g_CurrentDb->otFront[1], &g_MagicEscapeTiles[0].poly[g_MagicEscapeBuffer],
             &g_MagicEscapeTiles[TILE_COUNT - 1].poly[g_MagicEscapeBuffer]);
    g_MagicEscapeBuffer ^= 1;
    effect->frame++;
}

// Neither the stage nor the units are drawn behind the tiles.
void MagicHideModels(void) {
    EffectSlot* effect = CURRENT_EFFECT;
    s32 i;

    g_BattleStageHideFlags |= STAGE_HIDE_SCENE;
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        g_BattleModels[i].specialFlags |= BATTLE_MODEL_INACTIVE;
    }
    effect->startFrame = EFFECT_DONE;
}

void MagicStart(s32 unusedTargets, s32 unusedCaster) {
    MagicInitEscape();
    MagicCopyScreen();
    BattleEffectRegister(MagicUpdateEscape);
    BattleEffectRegister(MagicHideModels);
    BattleAkaoCommand(AKAO_PLAY_SOUND, AKAO_PAN_CENTER, 0x5D);
}
