//! PSYQ=4.0 CC1=2.7.2 UNROLL=true FORCE_ADDR=true
//! JP: PSYQ=3.3 CC1=2.7.2 UNROLL=true FORCE_ADDR=true

#include <game.h>
#include <host/enhancements.h>
#include <libetc.h>
#include <libgpu.h>
#include <libgte.h>
#include "chocobo_retail.h"

// Only passed to ChocoboDrawText, which does not use it.
#ifdef RETAIL_PAL_FR
#define CHOCOBO_BET_NAME_LEN 10
#else
#define CHOCOBO_BET_NAME_LEN CHOCOBO_NAME_LEN
#endif

// A bet is the column and the row of its ticket in two decimal digits, or -1.
#define CURSOR_TICKET (g_ChocoboBetColumn * 10 + g_ChocoboBetRow)

// The labels and icons of the bet menu. The comments tell which numbers and texts of the code they stand next to.
const SPRT g_ChocoboBetSprites[] = {
    CHOCOBO_SPRITE(PRIM_SPRT_SEMI, 14, 14, 0, 0, getClut(576, 486), 168, 24), // Heading
    CHOCOBO_SPRITE(PRIM_SPRT_SEMI, 191, 10, 0, 32, getClut(576, 486), 80, 24), // The word for the class
#ifdef CHOCOBO_TRANSLATED
    CHOCOBO_SPRITE(PRIM_SPRT_SEMI, 194, 40, 136, 31, getClut(576, 486), 64, 10), // Before the speed
    CHOCOBO_SPRITE(PRIM_SPRT_SEMI, 194, 63, 136, 47, getClut(576, 486), 64, 10), // Before the stamina
    CHOCOBO_SPRITE(PRIM_SPRT_SEMI, 194, 86, 152, 63, getClut(576, 486), 32, 10), // Before the name
    CHOCOBO_SPRITE(PRIM_SPRT_SEMI, 11, 155, 216, 63, getClut(576, 486), 32, 13), // Above the prizes
    CHOCOBO_SPRITE(PRIM_SPRT_SEMI, 295, 48, 216, 47, getClut(576, 486), 24, 13), // Behind the speed
#else
    CHOCOBO_SPRITE(PRIM_SPRT_SEMI, 194, 40, 136, 32, getClut(576, 486), 64, 9), // Before the speed
    CHOCOBO_SPRITE(PRIM_SPRT_SEMI, 194, 63, 136, 48, getClut(576, 486), 64, 9), // Before the stamina
    CHOCOBO_SPRITE(PRIM_SPRT_SEMI, 194, 86, 152, 64, getClut(576, 486), 32, 9), // Before the name
    CHOCOBO_SPRITE(PRIM_SPRT_SEMI, 11, 155, 216, 64, getClut(576, 486), 32, 12), // Above the prizes
    CHOCOBO_SPRITE(PRIM_SPRT_SEMI, 295, 48, 216, 48, getClut(576, 486), 24, 12), // Behind the speed
#endif
    CHOCOBO_SPRITE(PRIM_SPRT_SEMI, 290, 218, 216, 32, getClut(576, 486), 32, 12), // Behind the money
    CHOCOBO_SPRITE(PRIM_SPRT_SEMI, 256, 192, 184, 240, getClut(576, 487), 26, 16), // "No." before the racer's number
#ifdef CHOCOBO_TRANSLATED
    CHOCOBO_SPRITE(PRIM_SPRT_SEMI, 276, 10, 80, 32, getClut(576, 491), 30, 32), // The letter of the class
#else
    CHOCOBO_SPRITE(PRIM_SPRT_SEMI, 276, 10, 80, 32, getClut(576, 491), 28, 32), // The letter of the class
#endif
    CHOCOBO_SPRITE(PRIM_SPRT_SEMI, 286, 181, 0, 208, getClut(576, 487), 20, 24), // Number of the shown racer
};

// The labels of the result screen.
const SPRT g_ChocoboResultSprites[] = {
    CHOCOBO_SPRITE(PRIM_SPRT_SEMI, 11, 155, 216, 64, getClut(576, 486), 32, 12), // Above the prizes
    CHOCOBO_SPRITE(PRIM_SPRT_SEMI, 187, 36, 176, 112, getClut(576, 490), 32, 26), // First place
    CHOCOBO_SPRITE(PRIM_SPRT_SEMI, 187, 68, 176, 143, getClut(576, 490), 32, 24), // Second place
    CHOCOBO_SPRITE(PRIM_SPRT_SEMI, 195, 108, 208, 112, getClut(576, 487), 28, 16), // Third place
    CHOCOBO_SPRITE(PRIM_SPRT_SEMI, 195, 139, 208, 128, getClut(576, 487), 28, 16), // Fourth place
    CHOCOBO_SPRITE(PRIM_SPRT_SEMI, 195, 168, 176, 176, getClut(576, 487), 28, 16), // Fifth place
    CHOCOBO_SPRITE(PRIM_SPRT_SEMI, 195, 198, 176, 192, getClut(576, 487), 28, 16), // Sixth place
    CHOCOBO_SPRITE(PRIM_SPRT_SEMI, 20, 10, 0, 64, getClut(576, 486), 144, 24), // Heading
    CHOCOBO_SPRITE(PRIM_SPRT_SEMI, 220, 37, 0, 88, getClut(576, 488), 24, 16), // Crown above the name of the first
    CHOCOBO_SPRITE(PRIM_SPRT_SEMI, 220, 70, 32, 88, getClut(576, 488), 16, 16), // Crown above that of the second
    CHOCOBO_SPRITE(PRIM_SPRT_SEMI, 232, 15, 192, 216, getClut(576, 500), 12, 10), // Between both numbers
};

// The labels, digits and signs of both bet screens.
#define BET_LABEL_PAGE GetTPage(0, 0, 640, 256)

