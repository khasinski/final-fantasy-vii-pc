#include "options.h"
#include "disc_picker.h"
#include "discs.h"
#include "hd_backgrounds.h"
#include "hd_downloader.h"
#include "memory_cards.h"
#include "menu_art.h"
#include "settings.h"
#include "window_picture.h"
#include <SDL3/SDL.h>
#include <host/disc.h>
#include <host/engine.h>
#include <main/sysmenu.h>
#include <savevars.h>
#include <psyz/audio.h>
#include <psyz/overlay_sdl3.h>
#include <psyz/video.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Laid out as the game's Item menu: pages, help, list.
#define SCREEN_Y 8
#define PAGE_WIDTH 70
#define VALUE_X 150
#define ROW_HEIGHT 16
#define VISIBLE_ROWS 9
#define LIST_Y (SCREEN_Y + 51)
#define ACTIONS_Y (SCREEN_Y + 204)
#define REPEAT_FIRST 24 // blanks until a held direction repeats
#define REPEAT_NEXT 5
#define STICK_PRESSED 16000
#define STICK_RELEASED 10000

typedef enum { PAGE_GRAPHICS, PAGE_CONTROLS, PAGE_SOUND, PAGE_GAME, PAGE_DISCS, NUM_PAGES } Page;
typedef enum { ACTION_RESUME, ACTION_DEFAULTS, ACTION_QUIT, NUM_ACTIONS } Action;
typedef enum { FOCUS_PAGES, FOCUS_ROWS, FOCUS_ACTIONS } Focus;
typedef enum {
    INPUT_NONE,
    INPUT_UP,
    INPUT_DOWN,
    INPUT_LEFT,
    INPUT_RIGHT,
    INPUT_CONFIRM,
    INPUT_CANCEL,
    INPUT_PREVIOUS,
    INPUT_NEXT,
    INPUT_CLOSE
} Input;

// By the bit of the PlayStation pad.
static const Input s_PadInputs[NUM_PAD_BUTTONS] = {
    INPUT_NONE,    INPUT_NONE, INPUT_PREVIOUS, INPUT_NEXT, INPUT_NONE, INPUT_CONFIRM, INPUT_CANCEL, INPUT_NONE,
    INPUT_NONE,    INPUT_NONE, INPUT_NONE,     INPUT_CONFIRM, INPUT_UP, INPUT_RIGHT,  INPUT_DOWN,   INPUT_LEFT,
};
static const u8 s_ControlRows[] = {12, 14, 15, 13, 5, 6, 4, 7, 2, 3, 0, 1, 11, 8}; // the game has no use for L3 and R3
static const char* const s_PageNames[NUM_PAGES] = {"Graphics", "Controls", "Sound", "Game", "Discs"};
static const char* const s_ActionNames[NUM_ACTIONS] = {"Resume", "Defaults", "Quit game"};
static const char* const s_ActionHelp[NUM_ACTIONS] = {
    "Back to the game.",
    "The first values of this page.",
    "What you have not saved is lost.",
};
static const u8 s_FirstSetting[NUM_PAGES + 1] = {SETTING_FULLSCREEN, SETTING_VOLUME, SETTING_VOLUME, SETTING_SPEED,
                                                 NUM_SETTINGS,       NUM_SETTINGS};

static struct {
    s32 open;
    Page page;
    Focus focus;
    s32 row;
    s32 scroll;
    Action action;
    s32 capturing; // the row waits for a key or a button
    s32 sure;      // to quit, or to put in a disc that the story does not need
    s32 picking;   // the window for files is open
    s32 dirty;
    const char* notice; // instead of the help
    Input held;
    s32 heldBlanks;
    s32 stick; // is pushed
} s_Menu;
static s32 s_WantOpen;
static s32 s_Headless;

int OptionsIsOpen(void) { return s_Menu.open; }

static s32 CountRows(void) {
    if (s_Menu.page == PAGE_CONTROLS) {
        return LEN(s_ControlRows) + 1; // + Fast forward binding
    }
    if (s_Menu.page == PAGE_DISCS) {
        return NUM_DISCS + 1;
    }
    if (s_Menu.page == PAGE_GRAPHICS) {
        return s_FirstSetting[s_Menu.page + 1] - s_FirstSetting[s_Menu.page] + 2;
    }
    return s_FirstSetting[s_Menu.page + 1] - s_FirstSetting[s_Menu.page] + (s_Menu.page == PAGE_GAME ? 2 : 0);
}

static s32 IsFastForwardRow(s32 row) { return s_Menu.page == PAGE_CONTROLS && row == LEN(s_ControlRows); }

