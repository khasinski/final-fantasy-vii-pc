#include "hd_downloader.h"
#include "hd_backgrounds.h"
#include "settings.h"
#include <host/environment.h>
#include <stdint.h>
#include <SDL3/SDL.h>
#include <cJSON.h>
#include <curl/curl.h>
#include <miniz.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static struct {
    SDL_Thread* thread;
    SDL_AtomicInt busy, done, progress, cancel;
    char root[2048];
    char active[2048];
    char version[32];
    char archiveSha[65];
    char message[180];
    char resultMessage[180];
    int verifyOnly;
    int success;
} s_Dl;

typedef struct {
    uint32_t h[8];
    uint64_t bytes;
    unsigned used;
    unsigned char block[64];
} HdSha;

static uint32_t ShaRor(uint32_t x, unsigned n) { return (x >> n) | (x << (32 - n)); }

static void ShaBlock(HdSha* s, const unsigned char* b) {
    static const uint32_t k[64] = {
        0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
        0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
        0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
        0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
        0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
        0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
        0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
        0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2};
    uint32_t w[64];
    uint32_t a, b0, c, d, e, f, g, h;
    unsigned i;

    for (i = 0; i < 16; ++i) {
        w[i] = (uint32_t)b[i * 4] << 24 | (uint32_t)b[i * 4 + 1] << 16 | (uint32_t)b[i * 4 + 2] << 8 | b[i * 4 + 3];
    }
    for (i = 16; i < 64; ++i) {
        uint32_t x = w[i - 15], y = w[i - 2];
        w[i] = w[i - 16] + (ShaRor(x, 7) ^ ShaRor(x, 18) ^ (x >> 3)) + w[i - 7] +
               (ShaRor(y, 17) ^ ShaRor(y, 19) ^ (y >> 10));
    }
    a = s->h[0]; b0 = s->h[1]; c = s->h[2]; d = s->h[3];
    e = s->h[4]; f = s->h[5]; g = s->h[6]; h = s->h[7];
    for (i = 0; i < 64; ++i) {
        uint32_t t = h + (ShaRor(e, 6) ^ ShaRor(e, 11) ^ ShaRor(e, 25)) + ((e & f) ^ (~e & g)) + k[i] + w[i];
        uint32_t u = (ShaRor(a, 2) ^ ShaRor(a, 13) ^ ShaRor(a, 22)) + ((a & b0) ^ (a & c) ^ (b0 & c));
        h = g; g = f; f = e; e = d + t; d = c; c = b0; b0 = a; a = t + u;
    }
    s->h[0] += a; s->h[1] += b0; s->h[2] += c; s->h[3] += d;
    s->h[4] += e; s->h[5] += f; s->h[6] += g; s->h[7] += h;
}

static void ShaInit(HdSha* s) {
    *s = (HdSha){{0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19},
                 0,
                 0,
                 {0}};
}

static void ShaAdd(HdSha* s, const void* ptr, size_t n) {
    const unsigned char* p = ptr;

    s->bytes += n;
    while (n) {
        size_t take = 64 - s->used;
        if (take > n) {
            take = n;
        }
        memcpy(s->block + s->used, p, take);
        s->used += (unsigned)take;
        p += take;
        n -= take;
        if (s->used == 64) {
            ShaBlock(s, s->block);
            s->used = 0;
        }
    }
}

static void ShaEnd(HdSha* s, char out[65]) {
    uint64_t bits = s->bytes * 8;
    unsigned char pad[128] = {0x80};
    size_t n = s->used < 56 ? 56 - s->used : 120 - s->used;
    unsigned i;

    ShaAdd(s, pad, n);
    for (i = 0; i < 8; ++i) {
        pad[i] = (unsigned char)(bits >> (56 - i * 8));
    }
    ShaAdd(s, pad, 8);
    for (i = 0; i < 8; ++i) {
        snprintf(out + i * 8, 9, "%08x", s->h[i]);
    }
}