// Parts of both bet screens. Inline functions would load the buffer address at every use.
#define BET_BEGIN_FRAME()                                                                                              \
    {                                                                                                                  \
        ChocoboGpuBuffer* gfx;                                                                                         \
                                                                                                                       \
        g_ChocoboDrawState.index ^= 1;                                                                                 \
        gfx = &g_ChocoboBuffers[0];                                                                                    \
        if (g_ChocoboCurBuf == &g_ChocoboBuffers[0]) {                                                                 \
            gfx++;                                                                                                     \
        }                                                                                                              \
        g_ChocoboCurBuf = gfx;                                                                                         \
        ClearOTagR(gfx->ot, LEN(gfx->ot));                                                                             \
        ClearOTagR(g_ChocoboCurBuf->menuOt, 1);                                                                        \
        SysMenuSetOtag(g_ChocoboCurBuf->menuOt);                                                                       \
        if (g_ChocoboDrawState.index) {                                                                                \
            SysMenuSetPoly(&g_MenuPolyBuffers[0][HOST_PACKETS(0x1000)]);                                                             \
        } else {                                                                                                       \
            SysMenuSetPoly(g_MenuPolyBuffers[0]);                                                                      \
        }                                                                                                              \
        g_ChocoboPrimCount = 0;                                                                                        \
        g_ChocoboDrawState.cur = g_ChocoboCurBuf;                                                                      \
    }

#define BET_DRAW_BACKGROUND()                                                                                          \
    {                                                                                                                  \
        VSync(2);                                                                                                      \
        PutDrawEnv(&g_ChocoboCurBuf->draw);                                                                            \
        PutDispEnv(&g_ChocoboCurBuf->disp);                                                                            \
        ClearImage(&g_ChocoboCurBuf->draw.clip, 0, 0, 0);                                                              \
        g_ChocoboTexturePage.tpage = GetTPage(1, 0, 448, 256);                                                         \
        DrawPrim(&g_ChocoboTexturePage);                                                                               \
        DrawPrim(&g_ChocoboBetBackground);                                                                             \
        g_ChocoboTexturePage.tpage = GetTPage(1, 0, 576, 256);                                                         \
        DrawPrim(&g_ChocoboTexturePage);                                                                               \
        DrawPrim(&g_ChocoboBetBackgroundRight);                                                                        \
    }

#define RESET_PREVIEW_POSITION()                                                                                       \
    {                                                                                                                  \
        g_ChocoboPreviewZ = 900;                                                                                       \
        g_ChocoboPreviewY = 240;                                                                                       \
        g_ChocoboPreviewX = 320;                                                                                       \
    }

// Before the race: look at the racers and buy up to three tickets. A racing player cannot buy any.
void ChocoboBetMenu(void) {
    s32 bets[CHOCOBO_MAX_BETS];
    s32 count;
    s32 slot;
    s32 playSound;
    s32 i;
    s32 k;

    g_AkaoCmd.opcode = AKAO_PLAY_MUSIC;
    g_AkaoCmd.params[0] = (uintptr_t)CHOCOBO_MUSIC_BET;
    AkaoExec();
    count = 0;
    ClearImage(&g_ChocoboBetScreen, 0, 0, 0);
    RESET_PREVIEW_POSITION();
    slot = 0;
    ChocoboDealPrizes();
    g_ChocoboBetColumn = g_ChocoboBetRow = 0;
    g_ChocoboBetBlink = 0;
    g_ChocoboBetCursorVisible = bets[0] = bets[1] = bets[2] = -1;

    while (1) {
        playSound = 0;
        BET_BEGIN_FRAME();
        ChocoboDrawBetTickets(1);
        if (g_ChocoboFadeAlpha >= CHOCOBO_FADE_BLACK && g_ChocoboFadeSpeed > 0) {
            g_ChocoboFadeSpeed = 0;
            *g_ChocoboGilPtr -= g_ChocoboBetCost[g_ChocoboRaceClass][count];
            break;
        }
        g_ChocoboFrame++;
        g_ChocoboBetBlink++;
        g_ChocoboButtons = InputReadPadsRaw();
        if (g_ChocoboButtons != g_ChocoboPreviousButtons) {
            if (g_ChocoboButtons & PAD_START) {
                g_ChocoboFadeSpeed = CHOCOBO_FADE_STEP;
            }
            g_ChocoboBetBlink = 0;
            if (g_ChocoboButtons & PAD_L1) {
                if (--g_ChocoboFocusRacer < 0) {
                    g_ChocoboFocusRacer = NUM_CHOCOBO - 1;
                }
                playSound = -1;
            }
            if (g_ChocoboButtons & (PAD_R1 | PAD_L2)) {
                if (++g_ChocoboFocusRacer >= NUM_CHOCOBO) {
                    g_ChocoboFocusRacer = 0;
                }
                playSound = -1;
            }
            if ((g_ChocoboButtons & (PAD_SELECT | PAD_CIRCLE)) && !g_ChocoboPlayerRacing) {
                playSound = -1;
                // A chosen ticket is given back.
                for (k = 0; k < LEN(bets); k++) {
                    if (++slot >= LEN(bets)) {
                        slot = 0;
                    }
                    if (bets[slot] == CURSOR_TICKET) {
                        g_ChocoboTickets[g_ChocoboBetColumn][g_ChocoboBetRow].request = TICKET_REQUEST_CLEAR;
                        bets[slot] = -1;
                        break;
                    }
                }
                if (k == LEN(bets)) {
                    for (k = 0; k < LEN(bets); k++) {
                        if (++slot >= LEN(bets)) {
                            slot = 0;
                        }
                        if (bets[slot] == -1 || bets[slot] == CURSOR_TICKET) {
                            g_ChocoboTickets[g_ChocoboBetColumn][g_ChocoboBetRow].request = TICKET_REQUEST_SELECT;
                            bets[slot] = CURSOR_TICKET;
                            break;
                        }
                    }
                    // The fourth ticket replaces the one of the next slot: the oldest, unless one was given back.
                    if (k == LEN(bets)) {
                        if (++slot >= LEN(bets)) {
                            slot = 0;
                        }
                        g_ChocoboTickets[bets[slot] / 10][bets[slot] % 10].request = TICKET_REQUEST_CLEAR;
                        g_ChocoboTickets[g_ChocoboBetColumn][g_ChocoboBetRow].request = TICKET_REQUEST_SELECT;
                        bets[slot] = CURSOR_TICKET;
                    }
                }
                count = 0;
                for (i = 0; i < LEN(bets); i++) {
                    if (bets[i] != -1) {
                        count++;
                    }
                }
                // The unsigned difference wraps around when the money is not enough.
                if (*g_ChocoboGilPtr < *g_ChocoboGilPtr - g_ChocoboBetCost[g_ChocoboRaceClass][count]) {
                    count--;
                    g_ChocoboTickets[g_ChocoboBetColumn][g_ChocoboBetRow].request = TICKET_REQUEST_CLEAR;
                    bets[slot] = -1;
                }
            }
        }
        if (!g_ChocoboPlayerRacing && g_ChocoboPreviousButtons != g_ChocoboButtons) {
            if (g_ChocoboButtons & PAD_LEFT) {
                if (--g_ChocoboBetColumn < 0) {
                    g_ChocoboBetColumn = CHOCOBO_BET_COLUMNS - 1;
                }
                playSound = -1;
            }
            if (g_ChocoboButtons & PAD_RIGHT) {
                if (++g_ChocoboBetColumn >= CHOCOBO_BET_COLUMNS) {
                    g_ChocoboBetColumn = 0;
                }
                playSound = -1;
            }
            if (g_ChocoboButtons & PAD_UP) {
                if (--g_ChocoboBetRow < 0) {
                    g_ChocoboBetRow = CHOCOBO_BET_ROWS - 1;
                }
                playSound = -1;
            }
            if (g_ChocoboButtons & PAD_DOWN) {
                if (++g_ChocoboBetRow >= CHOCOBO_BET_ROWS) {
                    g_ChocoboBetRow = 0;
                }
                playSound = -1;
            }
        }
        g_ChocoboPreviousButtons = g_ChocoboButtons;
        VSync(1);
        DrawSync(0);
        VSync(1);
        if (playSound) {
            g_AkaoCmd.opcode = AKAO_PLAY_SOUND;
            g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
            g_AkaoCmd.params[1] = SFX_MENU_CURSOR_MOVE;
            AkaoExec();
        }
        BET_DRAW_BACKGROUND();
        ChocoboDrawBetPreview(g_ChocoboFocusRacer);
        for (i = 0; i < CHOCOBO_BET_PANELS; i++) {
            PRIM.ft4 = g_ChocoboBetPanels[g_ChocoboRaceClass * CHOCOBO_BET_PANELS + i];
            ADD_PRIM(4000);
        }
        g_ChocoboTexturePage.tpage = BET_LABEL_PAGE;
        PRIM.ft3 = g_ChocoboTexturePage;
        ADD_PRIM(131);
        for (i = 0; i < LEN(g_ChocoboBetSprites) - 1; i++) {
            PRIM.sprt = g_ChocoboBetSprites[i];
            ADD_PRIM(130);
        }
        PRIM.sprt = g_ChocoboBetSprites[i];
        PRIM.sprt.u0 = g_ChocoboFocusRacer * 32;
        ADD_PRIM(130);
        ChocoboDrawBetNumber(*g_ChocoboGilPtr - g_ChocoboBetCost[g_ChocoboRaceClass][count], 276, 214);
        ChocoboDrawBetNumber(g_ChocoboRacers[g_ChocoboFocusRacer].topSpeed / 34, 284, 43);
        ChocoboDrawBetNumber(g_ChocoboRacers[g_ChocoboFocusRacer].stamina / 10, 284, 66);
        ChocoboDrawPrizes();
        ChocoboDrawText(g_ChocoboRacers[g_ChocoboFocusRacer].name, CHOCOBO_BET_NAME_LEN, 240, 88);
        DrawOTag(&g_ChocoboCurBuf->ot[LEN(g_ChocoboCurBuf->ot) - 1]);
        DrawOTag(g_ChocoboCurBuf->menuOt);
        ChocoboDrawFade();
    }
}

