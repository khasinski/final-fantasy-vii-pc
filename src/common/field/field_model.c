//! PSYQ=3.3 COMM=true
#include <libetc.h>
#include "field/field_private.h"

typedef struct {
    u32 size;
    u32 sectionOffset;
} FieldBsxFile;
typedef struct {
    u32 pad;
    u32 modelCount;
    u32 texturesOffset;
    u32 workspaceEndOffset;
} FieldBsxSection;
typedef struct {
    u32 size;
    u8 textureCount;
    u8 tdbOffsetHigh;
    u16 tdbOffsetLow;
} FieldBsxTextures;
typedef struct {
    u16 width;
    u16 height;
    u16 x;
    u16 y;
    u32 dataOffset;
} FieldBsxTexture;
typedef struct {
    u16 modelId;
    u16 scale;
    u32 dataOffset;
    u8 ambientR;
    u8 ambientG;
    u8 ambientB;
    u8 pad;
    u16 light1X;
    u16 light1Y;
    u16 light1Z;
    s8 boneStart;
    u8 boneEnd;
    u8 light1R;
    u8 light1G;
    u8 light1B;
    u8 boneCount;
    u16 light2X;
    u16 light2Y;
    u16 light2Z;
    s8 partStart;
    u8 partsEnd;
    u8 light2R;
    u8 light2G;
    u8 light2B;
    u8 partCount;
    u16 light3X;
    u16 light3Y;
    u16 light3Z;
    s8 animationStart;
    u8 animationEnd;
    u8 light3R;
    u8 light3G;
    u8 light3B;
    u8 animationCount;
} FieldBsxModel;
// FieldTdbEntry.type
enum { TDB_MEMORY, TDB_FACE_TEXTURE, TDB_FACE_PALETTE, TDB_VRAM };

typedef struct {
    u32 type;
    u32 sourceOffset;
    u32 size;
    union {
        u32 destination; // an address
        u32 index;
        RECT rect;
    } target;
} FieldTdbEntry;
typedef struct {
    s32 count;
    u32 pad;
} FieldTdbHeader;

// The loader copies records one word at a time. Struct assignment changes the generated loads.
// The data pointers in the file are relative to 0x80000000. Only the initial load relocates them.
typedef u32 BsxPartWords[sizeof(FieldModelPart) / sizeof(u32)];
typedef u32 BsxAnimationWords[sizeof(FieldModelAnimation) / sizeof(u32)];
enum { BSX_PART_DATA = 6, BSX_ANIMATION_DATA = 3 };

static u8* KawaiInitModel(FieldModel* model, u8* nextFree, s32 modelId);
static u8* KawaiCreatePartPackets(FieldModelPart* part, u8* nextFree, s32 relocate, s32 modelId);

u8 g_KawaiBufferIndex[1];
FieldFaceTextureHeader* g_FieldFaceTextureData;
FieldSplashEntry* g_FieldKawaiSplashEntries;
u8* g_FieldModelLoadCursor;

static void FieldModelLoadBsxTexToVram(FieldBsxTextures* textures);
static void FieldModelBsxTdbModify(u8* data);

#define COPY_BSX_PART(dst, src)                                                                                        \
    {                                                                                                                  \
        (dst)[0] = (src)[0];                                                                                           \
        (dst)[1] = (src)[1];                                                                                           \
        (dst)[2] = (src)[2];                                                                                           \
        (dst)[3] = (src)[3];                                                                                           \
        (dst)[4] = (src)[4];                                                                                           \
        (dst)[5] = (src)[5];                                                                                           \
        (dst)[BSX_PART_DATA] = (src)[BSX_PART_DATA];                                                                   \
        (dst)[7] = (src)[7];                                                                                           \
    }

#define COPY_BSX_ANIMATION(dst, src)                                                                                   \
    {                                                                                                                  \
        (dst)[0] = (src)[0];                                                                                           \
        (dst)[1] = (src)[1];                                                                                           \
        (dst)[2] = (src)[2];                                                                                           \
        (dst)[BSX_ANIMATION_DATA] = (src)[BSX_ANIMATION_DATA];                                                         \
    }

