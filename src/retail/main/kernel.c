//! PSYQ=3.6 CC1=2.7.2 G=8 COMM=true
#ifndef RETAIL_JP
#define KERNEL_RETAIL_TEXT
#if defined(RETAIL_PAL_DE) || defined(RETAIL_PAL_FR) || defined(RETAIL_PAL_ES) || defined(RETAIL_PAL_ES_REV1)
#define KERNEL_TEXT_CAPACITY 0x5F60
#else
#define KERNEL_TEXT_CAPACITY 0x5E00
#endif

#include "battle/battle_private.h"
#include "main/main_private.h"

#include "../../PREVIEWS/main/kernel.c"
#endif
