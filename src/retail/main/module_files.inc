// Where the sounds and the modules are on the disc.
#include "retail_files.h"

// The table was made before the last build of these modules
#if defined(RETAIL_JP)
#undef SIZE_FIELD_FIELD_BIN
#define SIZE_FIELD_FIELD_BIN 84478
#undef SIZE_FIELD_SNOBO_BIN
#define SIZE_FIELD_SNOBO_BIN 74784
#undef SIZE_FIELD_SNOBO2_BIN
#define SIZE_FIELD_SNOBO2_BIN 74126
#elif defined(RETAIL_PAL)
#undef SIZE_FIELD_FIELD_BIN
#define SIZE_FIELD_FIELD_BIN 85487
#undef SIZE_MINI_SNOBO_BIN
#define SIZE_MINI_SNOBO_BIN 70482
#elif defined(RETAIL_PAL_DE)
#undef SIZE_FIELD_FIELD_BIN
#define SIZE_FIELD_FIELD_BIN 85468
#undef SIZE_MINI_SNOBO_BIN
#define SIZE_MINI_SNOBO_BIN 70471
#undef SIZE_MINI_SNOBO2_BIN
#define SIZE_MINI_SNOBO2_BIN 81464
#elif defined(RETAIL_PAL_FR)
#undef SIZE_MINI_SNOBO_BIN
#define SIZE_MINI_SNOBO_BIN 70473
#undef SIZE_MINI_SNOBO2_BIN
#define SIZE_MINI_SNOBO2_BIN 81469
#elif defined(RETAIL_PAL_ES) || defined(RETAIL_PAL_ES_REV1)
#undef SIZE_FIELD_FIELD_BIN
#define SIZE_FIELD_FIELD_BIN 85490
#undef SIZE_MINI_SNOBO_BIN
#define SIZE_MINI_SNOBO_BIN 70478
#undef SIZE_MINI_SNOBO2_BIN
#define SIZE_MINI_SNOBO2_BIN 81446
#endif

#ifdef RETAIL_JP
#define MINIGAME(name) {LBA_FIELD_##name##_BIN, SIZE_FIELD_##name##_BIN}
#else
#define MINIGAME(name) {LBA_MINI_##name##_BIN, SIZE_MINI_##name##_BIN}
#endif
#define DISC_FILE_ENTRY(name) {DISC_FILE(name)}

Yamada yama_sound_instr_all = DISC_FILE_ENTRY(SOUND_INSTR_ALL);
Yamada yama_sound_effect = DISC_FILE_ENTRY(SOUND_EFFECT_ALL);
Yamada yama_sound_instr_dat = DISC_FILE_ENTRY(SOUND_INSTR_DAT);
Yamada yama_sound_instr2_all = DISC_FILE_ENTRY(SOUND_INSTR2_ALL);
Yamada yama_sound_instr2_dat = DISC_FILE_ENTRY(SOUND_INSTR2_DAT);
Yamada yama_field_field = DISC_FILE_ENTRY(FIELD_FIELD_BIN);
Yamada yama_world_world = DISC_FILE_ENTRY(WORLD_WORLD_BIN);
Yamada yama_mini_condor = MINIGAME(CONDOR);
Yamada yama_mini_snobo = MINIGAME(SNOBO);
Yamada yama_mini_snobo2 = MINIGAME(SNOBO2);
Yamada yama_field_dschange = DISC_FILE_ENTRY(FIELD_DSCHANGE_X);
Yamada yama_field_ending = DISC_FILE_ENTRY(FIELD_ENDING_X);
Yamada yama_mini_chocobo = MINIGAME(CHOCOBO);
Yamada yama_mini_jet = MINIGAME(JET);
Yamada yama_mini_submar = MINIGAME(SUBMAR);
Yamada yama_mini_highway = MINIGAME(HIGHWAY);
