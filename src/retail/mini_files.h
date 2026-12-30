#ifndef RETAIL_MINI_FILES_H
#define RETAIL_MINI_FILES_H

#include "retail_files.h"

// Where a file of a minigame is on the disc, for example MINI_LBA(CHOCOBO_DAT). The first release has the files of the
// minigames in the folder of the field, later ones have a folder MINI.
#ifdef RETAIL_JP
#define MINI_LBA(name) LBA_FIELD_##name
#define MINI_SIZE(name) SIZE_FIELD_##name
#else
#define MINI_LBA(name) LBA_MINI_##name
#define MINI_SIZE(name) SIZE_MINI_##name
#endif

// An entry of a table of files: first sector and size.
#define MINI_DISC_FILE(name) {MINI_LBA(name), MINI_SIZE(name)}

#endif
