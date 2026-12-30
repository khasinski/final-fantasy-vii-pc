#ifndef RETAIL_MAGIC_PLAY_SOUND_H
#define RETAIL_MAGIC_PLAY_SOUND_H

#include "effect.h"

// BattleAkaoCommand written out: some authors fill the command themselves.
#define PLAY_SOUND(op, pan, sound)                                                                                     \
    g_AkaoCmd.opcode = op;                                                                                             \
    g_AkaoCmd.params[0] = pan;                                                                                         \
    g_AkaoCmd.params[1] = sound;                                                                                       \
    AkaoExec()
#define PLAY_SOUND_AT(pos, op, sound) PLAY_SOUND(op, BattlePositionToStereoPan(pos), sound)

#endif
