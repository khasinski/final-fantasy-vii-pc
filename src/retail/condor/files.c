//! PSYQ=3.3
// Where the files of Fort Condor are on the retail discs: sector and size, by CondorFileId. Nothing loads the last one,
// which has no number there.
#include "condor.h"
#include "../mini_files.h"

#ifdef RETAIL_JP
#define CONDOR_END_FILE MINI_DISC_FILE(END_BIN)
#else
#define CONDOR_END_FILE MINI_DISC_FILE(CDREND_BIN)
#endif

s32 g_CondorFiles[7][2] = {
    MINI_DISC_FILE(CONDOR0_LZS), MINI_DISC_FILE(CONDOR1_LZS), MINI_DISC_FILE(CONDOR2_LZS), MINI_DISC_FILE(CONDOR3_LZS),
    MINI_DISC_FILE(DATA_BIN),    MINI_DISC_FILE(CONDOR4_LZS), CONDOR_END_FILE,
};
