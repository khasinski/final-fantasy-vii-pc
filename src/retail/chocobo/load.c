//! PSYQ=4.0 CC1=2.7.2 UNROLL=true
//! JP: PSYQ=3.3 CC1=2.7.2 UNROLL=true
//! JP_INT,PAL_FR,PAL_DE,PAL_ES: PSYQ=4.0 CC1=2.7.2 O=0 g=false gcoff=false

#include "chocobo_retail.h"
#include "../mini_files.h"

// The first Japanese disc stores raw sectors in FIELD. Later builds compress each resource.
#ifdef RETAIL_JP
#define LoadRaceFile SystemLoadFileBySector
#else
#define LoadRaceFile SysCdromStartLoadLzs
#endif
#define RACE_DATA MINI_LBA(CHOCOBO_DAT)

enum ChocoboLba {
#ifdef RETAIL_JP
    LBA_COURSE_B_TEXTURE = RACE_DATA + 526,
    LBA_COURSE_A_TEXTURE = RACE_DATA + 250,
    LBA_COURSE_B_MODELS = RACE_DATA + 651,
    LBA_COURSE_A_MODELS = RACE_DATA + 590,
    LBA_CLASS_C = RACE_DATA + 903,
    LBA_CLASS_B = RACE_DATA + 807,
    LBA_CLASS_A = RACE_DATA + 711,
    LBA_CLASS_S = RACE_DATA + 999,
    LBA_COURSE_B = RACE_DATA + 314,
    LBA_COURSE_A = RACE_DATA,
    LBA_MUSIC_RACE = RACE_DATA + 1097,
    LBA_MUSIC_BET = RACE_DATA + 1099,
    LBA_MUSIC_WON = RACE_DATA + 1096,
    LBA_MUSIC_LOST = RACE_DATA + 1095,
#elif defined(CHOCOBO_TRANSLATED)
    LBA_COURSE_B_TEXTURE = RACE_DATA + 299,
    LBA_COURSE_A_TEXTURE = RACE_DATA + 153,
    LBA_COURSE_B_MODELS = RACE_DATA + 347,
    LBA_COURSE_A_MODELS = RACE_DATA + 312,
    LBA_CLASS_C = RACE_DATA + 449,
    LBA_CLASS_B = RACE_DATA + 412,
    LBA_CLASS_A = RACE_DATA + 385,
    LBA_CLASS_S = RACE_DATA + 515,
    LBA_COURSE_B = RACE_DATA + 168,
    LBA_COURSE_A = RACE_DATA,
    LBA_MUSIC_RACE = RACE_DATA + 559,
    LBA_MUSIC_BET = RACE_DATA + 560,
    LBA_MUSIC_WON = RACE_DATA + 558,
    LBA_MUSIC_LOST = RACE_DATA + 557,
#else
    LBA_COURSE_B_TEXTURE = RACE_DATA + 302,
    LBA_COURSE_A_TEXTURE = RACE_DATA + 153,
    LBA_COURSE_B_MODELS = RACE_DATA + 350,
    LBA_COURSE_A_MODELS = RACE_DATA + 315,
    LBA_CLASS_C = RACE_DATA + 454,
    LBA_CLASS_B = RACE_DATA + 416,
    LBA_CLASS_A = RACE_DATA + 388,
    LBA_CLASS_S = RACE_DATA + 521,
    LBA_COURSE_B = RACE_DATA + 171,
    LBA_COURSE_A = RACE_DATA,
    LBA_MUSIC_RACE = RACE_DATA + 566,
    LBA_MUSIC_BET = RACE_DATA + 567,
    LBA_MUSIC_WON = RACE_DATA + 565,
    LBA_MUSIC_LOST = RACE_DATA + 564,
#endif
};

// The sizes of the resources in memory. On the first Japanese disc they are also the sectors that each one takes there;
// later builds still pass them, although the compressed resources are shorter. COURSE_A_MODELS_SIZE and
// COURSE_B_MODELS_SIZE are in the header, because the packets follow the models.
enum ChocoboLoadSize {
    COURSE_TEXTURE_SIZE = 256 * 256 * sizeof(u16), // textureRect
    BET_BACKGROUND_SIZE = 384 * 256 * sizeof(u16), // backgroundRect
    COURSE_A_SIZE = 0x7D000,
    COURSE_B_SIZE = 0x6A000,
    MUSIC_RACE_SIZE = 0x1000,
    MUSIC_BET_SIZE = 0x1000,
    MUSIC_WON_SIZE = 0x800,
    MUSIC_LOST_SIZE = 0x800
};

