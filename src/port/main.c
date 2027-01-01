// Entry point: opens the disc of the user and runs the game's own main function.
//
//   final-fantasy-vii-pc [disc.cue ...]     or FF7_DISC=disc.cue. Without either the player chooses the files once.
//
// For tests:
//   PSYZ_HEADLESS=1           no window; sound then runs on the clock of the picture
//   FF7_FRAME_LIMIT=n         end after n fields
//   FF7_CAPTURE=file          where pictures go: file.<field>.ppm
//   FF7_CAPTURE_AT=a,b,c      fields to write
//   FF7_PAD=field:mask,...    buttons (hex, as PadRead gives them) from a field on
//   FF7_STORY_DISC=n          the new game says that it goes on with this disc, so it is changed first
//   FF7_START=state[:map]   a new game begins in this GameState, or on this map of the field
//   FF7_EFFECT=command:first[:last]  see HostTestAction
//   FF7_KEYS=field:key,...    keys of the keyboard pressed at that field, by their names in SDL: Escape, Down, ...
//   FF7_PICK=file|file       what the player chooses in the window for files
//   FF7_SETTINGS=file         instead of settings.txt in the preferences folder
//   FF7_SOUND=file           what is heard, stereo in 16 bits at 44100 Hz without a header
//   FF7_TRACE_OVERLAYS=1      print every module that gets loaded and every disc that is put in
#include <SDL3/SDL.h>
#include <libgte.h>
#include <libgpu.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <psyz.h>
#include <psyz/audio.h>
#include <psyz/cd.h>
#include <psyz/system.h>
#include <psyz/video.h>
#include <host/disc.h>
#include <host/engine.h>
#include <host/enhancements.h>
#include <host/overlay.h>
#include <host/pad.h>
#include <host/start.h>
#include "disc_picker.h"
#include "discs.h"
#include "hd_downloader.h"
#include "memory_cards.h"
#include "menu_art.h"
#include "options.h"
#include "settings.h"

static long s_Field;
static long s_FieldLimit;

// What the window shows, for the captures: they come from before the menu.
static void AddMenu(u8* pixels, s32 width, s32 height) {
    s32 menuW = width;
    s32 menuH = height;
    s32 offX;
    s32 offY;
    u32 shade = g_MenuPicture[LEN(g_MenuPicture) - 1];
    s32 px;
    s32 py;
    s32 k;

    if (menuW * 3 > menuH * 4) {
        menuW = menuH * 4 / 3;
    } else {
        menuH = menuW * 3 / 4;
    }
    offX = (width - menuW) / 2;
    offY = (height - menuH) / 2;

    for (py = 0; py < height; py++) {
        for (px = 0; px < width; px++) {
            s32 idx = (py * width + px) * 3;
            u32 color = 0;

            if (px >= offX && px < offX + menuW && py >= offY && py < offY + menuH) {
                s32 x = (px - offX) * MENU_WIDTH / menuW;
                s32 y = (py - offY) * MENU_HEIGHT / menuH;
                color = g_MenuPicture[y * MENU_WIDTH + x];
            }
            for (k = 0; k < 3; k++) {
                u32 back = pixels[idx + k] * (255 - (shade >> 24)) / 255;

                pixels[idx + k] = (color >> k * 8 & 0xFF) + back * (255 - (color >> 24)) / 255;
            }
        }
    }
}

static void WriteCapture(void) {
    const char* name = getenv("FF7_CAPTURE");
    char path[1024];
    s32 width;
    s32 height;
    u8* pixels;
    FILE* file;

    DrawSync(0); // the picture that is shown next has all that is drawn so far
    pixels = OptionsIsOpen() || g_Settings[SETTING_RESOLUTION] || g_Settings[SETTING_ANTIALIASING]
                 ? Psyz_VideoAllocRenderedFrame(&width, &height)
                 : Psyz_VideoAllocCapturedFrame(&width, &height);
    if (pixels == NULL) {
        return;
    }
    if (OptionsIsOpen()) {
        AddMenu(pixels, width, height);
    }
    snprintf(path, sizeof(path), "%s.%ld.ppm", name != NULL ? name : "capture", s_Field);
    file = fopen(path, "wb");
    if (file != NULL) {
        fprintf(file, "P6\n%d %d\n255\n", width, height);
        fwrite(pixels, 3, width * height, file);
        fclose(file);
    }
    free(pixels);
}

static void WriteSound(const short* samples, int frames, void* file) { fwrite(samples, 4, frames, file); }