u8* LoadLocalFieldModelAndInitAll(FieldModelLoaderHeader* header, FieldModelData* models, const u8* options,
                                  void* data) {
    MATRIX identity;
    RECT rect;
    FieldModelLoaderData* loader = (FieldModelLoaderData*)(header + 1);
    u8* workspaceEnd;
    Yamada* fileInfo;
    FieldBsxFile* file;
    FieldBsxSection* section;
    FieldBsxTextures* textures;
    FieldBsxModel* model;
    FieldBsxModel* copyModelSrc;
    FieldBsxModel* copyModelDst;
    FieldModel* entry;
    u32* src;
    u32* copySrc;
    u32* copyDst;
    u32 byteSize;
    u32* bones;
    BsxPartWords* parts;
    BsxAnimationWords* anims;
    u8* nextFree;
    u8* params = (u8*)getScratchAddr(0);
    u8* bufferIndex;
    u32 modelCount;
    s32 i, j, k;
    u32 count;
    s32 modelId;
    s32 words;
    s32 wholeWords;
    s32 blocks;
    u32 relocation;
    uintptr_t loaderAddress;

    fileInfo = FIELD_MODEL_SCRATCH->globalModels;
    file = data;
    // The first byte: read the file named in the scratchpad; 0 = data is that file already
    if (*options) {
        SysCdromStartLoadLzs(fileInfo->loc, fileInfo->len, (u32*)file, NULL);
        while (SystemCdromReadChain()) {
        }
    } else {
        copySrc = (u32*)file;
        byteSize = file->size;
        copyDst = (u32*)g_FieldModelLoadCursor;
        wholeWords = byteSize >> 2;
        byteSize &= 3;
        words = wholeWords + (byteSize != 0);
        blocks = words / 4;
        for (k = 0; k < blocks; k++) {
            copyDst[0] = copySrc[0];
            copyDst[1] = copySrc[1];
            copyDst[2] = copySrc[2];
            copyDst[3] = copySrc[3];
            copyDst += 4;
            copySrc += 4;
        }
        for (k = blocks * 4; k < words; k++) {
            *copyDst++ = *copySrc++;
        }
        file = (FieldBsxFile*)g_FieldModelLoadCursor;
    }
    section = (FieldBsxSection*)((u8*)file + file->sectionOffset);
    textures = (FieldBsxTextures*)((u8*)section + section->texturesOffset);
    if (textures->tdbOffsetHigh || textures->tdbOffsetLow) {
        FieldModelBsxTdbModify((u8*)textures + ((textures->tdbOffsetHigh << 16) | textures->tdbOffsetLow));
    }
    FieldModelLoadBsxTexToVram(textures);
    DrawSync(0);

    relocation = HostWord(file) - 0x80000000;
    modelCount = section->modelCount;
    for (i = 0; i < modelCount; i++) {
        if (loader[i].used) {
            j = 0;
            model = &((FieldBsxModel*)(section + 1))[i];
            entry = &MODEL_LIST(models)[loader[i].modelEntryIndex];
            entry->scale = model->scale;
            src = (u32*)((u8*)model + model->dataOffset);
            count = model->boneCount;
            bones = (u32*)MODEL_DATA(entry);
            for (; j < count; j++) {
                bones[model->boneStart + j] = *src++;
            }
            count = model->partCount;
            parts = (BsxPartWords*)(MODEL_DATA(entry) + entry->partsOffset);
            for (j = 0; j < count; j++) {
                COPY_BSX_PART(parts[model->partStart + j], src);
                parts[model->partStart + j][BSX_PART_DATA] = relocation + src[BSX_PART_DATA];
                src += sizeof(BsxPartWords) / sizeof(u32);
            }
            count = model->animationCount;
            anims = (BsxAnimationWords*)(MODEL_DATA(entry) + entry->animationOffset);
            for (j = 0; j < count; j++) {
                COPY_BSX_ANIMATION(anims[model->animationStart + j], src);
                anims[model->animationStart + j][BSX_ANIMATION_DATA] = relocation + src[BSX_ANIMATION_DATA];
                src += sizeof(BsxAnimationWords) / sizeof(u32);
            }
        }
    }

    // The file leaves room for packets with the short tags of the PlayStation. They start at the section and grow by
    // less than the half.
    workspaceEnd = (u8*)section + (section->workspaceEndOffset * 2 + 15) / 16 * 16;
    copyModelSrc = (FieldBsxModel*)(section + 1);
    copyModelDst = (FieldBsxModel*)workspaceEnd;
    for (i = 0; i < modelCount; i++) {
        u32* modelSrc = (u32*)&copyModelSrc[i];
        u32* modelDst = (u32*)&copyModelDst[i];
        modelDst[0] = modelSrc[0];
        modelDst[1] = modelSrc[1];
        modelDst[2] = modelSrc[2];
        modelDst[3] = modelSrc[3];
        modelDst[4] = modelSrc[4];
        modelDst[5] = modelSrc[5];
        modelDst[6] = modelSrc[6];
        modelDst[7] = modelSrc[7];
        modelDst[8] = modelSrc[8];
        modelDst[9] = modelSrc[9];
        modelDst[10] = modelSrc[10];
        modelDst[11] = modelSrc[11];
    }

    nextFree = (u8*)section;
    for (i = 0; i < modelCount; i++) {
        FieldModelLoaderData* entry = loader;
        model = &((FieldBsxModel*)workspaceEnd)[i];

        // "&loader[i]" does not match
        loaderAddress = (uintptr_t)entry;
        entry = (FieldModelLoaderData*)(i * sizeof(FieldModelLoaderData) + loaderAddress);
        if (entry->used) {
            modelId = entry->modelEntryIndex;
            nextFree = KawaiInitModel(&MODEL_LIST(models)[modelId], nextFree, modelId);
            if (MODEL_LIST(models)[modelId].textureFaceId < NUM_FACES) {
                setRECT(&rect, 320, 480 + modelId, 16, 1);
                LoadImage(&rect, (u32*)FACE_PALETTE(MODEL_LIST(models)[modelId].textureFaceId));
                params[0] = 0;
                params[1] = 0;
                params[2] = 0;
                params[3] = modelId;
                KawaiLoadEyesMouthTexToVram(&MODEL_LIST(models)[modelId], params);
            }
            identity.m[0][0] = identity.m[1][1] = identity.m[2][2] = 4096;
            identity.m[0][1] = identity.m[0][2] = identity.m[1][0] = identity.m[1][2] = identity.m[2][0] =
                identity.m[2][1] = identity.t[0] = identity.t[1] = identity.t[2] = 0;
            *(u32*)getScratchAddr(0) = KAWAI_MOVE_BONES;
            KawaiBuildBoneMatrices(&MODEL_LIST(models)[modelId], &identity, 0, 0);
            params[0] = model->ambientR;
            params[1] = model->ambientG;
            params[2] = model->ambientB;
            params[KAWAI_LIGHT_COLOR(0)] = model->light1R;
            params[KAWAI_LIGHT_COLOR(0) + 1] = model->light1G;
            params[KAWAI_LIGHT_COLOR(0) + 2] = model->light1B;
            KAWAI_WRITE_S16(params, KAWAI_LIGHT_DIR(0, 0), model->light1X);
            KAWAI_WRITE_S16(params, KAWAI_LIGHT_DIR(0, 1), model->light1Y);
            KAWAI_WRITE_S16(params, KAWAI_LIGHT_DIR(0, 2), model->light1Z);
            params[KAWAI_LIGHT_COLOR(1)] = model->light2R;
            params[KAWAI_LIGHT_COLOR(1) + 1] = model->light2G;
            params[KAWAI_LIGHT_COLOR(1) + 2] = model->light2B;
            KAWAI_WRITE_S16(params, KAWAI_LIGHT_DIR(1, 0), model->light2X);
            KAWAI_WRITE_S16(params, KAWAI_LIGHT_DIR(1, 1), model->light2Y);
            KAWAI_WRITE_S16(params, KAWAI_LIGHT_DIR(1, 2), model->light2Z);
            params[KAWAI_LIGHT_COLOR(2)] = model->light3R;
            params[KAWAI_LIGHT_COLOR(2) + 1] = model->light3G;
            params[KAWAI_LIGHT_COLOR(2) + 2] = model->light3B;
            KAWAI_WRITE_S16(params, KAWAI_LIGHT_DIR(2, 0), model->light3X);
            KAWAI_WRITE_S16(params, KAWAI_LIGHT_DIR(2, 1), model->light3Y);
            KAWAI_WRITE_S16(params, KAWAI_LIGHT_DIR(2, 2), model->light3Z);
            params[KAWAI_LIGHT_FORCE] = 0;
            KawaiLightingApplyToModel(&MODEL_LIST(models)[modelId], params);
            KAWAI_WRITE_S16(params, 0, 0);
            KAWAI_WRITE_S16(params, 2, 0);
            KAWAI_WRITE_S16(params, 4, 0);
            params[6] = KAWAI_COLOR_ALL;
            KawaiAddColorToModel(&MODEL_LIST(models)[modelId], params);
            bufferIndex = &g_KawaiBufferIndex[0];
            *bufferIndex ^= 1;
            KAWAI_WRITE_S16(params, 0, 0);
            KAWAI_WRITE_S16(params, 2, 0);
            KAWAI_WRITE_S16(params, 4, 0);
            params[6] = KAWAI_COLOR_ALL;
            KawaiAddColorToModel(&MODEL_LIST(models)[modelId], params);
            *bufferIndex ^= 1;
        }
    }

    g_FieldKawaiSplashEntries = (FieldSplashEntry*)workspaceEnd;
    return workspaceEnd;
}