// Draws a number whose last digit stands at x.
void ChocoboDrawBetNumber(u32 number, s32 x, s32 y) {
    SPRT_16 digits[11];
    s32 i;
    s32 digit;

    g_ChocoboTexturePage.tpage = BET_LABEL_PAGE;
    PRIM.ft3 = g_ChocoboTexturePage;
    ADD_PRIM(61);

    if (!number) {
        digits[0].x0 = x;
        digits[0].y0 = y;
        digits[0].u0 = 8;
        digits[0].v0 = 240;
        digits[0].clut = getClut(576, 487);
        setlen(&digits[0], 3);
        *(u32*)&digits[0].r0 = GREY_PRIM(PRIM_SPRT_16);
        PRIM.sprt16 = digits[0];
        ADD_PRIM(60);
    } else {
        for (i = 0; i < LEN(digits); i++) {
            digit = number % 10;
            digits[i].x0 = x - i * 12;
            digits[i].y0 = y;
            if (number) {
                digits[i].u0 = digit * 16 + 8;
            } else {
                digits[i].u0 = 240;
            }
            digits[i].v0 = 240;
            digits[i].clut = getClut(576, 487);
            setlen(&digits[i], 3);
            *(u32*)&digits[i].r0 = GREY_PRIM(PRIM_SPRT_16);
            number /= 10;
            PRIM.sprt16 = digits[i];
            ADD_PRIM(60);
        }
    }
}

