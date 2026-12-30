//! PSYQ=3.3 CC1=2.6.3
#include "knights.h"

extern s32 g_MagicTargetCursor;

// Each knight consumes one strictly increasing run of actor slots. A repeated or lower slot belongs to
// the next hit. The hit index is the position in the full list, including all earlier knights' targets.
void MagicQueueKnightDamage(void) {
    BattleEvent* event;
    s32 targetSlot;

    if (!g_BattlePaused) {
        while (1) {
            targetSlot = g_BattleTargetSlots[g_MagicTargetCursor];
            if (targetSlot == TARGET_LIST_END) {
                break;
            }
            event = BattleEventQueuePush(BATTLE_EVENT_TARGET_SEQUENCE);
            event->target = targetSlot;
            event->u.hit = g_MagicTargetCursor;
            g_MagicTargetCursor++;
            if (g_BattleTargetSlots[g_MagicTargetCursor] <= g_BattleTargetSlots[g_MagicTargetCursor - 1]) {
                break;
            }
        }
    }
}