#include "field_model_packets.inc"

static void FieldModelLoadBsxTexToVram(FieldBsxTextures* textures) {
    RECT rect;
    u32 i;
    u32 count = textures->textureCount;
    FieldBsxTexture* texture = (FieldBsxTexture*)(textures + 1);

    for (i = 0; i < count; i++) {
        setRECT(&rect, texture[i].x, texture[i].y, texture[i].width, texture[i].height);
        LoadImage(&rect, (u32*)((u8*)textures + texture[i].dataOffset));
    }
}

static void FieldModelBsxTdbModify(u8* data) {
    FieldTdbHeader* header = (FieldTdbHeader*)data;
    FieldTdbEntry* entries;
    s32 count;
    s32 i;

    if (header && (count = header->count)) {
        entries = (FieldTdbEntry*)(header + 1);
        for (i = 0; i < count; i++) {
            switch (entries[i].type) {
            case TDB_MEMORY:
                memcpy(HostPtr(entries[i].target.destination), data + entries[i].sourceOffset, entries[i].size);
                break;
            case TDB_FACE_TEXTURE:
                if (entries[i].target.index < g_FieldFaceTextureData->header.textureCount) {
                    memcpy(FACE_TEXTURE(entries[i].target.index), data + entries[i].sourceOffset, FACE_TEXTURE_SIZE);
                }
                break;
            case TDB_FACE_PALETTE:
                if (entries[i].target.index < g_FieldFaceTextureData->header.paletteCount) {
                    memcpy(FACE_PALETTE(entries[i].target.index), data + entries[i].sourceOffset, FACE_PALETTE_SIZE);
                }
                break;
            case TDB_VRAM:
                LoadImage(&entries[i].target.rect, (u32*)(data + entries[i].sourceOffset));
                break;
            }
        }
    }
}

