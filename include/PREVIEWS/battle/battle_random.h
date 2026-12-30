#ifndef BATTLE_RANDOM_H
#define BATTLE_RANDOM_H

#include <common.h>

// Used by the initial ATB gauges in BATINI and by battle turns. The rain
// animation calls it with an implicit int return type (see battle_popup.c).
u16 BattleGetRndU16(void);

#endif
