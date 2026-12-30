//! PSYQ=3.6 G=8 COMM=true
#ifndef RETAIL_JP // it has an older assembler, see yamada_jp.c
#define RETAIL_MAIN
#include <game.h>
#include "retail_files.h"

#define LBA_INIT_YAMADA LBA_INIT_YAMADA_BIN
#include "../../PREVIEWS/main/yamada.c"
#endif
