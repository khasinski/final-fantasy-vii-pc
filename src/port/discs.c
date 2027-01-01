// The three discs. The game asks for one by its number; the images are found by their names or by what is on them.
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <SDL3/SDL.h>
#include <common.h>
#include <host/disc.h>
#include <psyz/cd.h>
#include "disc_picker.h"
#include "discs.h"
#include "settings.h"

#define MAX_PATH 2048

int Psyz_CdSetDiskPath(const char* path);
extern int CD_nopen; // libcd reads the directories again when it changes

typedef struct {
    const char* version;
    const char* programs[NUM_DISCS];
} ReleaseInfo;

static const ReleaseInfo s_Releases[] = {
    {"USA", {"SCUS_941.63;1", "SCUS_941.64;1", "SCUS_941.65;1"}},
    {"PAL", {"SCES_008.67;1", "SCES_108.67;1", "SCES_208.67;1"}},
    {"PAL_FR", {"SCES_008.68;1", "SCES_108.68;1", "SCES_208.68;1"}},
    {"PAL_DE", {"SCES_008.69;1", "SCES_108.69;1", "SCES_208.69;1"}},
    {"PAL_ES", {"SCES_009.00;1", "SCES_109.00;1", "SCES_209.00;1"}},
    {"PAL_ES_REV1", {"SCES_009.00;1", "SCES_109.00;1", "SCES_209.00;1"}},
    {"JP", {"SLPS_007.00;1", "SLPS_007.01;1", "SLPS_007.02;1"}},
    {"JP_INT", {"SLPS_010.57;1", "SLPS_010.58;1", "SLPS_010.59;1"}},
};

#define PAL_ES_REV1_KERNEL_SIZE 21629u

static char s_Paths[NUM_DISCS][MAX_PATH];
static char s_Saved[NUM_DISCS][MAX_PATH]; // from the settings file
static char s_Current[MAX_PATH];
static int s_CurrentDisc = -1;
static int s_ReleaseIndex = -1;
static int s_Told[NUM_DISCS];

static int DetectReleaseAndDisc(int* outRelease) {
    u32 size;
    size_t r;
    int i;

    for (r = 0; r < LEN(s_Releases); r++) {
        // PAL_ES_REV1 shares serials with PAL_ES; distinguish via INIT/KERNEL.BIN size.
        if (strcmp(s_Releases[r].version, "PAL_ES_REV1") == 0) {
            continue;
        }
        for (i = 0; i < NUM_DISCS; i++) {
            if (HostDiscFindFile(s_Releases[r].programs[i], &size) >= 0) {
                int release = (int)r;

                if (strcmp(s_Releases[r].version, "PAL_ES") == 0) {
                    u32 ksize = 0;

                    if (HostDiscFindFile("INIT/KERNEL.BIN;1", &ksize) >= 0 && ksize == PAL_ES_REV1_KERNEL_SIZE) {
                        release = (int)(r + 1); // PAL_ES_REV1
                    }
                }
                if (outRelease != NULL) {
                    *outRelease = release;
                }
                return i;
            }
        }
    }
    return -1;
}

static int FindProgram(void) {
    int release = -1;
    int disc = DetectReleaseAndDisc(&release);

    if (disc < 0) {
        return -1;
    }
    if (s_ReleaseIndex >= 0 && release != s_ReleaseIndex) {
        return -1;
    }
    if (s_ReleaseIndex < 0) {
        s_ReleaseIndex = release;
    }
    return disc;
}

const char* GetProgramName(void) {
    int disc = FindProgram();

    return (disc >= 0 && s_ReleaseIndex >= 0) ? s_Releases[s_ReleaseIndex].programs[disc] : NULL;
}

const char* GetGameVersion(void) {
    if (s_ReleaseIndex < 0) {
        FindProgram();
    }
    return s_ReleaseIndex >= 0 ? s_Releases[s_ReleaseIndex].version : NULL;
}