// Shows the running racer with its bird.
void ChocoboDrawBetPreview(s32 racerId) {
    MATRIX matrix;
    SVECTOR rotation;
    VECTOR position;
    Chocobo* racer = &g_ChocoboRacers[racerId];
    FieldModel* mount;
    FieldModelAnimation* animations;
    s32 animation;
    u32 pad;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0x800;
    RotMatrix(&rotation, &matrix);
    position.vx = g_ChocoboPreviewX;
    position.vy = g_ChocoboPreviewY;
    position.vz = g_ChocoboPreviewZ;
    TransMatrix(&matrix, &position);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    PushMatrix();

    animation = racer->personality == PERSONALITY_WILD ? CHOCOBO_ANIM_DASH : CHOCOBO_ANIM_RUN;
    mount = &MODEL_LIST(g_ChocoboModelData)[racer->mountModel];
    animations = GET_ANIMATIONS(mount);
    // Holding R2 on the first pad hands manual preview controls to the second.
    if (g_ChocoboButtons & PAD_R2) {
        pad = g_ChocoboButtons >> 16;
        if (pad & PAD_LEFT) {
            g_ChocoboPreviewYaw++;
        }
        if (pad & PAD_RIGHT) {
            g_ChocoboPreviewYaw--;
        }
        if (pad & PAD_UP) {
            g_ChocoboPreviewPitch++;
        }
        if (pad & PAD_DOWN) {
            g_ChocoboPreviewPitch--;
        }
        if (pad & PAD_L1) {
            g_ChocoboPreviewRoll++;
        }
        if (pad & PAD_L2) {
            g_ChocoboPreviewRoll--;
        }
        if (pad & PAD_R1) {
            g_ChocoboPreviewZ -= 20;
            if (g_ChocoboPreviewZ < 150) {
                g_ChocoboPreviewZ = 150;
            }
        }
        if (pad & PAD_R2) {
            g_ChocoboPreviewZ += 20;
            if (g_ChocoboPreviewZ > 2048) {
                g_ChocoboPreviewZ = 2048;
            }
        }
        if (pad & PAD_SQUARE) {
            g_ChocoboPreviewX -= 20;
            if (g_ChocoboPreviewX < -1024) {
                g_ChocoboPreviewX = -1024;
            }
        }
        if (pad & PAD_CIRCLE) {
            g_ChocoboPreviewX += 20;
            if (g_ChocoboPreviewX > 1024) {
                g_ChocoboPreviewX = 1024;
            }
        }
        if (pad & PAD_TRIANGLE) {
            g_ChocoboPreviewY -= 20;
            if (g_ChocoboPreviewY < -1024) {
                g_ChocoboPreviewY = -1024;
            }
        }
        if (pad & PAD_CROSS) {
            g_ChocoboPreviewY += 20;
            if (g_ChocoboPreviewY > 1024) {
                g_ChocoboPreviewY = 1024;
            }
        }
        if (pad & PAD_SELECT) {
            RESET_PREVIEW_POSITION();
        }
    } else if (g_ChocoboFrame & 2) {
        g_ChocoboPreviewYaw++;
    }
    MODEL_LIST(g_ChocoboModelData)[racer->riderModel].rotationX = mount->rotationX = -g_ChocoboPreviewPitch;
    MODEL_LIST(g_ChocoboModelData)[racer->riderModel].rotationY = mount->rotationY = -g_ChocoboPreviewYaw;
    MODEL_LIST(g_ChocoboModelData)[racer->riderModel].rotationZ = mount->rotationZ = -g_ChocoboPreviewRoll;
    g_ChocoboPreviewFrame += 256;
    if (g_ChocoboPreviewFrame >> 8 >= animations[animation].frameCount) {
        g_ChocoboPreviewFrame &= 0xFF;
    }
    *getScratchAddr(0) = KAWAI_MOVE_BONES | KAWAI_PLACE_MODEL;
    KawaiBuildBoneMatrices(mount, &matrix, animation, g_ChocoboPreviewFrame >> 8);
    KawaiDrawModel(mount);
    *getScratchAddr(0) = KAWAI_MOVE_BONES | KAWAI_PLACE_MODEL;
    KawaiBuildBoneMatrices(&MODEL_LIST(g_ChocoboModelData)[racer->riderModel], &matrix, animation,
                           g_ChocoboPreviewFrame >> 8);
    KawaiDrawModel(&MODEL_LIST(g_ChocoboModelData)[racer->riderModel]);
    PopMatrix();
}

