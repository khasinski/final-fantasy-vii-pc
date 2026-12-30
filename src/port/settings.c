#include "settings.h"
#include "discs.h"
#include "hd_backgrounds.h"
#include <host/enhancements.h>
#include <SDL3/SDL.h>
#include <psyz/audio.h>
#include <psyz/gpu.h>
#include <psyz/overlay_sdl3.h>
#include <psyz/video.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LEN(x) ((int)(sizeof(x) / sizeof(*(x))))
#define CHOICES(list) list, LEN(list)

static const char* const s_OffOn[] = {"Off", "On"};
static const char* const s_Resolutions[] = {"1x", "2x", "3x", "4x", "6x", "8x"};
static const char* const s_Dithering[] = {"Original", "Off"};
static const char* const s_Pixels[] = {"4:3 screen", "Square"};
static const char* const s_Vsync[] = {"Auto", "On", "Off"};
static const char* const s_Speeds[] = {"1x", "2x", "3x", "4x"};
static const char* const s_FastForward[] = {"2x", "3x", "4x", "8x"};
static const char* const s_FastForwardMode[] = {"Hold", "Toggle"};
static const char* const s_RunThreshold[] = {"50%", "65%", "80%", "95%"};
static const char* const s_Encounters[] = {"Normal", "Half", "Off"};
static const char* const s_FastSummons[] = {"Off", "2x", "4x"};
static const unsigned s_ResolutionFactors[] = {1, 2, 3, 4, 6, 8};
static const int s_FastForwardSpeeds[] = {2, 3, 4, 8};

const SettingInfo g_SettingInfos[NUM_SETTINGS] = {
    [SETTING_FULLSCREEN] = {"fullscreen", "Fullscreen", "Use the whole screen. F4 does the same.", CHOICES(s_OffOn), 0},
    [SETTING_RESOLUTION] = {"resolution", "Resolution", "How finely 3D is drawn. 1x is the PlayStation.",
                            CHOICES(s_Resolutions), 0},
    [SETTING_ANTIALIASING] = {"antialiasing", "Antialiasing", "Smooth the edges of models.", CHOICES(s_OffOn), 0},
    [SETTING_PRECISION] = {"precise-3d", "Precise 3D", "Models and effects without shaking or bent textures.",
                           CHOICES(s_OffOn), 0},
    [SETTING_MODEL_FILTERING] = {"model-filtering", "Model filter", "Smooth textures on 3D models.",
                                 CHOICES(s_OffOn), 0},
    [SETTING_WIDESCREEN] = {"widescreen", "Widescreen", "16:9 view in 3D scenes and wide fields.", CHOICES(s_OffOn), 0},
    [SETTING_INTERPOLATION] = {"interpolation", "Smooth 60 Hz", "Interpolate 3D motion between frames.",
                               CHOICES(s_OffOn), 0},
    [SETTING_HD_FONT] = {"hd-font", "HD font", "Draw sharp high-resolution dialogue and menu text.", CHOICES(s_OffOn), 0},
    [SETTING_HD_BACKGROUNDS] = {"hd-backgrounds", "HD backgrounds", "Draw 4x HD field backgrounds if a pack is installed.",
                                CHOICES(s_OffOn), 0},
    [SETTING_HD_MODELS] = {"hd-textures", "HD textures", "Load Duck-format HD model textures if installed.",
                           CHOICES(s_OffOn), 0},
    [SETTING_DITHERING] = {"dithering", "Dithering", "The dot pattern of the PlayStation in shaded colors.",
                           CHOICES(s_Dithering), 0},
    [SETTING_PIXELS] = {"picture", "Picture", "The shape of a TV screen, or of the pixels.", CHOICES(s_Pixels), 0},
    [SETTING_VSYNC] = {"vsync", "VSync", "On waits for the screen. Off may tear the picture.", CHOICES(s_Vsync), 0},
    [SETTING_VOLUME] = {"volume", "Volume", "Music and sound effects together.", NULL, VOLUME_STEPS + 1, VOLUME_STEPS},
    [SETTING_BACKGROUND_SOUND] = {"background-sound", "In background", "Sound while another window is in front.",
                                  CHOICES(s_OffOn), 1},
    [SETTING_SPEED] = {"speed", "Game speed", "Everything runs faster, the music too.", CHOICES(s_Speeds), 0},
    [SETTING_FAST_FORWARD] = {"fast-forward", "Fast forward", "The speed when fast forward is active.",
                              CHOICES(s_FastForward), 1},
    [SETTING_FAST_FORWARD_MODE] = {"fast-forward-mode", "FF button", "Hold the button, or press to toggle.",
                                   CHOICES(s_FastForwardMode), 0},
    [SETTING_AUTO_RUN] = {"auto-run", "Auto run", "Run by default on fields and world map; Cross walks.",
                          CHOICES(s_OffOn), 0},
    [SETTING_RUN_THRESHOLD] = {"run-threshold", "Stick run", "How far to push the left stick to run.",
                               CHOICES(s_RunThreshold), 2},
    [SETTING_SKIP_INTRO] = {"skip-intro", "Skip intro", "Start at the title screen without logos.", CHOICES(s_OffOn), 0},
    [SETTING_SKIP_MOVIES] = {"skip-movies", "Skip movies", "Press Start to skip streamed movies.", CHOICES(s_OffOn), 0},
    [SETTING_ENCOUNTERS] = {"encounters", "Encounters", "Frequency of random battles.", CHOICES(s_Encounters), 0},
    [SETTING_FAST_SUMMONS] = {"fast-summons", "Fast summons", "Speed up summon animations in battle.",
                              CHOICES(s_FastSummons), 0},
    [SETTING_SAVE_ANYWHERE] = {"save-anywhere", "Save anywhere", "Allow saving from the menu on any field.",
                               CHOICES(s_OffOn), 0},
    [SETTING_BACKGROUND_PAUSE] = {"background-pause", "Auto pause", "Stop while another window is in front.",
                                  CHOICES(s_OffOn), 0},
};

