#ifndef BATTLE_TURN_HANDLERS_H
#define BATTLE_TURN_HANDLERS_H

// Callbacks used by the dispatch tables in battle_turn.c.
#include "battle_version.h"
#include <common.h>

// g_BattleUnitEventHandlers, in unit event order
void BattleUnitResetAtbGauge(s32 unitSlot, s32 param);
void BattleUnitCloseCommandMenu(s32 unitSlot, s32 param);
void BattleUnitResetLimit(s32 unitSlot, s32 param);
void BattleUnitChkClearActiveTurn(s32 unitSlot, s32 param);
void BattleUnitResetAtbLimitTurn(s32 unitSlot, s32 param);
void BattleReceiveItem(s32 unitSlot, s32 itemId);
void BattleUnitResetTurn(s32 unitSlot, s32 param);
void BattleUnitSetBacklogState(s32 unitSlot, s32 param);
void BattleUnitSetDisabledTurn(s32 unitSlot, s32 param);
void BattleUnitClrDisabledTurn(s32 unitSlot, s32 param);
void BattleUnitSetManipulated(s32 unitSlot, s32 isManipulated);
void BattleUnitStealRndPartyItem(s32 unitSlot, s32 param);
void BattleUnitAddMenuListFlags(s32 unitSlot, s32 menuListFlags);
void BattleUnitAddEnemySkill(s32 unitSlot, s32 param);
void BattleUnitFlushEnemyTurnMasks(s32 unitSlot, s32 param);
void BattleTurnSchedUpdateParty(s32 unitSlot, s32 param);
void BattleSearchAndRemoveItemFromSlot(s32 unitSlot, s32 itemId);

// g_BattleFrameEventHandlers
void BattleFrameEventNop(void);
void BattleSetLimitBreakStringToDisplay(s32 unitSlot, s32 param);
void BattleUnitSetStolenItem(s32 unitSlot, s32 itemId);

// g_BattleMainEventHandlers, including the timers that share BattleClearStatusBit
void BattleClearStatusBit(s32 unitSlot, s32 param);
void BattleExpireDeathSentence(s32 unitSlot, s32 param);
void BattleChangeSlownumbToPetrify(s32 unitSlot, s32 param);
void BattleTickPoison(s32 unitSlot, s32 param);
void BattleStatusTimerNop(void);
void BattleMainEventNop(void);
void BattleHudResetLimit(s32 unitSlot, s32 param);
void BattleUnitQueueEnemySkill(s32 unitSlot, s32 param);
void BattleRemovePlayersFromBattle(s32 unitSlot, s32 mask);
void BattleSetItemWasStolenStringToDisplay(s32 unitSlot, s32 itemId);
void BattleUnitQueueMenuListFlags(s32 unitSlot, s32 param);
void BattleUnitMarkSensed(s32 unitSlot, s32 param);
void BattleUnitPlayAttackEffect(s32 unitSlot, s32 param);
void BattleUnitSetMenuMaxHpMp(s32 unitSlot, s32 param);
void BattleMainEventLastNop(void);

// g_BattleStatusChangeHandlers uses the same arguments on gaining and losing a status.
void BattleUnitInitStatusTimer(s32 unitSlot, s32 statusBit, s32 gained);
void BattleUnitClearStatusTimer(s32 unitSlot, s32 statusBit, s32 gained);
void BattlePostChangeSpeed(s32 unitSlot, s32 statusBit, s32 gained);
void BattlePostAddDeath(s32 unitSlot, s32 statusBit, s32 gained);
void BattlePostRemoveDeath(s32 unitSlot, s32 statusBit, s32 gained);
void BattleRestoreBattleActionIfCan(s32 unitSlot, s32 statusBit, s32 gained);
void BattlePostAddConfuseBerserk(s32 unitSlot, s32 statusBit, s32 gained);
void BattlePostRemoveConfuseBerserk(s32 unitSlot, s32 statusBit, s32 gained);
void BattlePostAddIncapacity(s32 unitSlot, s32 statusBit, s32 gained);
void BattlePostRemoveIncapacity(s32 unitSlot, s32 statusBit, s32 gained);
void BattlePostRefreshMenus(s32 unitSlot, s32 statusBit, s32 gained);
void BattleUnitSetHpChangeRate(s32 unitSlot, s32 statusBit, s32 gained);
void BattlePostAddReflect(s32 unitSlot, s32 statusBit, s32 gained);
void BattlePostChangeImprisoned(s32 unitSlot, s32 statusBit, s32 gained);
void BattlePostChangeManipulate(s32 unitSlot, s32 statusBit, s32 gained);
void BattlePostShowStatus(s32 unitSlot, s32 statusBit, s32 gained);

// Damage formulas. Entries 0x12 through 0x17 do nothing.
void BattleLowerFunc12(void);
void BattleLowerFunc13(void);
void BattleLowerFunc14(void);
void BattleLowerFunc15(void);
void BattleLowerFunc16(void);
void BattleLowerFunc17(void);
void BattleSetDamageAsNumOfEscapes(void);
#ifdef BATTLE_POST_JP
void BattleSetDamageAsMateriaCount(void);
#endif

// Hit formulas
void BattleRollPhysicalHit(void);
void BattleRollMagicalHit(void);
void BattleRollManipulateHit(void);
void BattleUpperFunc03(void);

#endif