int NameOtherDisc(const char* path, size_t from, int number, char* result, size_t size) {
    static const char* const words[] = {"disc", "disk", "cd"};
    size_t i;
    size_t k;
    int found = 0;

    if (strlen(path) >= size) {
        return 0;
    }
    strcpy(result, path);
    for (i = from; path[i] != '\0'; i++) {
        for (k = 0; k < LEN(words); k++) {
            size_t length = strlen(words[k]);

            if (SDL_strncasecmp(path + i, words[k], length) == 0) {
                length += strspn(path + i + length, " _-(");
                if (path[i + length] >= '1' && path[i + length] <= '0' + NUM_DISCS &&
                    !isdigit((unsigned char)path[i + length + 1])) {
                    result[i + length] = '0' + number;
                    found = 1;
                }
            }
        }
    }
    return found;
}

// Keeps the path of an image if it is a disc that is still missing. The caller puts the old image back.
static void Remember(const char* path) {
    int disc;

    if (strlen(path) < MAX_PATH && HostDiscOpen(path) && (disc = FindProgram()) >= 0 && s_Paths[disc][0] == '\0') {
        strcpy(s_Paths[disc], path);
    }
}

// Beside the image in the drive: "(Disc 1)" with another number in the folder and in the name, then in the name alone,
// then any CUE file of the same folder. At last the one that the player chose another time.
static void LookForDisc(int disc) {
    char path[MAX_PATH];
    size_t folder = strlen(s_Current);
    char** names;
    int count = 0;
    int i;

    while (folder > 0 && s_Current[folder - 1] != '/' && s_Current[folder - 1] != '\\') {
        folder--;
    }
    if (NameOtherDisc(s_Current, 0, disc + 1, path, sizeof(path))) {
        Remember(path);
    }
    if (s_Paths[disc][0] == '\0' && NameOtherDisc(s_Current, folder, disc + 1, path, sizeof(path))) {
        Remember(path);
    }
    if (s_Paths[disc][0] == '\0') {
        static const char* const patterns[] = {"*.cue", "*.chd"};
        int p;

        for (p = 0; p < 2 && s_Paths[disc][0] == '\0'; p++) {
            snprintf(path, sizeof(path), "%.*s", (int)folder, folder ? s_Current : "./");
            names = SDL_GlobDirectory(folder ? path : "./", patterns[p], SDL_GLOB_CASEINSENSITIVE, &count);
            for (i = 0; i < count && s_Paths[disc][0] == '\0'; i++) {
                snprintf(path, sizeof(path), "%.*s%s", (int)folder, s_Current, names[i]);
                Remember(path);
            }
            SDL_free(names);
        }
    }
    if (s_Paths[disc][0] == '\0' && s_Saved[disc][0] != '\0') {
        Remember(s_Saved[disc]);
    }
    HostDiscOpen(s_Current);
}

void FindDiscs(void) {
    int i;

    for (i = 0; i < NUM_DISCS; i++) {
        if (s_Paths[i][0] == '\0') {
            LookForDisc(i);
        }
    }
}

const char* GetDiscPath(int number) { return s_Paths[number - 1][0] != '\0' ? s_Paths[number - 1] : NULL; }

const char* GetSavedDiscPath(int number) {
    return s_Paths[number - 1][0] != '\0' ? s_Paths[number - 1] : s_Saved[number - 1];
}

void SetSavedDiscPath(int number, const char* path) { snprintf(s_Saved[number - 1], MAX_PATH, "%s", path); }

int GetDiscInDrive(void) { return s_CurrentDisc + 1; }

static int ReadChdSectorForLibcd(struct PsyzCdRead* read) {
    u8 raw[DISC_SECTOR_SIZE];

    if (read == NULL || read->buffer == NULL || read->size > DISC_SECTOR_SIZE) {
        return -1;
    }
    if (!HostDiscReadSector((s32)read->sector, raw)) {
        return -1;
    }
    memcpy(read->buffer, raw, read->size);
    return (int)read->size;
}

static int PutIntoDrive(const char* path) {
    if (!HostDiscOpen(path)) {
        return 0;
    }
    if (HostDiscIsChd()) {
        Psyz_CdSetDiskPath(NULL);
        Psyz_CdSetReadCB(ReadChdSectorForLibcd);
    } else {
        Psyz_CdSetReadCB(NULL);
        if (Psyz_CdSetDiskPath(path) != 0) {
            return 0;
        }
    }
    memmove(s_Current, path, strlen(path) + 1);
    s_CurrentDisc = FindProgram();
    if (getenv("FF7_TRACE_OVERLAYS") != NULL) {
        fprintf(stderr, "disc %d in the drive\n", s_CurrentDisc + 1);
    }
    CD_nopen++;
    return 1;
}