const char* const g_PadButtonNames[NUM_PAD_BUTTONS] = {
    "L2",     "R2", "L1", "R1",    "Triangle", "Circle", "Cross", "Square",
    "Select", "L3", "R3", "Start", "Up",       "Right",  "Down",  "Left",
};

int g_Settings[NUM_SETTINGS];
static int s_InitialKeys[NUM_PAD_BUTTONS], s_InitialPads[NUM_PAD_BUTTONS];
static int s_FastForwardKey = SDL_SCANCODE_TAB;
static int s_FastForwardPad = -1;
static int s_FastForwardActive;
static char s_Path[2048];

int FastForwardSpeed(void) { return s_FastForwardSpeeds[g_Settings[SETTING_FAST_FORWARD]]; }
int FastForwardKey(void) { return s_FastForwardKey; }
int FastForwardPad(void) { return s_FastForwardPad; }
int FastForwardActive(void) { return s_FastForwardActive; }

void SetFastForwardActive(int active) {
    s_FastForwardActive = active != 0;
    if (s_FastForwardActive) {
        Psyz_VideoSetSpeed(FastForwardSpeed());
    } else {
        ApplySetting(SETTING_SPEED);
    }
}

const char* PadBindingName(int binding) {
    const char* name;

    if (binding < 0) {
        return "None";
    }
    if (binding >= SDL_GAMEPAD_BUTTON_COUNT) {
        return binding == SDL_GAMEPAD_BUTTON_COUNT ? "lefttrigger" : "righttrigger";
    }
    name = SDL_GetGamepadStringForButton(binding);
    return name != NULL ? name : "";
}

static int FindPadBinding(const char* name) {
    int i;

    if (strcmp(name, "None") == 0) {
        return -1;
    }
    for (i = 0; i <= SDL_GAMEPAD_BUTTON_COUNT + 1; i++) {
        if (strcmp(name, PadBindingName(i)) == 0) {
            return i;
        }
    }
    return -1;
}

int BindKey(int button, int scancode) {
    int old = Psyz_GetKeyboardBinding_SDL3(button);
    int i;

    // Escape opens the menu, and the F keys belong to the window.
    if (scancode <= SDL_SCANCODE_UNKNOWN || scancode >= SDL_SCANCODE_COUNT || scancode == SDL_SCANCODE_ESCAPE ||
        scancode == s_FastForwardKey || (scancode >= SDL_SCANCODE_F1 && scancode <= SDL_SCANCODE_F12)) {
        return 0;
    }
    for (i = 0; i < NUM_PAD_BUTTONS; i++) {
        if (i != button && Psyz_GetKeyboardBinding_SDL3(i) == scancode) {
            Psyz_SetKeyboardBinding_SDL3(i, old);
        }
    }
    Psyz_SetKeyboardBinding_SDL3(button, scancode);
    return 1;
}

int BindPad(int button, int binding) {
    int old = Psyz_GetGamepadBinding_SDL3(button);
    int i;

    if (binding < 0 || binding > SDL_GAMEPAD_BUTTON_COUNT + 1 || binding == SDL_GAMEPAD_BUTTON_GUIDE) {
        return 0;
    }
    if (s_FastForwardPad == binding) {
        s_FastForwardPad = -1;
    }
    for (i = 0; i < NUM_PAD_BUTTONS; i++) {
        if (i != button && Psyz_GetGamepadBinding_SDL3(i) == binding) {
            Psyz_SetGamepadBinding_SDL3(i, old);
        }
    }
    Psyz_SetGamepadBinding_SDL3(button, binding);
    return 1;
}