static s32 IsCaptureField(void) {
    const char* list = getenv("FF7_CAPTURE_AT");
    char* end;

    while (list != NULL && *list) {
        if (strtol(list, &end, 10) == s_Field) {
            return 1;
        }
        list = *end ? end + 1 : end;
    }
    return 0;
}

u32 HostPadScript(void) {
    const char* list = getenv("FF7_PAD");
    char* end;
    u32 buttons = 0;

    while (list != NULL && *list) {
        long field = strtol(list, &end, 10);
        u32 mask = strtoul(*end ? end + 1 : end, &end, 16);

        if (field > s_Field) {
            break;
        }
        buttons = mask;
        list = *end ? end + 1 : end;
    }
    return buttons;
}

static void PressKeys(void) {
    const char* list = getenv("FF7_KEYS");
    char name[32];
    long field;
    int length;

    while (list != NULL && sscanf(list, "%ld:%31[^,]%n", &field, name, &length) == 2) {
        if (field == s_Field) {
            SDL_Event event = {.key = {.type = SDL_EVENT_KEY_DOWN, .scancode = SDL_GetScancodeFromName(name)}};

            SDL_PushEvent(&event);
            event.type = SDL_EVENT_KEY_UP;
            SDL_PushEvent(&event);
        }
        list += length;
        list += *list == ',';
    }
}

// The game never returns, so it ends at a field.
static void OnBlank(void) {
    s_Field++;
    PressKeys();
    if (IsCaptureField()) {
        WriteCapture();
    }
    if (Psyz_QuitRequested() || (s_FieldLimit && s_Field >= s_FieldLimit)) {
        fprintf(stderr, "final-fantasy-vii-pc: exit after %ld fields\n", s_Field);
        exit(0);
    }
}

static void OnVSync(void) {
    OnBlank();
    OptionsRun(OnBlank);
}

// The tables of the main program that the sources leave to the disc.
static s32 LoadProgram(void) {
    u32 size;
    u32 i;
    const char* name = GetProgramName();
    s32 sector = name != NULL ? HostDiscFindFile(name, &size) : -1;
    u8 raw[DISC_SECTOR_SIZE];
    u8* image;
    s32 result;

    if (sector < 0) {
        if (HostDiscFindFile("SLPS_010.60;1", NULL) >= 0) {
            fprintf(stderr,
                    "final-fantasy-vii-pc: Final Fantasy VII International Disc 4 (Perfect Guide) is not yet "
                    "supported (insert Disc 1, 2 or 3 to play)\n");
        } else {
            fprintf(stderr,
                    "final-fantasy-vii-pc: unrecognized disc image (supported: USA, PAL EN/FR/DE/ES, JP, JP "
                    "International)\n");
        }
        return 0;
    }
    image = malloc(size + 2048);
    for (i = 0; i < size; i += 2048, sector++) {
        if (!HostDiscReadSector(sector, raw)) {
            fprintf(stderr, "final-fantasy-vii-pc: the disc image is too short\n");
            return 0;
        }
        memcpy(image + i, raw + DISC_DATA_OFFSET, 2048);
    }
    result = HostOverlayLoadMain(image, size);
    free(image);
    return result;
}

void HostNewGame(u16* module, u16* field, u8* disc) {
    const char* start = getenv("FF7_START");
    const char* storyDisc = getenv("FF7_STORY_DISC");
    int state;
    int map;

    if (storyDisc != NULL) {
        *disc = atoi(storyDisc);
    }
    if (start == NULL) {
        return;
    }
    map = *field;
    if (sscanf(start, "%d:%d", &state, &map) >= 1) {
        *module = state;
        *field = map;
        if (g_GameEngine != NULL && g_GameEngine->worldBattleParams != NULL) {
            *g_GameEngine->worldBattleParams = map; // for a battle, its formation
        }
        SetGeomOffset(0, 0); // as the field leaves it for the minigames
    }
}

static int s_TestCommand = -1, s_TestEffect, s_TestLast;

s32 HostTestAction(s16* command, s16* attack) {
    const char* test = getenv("FF7_EFFECT");

    if (test == NULL || *command != 1) { // CMD_ATTACK
        return 0;
    }
    if (s_TestCommand < 0) {
        int count = sscanf(test, "%d:%d:%d", &s_TestCommand, &s_TestEffect, &s_TestLast);

        if (count < 2) {
            return 0;
        }
        if (count == 2) {
            s_TestLast = s_TestEffect;
        }
    }
    *command = 2; // CMD_MAGIC
    *attack = 27; // Fire
    return 1;
}