static int HashFile(const char* path, char out[65]) {
    SDL_IOStream* f = SDL_IOFromFile(path, "rb");
    unsigned char block[65536];
    HdSha s;
    size_t n;
    int ok;

    if (!f) {
        return 0;
    }
    ShaInit(&s);
    while ((n = SDL_ReadIO(f, block, sizeof(block))) > 0) {
        if (SDL_GetAtomicInt(&s_Dl.cancel)) {
            SDL_CloseIO(f);
            return 0;
        }
        ShaAdd(&s, block, n);
    }
    ok = SDL_GetIOStatus(f) == SDL_IO_STATUS_EOF;
    SDL_CloseIO(f);
    ShaEnd(&s, out);
    return ok;
}

static int IsHex64(const char* s) {
    unsigned i;

    if (!s || strlen(s) != 64) {
        return 0;
    }
    for (i = 0; i < 64; ++i) {
        if (!strchr("0123456789abcdef", s[i])) {
            return 0;
        }
    }
    return 1;
}

static int IsAllowedPackFile(const char* s) {
    size_t n;
    unsigned i;

    if (!s || strchr(s, '/') || strchr(s, '\\')) {
        return 0;
    }
    if (strcmp(s, "manifest.json") == 0) {
        return 1;
    }
    n = strlen(s);
    if (n < 20 || n > 26) {
        return 0;
    }
    for (i = 0; i < 16; ++i) {
        if (!strchr("0123456789abcdef", s[i])) {
            return 0;
        }
    }
    return strcmp(s + 16, ".webp") == 0 || strcmp(s + 16, ".png") == 0 || strcmp(s + 16, ".ref.png") == 0;
}

static const char* JsonStr(const cJSON* j, const char* key) {
    const cJSON* v = cJSON_GetObjectItemCaseSensitive(j, key);
    return cJSON_IsString(v) ? v->valuestring : NULL;
}

static cJSON* LoadJsonFile(const char* path, size_t limit) {
    size_t n = 0;
    char* data = SDL_LoadFile(path, &n);
    cJSON* j = NULL;

    if (!data) {
        return NULL;
    }
    if (n <= limit) {
        j = cJSON_ParseWithLength(data, n);
    }
    SDL_free(data);
    return j;
}

static int VerifyDirectory(const char* directory) {
    char manifestPath[2300];
    char filePath[2300];
    char actual[65];
    cJSON* manifest;
    const cJSON* atlases;
    const cJSON* item;
    int total;
    int count = 0;

    snprintf(manifestPath, sizeof(manifestPath), "%s/manifest.json", directory);
    manifest = LoadJsonFile(manifestPath, 8 * 1024 * 1024);
    if (!manifest) {
        return 0;
    }
    atlases = cJSON_GetObjectItemCaseSensitive(manifest, "atlases");
    if (!cJSON_IsArray(atlases) || (total = cJSON_GetArraySize(atlases)) < 1) {
        cJSON_Delete(manifest);
        return 0;
    }
    cJSON_ArrayForEach(item, atlases) {
        const char* file = JsonStr(item, "file");
        const char* sha = JsonStr(item, "atlas_sha256");
        const char* refFile = JsonStr(item, "reference_file");
        const char* refSha = JsonStr(item, "reference_sha256");

        if (SDL_GetAtomicInt(&s_Dl.cancel) || !IsAllowedPackFile(file) || !IsHex64(sha)) {
            cJSON_Delete(manifest);
            return 0;
        }
        snprintf(filePath, sizeof(filePath), "%s/%s", directory, file);
        if (!HashFile(filePath, actual) || strcmp(actual, sha) != 0) {
            cJSON_Delete(manifest);
            return 0;
        }
        if (refFile != NULL && *refFile != '\0' && strcmp(refFile, file) != 0) {
            if (!IsAllowedPackFile(refFile) || !IsHex64(refSha)) {
                cJSON_Delete(manifest);
                return 0;
            }
            snprintf(filePath, sizeof(filePath), "%s/%s", directory, refFile);
            if (!HashFile(filePath, actual) || strcmp(actual, refSha) != 0) {
                cJSON_Delete(manifest);
                return 0;
            }
        }
        SDL_SetAtomicInt(&s_Dl.progress, 95 + (++count * 5 / total));
    }
    cJSON_Delete(manifest);
    return 1;
}

