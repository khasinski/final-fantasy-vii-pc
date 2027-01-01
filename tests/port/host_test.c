// The rules of the host layer that the sources of the game rely on.
#include <common.h>
#include <libgte.h>
#include <libgpu.h>
#include <psyz/system.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../src/port/discs.h"
#include "../../src/port/memory_cards.h"
#include "../../src/port/settings.h"
#include <host/disc.h>
#include <SDL3/SDL.h>
#include <psyz/overlay_sdl3.h>

static int s_Failed;
static s32 s_Variable[4];

#define CHECK(condition)                                                                                               \
    do {                                                                                                               \
        if (!(condition)) {                                                                                            \
            fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #condition);                                            \
            s_Failed = 1;                                                                                              \
        }                                                                                                              \
    } while (0)

static void TestWords(void) {
    CHECK(HostWord(NULL) == 0);
    CHECK(HostPtr(0) == NULL);
    CHECK(HostWord(PSX_RAM(0x801B0000)) == 0x801B0000);
    CHECK(HostPtr(HostWord(&s_Variable[3])) == &s_Variable[3]);
    CHECK(HostPtr(HostWord(s_Variable) + 8) == &s_Variable[2]);
}

// The numbers are those of the GPU.
static void TestPacketLengths(void) {
    CHECK(PACKET_WORDS(POLY_F3) == 4);
    CHECK(PACKET_WORDS(POLY_FT3) == 7);
    CHECK(PACKET_WORDS(POLY_G3) == 6);
    CHECK(PACKET_WORDS(POLY_GT3) == 9);
    CHECK(PACKET_WORDS(POLY_F4) == 5);
    CHECK(PACKET_WORDS(POLY_FT4) == 9);
    CHECK(PACKET_WORDS(POLY_G4) == 8);
    CHECK(PACKET_WORDS(POLY_GT4) == 12);
    CHECK(PACKET_WORDS(LINE_F2) == 3);
    CHECK(PACKET_WORDS(LINE_F3) == 5);
    CHECK(PACKET_WORDS(TILE) == 3);
    CHECK(PACKET_WORDS(SPRT) == 4);
}

static void SetTestEnv(const char* name, const char* value) {
#ifdef _WIN32
    CHECK(_putenv_s(name, value) == 0);
#else
    CHECK(setenv(name, value, 1) == 0);
#endif
}

static void TestCards(void) {
    char path[256];

    SetTestEnv("FF7_CARDS", "cards-test");
    UseMemoryCardFolder();
    Psyz_AdjustPath(path, "bu10:BASCUS-94163FF7-S01", sizeof(path));
    CHECK(strcmp(path, "cards-test/bu10/BASCUS-94163FF7-S01") == 0);
    Psyz_AdjustPath(path, "bu00:*", sizeof(path));
    CHECK(strcmp(path, "cards-test/bu00/") == 0);
}

static void WriteText(const char* path, const char* text) {
    FILE* file = fopen(path, "w");

    fputs(text, file);
    fclose(file);
}

