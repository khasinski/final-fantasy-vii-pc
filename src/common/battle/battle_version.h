#ifndef BATTLE_VERSION_H
#define BATTLE_VERSION_H

// PREVIEWS and the first Japanese release share the early battle rules. The US,
// International and PAL releases add the enemy markers and new animation opcodes.
#include "release.h"

// PREVIEWS already limits steal attempts to the last eight hits and carries
// the previous selection into the next Quadra Magic cast. JP alone differs.
#ifdef RETAIL_JP
#define QUADRA_RESELECT_FROM_SEQUENCE
#define STEAL_ON_EVERY_HIT
#endif

#ifdef RETAIL_AFTER_JP
#define BATTLE_POST_JP
#define AIRE_TAM_STORM_DAMAGE
#define ESCAPE_DAMAGE_IGNORES_LEVEL
#define RECORD_ACTION_BEFORE_AI
#define KEEP_DEATH_SENTENCE_TIMER_UNSET
#define PRESERVE_FROG_SELF_EFFECT
#define NAME_ENEMY_IN_FAILURE_MESSAGE
#define SEPARATE_BATTLE_MESSAGE_COPY
// Special weapon formulas A4-A8 take the original attack power into account.
#define SCALED_WEAPON_POWER
// Counter + Mime keeps the counter priority. Turn counting waits for the copies.
#define MIME_CHAINED_TURNS
// Copies use the original command's materia effects without spending another All.
#define MIME_SKIP_COMMAND_MENU
// Backing out of the second target restores the first item without leaving step two.
#define W_ITEM_REFUND_ON_TARGET_CANCEL
#endif

#endif