static int SaveActivePointer(const char* leafDir, const char* version, const char* sha) {
    cJSON* j = cJSON_CreateObject();
    char* text;
    char path[2300];
    char tmp[2300];
    int ok = 0;

    if (!j) {
        return 0;
    }
    cJSON_AddStringToObject(j, "directory", leafDir);
    cJSON_AddStringToObject(j, "version", version);
    cJSON_AddStringToObject(j, "sha256", sha);
    text = cJSON_PrintUnformatted(j);
    cJSON_Delete(j);
    if (!text) {
        return 0;
    }
    snprintf(path, sizeof(path), "%s/active.json", s_Dl.root);
    snprintf(tmp, sizeof(tmp), "%s/active.new.json", s_Dl.root);
    ok = SDL_SaveFile(tmp, text, strlen(text)) && SDL_RenamePath(tmp, path);
    if (!ok) {
        SDL_RemovePath(tmp);
    }
    cJSON_free(text);
    return ok;
}

typedef struct {
    char* mem;
    size_t len;
    size_t cap;
    SDL_IOStream* file;
    HdSha sha;
    int hashFile;
    int64_t expectedBytes;
} Transfer;

static size_t WriteCb(void* ptr, size_t size, size_t nmemb, void* userdata) {
    Transfer* t = userdata;
    size_t bytes = size * nmemb;

    if (SDL_GetAtomicInt(&s_Dl.cancel)) {
        return 0;
    }
    if (t->file) {
        if (SDL_WriteIO(t->file, ptr, bytes) != bytes) {
            return 0;
        }
        if (t->hashFile) {
            ShaAdd(&t->sha, ptr, bytes);
        }
        t->len += bytes;
        if (t->expectedBytes > 0) {
            int pct = (int)((t->len * 80) / (size_t)t->expectedBytes);
            SDL_SetAtomicInt(&s_Dl.progress, SDL_clamp(pct, 1, 80));
        }
        return bytes;
    }
    if (t->len + bytes + 1 > t->cap) {
        size_t newCap = (t->cap ? t->cap * 2 : 4096) + bytes;
        char* grown;
        if (newCap > 4 * 1024 * 1024) {
            return 0;
        }
        grown = realloc(t->mem, newCap);
        if (!grown) {
            return 0;
        }
        t->mem = grown;
        t->cap = newCap;
    }
    memcpy(t->mem + t->len, ptr, bytes);
    t->len += bytes;
    t->mem[t->len] = '\0';
    return bytes;
}

static int HttpGet(const char* url, Transfer* t) {
    CURL* curl = curl_easy_init();
    CURLcode res;
    long code = 0;

    if (!curl) {
        return 0;
    }
    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCb);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, t);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "FinalFantasyVII-PC/0.1");
    curl_easy_setopt(curl, CURLOPT_NOPROXY, "127.0.0.1,localhost");
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 15L);
    curl_easy_setopt(curl, CURLOPT_LOW_SPEED_LIMIT, 1024L);
    curl_easy_setopt(curl, CURLOPT_LOW_SPEED_TIME, 20L);
    res = curl_easy_perform(curl);
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &code);
    curl_easy_cleanup(curl);
    return res == CURLE_OK && code >= 200 && code < 300;
}

static int ExtractZip(const char* zipPath, const char* dstDir) {
    mz_zip_archive zip;
    mz_uint count;
    mz_uint i;

    memset(&zip, 0, sizeof(zip));
    if (!mz_zip_reader_init_file(&zip, zipPath, 0)) {
        return 0;
    }
    count = mz_zip_reader_get_num_files(&zip);
    if (count == 0 || count > 16384) {
        mz_zip_reader_end(&zip);
        return 0;
    }
    SDL_CreateDirectory(dstDir);
    for (i = 0; i < count; ++i) {
        mz_zip_archive_file_stat st;
        char outPath[2300];

        if (SDL_GetAtomicInt(&s_Dl.cancel) || !mz_zip_reader_file_stat(&zip, i, &st)) {
            mz_zip_reader_end(&zip);
            return 0;
        }
        if (st.m_is_directory || !IsAllowedPackFile(st.m_filename)) {
            mz_zip_reader_end(&zip);
            return 0;
        }
        snprintf(outPath, sizeof(outPath), "%s/%s", dstDir, st.m_filename);
        if (!mz_zip_reader_extract_to_file(&zip, i, outPath, 0)) {
            mz_zip_reader_end(&zip);
            return 0;
        }
        SDL_SetAtomicInt(&s_Dl.progress, 80 + (int)((i + 1) * 15 / count));
    }
    mz_zip_reader_end(&zip);
    return 1;
}