static void TestSettings(void) {
    enum { CIRCLE = 5, CROSS = 6 };

    remove("settings-test.txt");
    SetTestEnv("FF7_SETTINGS", "settings-test.txt");
    LoadSettings();
    CHECK(g_Settings[SETTING_RESOLUTION] == 0);
    CHECK(g_Settings[SETTING_VOLUME] == VOLUME_STEPS);
    CHECK(!BindKey(CIRCLE, SDL_SCANCODE_ESCAPE));
    CHECK(BindKey(CIRCLE, SDL_SCANCODE_X)); // was Cross
    CHECK(Psyz_GetKeyboardBinding_SDL3(CROSS) == SDL_SCANCODE_D);
    g_Settings[SETTING_RESOLUTION] = 3;
    g_Settings[SETTING_VOLUME] = 7;
    SaveSettings();
    ResetBindings();
    CHECK(Psyz_GetKeyboardBinding_SDL3(CIRCLE) == SDL_SCANCODE_D);
    LoadSettings();
    CHECK(g_Settings[SETTING_RESOLUTION] == 3);
    CHECK(g_Settings[SETTING_VOLUME] == 7);
    CHECK(Psyz_GetKeyboardBinding_SDL3(CIRCLE) == SDL_SCANCODE_X);
    CHECK(Psyz_GetKeyboardBinding_SDL3(CROSS) == SDL_SCANCODE_D);

    // Any path, also of a disc that is not there now.
    WriteText("settings-test.txt", "disc-2 = /games/a = b/FF7 (Disc 2).cue\ndisc-4 = /x.cue\n");
    LoadSettings();
    CHECK(strcmp(GetSavedDiscPath(2), "/games/a = b/FF7 (Disc 2).cue") == 0);
    CHECK(GetDiscPath(2) == NULL);
    SetSavedDiscPath(2, "");
    SaveSettings();
    LoadSettings();
    CHECK(GetSavedDiscPath(2)[0] == '\0');

    // What makes no sense leaves the first value.
    WriteText("settings-test.txt", "resolution = 99x\nvolume = -4\nnothing\nkey-Circle = Nokey\nspeed = 2x\n");
    LoadSettings();
    CHECK(g_Settings[SETTING_RESOLUTION] == 0);
    CHECK(g_Settings[SETTING_VOLUME] == VOLUME_STEPS);
    CHECK(g_Settings[SETTING_SPEED] == 1);

    // A retired font setting must not select the next option in the graphics menu.
    WriteText("settings-test.txt", "hd-backgrounds = Off\nhd-font = On\nhd-textures = On\n");
    LoadSettings();
    CHECK(g_Settings[SETTING_HD_BACKGROUNDS] == 0);
    CHECK(g_Settings[SETTING_HD_MODELS] == 1);

    // Enhancement settings & fast-forward bindings round-trip cleanly.
    g_Settings[SETTING_WIDESCREEN] = 1;
    g_Settings[SETTING_MODEL_FILTERING] = 1;
    g_Settings[SETTING_INTERPOLATION] = 1;
    g_Settings[SETTING_HD_BACKGROUNDS] = 1;
    g_Settings[SETTING_AUTO_RUN] = 1;
    g_Settings[SETTING_SKIP_INTRO] = 1;
    g_Settings[SETTING_ENCOUNTERS] = 2;
    g_Settings[SETTING_FAST_SUMMONS] = 2;
    g_Settings[SETTING_SAVE_ANYWHERE] = 1;
    CHECK(BindFastForwardKey(SDL_SCANCODE_F));
    CHECK(BindFastForwardPad(SDL_GAMEPAD_BUTTON_RIGHT_STICK));
    SaveSettings();
    ResetBindings();
    CHECK(FastForwardKey() == SDL_SCANCODE_TAB);
    CHECK(FastForwardPad() == -1);
    LoadSettings();
    CHECK(g_Settings[SETTING_WIDESCREEN] == 1);
    CHECK(g_Settings[SETTING_MODEL_FILTERING] == 1);
    CHECK(g_Settings[SETTING_INTERPOLATION] == 1);
    CHECK(g_Settings[SETTING_HD_BACKGROUNDS] == 1);
    CHECK(g_Settings[SETTING_AUTO_RUN] == 1);
    CHECK(g_Settings[SETTING_SKIP_INTRO] == 1);
    CHECK(g_Settings[SETTING_ENCOUNTERS] == 2);
    CHECK(g_Settings[SETTING_FAST_SUMMONS] == 2);
    CHECK(g_Settings[SETTING_SAVE_ANYWHERE] == 1);
    CHECK(FastForwardKey() == SDL_SCANCODE_F);
    CHECK(FastForwardPad() == SDL_GAMEPAD_BUTTON_RIGHT_STICK);
    remove("settings-test.txt");
}

static void TestDiscNames(void) {
    char name[64];

    CHECK(NameOtherDisc("FF7 (Disc 1)/FF7 (Disc 1).cue", 0, 3, name, sizeof(name)));
    CHECK(strcmp(name, "FF7 (Disc 3)/FF7 (Disc 3).cue") == 0);
    CHECK(NameOtherDisc("FF7 (Disc 1).chd", 0, 2, name, sizeof(name)));
    CHECK(strcmp(name, "FF7 (Disc 2).chd") == 0);
    CHECK(NameOtherDisc("FF7 (Disc 1)/FF7 (Disc 1).cue", 13, 2, name, sizeof(name)));
    CHECK(strcmp(name, "FF7 (Disc 1)/FF7 (Disc 2).cue") == 0);
    CHECK(NameOtherDisc("ff7_cd2.CUE", 0, 1, name, sizeof(name)));
    CHECK(strcmp(name, "ff7_cd1.CUE") == 0);
    CHECK(!NameOtherDisc("disc 12.cue", 0, 2, name, sizeof(name)));
    CHECK(!NameOtherDisc("ff7.cue", 0, 2, name, sizeof(name)));
    CHECK(!NameOtherDisc("disc 1.cue", 0, 2, name, 5));
}