static s32 IsFolderRow(s32 row) { return s_Menu.page == PAGE_GAME && row == CountRows() - 2; }

static s32 IsSaveEditorRow(s32 row) { return s_Menu.page == PAGE_GAME && row == CountRows() - 1; }

static s32 IsHdDownloadRow(s32 row) { return s_Menu.page == PAGE_GRAPHICS && row == CountRows() - 2; }

static s32 IsHdVerifyRow(s32 row) { return s_Menu.page == PAGE_GRAPHICS && row == CountRows() - 1; }

static const char* PadName(s32 binding) {
    static const char* const names[] = {"South",  "East",    "West",     "North",     "Back",
                                        "Guide",  "Start",   "L stick",  "R stick",   "L shoulder",
                                        "R shoulder", "Pad up", "Pad down", "Pad left", "Pad right"};
    static const char* const labels[] = {NULL, "A", "B", "X", "Y", "Cross", "Circle", "Square", "Triangle"};
    SDL_JoystickID* pads;
    SDL_GamepadButtonLabel label = SDL_GAMEPAD_BUTTON_LABEL_UNKNOWN;

    if (binding < 0) {
        return "None";
    }
    if (binding >= SDL_GAMEPAD_BUTTON_COUNT) {
        return binding == SDL_GAMEPAD_BUTTON_COUNT ? "L trigger" : "R trigger";
    }
    if (binding <= SDL_GAMEPAD_BUTTON_NORTH && (pads = SDL_GetGamepads(NULL)) != NULL) {
        if (pads[0] != 0) { // as printed on the one that is connected
            label = SDL_GetGamepadButtonLabelForType(SDL_GetGamepadTypeForID(pads[0]), binding);
        }
        SDL_free(pads);
    }
    if (label > SDL_GAMEPAD_BUTTON_LABEL_UNKNOWN && label < LEN(labels)) {
        return labels[label];
    }
    return binding >= 0 && binding < LEN(names) ? names[binding] : PadBindingName(binding);
}

static void DrawSetting(s32 y, SettingId id) {
    const SettingInfo* info = &g_SettingInfos[id];
    char number[8];
    s32 x = VALUE_X;
    s32 i;

    MenuArtText(40, y, info->label, TEXT_CYAN);
    if (info->choices == NULL) {
        MenuArtSlider(VALUE_X, y, 136, g_Settings[id], info->numChoices - 1);
        snprintf(number, sizeof(number), "%d%%", g_Settings[id] * 100 / (info->numChoices - 1));
        MenuArtText(VALUE_X + 146, y, number, TEXT_WHITE);
        return;
    }
    for (i = 0; i < info->numChoices; i++) {
        s32 end = MenuArtText(x, y, info->choices[i], g_Settings[id] == i ? TEXT_WHITE : TEXT_GREY);

        x = info->numChoices <= 3 ? x + (info->numChoices == 2 ? 86 : 65) : end + 12;
    }
}

static void DrawDiscRow(s32 y, s32 row) {
    char name[8];

    if (row == NUM_DISCS) {
        MenuArtText(40, y, "Disc files", TEXT_CYAN);
        MenuArtText(VALUE_X, y, s_Menu.picking ? "Choosing..." : "Choose", TEXT_WHITE);
        return;
    }
    snprintf(name, sizeof(name), "Disc %d", row + 1);
    MenuArtText(40, y, name, TEXT_CYAN);
    if (row + 1 == GetDiscInDrive()) {
        MenuArtText(VALUE_X, y, "In the drive", TEXT_WHITE);
    } else {
        MenuArtText(VALUE_X, y, GetDiscPath(row + 1) != NULL ? "Put in" : "Not found", TEXT_GREY);
    }
}