void HostTestEffect(s16 actor, u8* command, u8* effect) {
    if (s_TestCommand < 0 || actor > 2 || *command != 2) {
        return;
    }
    if (s_TestEffect > s_TestLast) {
        fprintf(stderr, "effects done at field %ld\n", s_Field);
        exit(0);
    }
    fprintf(stderr, "effect %d:%d at field %ld\n", s_TestCommand, s_TestEffect, s_Field);
    *command = s_TestCommand;
    *effect = s_TestEffect++;
}

static int ChooseDiscs(const char* program) {
    PickerResult result;

    while (!OpenSavedDiscs()) {
        result = PickDiscs();
        if (result == PICKER_NO_DISC && getenv("PSYZ_HEADLESS") == NULL) {
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Final Fantasy VII",
                                     "None of these is a supported Final Fantasy VII PlayStation disc (USA, Europe, "
                                     "France, Germany, Spain, Japan or International), or the BIN file is not beside "
                                     "its CUE file.",
                                     NULL);
            continue;
        }
        if (result != PICKER_DONE) {
            fprintf(stderr, "usage: %s \"Final Fantasy VII (Disc 1).cue\" [CUE/CHD files of the other discs]\n", program);
            return 0;
        }
    }
    FindDiscs();
    SaveSettings();
    return 1;
}

int main(int argc, char** argv) {
    char* disc = getenv("FF7_DISC");
    const char* limit = getenv("FF7_FRAME_LIMIT");
    char* discArgs[8];
    int discArgCount = 0;
    int downloadBg = 0;
    int verifyBg = 0;
    int i;
    FILE* sound;

    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--portable") == 0) {
            HostEnablePortableMode();
        } else if (strcmp(argv[i], "--download-backgrounds") == 0) {
            downloadBg = 1;
        } else if (strcmp(argv[i], "--verify-backgrounds") == 0) {
            verifyBg = 1;
        } else if (discArgCount < 8) {
            discArgs[discArgCount++] = argv[i];
        }
    }
    if (getenv("PSYZ_HEADLESS") != NULL && getenv("PSYZ_AUDIO_CLOCK") == NULL) {
#ifdef _WIN32
        _putenv_s("PSYZ_AUDIO_CLOCK", "video");
#else
        setenv("PSYZ_AUDIO_CLOCK", "video", 0);
#endif
    }
    HostInstallCrashHandler();
    LoadSettings();
    HdDownloaderInit();
    if (downloadBg || verifyBg) {
        return HdDownloaderRunCli(verifyBg && !downloadBg);
    }
    if (discArgCount == 0 && (disc == NULL || *disc == '\0')) {
        if (!ChooseDiscs(argv[0])) {
            return 1;
        }
    } else if (!(discArgCount > 0 ? OpenDiscs(discArgCount, discArgs) : OpenDiscs(1, &disc))) {
        fprintf(stderr, "final-fantasy-vii-pc: cannot open %s, or the BIN file that it names\n",
                discArgCount > 0 ? discArgs[0] : disc);
        return 1;
    }
    const char* version = GetGameVersion();
    if (version == NULL) {
        fprintf(stderr, "final-fantasy-vii-pc: unrecognized disc image (supported: USA, PAL EN/FR/DE/ES, JP, JP International)\n");
        return 1;
    }
    if (!HostEngineLoad(version)) {
        return 1;
    }
    if (getenv("FF7_TRACE_OVERLAYS") != NULL) {
        fprintf(stderr, "version %s\n", version);
    }
    UseMemoryCardFolder();
    Psyz_SetTitle("Final Fantasy VII");
    OptionsInit();
    HostOverlayInit();
    if (!LoadProgram()) {
        return 1;
    }
    if (!MenuArtLoad()) {
        fprintf(stderr, "final-fantasy-vii-pc: the disc image has no menu pictures\n");
        return 1;
    }
    s_FieldLimit = limit != NULL ? atol(limit) : 0;
    Psyz_SetVSyncCb(OnVSync);
    if (getenv("FF7_SOUND") != NULL && (sound = fopen(getenv("FF7_SOUND"), "wb")) != NULL) {
        Psyz_AudioSetCaptureCallback(WriteSound, sound);
    }
    Psyz_AudioInit(); // PsyZ opens the device by itself only when the disc plays sound
    g_GameEngine->gameMain();
    return 0;
}
