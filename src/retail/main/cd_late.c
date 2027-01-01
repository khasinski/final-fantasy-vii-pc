//! PSYQ=3.3 CC1=2.6.3 G=4 COMM=true
#if !defined(RETAIL_JP) && !defined(RETAIL_USA)
#define RETAIL_DISC
#define CD_SMALL_DATA
#ifdef RETAIL_JP_INT
#define DISK_NUMBER_FILE "\\MINT\\DISKNUM.CNF;1"
#endif
#include "../../PREVIEWS/main/cd.c"
#endif