// The textures use the place of the course, which is loaded last.
#define TEXTURE_BUFFER ((u32*)CHOCOBO_TRACK_ADDRESS)

// Loads the textures and models of the course and the background of the bet screens, then the course itself.
void ChocoboLoadTrackData(s32 course, s32 raceClass) {
    // The builds without optimization give every local a place on the stack, and one word before the two rectangles
    // stays untouched: a local that the original declares and never uses.
    s32 unused;
    RECT textureRect = {384, 0, 256, 256};
    RECT backgroundRect = {320, 256, 384, 256};

    if (course) {
        LoadRaceFile(LBA_COURSE_B_TEXTURE, COURSE_TEXTURE_SIZE, TEXTURE_BUFFER, NULL);
    } else {
        LoadRaceFile(LBA_COURSE_A_TEXTURE, COURSE_TEXTURE_SIZE, TEXTURE_BUFFER, NULL);
    }

    while (SystemCdromReadChain()) {
    }

    LoadImage(&textureRect, TEXTURE_BUFFER);
    DrawSync(0);

    if (course) {
        LoadRaceFile(LBA_COURSE_B_MODELS, COURSE_B_MODELS_SIZE, (u32*)CHOCOBO_MODEL_ADDRESS, NULL);
    } else {
        LoadRaceFile(LBA_COURSE_A_MODELS, COURSE_A_MODELS_SIZE, (u32*)CHOCOBO_MODEL_ADDRESS, NULL);
    }

    while (SystemCdromReadChain()) {
    }

    switch (raceClass) {
    case CHOCOBO_CLASS_C:
        LoadRaceFile(LBA_CLASS_C, BET_BACKGROUND_SIZE, TEXTURE_BUFFER, NULL);
        break;
    case CHOCOBO_CLASS_B:
        LoadRaceFile(LBA_CLASS_B, BET_BACKGROUND_SIZE, TEXTURE_BUFFER, NULL);
        break;
    case CHOCOBO_CLASS_A:
        LoadRaceFile(LBA_CLASS_A, BET_BACKGROUND_SIZE, TEXTURE_BUFFER, NULL);
        break;
    case CHOCOBO_CLASS_S:
        LoadRaceFile(LBA_CLASS_S, BET_BACKGROUND_SIZE, TEXTURE_BUFFER, NULL);
        break;
    }

    while (SystemCdromReadChain()) {
    }

    LoadImage(&backgroundRect, TEXTURE_BUFFER);
    DrawSync(0);

    if (course) {
        LoadRaceFile(LBA_COURSE_B, COURSE_B_SIZE, (u32*)CHOCOBO_TRACK_ADDRESS, NULL);
    } else {
        LoadRaceFile(LBA_COURSE_A, COURSE_A_SIZE, (u32*)CHOCOBO_TRACK_ADDRESS, NULL);
    }

    while (SystemCdromReadChain()) {
    }
}

void ChocoboLoadMusic(void) {
    LoadRaceFile(LBA_MUSIC_RACE, MUSIC_RACE_SIZE, (u32*)CHOCOBO_MUSIC_RACE, NULL);
    while (SystemCdromReadChain()) {
    }
    LoadRaceFile(LBA_MUSIC_BET, MUSIC_BET_SIZE, (u32*)CHOCOBO_MUSIC_BET, NULL);
    while (SystemCdromReadChain()) {
    }
    LoadRaceFile(LBA_MUSIC_WON, MUSIC_WON_SIZE, (u32*)CHOCOBO_MUSIC_WON, NULL);
    while (SystemCdromReadChain()) {
    }
    LoadRaceFile(LBA_MUSIC_LOST, MUSIC_LOST_SIZE, (u32*)CHOCOBO_MUSIC_LOST, NULL);
    while (SystemCdromReadChain()) {
    }
}