static int Worker(void* unused) {
    const char* server = getenv("FF7_HD_SERVER");
    char url[2300];
    char zipPath[2300];
    char stageLeaf[128];
    char stageDir[2300];
    char actualSha[65];
    Transfer meta = {0};
    Transfer zipTx = {0};
    cJSON* latest = NULL;
    const char* version;
    const char* dlUrl;
    const char* sha;
    const cJSON* bytesItem;
    (void)unused;

    SDL_CreateDirectory(s_Dl.root);
    if (s_Dl.verifyOnly) {
        const char* dir = HostHdBgPackDir();
        if (dir[0] == '\0') {
            snprintf(s_Dl.resultMessage, sizeof(s_Dl.resultMessage), "No HD background pack installed.");
        } else if (VerifyDirectory(dir)) {
            s_Dl.success = 1;
            snprintf(s_Dl.resultMessage, sizeof(s_Dl.resultMessage), "HD background pack verified.");
        } else {
            snprintf(s_Dl.resultMessage, sizeof(s_Dl.resultMessage), "Verification failed or cancelled.");
        }
        goto finish;
    }

    if (server == NULL || *server == '\0') {
        server = "https://pe.polanka.ovh/ff7";
    }
    snprintf(url, sizeof(url), "%s/api/mods/upscale/latest", server);
    if (!HttpGet(url, &meta) || meta.mem == NULL) {
        snprintf(s_Dl.resultMessage, sizeof(s_Dl.resultMessage), "Could not reach HD pack server.");
        goto finish;
    }
    latest = cJSON_ParseWithLength(meta.mem, meta.len);
    free(meta.mem);
    if (!latest) {
        snprintf(s_Dl.resultMessage, sizeof(s_Dl.resultMessage), "Invalid catalog JSON from server.");
        goto finish;
    }
    version = JsonStr(latest, "version");
    dlUrl = JsonStr(latest, "url");
    sha = JsonStr(latest, "sha256");
    bytesItem = cJSON_GetObjectItemCaseSensitive(latest, "bytes");
    if (!cJSON_IsNumber(bytesItem)) {
        bytesItem = cJSON_GetObjectItemCaseSensitive(latest, "size");
    }
    if (!version || !dlUrl || !IsHex64(sha)) {
        snprintf(s_Dl.resultMessage, sizeof(s_Dl.resultMessage), "Catalog missing version, url, or sha256.");
        goto finish;
    }

    snprintf(zipPath, sizeof(zipPath), "%s/download.partial.zip", s_Dl.root);
    zipTx.file = SDL_IOFromFile(zipPath, "wb");
    if (!zipTx.file) {
        snprintf(s_Dl.resultMessage, sizeof(s_Dl.resultMessage), "Cannot write download file.");
        goto finish;
    }
    ShaInit(&zipTx.sha);
    zipTx.hashFile = 1;
    zipTx.expectedBytes = cJSON_IsNumber(bytesItem) ? (int64_t)bytesItem->valuedouble : 0;
    snprintf(s_Dl.message, sizeof(s_Dl.message), "Downloading HD backgrounds v%s...", version);
    if (!HttpGet(dlUrl, &zipTx)) {
        SDL_CloseIO(zipTx.file);
        SDL_RemovePath(zipPath);
        snprintf(s_Dl.resultMessage, sizeof(s_Dl.resultMessage),
                 SDL_GetAtomicInt(&s_Dl.cancel) ? "Download cancelled." : "Download failed.");
        goto finish;
    }
    SDL_CloseIO(zipTx.file);
    ShaEnd(&zipTx.sha, actualSha);
    if (strcmp(actualSha, sha) != 0) {
        SDL_RemovePath(zipPath);
        snprintf(s_Dl.resultMessage, sizeof(s_Dl.resultMessage), "Archive SHA-256 mismatch.");
        goto finish;
    }

    snprintf(stageLeaf, sizeof(stageLeaf), "v%s-%.16s", version, sha);
    snprintf(stageDir, sizeof(stageDir), "%s/%s", s_Dl.root, stageLeaf);
    snprintf(s_Dl.message, sizeof(s_Dl.message), "Extracting & verifying HD pack...");
    if (!ExtractZip(zipPath, stageDir) || !VerifyDirectory(stageDir)) {
        SDL_RemovePath(zipPath);
        snprintf(s_Dl.resultMessage, sizeof(s_Dl.resultMessage), "Pack extraction or file check failed.");
        goto finish;
    }
    SDL_RemovePath(zipPath);
    if (!SaveActivePointer(stageLeaf, version, sha)) {
        snprintf(s_Dl.resultMessage, sizeof(s_Dl.resultMessage), "Could not save active.json.");
        goto finish;
    }
    s_Dl.success = 1;
    snprintf(s_Dl.resultMessage, sizeof(s_Dl.resultMessage), "Installed HD backgrounds v%s.", version);

finish:
    cJSON_Delete(latest);
    SDL_SetAtomicInt(&s_Dl.progress, s_Dl.success ? 100 : 0);
    SDL_SetAtomicInt(&s_Dl.done, 1);
    return 0;
}