static void DrawRow(s32 y, s32 row) {
    s32 button;

    if (s_Menu.page == PAGE_DISCS) {
        DrawDiscRow(y, row);
        return;
    }

    if (s_Menu.page != PAGE_CONTROLS) {
        if (IsFolderRow(row)) {
            MenuArtText(40, y, "Memory cards", TEXT_CYAN);
            MenuArtText(VALUE_X, y, "Open folder", TEXT_WHITE);
        } else if (IsSaveEditorRow(row)) {
            MenuArtText(40, y, "Save editor", TEXT_CYAN);
            MenuArtText(VALUE_X, y, "Open", TEXT_WHITE);
        } else if (IsHdDownloadRow(row)) {
            char label[32];
            MenuArtText(40, y, "HD pack", TEXT_CYAN);
            if (HdDownloaderBusy()) {
                snprintf(label, sizeof(label), "Cancel (%d%%)", HdDownloaderPercent());
                MenuArtText(VALUE_X, y, label, TEXT_YELLOW);
            } else {
                MenuArtText(VALUE_X, y, HostHdBgHasActivePack() ? "Update pack" : "Download pack", TEXT_WHITE);
            }
        } else if (IsHdVerifyRow(row)) {
            MenuArtText(40, y, "Verify pack", TEXT_CYAN);
            if (HdDownloaderBusy()) {
                MenuArtText(VALUE_X, y, "Busy...", TEXT_GREY);
            } else if (HostHdBgHasActivePack()) {
                MenuArtText(VALUE_X, y, "Verify files", TEXT_WHITE);
            } else {
                MenuArtText(VALUE_X, y, "Not installed", TEXT_GREY);
            }
        } else {
            DrawSetting(y, s_FirstSetting[s_Menu.page] + row);
        }
        return;
    }
    if (IsFastForwardRow(row)) {
        MenuArtText(40, y, "Fast forward", TEXT_CYAN);
        if (s_Menu.capturing && row == s_Menu.row) {
            MenuArtText(VALUE_X, y, "Press a key or a button", TEXT_YELLOW);
            return;
        }
        MenuArtText(VALUE_X, y, SDL_GetScancodeName(FastForwardKey()), TEXT_WHITE);
        MenuArtText(VALUE_X + 100, y, PadName(FastForwardPad()), TEXT_WHITE);
        return;
    }
    button = s_ControlRows[row];
    MenuArtText(40, y, g_PadButtonNames[button], TEXT_CYAN);
    if (s_Menu.capturing && row == s_Menu.row) {
        MenuArtText(VALUE_X, y, "Press a key or a button", TEXT_YELLOW);
        return;
    }
    MenuArtText(VALUE_X, y, SDL_GetScancodeName(Psyz_GetKeyboardBinding_SDL3(button)), TEXT_WHITE);
    MenuArtText(VALUE_X + 100, y, PadName(Psyz_GetGamepadBinding_SDL3(button)), TEXT_WHITE);
}

// The end of a file's name, as much as fits. The font has only ASCII.
static const char* GetDiscHelp(s32 row) {
    static char text[80];
    const char* path = row < NUM_DISCS ? GetDiscPath(row + 1) : NULL;
    const char* name;
    s32 i;

    if (row == NUM_DISCS) {
        return "The CUE files, all at once or one by one.";
    }
    if (path == NULL) {
        return "Confirm to choose its CUE file.";
    }
    for (name = path; *path; path++) {
        if (*path == '/' || *path == '\\') {
            name = path + 1;
        }
    }
    while (strlen(name) >= sizeof(text) || MenuArtTextWidth(name) > 330) {
        name++;
    }
    for (i = 0; name[i]; i++) {
        text[i] = name[i] >= ' ' && name[i] <= '~' ? name[i] : '?';
    }
    text[i] = '\0';
    return text;
}

static const char* GetHelp(void) {
    if (s_Menu.notice != NULL) {
        return s_Menu.notice;
    }
    if (s_Menu.focus == FOCUS_ACTIONS) {
        return s_ActionHelp[s_Menu.action];
    }
    if (s_Menu.focus == FOCUS_PAGES) {
        return "";
    }
    if (s_Menu.page == PAGE_CONTROLS) {
        return s_Menu.capturing ? "Escape keeps the old one." : "Keyboard and gamepad. Confirm to change.";
    }
    if (s_Menu.page == PAGE_DISCS) {
        return GetDiscHelp(s_Menu.row);
    }
    if (IsFolderRow(s_Menu.row)) {
        return "Your saved games are here.";
    }
    if (IsSaveEditorRow(s_Menu.row)) {
        return "Opens ff7-save-editor for your memory cards.";
    }
    if (IsHdDownloadRow(s_Menu.row) || IsHdVerifyRow(s_Menu.row)) {
        const char* status = HdDownloaderStatus();
        if (status != NULL && *status != '\0') {
            return status;
        }
        return IsHdDownloadRow(s_Menu.row) ? "Download or update the 4x HD background pack."
                                           : "Verify SHA-256 checksums of the installed HD pack.";
    }
    return g_SettingInfos[s_FirstSetting[s_Menu.page] + s_Menu.row].help;
}