// The settings file keeps the paths, and it has no folder to start from.
static void GetFullPath(const char* path, char* result) {
    char* folder = NULL;

    if (path[0] != '/' && path[0] != '\\' && path[0] != '\0' && path[1] != ':') {
        folder = SDL_GetCurrentDirectory();
    }
    snprintf(result, MAX_PATH, "%s%s", folder != NULL ? folder : "", path);
    SDL_free(folder);
}

int OpenDiscs(int count, char** cuePaths) {
    char path[MAX_PATH];
    int i;

    s_ReleaseIndex = -1;
    memset(s_Paths, 0, sizeof(s_Paths));
    for (i = 0; i < count; i++) {
        GetFullPath(cuePaths[i], path);
        Remember(path);
    }
    GetFullPath(cuePaths[0], path);
    return PutIntoDrive(path);
}

int OpenSavedDiscs(void) {
    int i;

    for (i = 0; i < NUM_DISCS; i++) {
        Remember(s_Saved[i]);
    }
    for (i = 0; i < NUM_DISCS; i++) {
        if (s_Paths[i][0] != '\0' && PutIntoDrive(s_Paths[i])) {
            return 1;
        }
    }
    return 0;
}

int AddDiscs(int count, char** cuePaths) {
    char path[MAX_PATH];
    int added = 0;
    int disc;
    int i;

    for (i = 0; i < count; i++) {
        GetFullPath(cuePaths[i], path);
        if (HostDiscOpen(path) && (disc = FindProgram()) >= 0) {
            strcpy(s_Paths[disc], path);
            added++;
        }
    }
    if (s_Current[0] != '\0') {
        HostDiscOpen(s_Current);
    }
    return added;
}

// The game waits for this disc. Returns 1 when the player chose it.
static int AskForDisc(int number) {
    static const SDL_MessageBoxButtonData buttons[] = {
        {SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 0, "Not now"},
        {SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 1, "Choose files..."},
    };
    char text[256];
    SDL_MessageBoxData box = {SDL_MESSAGEBOX_INFORMATION, NULL, "Final Fantasy VII", text, SDL_arraysize(buttons),
                              buttons, NULL};
    int button = 0;

    snprintf(text, sizeof(text),
             "The game goes on with disc %d, which was not found.\n\nChoose its CUE file now, or later in the options "
             "(Escape, Discs). Then press a button of the game.",
             number);
    if (!SDL_ShowMessageBox(&box, &button) || button != 1 || PickDiscs() != PICKER_DONE) {
        return 0;
    }
    SaveSettings();
    return s_Paths[number - 1][0] != '\0';
}

s32 HostDiscFind(s32 number) {
    int disc = number - 1;

    if (disc < 0 || disc >= NUM_DISCS) {
        return 0;
    }
    // SysCdromRecover waits for a drive that turns. PsyZ reports that only after the lid was closed, and CdInit forgets it.
    Psyz_CdShellOpen(0);
    if (s_Paths[disc][0] == '\0') {
        LookForDisc(disc);
    }
    if (s_Paths[disc][0] != '\0') {
        return 1;
    }
    if (!s_Told[disc]) {
        s_Told[disc] = 1;
        fprintf(stderr,
                "final-fantasy-vii-pc: The game goes on with disc %d, which was not found.\nPut its CUE and BIN files "
                "beside those of the disc in use, or choose them in the options, and press a button:\n%s\n",
                number, s_Current);
    }
    if (getenv("PSYZ_HEADLESS") == NULL) {
        return AskForDisc(number);
    }
    return 0;
}

s32 HostDiscInsert(s32 number) {
    char old[MAX_PATH];

    if (!HostDiscFind(number)) {
        return 0;
    }
    strcpy(old, s_Current);
    if (PutIntoDrive(s_Paths[number - 1])) {
        return 1;
    }
    s_Paths[number - 1][0] = '\0'; // the file is gone
    PutIntoDrive(old);
    return 0;
}