int BindFastForwardKey(int scancode) {
    int i;

    if (scancode <= SDL_SCANCODE_UNKNOWN || scancode >= SDL_SCANCODE_COUNT || scancode == SDL_SCANCODE_ESCAPE ||
        (scancode >= SDL_SCANCODE_F1 && scancode <= SDL_SCANCODE_F12)) {
        return 0;
    }
    for (i = 0; i < NUM_PAD_BUTTONS; i++) {
        if (Psyz_GetKeyboardBinding_SDL3(i) == scancode) {
            return 0;
        }
    }
    s_FastForwardKey = scancode;
    return 1;
}

int BindFastForwardPad(int binding) {
    if (binding < 0 || binding > SDL_GAMEPAD_BUTTON_COUNT + 1 || binding == SDL_GAMEPAD_BUTTON_GUIDE) {
        return 0;
    }
    s_FastForwardPad = binding;
    return 1;
}

void ResetBindings(void) {
    int i;

    for (i = 0; i < NUM_PAD_BUTTONS; i++) {
        Psyz_SetKeyboardBinding_SDL3(i, s_InitialKeys[i]);
        Psyz_SetGamepadBinding_SDL3(i, s_InitialPads[i]);
    }
    s_FastForwardKey = SDL_SCANCODE_TAB;
    s_FastForwardPad = -1;
}

void ResetSetting(SettingId id) { g_Settings[id] = g_SettingInfos[id].initial; }

static const char* HdModelsRoot(void) {
    static char dir[2048];
    const char* env = getenv("FF7_HD_MODELS");

    if (env != NULL && *env != '\0') {
        return env;
    }
    snprintf(dir, sizeof(dir), "%shd-models", HostUserDataDir());
    return dir;
}

void ApplySetting(SettingId id) {
    int value = g_Settings[id];

    switch (id) {
    case SETTING_FULLSCREEN:
        if (getenv("PSYZ_HEADLESS") == NULL) {
            Psyz_SetFullscreen_SDL3(value);
        }
        break;
    case SETTING_RESOLUTION:
        Psyz_VideoSetInternalResolution(s_ResolutionFactors[value]);
        break;
    case SETTING_ANTIALIASING:
        Psyz_VideoSetAntialiasing(value);
        break;
    case SETTING_PRECISION:
        Psyz_VideoSetGeometryCorrection(value);
        Psyz_VideoSetEffectGeometryCorrection(value);
        break;
    case SETTING_MODEL_FILTERING:
        Psyz_VideoSetModelFiltering(value);
        break;
    case SETTING_WIDESCREEN:
        HostWidescreenApplySetting();
        break;
    case SETTING_INTERPOLATION:
        Psyz_GpuSetFrameInterpolation(value);
        break;
    case SETTING_HD_FONT:
        Psyz_GpuSetFontContextEnabled(0, value);
        Psyz_GpuSetFontContextEnabled(1, value);
        break;
    case SETTING_HD_BACKGROUNDS:
        HostHdBgSetEnabled(value);
        break;
    case SETTING_HD_MODELS:
        if (Psyz_GpuSetHdModels(value, value ? HdModelsRoot() : NULL) < 0) {
            g_Settings[SETTING_HD_MODELS] = 0;
            Psyz_GpuSetHdModels(0, NULL);
        }
        break;
    case SETTING_DITHERING:
        Psyz_VideoSetDitheringMode(value ? PSYZ_DITHER_OFF : PSYZ_DITHER_AUTO);
        break;
    case SETTING_PIXELS:
        Psyz_VideoSetAspectMode(value ? PSYZ_ASPECT_SQUARE : PSYZ_ASPECT_DISPLAY);
        break;
    case SETTING_VSYNC:
        Psyz_VideoSetVsyncMode(value == 0 ? PSYZ_VSYNC_AUTO : value == 1 ? PSYZ_VSYNC_ON : PSYZ_VSYNC_OFF);
        break;
    case SETTING_VOLUME:
        Psyz_AudioSetOutputVolume(value * 100 / VOLUME_STEPS);
        break;
    case SETTING_SPEED:
        if (!s_FastForwardActive) {
            Psyz_VideoSetSpeed(value + 1);
        }
        break;
    default: // read where they matter
        break;
    }
}

void ApplySettings(void) {
    int i;

    for (i = 0; i < NUM_SETTINGS; i++) {
        // Leave PsyZ alone where nothing differs: a start without a file is the original.
        if (g_Settings[i] != g_SettingInfos[i].initial) {
            ApplySetting(i);
        }
    }
}