static void Draw(void) {
    s32 rows = CountRows();
    s32 i;

    MenuArtClear();
    MenuArtWindow(0, SCREEN_Y + 5, 364, 24);
    MenuArtWindow(0, SCREEN_Y + 29, 364, 22);
    MenuArtWindow(0, LIST_Y, 364, ACTIONS_Y - LIST_Y);
    MenuArtWindow(0, ACTIONS_Y, 364, 24);

    for (i = 0; i < NUM_PAGES; i++) {
        MenuArtText(36 + i * PAGE_WIDTH, SCREEN_Y + 11, s_PageNames[i], i == s_Menu.page ? TEXT_WHITE : TEXT_GREY);
    }
    MenuArtText(16, SCREEN_Y + 34, GetHelp(), s_Menu.notice != NULL ? TEXT_YELLOW : TEXT_WHITE);
    for (i = 0; i < VISIBLE_ROWS && s_Menu.scroll + i < rows; i++) {
        DrawRow(LIST_Y + 7 + i * ROW_HEIGHT, s_Menu.scroll + i);
    }
    if (rows > VISIBLE_ROWS) {
        MenuArtScrollbar(352, LIST_Y + 4, ACTIONS_Y - LIST_Y - 8, s_Menu.scroll, VISIBLE_ROWS, rows);
    }
    for (i = 0; i < NUM_ACTIONS; i++) {
        MenuArtText(40 + i * 110, ACTIONS_Y + 6, s_ActionNames[i], TEXT_WHITE);
    }
    switch (s_Menu.focus) {
    case FOCUS_PAGES:
        MenuArtHand(10 + s_Menu.page * PAGE_WIDTH, SCREEN_Y + 10);
        break;
    case FOCUS_ROWS:
        MenuArtHand(12, LIST_Y + 6 + (s_Menu.row - s_Menu.scroll) * ROW_HEIGHT);
        break;
    case FOCUS_ACTIONS:
        MenuArtHand(14 + s_Menu.action * 110, ACTIONS_Y + 5);
        break;
    }
}

static void SelectRow(s32 row) {
    s_Menu.focus = FOCUS_ROWS;
    s_Menu.row = row;
    s_Menu.scroll = SDL_clamp(s_Menu.scroll, row - VISIBLE_ROWS + 1, row);
}

static void SelectPage(s32 page) {
    s_Menu.page = (page + NUM_PAGES) % NUM_PAGES;
    s_Menu.row = 0;
    s_Menu.scroll = 0;
}

static void OpenCardFolder(void) {
    char url[4096] = "file://";
    const char* path = MemoryCardFolder();
    s32 length = 7;

    if (*path == '\0') {
        s_Menu.notice = "This start of the game has no folder.";
        return;
    }
    if (*path != '/') { // C:/...
        url[length++] = '/';
    }
    for (; *path && length < sizeof(url) - 4; path++) {
        if (SDL_isalnum((u8)*path) || SDL_strchr("/\\:._-~", *path) != NULL) {
            url[length++] = *path == '\\' ? '/' : *path;
        } else {
            length += snprintf(url + length, 4, "%%%02X", (u8)*path);
        }
    }
    url[length] = '\0';
    if (!SDL_OpenURL(url)) {
        s_Menu.notice = "The folder does not open.";
    }
}

static void OpenSaveEditor(void) {
#ifdef _WIN32
    static const char* const kCandidates[] = {
        "ff7-save-editor.exe",
        "save-editor\\target\\release\\ff7-save-editor.exe",
        "..\\save-editor\\target\\release\\ff7-save-editor.exe",
    };
#else
    static const char* const kCandidates[] = {
        "ff7-save-editor",
        "save-editor/target/release/ff7-save-editor",
        "../save-editor/target/release/ff7-save-editor",
        "../../save-editor/target/release/ff7-save-editor",
    };
#endif
    const char* base = SDL_GetBasePath();
    const char* cards = MemoryCardFolder();
    char found[2048] = "";
    const char* args[3];
    size_t i;

    for (i = 0; i < LEN(kCandidates) && found[0] == '\0'; i++) {
        char probe[2048];
        if (base != NULL && *base != '\0') {
            snprintf(probe, sizeof(probe), "%s%s", base, kCandidates[i]);
            if (SDL_GetPathInfo(probe, NULL)) {
                snprintf(found, sizeof(found), "%s", probe);
                break;
            }
        }
        if (SDL_GetPathInfo(kCandidates[i], NULL)) {
            snprintf(found, sizeof(found), "%s", kCandidates[i]);
            break;
        }
    }
    if (found[0] == '\0') {
        s_Menu.notice = "Put ff7-save-editor beside the game.";
        return;
    }
    args[0] = found;
    args[1] = (cards != NULL && *cards != '\0') ? cards : NULL;
    args[2] = NULL;
    if (SDL_CreateProcess(args, false) == NULL) {
        s_Menu.notice = "Could not start ff7-save-editor.";
    }
}

