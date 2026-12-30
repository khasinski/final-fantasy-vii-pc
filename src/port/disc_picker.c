#include "disc_picker.h"
#include "discs.h"
#include <SDL3/SDL.h>
#include <psyz/overlay_sdl3.h>
#include <stdlib.h>

#define MAX_FILES 32

static char* s_Files[MAX_FILES];
static int s_NumFiles;
static int s_Failed;
static SDL_AtomicInt s_Answered;

// May run in another thread.
static void SDLCALL OnChosen(void* data, const char* const* files, int filter) {
    s_Failed = files == NULL;
    for (s_NumFiles = 0; files != NULL && files[s_NumFiles] != NULL && s_NumFiles < MAX_FILES; s_NumFiles++) {
        s_Files[s_NumFiles] = SDL_strdup(files[s_NumFiles]);
    }
    SDL_SetAtomicInt(&s_Answered, 1);
}

// For tests: FF7_PICK has the files, with | between them.
static void AnswerForTest(const char* list) {
    const char* files[MAX_FILES + 1];
    char* copy = SDL_strdup(list);
    char* rest = copy;
    int count = 0;

    while (count < MAX_FILES && (files[count] = SDL_strtok_r(rest, "|", &rest)) != NULL) {
        count++;
    }
    files[count] = NULL;
    OnChosen(NULL, files, 0);
    SDL_free(copy);
}

int DiscPickerStart(void) {
    static const SDL_DialogFileFilter filters[] = {{"Disc images (CUE, CHD)", "cue;chd"}};
    const char* test = getenv("FF7_PICK");

    SDL_SetAtomicInt(&s_Answered, 0);
    if (test != NULL) {
        AnswerForTest(test);
        return 1;
    }
    if (getenv("PSYZ_HEADLESS") != NULL || !SDL_InitSubSystem(SDL_INIT_VIDEO)) {
        return 0;
    }
    SDL_ShowOpenFileDialog(OnChosen, NULL, Psyz_GetWindow_SDL3(), filters, 1, NULL, true);
    return 1;
}

PickerResult DiscPickerPoll(void) {
    int added;
    int i;

    if (!SDL_GetAtomicInt(&s_Answered)) {
        return PICKER_OPEN;
    }
    if (s_Failed) {
        return PICKER_FAILED;
    }
    if (s_NumFiles == 0) {
        return PICKER_CANCELLED;
    }
    added = AddDiscs(s_NumFiles, s_Files);
    for (i = 0; i < s_NumFiles; i++) {
        SDL_free(s_Files[i]);
    }
    s_NumFiles = 0;
    return added > 0 ? PICKER_DONE : PICKER_NO_DISC;
}

PickerResult PickDiscs(void) {
    PickerResult result;

    if (!DiscPickerStart()) {
        return PICKER_FAILED;
    }
    while ((result = DiscPickerPoll()) == PICKER_OPEN) {
        SDL_PumpEvents();
        SDL_Delay(10);
    }
    return result;
}