// Draws three different prizes from the pool of the class and deals them to the 15 tickets: seven of the first, five
// of the second and three of the third one. An exclusive prize is always the third.
void ChocoboDealPrizes(void) {
    s32 ids[CHOCOBO_BET_ROWS * CHOCOBO_BET_COLUMNS];
    s32 groups[CHOCOBO_BET_ROWS * CHOCOBO_BET_COLUMNS];
    s32 i;
    s32 j;
    s32 poolSize;
    s32 prizeIndex;
    s32 x;
    s32 k; // The registers show an own variable for the rows.
    s32 hasExclusive;
    s32 exclusiveId;
    s32 id;
    s32 swap;

    switch (g_ChocoboRaceClass) {
    case CHOCOBO_CLASS_C:
        g_ChocoboPrizePtr = g_ChocoboPrizeTableC;
        break;
    case CHOCOBO_CLASS_B:
        g_ChocoboPrizePtr = g_ChocoboPrizeTableB;
        break;
    case CHOCOBO_CLASS_A:
        g_ChocoboPrizePtr = g_ChocoboPrizeTableA;
        break;
    case CHOCOBO_CLASS_S:
        g_ChocoboPrizePtr = g_ChocoboPrizeTableS;
        break;
    }
    i = 0;
    hasExclusive = 0;
    poolSize = g_ChocoboPrizePtr->count;
    g_ChocoboPrizePtr++;
    g_ChocoboPrizeIds[0] = g_ChocoboPrizeIds[1] = g_ChocoboPrizeIds[2] = -1;
    exclusiveId = -1;
    // Both tests for the third prize are in the code, at the top and at the end of the loop.
    while (i != CHOCOBO_BET_PRIZES) {
        prizeIndex = rand() % poolSize;
        id = g_ChocoboPrizePtr[prizeIndex].prize.id;
        if (id == g_ChocoboPrizeIds[0] || id == g_ChocoboPrizeIds[1] || id == g_ChocoboPrizeIds[2]) {
            continue;
        }
        if (g_ChocoboPrizePtr[prizeIndex].prize.bonusOnly) {
            if (hasExclusive && g_ChocoboPrizePtr[prizeIndex].prize.exclusive) {
                continue;
            }
            if (g_ChocoboBonusFlag) {
                g_ChocoboPrizeIds[i++] = id;
            }
            // An error of the game: an exclusive prize that was refused here still keeps out the other ones.
            if (g_ChocoboPrizePtr[prizeIndex].prize.exclusive) {
                exclusiveId = g_ChocoboPrizePtr[prizeIndex].prize.id;
                hasExclusive = -1;
            }
        } else {
            if (hasExclusive && g_ChocoboPrizePtr[prizeIndex].prize.exclusive) {
                continue;
            }
            g_ChocoboPrizeIds[i++] = id;
            if (g_ChocoboPrizePtr[prizeIndex].prize.exclusive) {
                exclusiveId = g_ChocoboPrizePtr[prizeIndex].prize.id;
                hasExclusive = -1;
            }
        }
        if (i >= CHOCOBO_BET_PRIZES) {
            break;
        }
    }

    for (i = 0; i < CHOCOBO_BET_PRIZES; i++) {
        for (j = 0; j < CHOCOBO_BET_PRIZES - 1; j++) {
            if (g_ChocoboPrizeIds[j] > g_ChocoboPrizeIds[j + 1]) {
                swap = g_ChocoboPrizeIds[j];
                g_ChocoboPrizeIds[j] = g_ChocoboPrizeIds[j + 1];
                g_ChocoboPrizeIds[j + 1] = swap;
            }
        }
    }

    if (exclusiveId != -1) {
        if (g_ChocoboPrizeIds[0] == exclusiveId) {
            g_ChocoboPrizeIds[0] = g_ChocoboPrizeIds[2];
            g_ChocoboPrizeIds[2] = exclusiveId;
        } else if (g_ChocoboPrizeIds[1] == exclusiveId) {
            g_ChocoboPrizeIds[1] = g_ChocoboPrizeIds[2];
            g_ChocoboPrizeIds[2] = exclusiveId;
        }
    }

    for (i = 0; i < 7; i++) {
        ids[i] = g_ChocoboPrizeIds[0];
        groups[i] = 0;
    }
    for (i = 7; i < 12; i++) {
        ids[i] = g_ChocoboPrizeIds[1];
        groups[i] = 1;
    }
    for (i = 12; i < CHOCOBO_BET_ROWS * CHOCOBO_BET_COLUMNS; i++) {
        ids[i] = g_ChocoboPrizeIds[2];
        groups[i] = 2;
    }

    for (i = 0; i < 100; i++) {
        x = rand() % (CHOCOBO_BET_ROWS * CHOCOBO_BET_COLUMNS);
        j = rand() % (CHOCOBO_BET_ROWS * CHOCOBO_BET_COLUMNS);
        swap = ids[x];
        ids[x] = ids[j];
        ids[j] = swap;
        swap = groups[x];
        groups[x] = groups[j];
        groups[j] = swap;
    }

    for (k = 0; k < CHOCOBO_BET_ROWS; k++) {
        for (i = 0; i < CHOCOBO_BET_COLUMNS; i++) {
            g_ChocoboTickets[i][k].phase = TICKET_HIDDEN;
            g_ChocoboTickets[i][k].width = 0;
            g_ChocoboTickets[i][k].prizeVisible = 0;
            g_ChocoboTickets[i][k].prizeId = ids[k * CHOCOBO_BET_COLUMNS + i];
            g_ChocoboTickets[i][k].prizeGroup = groups[k * CHOCOBO_BET_COLUMNS + i];
            g_ChocoboTickets[i][k].request = TICKET_REQUEST_CLEAR;
            setlen(&g_ChocoboBuffers[0].ticketCards[i][k], 9);
            setlen(&g_ChocoboBuffers[1].ticketCards[i][k], 9);
        }
    }
    g_ChocoboGilPtr = &Savemap.gil;
    g_ChocoboFocusRacer = 0;
}

// The distance of the tickets on the board and the size of their pictures. The width is counted from the middle.
#define TICKET_SIZE 34
#define TICKET_OPEN_WIDTH 16

// A packet of the ticket that stands in column i and row j.
#define TICKET(packets) g_ChocoboCurBuf->packets[i][j]