static void ChangeSetting(s32 step, s32 wrap) {
    SettingId id = s_FirstSetting[s_Menu.page] + s_Menu.row;
    s32 count = g_SettingInfos[id].numChoices;
    s32 value = g_Settings[id] + step;

    if (wrap) {
        value = (value + count) % count;
    }
    if (value >= 0 && value < count && value != g_Settings[id]) {
        g_Settings[id] = value;
        ApplySetting(id);
    }
}

static void RestorePage(void) {
    s32 i;

    if (s_Menu.page == PAGE_CONTROLS) {
        ResetBindings();
    }
    for (i = s_FirstSetting[s_Menu.page]; i < s_FirstSetting[s_Menu.page + 1]; i++) {
        ResetSetting(i);
        ApplySetting(i);
    }
    s_Menu.notice = s_Menu.page == PAGE_DISCS ? "Nothing to set back on this page." : "This page has its first values again.";
}

static void ChooseFiles(void) {
    s_Menu.picking = DiscPickerStart();
    if (!s_Menu.picking) {
        s_Menu.notice = "The window for files does not open.";
    }
}

static void FinishChoosing(void) {
    PickerResult result = DiscPickerPoll();

    if (result == PICKER_OPEN) {
        return;
    }
    s_Menu.picking = 0;
    s_Menu.dirty = 1;
    s_Menu.notice = result == PICKER_NO_DISC  ? "No supported Final Fantasy VII disc is among these files."
                    : result == PICKER_FAILED ? "The window for files does not open."
                                              : NULL;
    if (result == PICKER_DONE) {
        FindDiscs();
        SaveSettings();
    }
}

static void ConfirmDiscRow(s32 sure) {
    s32 disc = s_Menu.row + 1;
    s32 needed = (g_GameEngine != NULL && g_GameEngine->storyDisc != NULL) ? *g_GameEngine->storyDisc : 0;

    if (disc > NUM_DISCS || GetDiscPath(disc) == NULL) {
        ChooseFiles();
    } else if (disc == GetDiscInDrive()) {
        s_Menu.notice = "This disc is in the drive already.";
    } else if (needed >= 1 && needed <= NUM_DISCS && disc != needed && !sure) {
        s_Menu.sure = 1;
        s_Menu.notice = "The story needs another disc. Confirm again to change.";
    } else if (HostDiscChange(disc)) {
        s_Menu.notice = "The disc is changed.";
    } else {
        s_Menu.notice = "The game is reading. Try again in a moment.";
    }
}

static void DoAction(void) {
    SDL_Event quit = {.type = SDL_EVENT_QUIT};

    switch (s_Menu.action) {
    case ACTION_RESUME:
        s_Menu.open = 0;
        break;
    case ACTION_DEFAULTS:
        RestorePage();
        break;
    case ACTION_QUIT:
        if (!s_Menu.sure) {
            s_Menu.sure = 1;
            s_Menu.notice = "Confirm again to quit. What you have not saved is lost.";
            break;
        }
        SaveSettings();
        SDL_PushEvent(&quit);
        break;
    default:
        break;
    }
}

