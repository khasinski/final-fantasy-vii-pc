#ifndef HOST_START_H
#define HOST_START_H

#include <common.h>

// Lets FF7_START=<GameState>[:<field or formation>] begin a new game in another place. For tests.
void HostNewGame(u16* module, u16* field, u8* disc);

// FF7_EFFECT=<command>:<first>[:<last>] shows the effects of a battle command one after the other: every attack of the
// party becomes a spell that is drawn as the next effect. For tests; the numbers are those of the tables of effect files
// in battle_anim.c.
s32 HostTestAction(s16* command, s16* attack); // 1 if it changed the action
void HostTestEffect(s16 actor, u8* command, u8* effect);

#endif