// Moves each ticket one step towards the side it was asked to show, and draws the 5 x 3 board.
void ChocoboDrawBetTickets(s32 betting) {
    s32 i;
    s32 j;

    for (j = 0; j < CHOCOBO_BET_ROWS; j++) {
        for (i = 0; i < CHOCOBO_BET_COLUMNS; i++) {
            switch (g_ChocoboTickets[i][j].request) {
            case TICKET_REQUEST_NONE:
                break;
            case TICKET_REQUEST_SELECT:
                switch (g_ChocoboTickets[i][j].phase) {
                case TICKET_HIDDEN:
                    g_ChocoboTickets[i][j].width = 0;
                    g_ChocoboTickets[i][j].phase = TICKET_OPEN_FRONT;
                    break;
                case TICKET_FRONT:
                    g_ChocoboTickets[i][j].request = TICKET_REQUEST_DONE;
                    break;
                case TICKET_BACK:
                    g_ChocoboTickets[i][j].width = TICKET_OPEN_WIDTH;
                    g_ChocoboTickets[i][j].phase = TICKET_CLOSE_BACK;
                    break;
                case TICKET_CLOSE_FRONT:
                    g_ChocoboTickets[i][j].phase = TICKET_OPEN_FRONT;
                    break;
                case TICKET_OPEN_BACK:
                    g_ChocoboTickets[i][j].phase = TICKET_CLOSE_BACK;
                    break;
                }
                break;
            case TICKET_REQUEST_CLEAR:
                switch (g_ChocoboTickets[i][j].phase) {
                case TICKET_HIDDEN:
                    g_ChocoboTickets[i][j].width = 0;
                    g_ChocoboTickets[i][j].phase = TICKET_OPEN_BACK;
                    break;
                case TICKET_FRONT:
                    g_ChocoboTickets[i][j].width = TICKET_OPEN_WIDTH;
                    g_ChocoboTickets[i][j].phase = TICKET_CLOSE_FRONT;
                    break;
                case TICKET_BACK:
                    g_ChocoboTickets[i][j].request = TICKET_REQUEST_DONE;
                    break;
                case TICKET_OPEN_FRONT:
                    g_ChocoboTickets[i][j].phase = TICKET_CLOSE_FRONT;
                    break;
                case TICKET_CLOSE_BACK:
                    g_ChocoboTickets[i][j].phase = TICKET_OPEN_BACK;
                    break;
                case TICKET_OPEN_BACK:
                    break;
                }
                break;
            }

            switch (g_ChocoboTickets[i][j].phase) {
            case TICKET_CLOSE_FRONT:
                g_ChocoboTickets[i][j].back = 0;
                g_ChocoboTickets[i][j].width -= 2;
                if (g_ChocoboTickets[i][j].width == 0) {
                    g_ChocoboTickets[i][j].phase = TICKET_HIDDEN;
                }
                break;
            case TICKET_OPEN_FRONT:
                g_ChocoboTickets[i][j].back = 0;
                g_ChocoboTickets[i][j].width += 2;
                if (g_ChocoboTickets[i][j].width >= TICKET_OPEN_WIDTH) {
                    g_ChocoboTickets[i][j].phase = TICKET_FRONT;
                }
                break;
            case TICKET_CLOSE_BACK:
                g_ChocoboTickets[i][j].back = 0xFF;
                g_ChocoboTickets[i][j].width -= 2;
                if (g_ChocoboTickets[i][j].width == 0) {
                    g_ChocoboTickets[i][j].phase = TICKET_HIDDEN;
                }
                break;
            case TICKET_OPEN_BACK:
                g_ChocoboTickets[i][j].back = 0xFF;
                g_ChocoboTickets[i][j].width += 2;
                if (g_ChocoboTickets[i][j].width >= TICKET_OPEN_WIDTH) {
                    g_ChocoboTickets[i][j].phase = TICKET_BACK;
                }
                break;
            }

            TICKET(ticketCards).x0 = TICKET(ticketCards).x2 = i * TICKET_SIZE + 23 - g_ChocoboTickets[i][j].width;
            TICKET(ticketCards).x1 = TICKET(ticketCards).x3 = i * TICKET_SIZE + 23 + g_ChocoboTickets[i][j].width;
            if (g_ChocoboPlayerRacing && betting) {
                *(u32*)&TICKET(ticketCards).r0 = GREY_PRIM(PRIM_FT4_SEMI);
                // A racing player holds all the tickets of his own bird.
                if (g_ChocoboBetPairs[j * CHOCOBO_BET_COLUMNS + i].first == 0 ||
                    g_ChocoboBetPairs[j * CHOCOBO_BET_COLUMNS + i].second == 0) {
                    g_ChocoboTickets[i][j].request = TICKET_REQUEST_SELECT;
                }
            } else if (i == g_ChocoboBetColumn && j == g_ChocoboBetRow && g_ChocoboBetCursorVisible) {
                TICKET(ticketCards).r0 = TICKET(ticketCards).b0 = TICKET(ticketCards).g0 =
                    (g_ChocoboBetBlink & 8) ? 0xB0 : 0x50;
                TICKET(ticketCards).code = PRIM_FT4_SEMI;
            } else {
                *(u32*)&TICKET(ticketCards).r0 = GREY_PRIM(PRIM_FT4_SEMI);
            }
            TICKET(ticketCards).u0 = TICKET(ticketCards).u2 = 64;
            TICKET(ticketCards).u1 = TICKET(ticketCards).u3 = 64 + TICKET_SIZE;
            if (g_ChocoboTickets[i][j].back == 0) {
                TICKET(ticketCards).tpage = GetTPage(1, 1, 576, 256);
                TICKET(ticketCards).clut = GetClut(320, 490);
                TICKET(ticketCards).v0 = TICKET(ticketCards).v1 = 0;
                TICKET(ticketCards).v2 = TICKET(ticketCards).v3 = TICKET_SIZE;
                TICKET(ticketCards).y0 = j * TICKET_SIZE - (g_ChocoboTickets[i][j].width >> 2) + 45;
                TICKET(ticketCards).y1 = (g_ChocoboTickets[i][j].width >> 2) + j * TICKET_SIZE + 37;
                TICKET(ticketCards).y2 = (g_ChocoboTickets[i][j].width >> 2) + j * TICKET_SIZE + 71;
                TICKET(ticketCards).y3 = j * TICKET_SIZE - (g_ChocoboTickets[i][j].width >> 2) + 79;
            } else {
                TICKET(ticketCards).tpage = GetTPage(1, 1, 576, 256);
                TICKET(ticketCards).clut = GetClut(320, 491);
                TICKET(ticketCards).v0 = TICKET(ticketCards).v1 = TICKET_SIZE;
                TICKET(ticketCards).v2 = TICKET(ticketCards).v3 = 2 * TICKET_SIZE;
                TICKET(ticketCards).y0 = (g_ChocoboTickets[i][j].width >> 2) + j * TICKET_SIZE + 37;
                TICKET(ticketCards).y1 = j * TICKET_SIZE - (g_ChocoboTickets[i][j].width >> 2) + 45;
                TICKET(ticketCards).y2 = j * TICKET_SIZE - (g_ChocoboTickets[i][j].width >> 2) + 79;
                TICKET(ticketCards).y3 = (g_ChocoboTickets[i][j].width >> 2) + j * TICKET_SIZE + 71;
            }

            TICKET(ticketPairs) = TICKET(ticketCards);
            TICKET(ticketPairs).tpage = BET_LABEL_PAGE;
            TICKET(ticketPairs).clut = getClut(576, 488);
            TICKET(ticketPairs).u0 = TICKET(ticketPairs).u2 = i * TICKET_SIZE;
            TICKET(ticketPairs).u1 = TICKET(ticketPairs).u3 = i * TICKET_SIZE + TICKET_SIZE;
            TICKET(ticketPairs).v0 = TICKET(ticketPairs).v1 = j * TICKET_SIZE + 104;
            TICKET(ticketPairs).v2 = TICKET(ticketPairs).v3 = j * TICKET_SIZE + 104 + TICKET_SIZE;

            if (g_ChocoboTickets[i][j].prizeVisible) {
                TICKET(ticketPrizes) = TICKET(ticketCards);
                TICKET(ticketPrizes).tpage = BET_LABEL_PAGE;
                TICKET(ticketPrizes).clut = getClut(576, 489);
                TICKET(ticketPrizes).u0 = TICKET(ticketPrizes).u2 = 208;
                TICKET(ticketPrizes).u1 = TICKET(ticketPrizes).u3 = 208 + TICKET_SIZE;
                TICKET(ticketPrizes).v0 = TICKET(ticketPrizes).v1 =
                    g_ChocoboTickets[i][j].prizeGroup * TICKET_SIZE + 144;
                TICKET(ticketPrizes).v2 = TICKET(ticketPrizes).v3 =
                    g_ChocoboTickets[i][j].prizeGroup * TICKET_SIZE + 144 + TICKET_SIZE;
                *(u32*)&TICKET(ticketPrizes).r0 = GREY_PRIM(PRIM_FT4_SEMI);
                addPrim(&g_ChocoboCurBuf->ot[1002], &TICKET(ticketPrizes));
            }
            addPrim(&g_ChocoboCurBuf->ot[1003], &TICKET(ticketPairs));
            addPrim(&g_ChocoboCurBuf->ot[1004], &TICKET(ticketCards));
        }
    }
}