static void HandleInput(Input input) {
    s32 sure = s_Menu.sure;
    s32 horizontal = input == INPUT_LEFT ? -1 : input == INPUT_RIGHT ? 1 : 0;

    if (input == INPUT_NONE || s_Menu.picking) {
        return;
    }
    s_Menu.dirty = 1;
    s_Menu.notice = NULL;
    s_Menu.sure = 0;
    if (input == INPUT_CLOSE) {
        s_Menu.open = 0;
        return;
    }
    if (input == INPUT_PREVIOUS || input == INPUT_NEXT) {
        SelectPage(s_Menu.page + (input == INPUT_NEXT ? 1 : -1));
        return;
    }
    switch (s_Menu.focus) {
    case FOCUS_PAGES:
        if (horizontal) {
            SelectPage(s_Menu.page + horizontal);
        } else if (input == INPUT_DOWN || input == INPUT_CONFIRM) {
            SelectRow(0);
        } else if (input == INPUT_UP) {
            s_Menu.focus = FOCUS_ACTIONS;
        } else if (input == INPUT_CANCEL) {
            s_Menu.open = 0;
        }
        break;
    case FOCUS_ROWS:
        if (input == INPUT_UP) {
            if (s_Menu.row > 0) {
                SelectRow(s_Menu.row - 1);
            } else {
                s_Menu.focus = FOCUS_PAGES;
            }
        } else if (input == INPUT_DOWN) {
            if (s_Menu.row < CountRows() - 1) {
                SelectRow(s_Menu.row + 1);
            } else {
                s_Menu.focus = FOCUS_ACTIONS;
            }
        } else if (input == INPUT_CANCEL) {
            s_Menu.focus = FOCUS_PAGES;
        } else if (s_Menu.page == PAGE_CONTROLS) {
            s_Menu.capturing = input == INPUT_CONFIRM;
        } else if (s_Menu.page == PAGE_DISCS) {
            if (input == INPUT_CONFIRM) {
                ConfirmDiscRow(sure);
            }
        } else if (IsFolderRow(s_Menu.row)) {
            if (input == INPUT_CONFIRM) {
                OpenCardFolder();
            }
        } else if (IsSaveEditorRow(s_Menu.row)) {
            if (input == INPUT_CONFIRM) {
                OpenSaveEditor();
            }
        } else if (IsHdDownloadRow(s_Menu.row)) {
            if (input == INPUT_CONFIRM) {
                if (HdDownloaderBusy()) {
                    HdDownloaderCancel();
                } else {
                    HdDownloaderStart(0);
                }
            }
        } else if (IsHdVerifyRow(s_Menu.row)) {
            if (input == INPUT_CONFIRM && !HdDownloaderBusy()) {
                HdDownloaderStart(1);
            }
        } else {
            ChangeSetting(horizontal ? horizontal : 1, !horizontal);
        }
        break;
    case FOCUS_ACTIONS:
        if (horizontal) {
            s_Menu.action = (s_Menu.action + horizontal + NUM_ACTIONS) % NUM_ACTIONS;
        } else if (input == INPUT_UP) {
            SelectRow(CountRows() - 1);
        } else if (input == INPUT_CONFIRM) {
            s_Menu.sure = sure;
            DoAction();
        } else {
            s_Menu.focus = FOCUS_PAGES;
        }
        break;
    }
}

static void Press(Input input) {
    s_Menu.held = input >= INPUT_UP && input <= INPUT_RIGHT ? input : INPUT_NONE;
    s_Menu.heldBlanks = 0;
    HandleInput(input);
}

static void RepeatHeld(void) {
    if (s_Menu.held != INPUT_NONE && ++s_Menu.heldBlanks >= REPEAT_FIRST) {
        s_Menu.heldBlanks = REPEAT_FIRST - REPEAT_NEXT;
        HandleInput(s_Menu.held);
    }
}

static Input GetKeyInput(SDL_Scancode key) {
    s32 i;

    switch (key) {
    case SDL_SCANCODE_ESCAPE:
        return INPUT_CLOSE;
    case SDL_SCANCODE_UP:
        return INPUT_UP;
    case SDL_SCANCODE_DOWN:
        return INPUT_DOWN;
    case SDL_SCANCODE_LEFT:
        return INPUT_LEFT;
    case SDL_SCANCODE_RIGHT:
        return INPUT_RIGHT;
    case SDL_SCANCODE_TAB:
        return INPUT_NEXT;
    case SDL_SCANCODE_RETURN:
    case SDL_SCANCODE_KP_ENTER:
        return INPUT_CONFIRM;
    default:
        break;
    }
    for (i = 0; i < NUM_PAD_BUTTONS; i++) {
        if (Psyz_GetKeyboardBinding_SDL3(i) == (int)key) {
            return s_PadInputs[i];
        }
    }
    return INPUT_NONE;
}

static Input GetPadInput(s32 binding) {
    s32 i;

    for (i = 0; i < NUM_PAD_BUTTONS; i++) {
        if (Psyz_GetGamepadBinding_SDL3(i) == binding) {
            return s_PadInputs[i];
        }
    }
    return INPUT_NONE;
}

static void EndCapture(s32 changed) {
    s_Menu.capturing = 0;
    s_Menu.dirty = 1;
    s_Menu.notice = changed ? NULL : "The port needs this key itself.";
}

static void HandleStick(const SDL_GamepadAxisEvent* event) {
    s32 vertical = event->axis == SDL_GAMEPAD_AXIS_LEFTY;
    s32 strength = abs(event->value);

    if (event->axis != SDL_GAMEPAD_AXIS_LEFTX && !vertical) {
        if (s_Menu.capturing && strength > STICK_PRESSED &&
            (event->axis == SDL_GAMEPAD_AXIS_LEFT_TRIGGER || event->axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER)) {
            int binding = SDL_GAMEPAD_BUTTON_COUNT + (event->axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER);
            EndCapture(IsFastForwardRow(s_Menu.row) ? BindFastForwardPad(binding)
                                                    : BindPad(s_ControlRows[s_Menu.row], binding));
        }
        return;
    }
    if (s_Menu.capturing) {
        return;
    }
    if (strength > STICK_PRESSED && !s_Menu.stick) {
        s_Menu.stick = 1 + vertical;
        if (vertical) {
            Press(event->value < 0 ? INPUT_UP : INPUT_DOWN);
        } else {
            Press(event->value < 0 ? INPUT_LEFT : INPUT_RIGHT);
        }
    } else if (strength < STICK_RELEASED && s_Menu.stick == 1 + vertical) {
        s_Menu.stick = 0;
        s_Menu.held = INPUT_NONE;
    }
}