static void WriteU32LE(u8* p, u32 v) {
    p[0] = (u8)(v & 0xFF);
    p[1] = (u8)((v >> 8) & 0xFF);
    p[2] = (u8)((v >> 16) & 0xFF);
    p[3] = (u8)((v >> 24) & 0xFF);
}

static size_t WriteIsoEntry(u8* buf, size_t off, const char* name, u32 lba, u32 size, u8 flags) {
    size_t nlen = strlen(name);
    size_t recLen = 33 + nlen + ((nlen & 1) == 0 ? 1 : 0);

    buf[off] = (u8)recLen;
    WriteU32LE(buf + off + 2, lba);
    WriteU32LE(buf + off + 10, size);
    buf[off + 25] = flags;
    buf[off + 32] = (u8)nlen;
    memcpy(buf + off + 33, name, nlen);
    return off + recLen;
}

static void MakeTestDisc(const char* base, const char* programName, u32 kernelSize) {
    static u8 disc[20][DISC_SECTOR_SIZE];
    char binPath[128];
    char cuePath[128];
    u8* pvd = disc[16] + DISC_DATA_OFFSET;
    u8* root = disc[18] + DISC_DATA_OFFSET;
    u8* initDir = disc[19] + DISC_DATA_OFFSET;
    size_t off = 0;
    FILE* f;

    memset(disc, 0, sizeof(disc));
    pvd[0] = 1;
    memcpy(pvd + 1, "CD001\x01", 6);
    WriteU32LE(pvd + 156 + 2, 18);   // root LBA
    WriteU32LE(pvd + 156 + 10, 2048); // root size

    off = WriteIsoEntry(root, off, programName, 24, 397312, 0);
    off = WriteIsoEntry(root, off, "INIT", 19, 2048, 2);

    off = 0;
    off = WriteIsoEntry(initDir, off, "WINDOW.BIN;1", 615, 13266, 0);
    if (kernelSize > 0) {
        off = WriteIsoEntry(initDir, off, "KERNEL.BIN;1", 622, kernelSize, 0);
    }

    snprintf(binPath, sizeof(binPath), "%s.bin", base);
    snprintf(cuePath, sizeof(cuePath), "%s.cue", base);
    f = fopen(binPath, "wb");
    CHECK(f != NULL);
    if (f != NULL) {
        fwrite(disc, sizeof(disc), 1, f);
        fclose(f);
    }
    f = fopen(cuePath, "w");
    CHECK(f != NULL);
    if (f != NULL) {
        fprintf(f, "FILE \"%s\" BINARY\n  TRACK 01 MODE2/2352\n    INDEX 01 00:00:00\n", binPath);
        fclose(f);
    }
}

static void TestDiscVersions(void) {
    static const struct {
        const char* program;
        u32 kernelSize;
        const char* expectedVersion;
        int expectedDisc;
    } cases[] = {
        {"SCUS_941.63;1", 22376, "USA", 1},
        {"SCUS_941.65;1", 22376, "USA", 3},
        {"SCES_008.67;1", 22376, "PAL", 1},
        {"SCES_108.68;1", 22376, "PAL_FR", 2},
        {"SCES_208.69;1", 22376, "PAL_DE", 3},
        {"SCES_009.00;1", 22082, "PAL_ES", 1},
        {"SCES_009.00;1", 21629, "PAL_ES_REV1", 1},
        {"SLPS_007.01;1", 20000, "JP", 2},
        {"SLPS_010.57;1", 22000, "JP_INT", 1},
    };
    size_t i;

    for (i = 0; i < LEN(cases); i++) {
        char* cue = "ver-test.cue";
        u32 winSize = 0;
        s32 winLba;

        MakeTestDisc("ver-test", cases[i].program, cases[i].kernelSize);
        CHECK(OpenDiscs(1, &cue));
        CHECK(GetGameVersion() != NULL && strcmp(GetGameVersion(), cases[i].expectedVersion) == 0);
        CHECK(GetDiscInDrive() == cases[i].expectedDisc);
        CHECK(GetProgramName() != NULL && strcmp(GetProgramName(), cases[i].program) == 0);
        winLba = HostDiscFindFile("INIT/WINDOW.BIN;1", &winSize);
        CHECK(winLba == 615 && winSize == 13266);
    }
    remove("ver-test.bin");
    remove("ver-test.cue");
}

int main(void) {
    TestWords();
    TestPacketLengths();
    TestCards();
    TestSettings();
    TestDiscNames();
    TestDiscVersions();
    return s_Failed;
}