// Turns every ticket over.
static inline void ChocoboTurnTickets(void) {
    s32 i;
    s32 j;

    for (j = 0; j < CHOCOBO_BET_ROWS; j++) {
        for (i = 0; i < CHOCOBO_BET_COLUMNS; i++) {
            g_ChocoboTickets[i][j].request = g_ChocoboTickets[i][j].back ? TICKET_REQUEST_SELECT : TICKET_REQUEST_CLEAR;
        }
    }
}

static inline void ChocoboSelectAllTickets(void) {
    s32 i;
    s32 j;

    for (j = 0; j < CHOCOBO_BET_ROWS; j++) {
        for (i = 0; i < CHOCOBO_BET_COLUMNS; i++) {
            g_ChocoboTickets[i][j].request = TICKET_REQUEST_SELECT;
        }
    }
}

static inline void ChocoboShowTicketPrizes(void) {
    s32 i;
    s32 j;

    for (j = 0; j < CHOCOBO_BET_ROWS; j++) {
        for (i = 0; i < CHOCOBO_BET_COLUMNS; i++) {
            g_ChocoboTickets[i][j].prizeVisible = 0xFF;
        }
    }
}

// The number of a winning racer at the top of the result screen.
#define ADD_RACER_NUMBER(racer, left)                                                                                  \
    {                                                                                                                  \
        *(u32*)&PRIM.sprt.r0 = GREY_PRIM(PRIM_SPRT);                                                                   \
        setlen(&PRIM.sprt, 4);                                                                                         \
        PRIM.sprt.x0 = (left);                                                                                         \
        PRIM.sprt.y0 = 10;                                                                                             \
        PRIM.sprt.v0 = 208;                                                                                            \
        PRIM.sprt.u0 = (racer) * 32;                                                                                   \
        PRIM.sprt.clut = getClut(576, 500);                                                                            \
        PRIM.sprt.w = 20;                                                                                              \
        PRIM.sprt.h = 24;                                                                                              \
        ADD_PRIM(30);                                                                                                  \
    }

// After the race: the finishing order and the board. The ticket of the first two racers wins its prize.
void ChocoboBetResult(void) {
    s32 first;
    s32 second;
    s32 winner;
    s32 timer;
    s32 i;
    s32 j;

    g_ChocoboBetCursorVisible = -1;
    timer = 0;
    g_AkaoCmd.opcode = AKAO_VOL_SLIDE_FROM_CURR;
    g_AkaoCmd.params[0] = 30;
    g_AkaoCmd.params[1] = 30;
    AkaoExec();
    ClearImage(&g_ChocoboBetScreen, 0, 0, 0);
    ChocoboInitSound();
    g_ChocoboFadeSpeed = -CHOCOBO_FADE_STEP;
    g_ChocoboFadeAlpha = CHOCOBO_FADE_BLACK - 1;
    g_AkaoCmd.opcode = AKAO_PLAY_MUSIC;
    g_AkaoCmd.params[0] = 0;
    AkaoExec();
    for (i = 0; i < NUM_CHOCOBO; i++) {
        if (g_ChocoboRacers[i].finishPlace == 1) {
            winner = first = i;
        }
        if (g_ChocoboRacers[i].finishPlace == 2) {
            second = i;
        }
    }
    if (second < first) {
        i = first;
        first = second;
        second = i;
    }
    // An error of the game: it looks at one pair more than there are.
    for (i = 0; i < LEN(g_ChocoboBetPairs) + 1; i++) {
        if (first == g_ChocoboBetPairs[i].first && second == g_ChocoboBetPairs[i].second) {
            break;
        }
    }
    if (i == LEN(g_ChocoboBetPairs) + 1) {
        i = 0;
    }
    g_ChocoboBetColumn = g_ChocoboBetPairs[i].column;
    g_ChocoboBetRow = g_ChocoboBetPairs[i].row;
    while (1) {
        BET_BEGIN_FRAME();
        ChocoboDrawBetTickets(0);
        for (i = 0; i < NUM_CHOCOBO; i++) {
            for (j = 0; j < NUM_CHOCOBO; j++) {
                if (g_ChocoboRacers[j].finishPlace == i + 1) {
                    ChocoboDrawText(g_ChocoboRacers[j].name, CHOCOBO_NAME_LEN + 1, 220, g_ChocoboResultRows[i]);
                    *(u32*)&PRIM.ft4.r0 = GREY_PRIM(PRIM_FT4_SEMI);
                    PRIM.ft4.x0 = PRIM.ft4.x2 = 298;
                    PRIM.ft4.x1 = PRIM.ft4.x3 = 298 + 16;
                    PRIM.ft4.y0 = PRIM.ft4.y1 = g_ChocoboResultRows[i];
                    PRIM.ft4.y2 = PRIM.ft4.y3 = g_ChocoboResultRows[i] + 16;
                    PRIM.ft4.u0 = PRIM.ft4.u2 = g_ChocoboRacers[j].mountModel * 16 + 48;
                    PRIM.ft4.u1 = PRIM.ft4.u3 = g_ChocoboRacers[j].mountModel * 16 + 48 + 16;
                    PRIM.ft4.v0 = PRIM.ft4.v1 = 88;
                    PRIM.ft4.v2 = PRIM.ft4.v3 = 88 + 16;
                    PRIM.ft4.clut = getClut(576, 488);
                    PRIM.ft4.tpage = BET_LABEL_PAGE;
                    setlen(&PRIM.ft4, 9);
                    ADD_PRIM(4000);
                }
            }
        }
        if (timer == 10) {
            g_AkaoCmd.opcode = AKAO_PLAY_SLOT2;
            g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
            g_AkaoCmd.params[1] = SFX_DRUMROLL;
            AkaoExec();
            ChocoboTurnTickets();
        }
        // The tickets of a racing player only win with his own bird.
        if (timer == 30 && g_ChocoboPlayerRacing && winner != g_ChocoboRacers[0].mountModel) {
            ChocoboSelectAllTickets();
        }
        if (timer == 110) {
            ChocoboTurnTickets();
        }
        if (timer == 115) {
            ChocoboShowTicketPrizes();
            // The second turn has only begun: back still tells the side before it, which is up on the chosen tickets.
            if (g_ChocoboTickets[g_ChocoboBetColumn][g_ChocoboBetRow].back) {
                Savemap.memory_bank_3[CHOCOBO_VAR_PRIZE] =
                    g_ChocoboTickets[g_ChocoboBetColumn][g_ChocoboBetRow].prizeId;
            }
            Savemap.memory_bank_3[CHOCOBO_VAR_PLACE] = g_ChocoboRacers[0].finishPlace - 1;
        }
        timer++;
        g_ChocoboFrame++;
        g_ChocoboBetBlink += 2;
        g_ChocoboButtons = InputReadPadsRaw();
        if (g_ChocoboButtons != g_ChocoboPreviousButtons &&
            (g_ChocoboButtons & (PAD_START | PAD_TRIANGLE | PAD_CIRCLE | PAD_CROSS | PAD_SQUARE)) && timer >= 160) {
            g_ChocoboFadeSpeed = CHOCOBO_FADE_STEP;
        }
        if (g_ChocoboFadeAlpha >= CHOCOBO_FADE_BLACK && g_ChocoboFadeSpeed > 0) {
            g_ChocoboFadeSpeed = 0;
            g_AkaoCmd.opcode = AKAO_VOL_SLIDE_FROM_CURR;
            g_AkaoCmd.params[0] = 30;
            g_AkaoCmd.params[1] = 30;
            AkaoExec();
            break;
        }
        VSync(1);
        DrawSync(0);
        VSync(1);
        BET_DRAW_BACKGROUND();
        for (i = 0; i < CHOCOBO_RESULT_PANELS; i++) {
            PRIM.ft4 = g_ChocoboResultPanels[g_ChocoboRaceClass * CHOCOBO_RESULT_PANELS + i];
            ADD_PRIM(4000);
        }
        g_ChocoboTexturePage.tpage = BET_LABEL_PAGE;
        g_ChocoboTexturePage.code = PRIM_FT3;
        PRIM.ft3 = g_ChocoboTexturePage;
        ADD_PRIM(31);
        for (i = 0; i < LEN(g_ChocoboResultSprites); i++) {
            PRIM.sprt = g_ChocoboResultSprites[i];
            ADD_PRIM(30);
        }
        ADD_RACER_NUMBER(first, 213);
        ADD_RACER_NUMBER(second, 243);
        ChocoboDrawPrizes();
        DrawOTag(&g_ChocoboCurBuf->ot[LEN(g_ChocoboCurBuf->ot) - 1]);
        DrawOTag(g_ChocoboCurBuf->menuOt);
        ChocoboDrawFade();
    }
}