// The menu is open: the keys and buttons are its own.
static bool HandleMenuEvent(const SDL_Event* event) {
    switch (event->type) {
    case SDL_EVENT_KEY_DOWN:
        if (event->key.scancode == SDL_SCANCODE_F4 && !s_Menu.capturing) {
            return false;
        }
        if (event->key.repeat) {
            return true;
        }
        if (s_Menu.capturing) {
            EndCapture(event->key.scancode == SDL_SCANCODE_ESCAPE ||
                       (IsFastForwardRow(s_Menu.row) ? BindFastForwardKey(event->key.scancode)
                                                     : BindKey(s_ControlRows[s_Menu.row], event->key.scancode)));
        } else {
            Press(GetKeyInput(event->key.scancode));
        }
        return true;
    case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
        if (s_Menu.capturing) {
            EndCapture(IsFastForwardRow(s_Menu.row) ? BindFastForwardPad(event->gbutton.button)
                                                    : BindPad(s_ControlRows[s_Menu.row], event->gbutton.button));
        } else if (event->gbutton.button == SDL_GAMEPAD_BUTTON_GUIDE) {
            Press(INPUT_CLOSE);
        } else {
            Press(GetPadInput(event->gbutton.button));
        }
        return true;
    case SDL_EVENT_KEY_UP:
    case SDL_EVENT_GAMEPAD_BUTTON_UP:
        s_Menu.held = INPUT_NONE;
        return true;
    case SDL_EVENT_GAMEPAD_AXIS_MOTION:
        HandleStick(&event->gaxis);
        return true;
    default:
        return false;
    }
}

static s32 IsStickChord(const SDL_GamepadButtonEvent* event) {
    SDL_Gamepad* pad = SDL_GetGamepadFromID(event->which);

    return (event->button == SDL_GAMEPAD_BUTTON_LEFT_STICK && SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_RIGHT_STICK)) ||
           (event->button == SDL_GAMEPAD_BUTTON_RIGHT_STICK && SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_LEFT_STICK));
}

// Before PsyZ sees the event: for it Escape ends the game.
static bool FilterEvent(const SDL_Event* event) {
    if (s_Menu.open) {
        return HandleMenuEvent(event);
    }
    switch (event->type) {
    case SDL_EVENT_KEY_DOWN:
        if (event->key.scancode == SDL_SCANCODE_ESCAPE) {
            s_WantOpen |= !event->key.repeat;
            return true;
        }
        if (event->key.scancode == (SDL_Scancode)FastForwardKey() &&
            !(event->key.mod & (SDL_KMOD_ALT | SDL_KMOD_GUI))) {
            if (!event->key.repeat) {
                if (g_Settings[SETTING_FAST_FORWARD_MODE]) {
                    SetFastForwardActive(!FastForwardActive());
                } else {
                    SetFastForwardActive(1);
                }
            }
            return true;
        }
        return false;
    case SDL_EVENT_KEY_UP:
        if (event->key.scancode == (SDL_Scancode)FastForwardKey() && !g_Settings[SETTING_FAST_FORWARD_MODE]) {
            SetFastForwardActive(0);
        }
        return false;
    case SDL_EVENT_WINDOW_FOCUS_LOST: // the release of FastForward may go to the other window
        if (!g_Settings[SETTING_FAST_FORWARD_MODE]) {
            SetFastForwardActive(0);
        }
        return false;
    case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
        s_WantOpen |= event->gbutton.button == SDL_GAMEPAD_BUTTON_GUIDE || IsStickChord(&event->gbutton);
        if (FastForwardPad() >= 0 && event->gbutton.button == FastForwardPad()) {
            if (g_Settings[SETTING_FAST_FORWARD_MODE]) {
                SetFastForwardActive(!FastForwardActive());
            } else {
                SetFastForwardActive(1);
            }
            return true;
        }
        return false;
    case SDL_EVENT_GAMEPAD_BUTTON_UP:
        if (FastForwardPad() >= 0 && event->gbutton.button == FastForwardPad() &&
            !g_Settings[SETTING_FAST_FORWARD_MODE]) {
            SetFastForwardActive(0);
            return true;
        }
        return false;
    default:
        return false;
    }
}

