//! PSYQ=3.3 CC1=2.6.3 COMM=true
// Transfers to and from the video memory, collected during a frame and carried out at its end.
#include "battle/battle_private.h"

BattleImageQueueEntry* g_BattleImageQueueEnd = g_BattleImageQueue;
s32 g_BattleClutRectIndex = 0;
s32 g_BattleTextureRectIndex = 0;
RECT g_BattleClutRects[8];
RECT g_BattleTextureRects[8];
BattleImageQueueEntry g_BattleImageQueue[16];

void BattleEnqueueLoadImage(RECT* rect, u32* ptr) {
    g_BattleImageQueueEnd->method = QUEUE_LOAD_IMAGE;
    g_BattleImageQueueEnd->rect = rect;
    g_BattleImageQueueEnd->ptr = ptr;
    g_BattleImageQueueEnd++;
}

void BattleEnqueueStoreImage(RECT* rect, u32* ptr) {
    g_BattleImageQueueEnd->method = QUEUE_STORE_IMAGE;
    g_BattleImageQueueEnd->rect = rect;
    g_BattleImageQueueEnd->ptr = ptr;
    g_BattleImageQueueEnd++;
}

// unused
static void BattleEnqueueMoveImage(RECT* rect, s32 x, s32 y) {
    g_BattleImageQueueEnd->method = QUEUE_MOVE_IMAGE;
    g_BattleImageQueueEnd->rect = rect;
    g_BattleImageQueueEnd->x = x;
    g_BattleImageQueueEnd->y = y;
    g_BattleImageQueueEnd++;
}

// BUG: the colour is ignored, BattleFlushImageQueue always clears to black
void BattleEnqueueClearImage(RECT* rect, s32 r, s32 g, s32 b) {
    g_BattleImageQueueEnd->method = QUEUE_CLEAR_IMAGE;
    g_BattleImageQueueEnd->rect = rect;
    g_BattleImageQueueEnd++;
}

void BattleFlushImageQueue(void) {
    BattleImageQueueEntry* item;

    for (item = g_BattleImageQueue; item < g_BattleImageQueueEnd; item++) {
        switch (item->method) {
        case QUEUE_LOAD_IMAGE:
            LoadImage(item->rect, item->ptr);
            break;
        case QUEUE_STORE_IMAGE:
            StoreImage(item->rect, item->ptr);
            break;
        case QUEUE_MOVE_IMAGE:
            MoveImage(item->rect, item->x, item->y);
            break;
        case QUEUE_CLEAR_IMAGE:
            ClearImage(item->rect, 0, 0, 0);
            break;
        }
    }
    g_BattleImageQueueEnd = g_BattleImageQueue;
}

// unused
static void BattleResetImageQueue(void) { g_BattleImageQueueEnd = g_BattleImageQueue; }

static void BattleSetLoadClutToVram(u32* addr, s16 x, s16 y) {
    TIM_IMAGE tim;

    OpenTIM(addr);
    if (ReadTIM(&tim) == NULL) {
        return; // not a picture; the original uses what the stack holds
    }
    if (tim.crect && tim.caddr) {
        g_BattleClutRects[g_BattleClutRectIndex] = *tim.crect;
        g_BattleClutRects[g_BattleClutRectIndex].x += x & ~15;
        g_BattleClutRects[g_BattleClutRectIndex].y = y + g_BattleClutRects[g_BattleClutRectIndex].y;
        BattleEnqueueLoadImage(&g_BattleClutRects[g_BattleClutRectIndex], (u32*)tim.caddr);
        g_BattleClutRectIndex = (g_BattleClutRectIndex + 1) & 7;
    }
}

static void BattleSetLoadTextureToVram(u32* addr, s32 pageStep) {
    TIM_IMAGE tim;
    s32 page;
    s32 offset;
    s32 newPage;

    OpenTIM(addr);
    if (ReadTIM(&tim) == NULL) {
        return; // not a picture; the original uses what the stack holds
    }
    if (tim.prect && tim.paddr) {
        g_BattleTextureRects[g_BattleTextureRectIndex] = *tim.prect;
        page = (tim.prect->y & 0x300) >> 4 | (tim.prect->x & 0x3FF) >> 6;
        newPage = page + pageStep;
        offset = (page & 0x0F) * 0x40;
        g_BattleTextureRects[g_BattleTextureRectIndex].x =
            ((newPage & 0x0F) * 0x40 + (g_BattleTextureRects[g_BattleTextureRectIndex].x - offset)) & 0x3FF;
        offset = (page & 0x30) * 0x10;
        g_BattleTextureRects[g_BattleTextureRectIndex].y =
            ((newPage & 0x30) * 0x10 + (g_BattleTextureRects[g_BattleTextureRectIndex].y - offset)) & 0x1FF;
        BattleEnqueueLoadImage(&g_BattleTextureRects[g_BattleTextureRectIndex], (u32*)tim.paddr);
        g_BattleTextureRectIndex = (g_BattleTextureRectIndex + 1) & 7;
    }
}

void BattleSetLoadTimToVram(u32* addr, s16 pageStep, s16 clutX, s16 clutY) {
    BattleSetLoadClutToVram(addr, clutX, clutY);
    BattleSetLoadTextureToVram(addr, pageStep);
}