void HdDownloaderInit(void) {
    char modsDir[2048];
    const char* userDir = HostUserDataDir();

    snprintf(modsDir, sizeof(modsDir), "%smods", userDir);
    SDL_CreateDirectory(modsDir);
    snprintf(s_Dl.root, sizeof(s_Dl.root), "%smods/hd-backgrounds", userDir);
    SDL_CreateDirectory(s_Dl.root);
}

void HdDownloaderStart(int verifyOnly) {
    if (SDL_GetAtomicInt(&s_Dl.busy)) {
        return;
    }
    HdDownloaderInit();
    s_Dl.verifyOnly = verifyOnly != 0;
    s_Dl.success = 0;
    SDL_SetAtomicInt(&s_Dl.cancel, 0);
    SDL_SetAtomicInt(&s_Dl.done, 0);
    SDL_SetAtomicInt(&s_Dl.progress, 0);
    SDL_SetAtomicInt(&s_Dl.busy, 1);
    snprintf(s_Dl.message, sizeof(s_Dl.message),
             verifyOnly ? "Verifying installed HD pack..." : "Checking HD background pack...");
    s_Dl.thread = SDL_CreateThread(Worker, "HD backgrounds", NULL);
    if (!s_Dl.thread) {
        SDL_SetAtomicInt(&s_Dl.busy, 0);
        snprintf(s_Dl.message, sizeof(s_Dl.message), "Could not start worker thread.");
    }
}

void HdDownloaderCancel(void) {
    if (SDL_GetAtomicInt(&s_Dl.busy)) {
        SDL_SetAtomicInt(&s_Dl.cancel, 1);
    }
}

void HdDownloaderPoll(void) {
    if (!SDL_GetAtomicInt(&s_Dl.busy) || !SDL_GetAtomicInt(&s_Dl.done)) {
        return;
    }
    if (s_Dl.thread) {
        SDL_WaitThread(s_Dl.thread, NULL);
        s_Dl.thread = NULL;
    }
    SDL_SetAtomicInt(&s_Dl.busy, 0);
    snprintf(s_Dl.message, sizeof(s_Dl.message), "%s", s_Dl.resultMessage);
    if (s_Dl.success) {
        HostHdBgReload();
        if (!s_Dl.verifyOnly && !g_Settings[SETTING_HD_BACKGROUNDS]) {
            g_Settings[SETTING_HD_BACKGROUNDS] = 1;
            ApplySetting(SETTING_HD_BACKGROUNDS);
            SaveSettings();
        }
    }
}

int HdDownloaderBusy(void) { return SDL_GetAtomicInt(&s_Dl.busy) != 0; }
int HdDownloaderPercent(void) { return SDL_GetAtomicInt(&s_Dl.progress); }
const char* HdDownloaderStatus(void) {
    return s_Dl.message[0] != '\0' ? s_Dl.message : "Download optional HD field backgrounds.";
}

int HdDownloaderRunCli(int verifyOnly) {
    int last = -1;

    HdDownloaderStart(verifyOnly);
    while (HdDownloaderBusy()) {
        int pct = HdDownloaderPercent();
        if (pct != last) {
            printf("HD backgrounds: %d%%\n", pct);
            fflush(stdout);
            last = pct;
        }
        SDL_Delay(25);
        HdDownloaderPoll();
    }
    printf("%s\n", HdDownloaderStatus());
    return s_Dl.success ? 0 : 1;
}