// The models, their matrices and packets. The original had fixed memory behind the module for this. Packets and
// pointers are larger here.
static _Alignas(16) u8 g_FieldModelMemory[0x200000];
FieldModelData* g_FieldModelData = (FieldModelData*)g_FieldModelMemory;

u8* FieldModelStructInit(FieldModelLoaderHeader* header, FieldModelData* modelData) {
    FieldModelLoaderData* loaders;
    FieldModel* entry;
    u8* buffer;
    s16 partsOffset;
    u32 i;

    buffer = (u8*)modelData;
    modelData->modelCount = 0;
    loaders = (FieldModelLoaderData*)(header + 1);
    for (i = 0; i < header->modelCount; i++) {
        if (loaders[i].used) {
            loaders[i].modelEntryIndex = modelData->modelCount;
            modelData->modelCount++;
        } else {
            loaders[i].modelEntryIndex = NO_MODEL;
        }
    }

    modelData->reserved1 = 0;
    modelData->reserved0 = 0;
    modelData->models = HostWord(modelData + 1);
    modelData->reserved2 = 0;
    buffer += sizeof(FieldModelData) + modelData->modelCount * sizeof(FieldModel);
    for (i = 0; i < header->modelCount; i++) {
        if (loaders[i].used) {
            if (loaders[i].globalModelId >= GLOBAL_MODEL_CLOUD && loaders[i].globalModelId <= GLOBAL_MODEL_VINCENT &&
                loaders[i].animationCount < 3) {
                loaders[i].animationCount = 3;
            }
            entry = &MODEL_LIST(modelData)[loaders[i].modelEntryIndex];
            entry->visible = 1;
            entry->kawaiType = KAWAI_NONE;
            entry->boneCount = loaders[i].boneCount;
            entry->partCount = loaders[i].partCount;
            entry->animationCount = loaders[i].animationCount;
            entry->rotationZ = 0;
            entry->rotationY = 0;
            entry->rotationX = 0;
            entry->translationZ = 0;
            entry->translationY = 0;
            entry->translationX = 0;
            entry->globalModelId = loaders[i].globalModelId;
            entry->textureFaceId = loaders[i].textureFaceId;
            entry->scale = 4096;
            partsOffset = loaders[i].boneCount * sizeof(FieldModelBone);
            entry->partsOffset = partsOffset;
            entry->animationOffset = partsOffset + loaders[i].partCount * sizeof(FieldModelPart);
            entry->modelData = HostWord(buffer);
            entry->partMatrices = HostWord(NULL);
            buffer += loaders[i].boneCount * sizeof(FieldModelBone) + loaders[i].partCount * sizeof(FieldModelPart) +
                      loaders[i].animationCount * sizeof(FieldModelAnimation);
        }
    }
    g_FieldModelLoadCursor = NULL;
    return buffer;
}

