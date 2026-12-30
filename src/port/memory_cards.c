#include "memory_cards.h"
#include <host/enhancements.h>
#include <SDL3/SDL.h>
#include <psyz/system.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char s_Folder[2048];

// "bu00:NAME" is the file NAME in the folder bu00, "bu00:*" the folder.
static int AdjustPath(char* dst, const char* src, int maxlen) {
    char card[2100];
    const char* name = src + 5;

    if (strlen(src) < 5 || strncmp(src, "bu", 2) != 0 || src[4] != ':') {
        return -1;
    }
    snprintf(card, sizeof(card), "%s/%.4s", s_Folder, src);
    SDL_CreateDirectory(card);
    snprintf(dst, maxlen, "%s/%s", card, *name == '*' ? "" : name);
    return strlen(dst);
}

const char* MemoryCardFolder(void) { return s_Folder; }

void UseMemoryCardFolder(void) {
    const char* folder = getenv("FF7_CARDS");
    const char* preferences;

    if (folder != NULL) {
        snprintf(s_Folder, sizeof(s_Folder), "%s", folder);
    } else {
        if (getenv("PSYZ_HEADLESS") != NULL) {
            return;
        }
        preferences = HostUserDataDir();
        if (preferences == NULL || *preferences == '\0') {
            return;
        }
        snprintf(s_Folder, sizeof(s_Folder), "%smemory-cards", preferences);
    }
    if (!SDL_CreateDirectory(s_Folder)) {
        fprintf(stderr, "final-fantasy-vii-pc: cannot create %s, the memory cards stay in the working directory\n",
                s_Folder);
        return;
    }
    Psyz_AdjustPathCB(AdjustPath);
}
