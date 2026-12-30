#ifndef BATTLE_FILES_H
#define BATTLE_FILES_H

// retail_files.h of a release is written by retail.py.
#include "retail_files.h"

#ifndef RETAIL_JP
// Files of the last battles. They are only on the last disc; the first one has empty sectors here.
#if defined(RETAIL_USA) || defined(RETAIL_JP_INT)
#define LAST_DISC_START 127101
#else
#define LAST_DISC_START 127391
#endif
#define LAST_DISC_FILE(offset, sectors) LAST_DISC_START + (offset), (sectors) * 2048
#endif

#endif