// The names of the three prizes with the signs that the tickets carry.
void ChocoboDrawPrizes(void) {
    s32 i;

    ChocoboDrawText(g_ChocoboPrizeNames[g_ChocoboPrizeIds[0]], CHOCOBO_PRIZE_NAME_LEN, 37, 172);
    ChocoboDrawText(g_ChocoboPrizeNames[g_ChocoboPrizeIds[1]], CHOCOBO_PRIZE_NAME_LEN, 37, 192);
    ChocoboDrawText(g_ChocoboPrizeNames[g_ChocoboPrizeIds[2]], CHOCOBO_PRIZE_NAME_LEN, 37, 212);
    for (i = 0; i < CHOCOBO_BET_PRIZES; i++) {
        PRIM.ft4.x0 = PRIM.ft4.x2 = 15;
        PRIM.ft4.y0 = PRIM.ft4.y1 = i * 21 + 169;
        PRIM.ft4.x1 = PRIM.ft4.x3 = 15 + 16;
        PRIM.ft4.y2 = PRIM.ft4.y3 = i * 21 + 169 + 16;
        PRIM.ft4.tpage = BET_LABEL_PAGE;
        PRIM.ft4.clut = getClut(576, 489);
        PRIM.ft4.u0 = PRIM.ft4.u2 = 216;
        PRIM.ft4.u1 = PRIM.ft4.u3 = 216 + 16;
        PRIM.ft4.v0 = PRIM.ft4.v1 = i * TICKET_SIZE + 152;
        PRIM.ft4.v2 = PRIM.ft4.v3 = i * TICKET_SIZE + 152 + 16;
        *(u32*)&PRIM.ft4.r0 = GREY_PRIM(PRIM_FT4_SEMI);
        setlen(&PRIM.ft4, 9);
        ADD_PRIM(2);
    }
}

// The length is not used, the text has an end mark.
void ChocoboDrawText(const u8* str, s32 len, s32 x, s32 y) { SysMenuDrawString(x, y, (const char*)str, TEXT_WHITE); }

// Darkens the finished frame and takes the next step of the fade.
void ChocoboDrawFade(void) {
    DRAWENV env;
    DR_ENV dr;

    if (g_ChocoboFadeAlpha) {
        env = g_ChocoboCurBuf->draw;
        env.tpage = GetTPage(0, 2, 0, 0);
        env.isbg = 0;
        SetDrawEnv(&dr, &env);
        DrawPrim(&dr);
        if (HostWidescreen()) {
            setXY4(&g_ChocoboFadePoly, -120, 0, 440, 0, -120, 240, 440, 240);
        } else {
            setXY4(&g_ChocoboFadePoly, 0, 0, 320, 0, 0, 240, 320, 240);
        }
        g_ChocoboFadePoly.r0 = g_ChocoboFadePoly.g0 = g_ChocoboFadePoly.b0 = g_ChocoboFadeAlpha;
        DrawPrim(&g_ChocoboFadePoly);
    }
    g_ChocoboFadeAlpha += g_ChocoboFadeSpeed;
    if (g_ChocoboFadeAlpha < 0) {
        g_ChocoboFadeAlpha = 0;
        g_ChocoboFadeSpeed = 0;
    } else if (g_ChocoboFadeAlpha > CHOCOBO_FADE_BLACK) {
        g_ChocoboFadeAlpha = CHOCOBO_FADE_BLACK;
    }
}
