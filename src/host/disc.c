#include <SDL3/SDL.h>
#include <host/disc.h>
#include <libchdr/chd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VOLUME_SECTOR 16
#define ROOT_RECORD 156

static FILE* s_Image;
static chd_file* s_Chd;
static u8* s_ChdHunkBuf;
static u32 s_ChdHunkSize;
static u32 s_ChdUnitSize;
static u32 s_ChdUnitsPerHunk;
static u32 s_ChdCachedHunk = UINT32_MAX;
static SDL_Mutex* s_DiscMutex;

static void EnsureDiscMutex(void) {
    if (s_DiscMutex == NULL) {
        s_DiscMutex = SDL_CreateMutex();
    }
}

static void CloseDiscLocked(void) {
    if (s_Image != NULL) {
        fclose(s_Image);
        s_Image = NULL;
    }
    if (s_Chd != NULL) {
        chd_close(s_Chd);
        s_Chd = NULL;
    }
    free(s_ChdHunkBuf);
    s_ChdHunkBuf = NULL;
    s_ChdHunkSize = 0;
    s_ChdUnitSize = 0;
    s_ChdUnitsPerHunk = 0;
    s_ChdCachedHunk = UINT32_MAX;
}

static s32 TryOpenChdLocked(const char* chdPath) {
    chd_file* chd = NULL;
    const chd_header* hdr;

    if (chd_open(chdPath, CHD_OPEN_READ, NULL, &chd) != CHDERR_NONE || chd == NULL) {
        return 0;
    }
    hdr = chd_get_header(chd);
    if (hdr == NULL || hdr->unitbytes < DISC_SECTOR_SIZE || hdr->hunkbytes < hdr->unitbytes) {
        chd_close(chd);
        return 0;
    }
    s_ChdHunkBuf = malloc(hdr->hunkbytes);
    if (s_ChdHunkBuf == NULL) {
        chd_close(chd);
        return 0;
    }
    s_Chd = chd;
    s_ChdHunkSize = hdr->hunkbytes;
    s_ChdUnitSize = hdr->unitbytes;
    s_ChdUnitsPerHunk = hdr->hunkbytes / hdr->unitbytes;
    s_ChdCachedHunk = UINT32_MAX;
    return 1;
}

s32 HostDiscIsChd(void) { return s_Chd != NULL; }

s32 HostDiscOpen(const char* cuePath) {
    char line[1024];
    char path[2048];
    char magic[8];
    char* name;
    char* end;
    const char* slash;
    s32 folderLength;
    FILE* cue;
    s32 ok = 0;

    EnsureDiscMutex();
    if (s_DiscMutex != NULL) {
        SDL_LockMutex(s_DiscMutex);
    }
    CloseDiscLocked();
    if (cuePath == NULL || *cuePath == '\0') {
        goto done;
    }
    cue = fopen(cuePath, "rb");
    if (cue == NULL) {
        goto done;
    }
    if (fread(magic, 1, 8, cue) == 8 && memcmp(magic, "MComprHD", 8) == 0) {
        fclose(cue);
        ok = TryOpenChdLocked(cuePath);
        goto done;
    }
    fseeko(cue, 0, SEEK_SET);
    slash = strrchr(cuePath, '/');
#ifdef _WIN32
    const char* backslash = strrchr(cuePath, '\\');
    if (backslash != NULL && (slash == NULL || backslash > slash)) {
        slash = backslash;
    }
#endif
    folderLength = slash != NULL ? (s32)(slash - cuePath + 1) : 0;
    while (s_Image == NULL && fgets(line, sizeof(line), cue) != NULL) {
        if (strstr(line, "FILE") == NULL || (name = strchr(line, '"')) == NULL ||
            (end = strchr(name + 1, '"')) == NULL) {
            continue;
        }
        *end = '\0';
        snprintf(path, sizeof(path), "%.*s%s", folderLength, cuePath, name + 1);
        s_Image = fopen(path, "rb");
        break;
    }
    fclose(cue);
    ok = s_Image != NULL;
done:
    if (s_DiscMutex != NULL) {
        SDL_UnlockMutex(s_DiscMutex);
    }
    return ok;
}

s32 HostDiscReadSector(s32 sector, u8* data) {
    s32 ok = 0;

    if (sector < 0 || data == NULL) {
        return 0;
    }
    EnsureDiscMutex();
    if (s_DiscMutex != NULL) {
        SDL_LockMutex(s_DiscMutex);
    }
    if (s_Chd != NULL) {
        u32 hunk = (u32)sector / s_ChdUnitsPerHunk;
        u32 offset = ((u32)sector % s_ChdUnitsPerHunk) * s_ChdUnitSize;

        if (hunk != s_ChdCachedHunk) {
            if (chd_read(s_Chd, hunk, s_ChdHunkBuf) != CHDERR_NONE) {
                s_ChdCachedHunk = UINT32_MAX;
                goto done;
            }
            s_ChdCachedHunk = hunk;
        }
        memcpy(data, s_ChdHunkBuf + offset, DISC_SECTOR_SIZE);
        ok = 1;
    } else if (s_Image != NULL) {
        ok = fseeko(s_Image, (off_t)sector * DISC_SECTOR_SIZE, SEEK_SET) == 0 &&
             fread(data, 1, DISC_SECTOR_SIZE, s_Image) == DISC_SECTOR_SIZE;
    }
done:
    if (s_DiscMutex != NULL) {
        SDL_UnlockMutex(s_DiscMutex);
    }
    return ok;
}

static u32 Read32(const u8* p) { return p[0] | p[1] << 8 | p[2] << 16 | (u32)p[3] << 24; }

s32 HostDiscFindFile(const char* name, u32* size) {
    u8 sector[DISC_SECTOR_SIZE];
    const u8* data = sector + DISC_DATA_OFFSET;
    size_t length = strlen(name);
    s32 folder;
    s32 count;
    u32 i;

    if (!HostDiscReadSector(VOLUME_SECTOR, sector) || memcmp(data + 1, "CD001", 5) != 0) {
        return -1;
    }
    folder = Read32(data + ROOT_RECORD + 2);
    count = (Read32(data + ROOT_RECORD + 10) + 2047) / 2048;
    for (; count > 0; count--, folder++) {
        if (!HostDiscReadSector(folder, sector)) {
            return -1;
        }
        for (i = 0; i < 2048 && data[i] != 0; i += data[i]) {
            if (data[i + 32] >= length && memcmp(data + i + 33, name, length) == 0) {
                *size = Read32(data + i + 10);
                return Read32(data + i + 2);
            }
        }
    }
    return -1;
}
