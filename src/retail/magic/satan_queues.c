//! PSYQ=3.3 CC1=2.6.3
#include "satan.h"

void MagicInitSatanQueues(void) {
    s32 i;
    s32 j;

    for (i = 0; i < SATAN_SPIRITS; i++) {
        g_MagicQueues[i].head = g_MagicQueues[i].tail = g_MagicQueues[i].count = 0;
        for (j = 0; j < SATAN_TRAIL_LENGTH; j++) {
            g_MagicQueues[i].items[j] = 0;
        }
    }
}

// Adds a position to a trail and forgets the oldest one when the queue is full.
void MagicPushQueue(SatanQueue* queue, SVECTOR* item) {
    s32 head = queue->head;
    s32 tail = queue->tail;
    s32 count = queue->count;

    queue->items[head++] = item;
    count++;
    if (count >= SATAN_TRAIL_LENGTH) {
        count = SATAN_TRAIL_LENGTH;
    }
    if (head >= SATAN_TRAIL_LENGTH) {
        head = 0;
    }
    if (head == tail) {
        count--;
        if (count < 0) {
            count = 0;
        }
        tail++;
        if (tail >= SATAN_TRAIL_LENGTH) {
            tail = 0;
        }
    }
    queue->head = head;
    queue->tail = tail;
    queue->count = count;
}

void MagicInitSatanSpirits(void) {
    s32 i;

    g_MagicSpiritCount = 0;
    for (i = 0; i < SATAN_SPIRITS; i++) {
        g_MagicSpirits[i].flags = 0;
    }
}