static s32 HasFocus(void) {
    SDL_Window* window = Psyz_GetWindow_SDL3();

    return s_Headless || window == NULL || (SDL_GetWindowFlags(window) & SDL_WINDOW_INPUT_FOCUS) != 0;
}

// The button that closed the menu must not reach the game.
static s32 IsPadHeld(void) {
    SDL_JoystickID* pads = SDL_GetGamepads(NULL);
    s32 held = 0;
    s32 i;
    s32 k;

    for (i = 0; pads != NULL && pads[i] != 0; i++) {
        for (k = 0; k < SDL_GAMEPAD_BUTTON_COUNT; k++) {
            held |= SDL_GetGamepadButton(SDL_GetGamepadFromID(pads[i]), k);
        }
    }
    SDL_free(pads);
    return held;
}

static void Wait(void (*onBlank)(void)) {
    Psyz_VideoVSync(0);
    onBlank();
}

static void ShowMenu(void (*onBlank)(void)) {
    SDL_Window* window = Psyz_GetWindow_SDL3();
    s32 width = 0, height = 0;
    s32 i;

    s_Menu.open = 1;
    s_Menu.capturing = 0;
    s_Menu.picking = 0;
    s_Menu.sure = 0;
    s_Menu.notice = NULL;
    s_Menu.held = INPUT_NONE;
    s_Menu.stick = 0;
    s_Menu.action = ACTION_RESUME;
    s_Menu.dirty = 1;
    SetFastForwardActive(0);
    FindDiscs();
    while (s_Menu.open) {
        static s32 s_LastBusy = -1;
        static s32 s_LastPct = -1;
        s32 w = 0, h = 0;
        s32 busy;
        s32 pct;

        HdDownloaderPoll();
        busy = HdDownloaderBusy();
        pct = HdDownloaderPercent();
        if (busy != s_LastBusy || pct != s_LastPct) {
            s_LastBusy = busy;
            s_LastPct = pct;
            s_Menu.dirty = 1;
        }
        if (window != NULL) {
            s32 fullscreen = (SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN) != 0;

            SDL_GetWindowSizeInPixels(window, &w, &h);
            if (!s_Headless && fullscreen != g_Settings[SETTING_FULLSCREEN]) { // F4, or the button of the window
                g_Settings[SETTING_FULLSCREEN] = fullscreen;
                s_Menu.dirty = 1;
            }
        }
        if (s_Menu.dirty || w != width || h != height) {
            s_Menu.dirty = 0;
            width = w;
            height = h;
            Draw();
            WindowPictureUpdate();
        }
        Wait(onBlank);
        RepeatHeld();
        if (s_Menu.picking) {
            FinishChoosing();
        }
    }
    WindowPictureHide();
    SaveSettings();
    for (i = 0; i < 60 && IsPadHeld(); i++) {
        Wait(onBlank);
    }
}

void OptionsRun(void (*onBlank)(void)) {
    static s32 applied, muted;
    s32 focus = HasFocus();
    s32 mute = !focus && !g_Settings[SETTING_BACKGROUND_SOUND];
    s32 paused;

    if (s_Menu.open) { // a blank while the game reads the new disc
        return;
    }
    if (!applied) {
        applied = 1;
        ApplySettings();
    }
    if (mute != muted) {
        muted = mute;
        if (mute) {
            Psyz_AudioSetOutputVolume(0);
        } else {
            ApplySetting(SETTING_VOLUME);
        }
    }
    if (!s_WantOpen && (focus || !g_Settings[SETTING_BACKGROUND_PAUSE])) {
        return;
    }
    paused = Psyz_AudioIsPaused();
    Psyz_PauseHostClock_SDL3(true);
    Psyz_AudioPause();
    while (!s_WantOpen && !HasFocus() && g_Settings[SETTING_BACKGROUND_PAUSE]) {
        Wait(onBlank);
    }
    if (s_WantOpen) {
        ShowMenu(onBlank);
        s_WantOpen = 0;
    }
    SDL_ResetKeyboard();
    Psyz_PauseHostClock_SDL3(false);
    if (!paused) {
        Psyz_AudioUnpause();
    }
}

void OptionsInit(void) {
    s_Headless = getenv("PSYZ_HEADLESS") != NULL;
    Psyz_SetOverlayEventFilter_SDL3(FilterEvent);
    WindowPictureInit();
}