static void ReadSetting(const char* name, const char* value) {
    int i;
    int k;

    if (strcmp(name, "key-FastForward") == 0) {
        BindFastForwardKey(SDL_GetScancodeFromName(value));
        return;
    }
    if (strcmp(name, "pad-FastForward") == 0) {
        int b = FindPadBinding(value);
        s_FastForwardPad = b;
        return;
    }
    for (i = 0; i < NUM_PAD_BUTTONS; i++) {
        if (strncmp(name, "key-", 4) == 0 && strcmp(name + 4, g_PadButtonNames[i]) == 0) {
            BindKey(i, SDL_GetScancodeFromName(value));
            return;
        }
        if (strncmp(name, "pad-", 4) == 0 && strcmp(name + 4, g_PadButtonNames[i]) == 0) {
            BindPad(i, FindPadBinding(value));
            return;
        }
    }
    if (strncmp(name, "disc-", 5) == 0) {
        i = atoi(name + 5);
        if (i >= 1 && i <= NUM_DISCS) {
            SetSavedDiscPath(i, value);
        }
        return;
    }
    for (i = 0; i < NUM_SETTINGS; i++) {
        const SettingInfo* info = &g_SettingInfos[i];

        if (strcmp(name, info->name) != 0) {
            continue;
        }
        if (info->choices == NULL) {
            k = atoi(value);
            if (k >= 0 && k < info->numChoices) {
                g_Settings[i] = k;
            }
            return;
        }
        for (k = 0; k < info->numChoices; k++) {
            if (strcmp(value, info->choices[k]) == 0) {
                g_Settings[i] = k;
            }
        }
        return;
    }
}

void LoadSettings(void) {
    const char* path = getenv("FF7_SETTINGS");
    char line[2300];
    const char* preferences;
    FILE* file;
    int i;

    for (i = 0; i < NUM_SETTINGS; i++) {
        ResetSetting(i);
    }
    for (i = 0; i < NUM_PAD_BUTTONS; i++) {
        s_InitialKeys[i] = Psyz_GetKeyboardBinding_SDL3(i);
        s_InitialPads[i] = Psyz_GetGamepadBinding_SDL3(i);
    }
    s_FastForwardKey = SDL_SCANCODE_TAB;
    s_FastForwardPad = -1;
    s_FastForwardActive = 0;
    if (path != NULL) {
        snprintf(s_Path, sizeof(s_Path), "%s", path);
    } else {
        if (getenv("PSYZ_HEADLESS") != NULL) {
            return;
        }
        preferences = HostUserDataDir();
        if (preferences == NULL || *preferences == '\0') {
            return;
        }
        snprintf(s_Path, sizeof(s_Path), "%ssettings.txt", preferences);
    }
    file = fopen(s_Path, "r");
    if (file == NULL) {
        return;
    }
    while (fgets(line, sizeof(line), file) != NULL) {
        char* value = strstr(line, " = ");

        line[strcspn(line, "\r\n")] = '\0';
        if (value != NULL) {
            *value = '\0';
            ReadSetting(line, value + 3);
        }
    }
    fclose(file);
}

void SaveSettings(void) {
    char temporary[2060];
    FILE* file;
    int i;
    int failed;

    if (s_Path[0] == '\0') {
        return;
    }
    snprintf(temporary, sizeof(temporary), "%s.new", s_Path);
    file = fopen(temporary, "w");
    if (file == NULL) {
        fprintf(stderr, "final-fantasy-vii-pc: cannot write %s\n", temporary);
        return;
    }
    for (i = 0; i < NUM_SETTINGS; i++) {
        const SettingInfo* info = &g_SettingInfos[i];

        if (info->choices != NULL) {
            fprintf(file, "%s = %s\n", info->name, info->choices[g_Settings[i]]);
        } else {
            fprintf(file, "%s = %d\n", info->name, g_Settings[i]);
        }
    }
    for (i = 0; i < NUM_PAD_BUTTONS; i++) {
        fprintf(file, "key-%s = %s\n", g_PadButtonNames[i], SDL_GetScancodeName(Psyz_GetKeyboardBinding_SDL3(i)));
        fprintf(file, "pad-%s = %s\n", g_PadButtonNames[i], PadBindingName(Psyz_GetGamepadBinding_SDL3(i)));
    }
    fprintf(file, "key-FastForward = %s\n", SDL_GetScancodeName(s_FastForwardKey));
    fprintf(file, "pad-FastForward = %s\n", PadBindingName(s_FastForwardPad));
    for (i = 1; i <= NUM_DISCS; i++) {
        if (GetSavedDiscPath(i)[0] != '\0') {
            fprintf(file, "disc-%d = %s\n", i, GetSavedDiscPath(i));
        }
    }
    failed = ferror(file);
    failed |= fclose(file);
    if (failed || !SDL_RenamePath(temporary, s_Path)) { // replaces the old file as a whole
        fprintf(stderr, "final-fantasy-vii-pc: cannot write %s\n", s_Path);
    }
}