static u8* FieldModelLoadBcx(FieldModelLoaderHeader* header, FieldModelData* models, u8* nextFree, u32 modelIndex);

u8* FieldModelLoadGlobalModels(FieldModelLoaderHeader* header, FieldModelData* modelData, u8* buffer,
                               s32 loadTextures) {
    Yamada* request;
    Yamada* globalModels;
    u32 i;

    globalModels = FIELD_MODEL_SCRATCH->globalModels;
    request = FIELD_MODEL_SCRATCH->faceTexture;
    for (i = 0; i < header->modelCount; i++) {
        FIELD_MODEL_SCRATCH->globalModels = globalModels;
        buffer = FieldModelLoadBcx(header, modelData, buffer, i);
    }
    if (loadTextures) {
        SysCdromStartLoadLzs(request->loc, request->len, (u32*)g_FieldFaceTextureData, NULL);
        while (SystemCdromReadChain()) {
        }
    }
    return buffer;
}

static u8* FieldModelLoadBcx(FieldModelLoaderHeader* header, FieldModelData* models, u8* nextFree, u32 modelIndex) {
    FieldModelLoaderData* loader = (FieldModelLoaderData*)(header + 1);
    FieldModelLoaderData* entry = &loader[modelIndex];
    Yamada* fileInfo = FIELD_MODEL_SCRATCH->globalModels;
    s32 globalModelId;
    u32 relocation;
    u32 i, j;
    u32 count;
    u32 copyCount;
    u32 existingIndex;
    FieldModel* source;
    FieldModel* model;
    u32* sourceBones;
    u32* bones;
    BsxPartWords* partSrc;
    BsxPartWords* partDst;
    BsxAnimationWords* animationSrc;
    BsxAnimationWords* animationDst;

    if (entry->used) {
        globalModelId = entry->globalModelId;
        if (globalModelId >= GLOBAL_MODEL_CLOUD && globalModelId <= GLOBAL_MODEL_VINCENT) {
            if (!entry->globalModelLoaded) {
                switch (globalModelId) {
                case GLOBAL_MODEL_CLOUD:
                    SysCdromStartLoadLzs(fileInfo[0].loc, fileInfo[0].len, (u32*)nextFree, NULL);
                    break;
                case GLOBAL_MODEL_AERITH:
                    SysCdromStartLoadLzs(fileInfo[1].loc, fileInfo[1].len, (u32*)nextFree, NULL);
                    break;
                case GLOBAL_MODEL_BARRET:
                    SysCdromStartLoadLzs(fileInfo[2].loc, fileInfo[2].len, (u32*)nextFree, NULL);
                    break;
                case GLOBAL_MODEL_TIFA:
                    SysCdromStartLoadLzs(fileInfo[3].loc, fileInfo[3].len, (u32*)nextFree, NULL);
                    break;
                case GLOBAL_MODEL_RED:
                    SysCdromStartLoadLzs(fileInfo[4].loc, fileInfo[4].len, (u32*)nextFree, NULL);
                    break;
                case GLOBAL_MODEL_CID:
                    SysCdromStartLoadLzs(fileInfo[5].loc, fileInfo[5].len, (u32*)nextFree, NULL);
                    break;
                case GLOBAL_MODEL_YUFFIE:
                    SysCdromStartLoadLzs(fileInfo[6].loc, fileInfo[6].len, (u32*)nextFree, NULL);
                    break;
                case GLOBAL_MODEL_CAITSITH:
                    SysCdromStartLoadLzs(fileInfo[7].loc, fileInfo[7].len, (u32*)nextFree, NULL);
                    break;
                case GLOBAL_MODEL_VINCENT:
                    SysCdromStartLoadLzs(fileInfo[8].loc, fileInfo[8].len, (u32*)nextFree, NULL);
                    break;
                }
                while (SystemCdromReadChain()) {
                }
                for (i = 0; i < header->modelCount; i++) {
                    if (loader[i].globalModelId == globalModelId) {
                        loader[i].globalModelLoaded = 1;
                    }
                }
                model = &MODEL_LIST(models)[loader[modelIndex].modelEntryIndex];
                source = (FieldModel*)(nextFree + ((FieldBsxFile*)nextFree)->sectionOffset);
                relocation = HostWord(nextFree) - 0x80000000;
                count = source->boneCount;
                source->modelData += relocation;
                sourceBones = (u32*)MODEL_DATA(source);
                bones = (u32*)MODEL_DATA(model);
                for (i = 0; i < count; i++) {
                    bones[i] = sourceBones[i];
                }
                count = source->partCount;
                partDst = (BsxPartWords*)(MODEL_DATA(model) + model->partsOffset);
                partSrc = (BsxPartWords*)(MODEL_DATA(source) + source->partsOffset);
                for (i = 0; i < count; i++) {
                    COPY_BSX_PART(partDst[i], partSrc[i]);

                    partDst[i][BSX_PART_DATA] = relocation + partSrc[i][BSX_PART_DATA];
                }
                count = source->animationCount;
                animationDst = (BsxAnimationWords*)(MODEL_DATA(model) + model->animationOffset);
                animationSrc = (BsxAnimationWords*)(MODEL_DATA(source) + source->animationOffset);
                for (i = 0; i < count; i++) {
                    COPY_BSX_ANIMATION(animationDst[i], animationSrc[i]);

                    animationDst[i][BSX_ANIMATION_DATA] = relocation + animationSrc[i][BSX_ANIMATION_DATA];
                }
                g_FieldModelLoadCursor = (u8*)source;
                return (u8*)source;
            }
            for (existingIndex = 0; existingIndex < modelIndex; existingIndex++) {
                // The original takes the number of the loader, which is higher if a model before it is not used.
                if (loader[existingIndex].globalModelId == globalModelId &&
                    loader[existingIndex].modelEntryIndex != NO_MODEL) {
                    model = &MODEL_LIST(models)[loader[modelIndex].modelEntryIndex];
                    source = &MODEL_LIST(models)[loader[existingIndex].modelEntryIndex];
                    bones = (u32*)MODEL_DATA(model);
                    copyCount = source->boneCount;
                    sourceBones = (u32*)MODEL_DATA(source);
                    for (j = 0; j < copyCount; j++) {
                        bones[j] = sourceBones[j];
                    }
                    copyCount = source->partCount;
                    partDst = (BsxPartWords*)(MODEL_DATA(model) + model->partsOffset);
                    partSrc = (BsxPartWords*)(MODEL_DATA(source) + source->partsOffset);
                    for (j = 0; j < copyCount; j++) {
                        COPY_BSX_PART(partDst[j], partSrc[j]);
                    }
                    copyCount = source->animationCount;
                    animationDst = (BsxAnimationWords*)(MODEL_DATA(model) + model->animationOffset);
                    animationSrc = (BsxAnimationWords*)(MODEL_DATA(source) + source->animationOffset);
                    for (j = 0; j < copyCount; j++) {
                        COPY_BSX_ANIMATION(animationDst[j], animationSrc[j]);
                    }
                    break;
                }
            }
            g_FieldModelLoadCursor = nextFree;
        }
    }
    return nextFree;
}
