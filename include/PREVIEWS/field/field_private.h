#ifndef FIELD_PRIVATE_H
#define FIELD_PRIVATE_H
#include <game.h>
#include <kawai.h>
#include <savevars.h>
#include "main/cd.h"
#include "main/sysmenu.h"

// Sizes in the tables after the header, see FieldScriptHeader
#define ENTITY_NAME_SIZE 8
#define ENTITY_SCRIPTS_SIZE (SCRIPTS_PER_ENTITY * 2)

typedef char FieldEntityName[ENTITY_NAME_SIZE];
#define GET_ENTITY_NAME(entityId) (((FieldEntityName*)(g_FieldScripts + 1))[entityId])

// Reads two bytes. The addresses are added as numbers, additions to a pointer do not match.
#define GET_FIELD_SCRIPT_OFFSET(dst, scriptOffset, entityDataOffset, extrasHeaderSize)                                 \
    (dst) = *((u8*)((scriptOffset) + (entityDataOffset) + (extrasHeaderSize) + (uintptr_t)g_FieldScripts) +               \
              sizeof(FieldScriptHeader));                                                                              \
    (dst) |= *((u8*)((scriptOffset) + ((entityDataOffset) + (uintptr_t)g_FieldScripts) + (extrasHeaderSize)) +            \
               sizeof(FieldScriptHeader) + 1)                                                                          \
             << 8

// "Nothing here" in the tables g_EntityToModel, g_EntityToLine, g_CharIdToEntity, g_WindowToEntity and
// g_FieldScriptSyncWaitEntity.
#define NO_MODEL 0xFF
#define NO_LINE 0xFF
#define NO_ENTITY 0xFF

// The model of an entity that has one
#define ENTITY_MODEL(entity) g_FieldEntityPtr[g_EntityToModel[entity]]
#define HAS_MODEL(entity) (g_EntityToModel[entity] != NO_MODEL) // false for NO_ENTITY

// Scripts of an entity. MAX_ENTITIES and NUM_SCRIPT_PRIORITIES are in game.h.
#define SCRIPTS_PER_ENTITY 32

// Positions have 12 fraction bits, animation frames 4. A turn has 256 steps.
#define TO_FIXED(x) ((x) << 12)
#define FROM_FIXED(x) ((x) >> 12)
#define FIXED_TO_S16(x) (((x) << 4) >> 16)
#define ANIM_FRAME_SHIFT 4
#define ANIM_SPEED_ONE (1 << ANIM_FRAME_SHIFT)
#define FULL_TURN 256

// Textures of the faces: two eyes and a mouth for each model.
#define NUM_FACES 33
#define NO_FACE_TEXTURE 126
#define FACE_TEXTURE_SIZE 512
#define FACE_PALETTE_SIZE 32

// globalModelId of the models that are read from their own files, in the order of g_GlobalModelFiles
enum {
    GLOBAL_MODEL_CLOUD = 1,
    GLOBAL_MODEL_AERITH,
    GLOBAL_MODEL_BARRET,
    GLOBAL_MODEL_TIFA,
    GLOBAL_MODEL_RED,
    GLOBAL_MODEL_CID,
    GLOBAL_MODEL_YUFFIE,
    GLOBAL_MODEL_CAITSITH,
    GLOBAL_MODEL_VINCENT,
};

// First word of the data of a model part; the vertices follow
#define PART_SCALED 1
#define PART_LIT 2

// Text windows, in pixels: the frame around the rows of DIALOG_LINE_HEIGHT; where a window has to stay
#define WINDOW_BORDER 9
#define WINDOW_MIN_POS 8
#define WINDOW_MIN_SIZE 8 // while it opens and closes
#define WINDOW_MAX_X 312
#define WINDOW_MAX_Y 224

// Bits of g_DebugLevel and g_DebugActorFlags: where the event debugger prints.
#define DEBUG_PAGE 1   // on the debug pages
#define DEBUG_WINDOW 2 // in the debug window
#define DEBUG_ANY 3
#define DEBUG_TRACED_ONLY 4 // only for the actors marked in g_DebugActorTraced

// Savemap.memory_bank_2: the party of the field scripts, CHAR_EMPTY where there is nobody.
#define FIELD_PARTY(slot) Savemap.memory_bank_2[BANK2_FIELD_PARTY + (slot)]
#define CHAR_FORCE_EMPTY 0xFE // slot that PRTYE and SPTYE leave free

// Savemap.memory_bank_1
#define PLAY_HOURS 16
#define PLAY_MINUTES 17
#define PLAY_SECONDS 18
#define PLAY_FRAMES 19
#define COUNTDOWN_HOURS 20
#define COUNTDOWN_MINUTES 21
#define COUNTDOWN_SECONDS 22
#define COUNTDOWN_FRAMES 23

// Savemap.memory_bank_4
#define STEP_COUNTER 6 // u16
#define POS_CURSOR_MODE 30
#define MATERIA_NO_ROOM 31 // set by SMTRA: 1 if the materia did not fit

// Savemap.memory_bank_5
#define IS_RAINING (Savemap.memory_bank_5[131] & 0x80)

// FieldGateway.fieldMapId of an unused gateway.
#define NO_GATEWAY 0x7FFF
#define NO_BG_GROUP 0xFF // FieldBgTrigger.backgroundGroupId of an unused trigger

// FieldState.pcPosX: put the player in the middle of the triangle.
#define NO_POSITION 0x7FFF
#define NO_CURSOR_POS 0x7FFF // g_PosCursorX and Y: no cursor

// FieldState.currentFieldScale of a map of normal size
#define FIELD_SCALE_ONE 512

// WindowData.flags
#define WINDOW_KEEP_OPEN 1
#define WINDOW_TEXT_AT_ONCE 2

// Priority of the main script of an entity; 0 is the highest.
#define LOWEST_PRIORITY 7

// FieldEntity.actionState
enum { ACTION_START, ACTION_RUNNING, ACTION_DONE };

// Animations that every walking model has.
enum { ANIM_STAND, ANIM_WALK, ANIM_RUN };

// Target slot selector (operand 3) of the ccanm opcode.
enum { CCANM_IDLE, CCANM_WALK, CCANM_RUN };

// g_EntitySplitJoinState
enum { SPLIT_JOIN_NONE, SPLIT_JOIN_MOVE, SPLIT_JOIN_TURN, SPLIT_JOIN_DONE };

// FieldBgTrigger.behaviour
enum {
    TRIGGER_SHOW,
    TRIGGER_HIDE,
    TRIGGER_SHOW_ON_LINE, // undone when the player leaves the line
    TRIGGER_HIDE_ON_LINE,
    TRIGGER_SHOW_BEHIND, // undone when the player leaves to the front
    TRIGGER_HIDE_BEHIND
};

typedef enum {
    DEBUG_PAGE_ERROR,
    DEBUG_PAGE_CTRL,
    DEBUG_PAGE_VALUES,
    DEBUG_PAGE_WORD, // current opcode and its arguments
    DEBUG_PAGE_ACTOR,
    DEBUG_PAGE_MENU,
    NUM_DEBUG_PAGES
} FieldDebugPageId;

// g_FieldDebugRunMode, numbered as the rows of the debug menu, from 1.
typedef enum {
    DEBUG_RUN_GO = 3,
    DEBUG_RUN_STOP,
    DEBUG_RUN_STEP,
} FieldDebugRunMode;

// Banks of the script variables, two to a parameter byte. The savemap has five banks of 256 bytes, each with a number
// for 8 and one for 16 bits; the variables of the map are lost when it is left. The opcodes SETX, GETX and SRCHX take
// only the numbers for 8 bits.
typedef enum {
    BANK_CONST, // the parameter is the value
    BANK1_8,
    BANK1_16,
    BANK2_8,
    BANK2_16,
    BANK_MAP_8,
    BANK_MAP_16,
    BANK5_16,
    BANK3_8 = 11,
    BANK3_16,
    BANK4_8,
    BANK4_16,
    BANK5_8,
} FieldBank;

// Scripts every entity has; the ones after them are called by other scripts.
typedef enum {
    SCRIPT_MAIN,
    SCRIPT_TALK,
    SCRIPT_PUSH,
    SCRIPT_ACROSS, // from here on for lines only
    SCRIPT_TOUCH,
    SCRIPT_TOUCH_ON,
    SCRIPT_TOUCH_OFF,
} FieldScriptSlot;

#ifndef NUM_WINDOWS // the world map has its own copy with a single window
#define NUM_WINDOWS 4
#define NUM_WINDOW_PARAMS 8
#endif

// Codes of the field text.

typedef enum {
    TEXT_CMD_GRAY = TEXT_ATTR_COLOR,
    TEXT_CMD_BLUE,
    TEXT_CMD_RED,
    TEXT_CMD_PURPLE,
    TEXT_CMD_GREEN,
    TEXT_CMD_CYAN,
    TEXT_CMD_YELLOW,
    TEXT_CMD_WHITE,
    TEXT_CMD_FLASH = TEXT_ATTR_BLINK,
    TEXT_CMD_RAINBOW = TEXT_ATTR_RAINBOW,
    TEXT_CMD_WAIT_OK,
    TEXT_CMD_WAIT,    // u16 frames follow
    TEXT_CMD_DECIMAL, // variable of the window, see MPARA
    TEXT_CMD_HEX,
    TEXT_CMD_SCROLL_OK,
    TEXT_CMD_DECIMAL_PAD, // filled up with spaces
    TEXT_CMD_STRING,      // u16 address in the memory banks and u16 length follow
    TEXT_CMD_FIXED_PITCH = TEXT_ATTR_FIXED_PITCH,
} FieldTextCommand;

typedef struct {
    u8 parameter;
    u8 state;
} FieldBgAnimEntry;

typedef struct {
    u32 layer0Offset;
    u32 texturePageOffset;
    u32 layer1Offset;
    u32 layers23Offset;
    s16 data[1];
} FieldTilemap;

// The offsets are those with the arrows, which the demo and the first release do not have.
typedef struct {
    OT_TYPE ot[4096]; // 0x00000: Main scene ordering table
#ifdef RETAIL_AFTER_JP
    SPRT_16 arrows[24]; // Arrows over the exits of the map
    DR_MODE arrowsDm;   // Arrow sprite draw mode
#endif
    OT_TYPE otFadeDrenv;  // 0x0418c: Fade draw environment OT entry
    OT_TYPE otSceneDrenv; // 0x04190: Scene draw environment OT entry

    DR_ENV fadeDrenv;  // 0x04194: Screen fade draw environment
    DR_ENV sceneDrenv; // 0x041d4: Main scene draw environment

    DR_ENV bgDrenv2S; // 0x04214: Background layer 2 start env
    DR_ENV bgDrenv3S; // 0x04254: Background layer 3 start env
    DR_ENV bgDrenv2E; // 0x04294: Background layer 2 end env
    DR_ENV bgDrenv3E; // 0x042d4: Background layer 3 end env

    u8 pad[1536];

    SPRT_16 bg1[2500]; // 0x04914: Background layer 0/1 sprites
    SPRT bg2[512];     // 0x0e554: Background layer 2/3 sprites

    FieldBgAnimEntry bgAnim[3012]; // 0x10d54: Background animation data
    DR_MODE bgDm[1700];            // 0x124dc: Background draw mode packets

    OT_TYPE otUi;     // 0x1748c: UI ordering table
    DR_MODE rainDm;   // 0x17490: Rain draw mode
    LINE_F2 rain[64]; // 0x1749c: Rain line primitives
} FieldRenderData;

// FieldEntity.kawaiState
enum { KAWAI_IDLE, KAWAI_REQUESTED, KAWAI_FINISHED };

// g_KawaiPointLightState
typedef enum {
    POINT_LIGHT_OFF = -1,
    POINT_LIGHT_INIT = 1,
    POINT_LIGHT_ON,
} KawaiPointLightState;

// The splash of one bone where it goes through the water: a semi-transparent quad for each frame buffer.
typedef struct {
    POLY_FT4 poly[2];
    SVECTOR position; // where the bone crosses the surface
    s16 boneLength;   // FieldModelBone.length with the sign changed
    s16 visible;      // the bone goes through the water
} FieldSplashEntry;

// Thirty slots of scratch per model, pointed at by g_FieldKawaiSplashEntries.
#define FIELD_SPLASH_SLOTS 30

// What the loader of the models takes from the start of the scratchpad.
typedef struct {
    Yamada* globalModels;
    Yamada* faceTexture;
} FieldModelScratch;

#define FIELD_MODEL_SCRATCH ((FieldModelScratch*)getScratchAddr(0))

typedef union {
    struct {
        u32 size;
        u16 textureCount;
        u16 paletteCount;
        u32 texturesOffset;
        u32 palettesOffset;
    } header;
    u8 bytes[1];
} FieldFaceTextureHeader;

typedef struct {
    s16 rate; // see ENCOUNTERS_ENABLED and ENCOUNTER_RATE
    s16 standard[6];
    s16 special[4];
    s16 pad;
} FieldEncounters;

typedef struct {
    s16 access1;
    s16 access2;
    s16 access3;
} FieldWalkmeshAccess;

typedef struct {
    u16 triangleCount;
    u16 pad;
    SVECTOR triangles[1];
    /*
    SVECTOR triangles[triangleCount][3];
    FieldWalkmeshAccess[triangleCount];
    */
} FieldWalkmesh;

// The parts of the file. It is loaded to the address that it was made for, so these are addresses of the PS1.
typedef struct {
    u32 scripts;     // FieldScriptHeader
    u32 walkmesh;    // FieldWalkmesh
    u32 tilemap;     // FieldTilemap
    u32 camera;      // FieldCamera
    u32 triggers;    // FieldTriggers
    u32 encounters;  // FieldEncounters
    u32 modelLoader; // FieldModelLoaderHeader
} FieldDatHeader;

// Files of a map in g_FieldFileInfo.
enum { FILE_DAT, FILE_MIM, FILE_BSX };
#define FIELD_FILE_SECTOR(map, file) g_FieldFileInfo[(map) * 6 + (file) * 2 + FILE_SECTOR]
#define FIELD_FILE_SIZE(map, file) g_FieldFileInfo[(map) * 6 + (file) * 2 + FILE_SIZE]

#define FIELD_DAT ((u8*)PSX_RAM(0x80115000))
#define FIELD_DAT_HEADER ((FieldDatHeader*)(FIELD_DAT - sizeof(FieldDatHeader)))
#define FIELD_SECTION(type, p) ((type*)HostPtr(*(p)))
#define PALETTE_VRAM_Y 480 // the palettes of the map
// MIM during map loading then face textures after the MIM is uploaded.
#define FIELD_TEXTURE_BUFFER ((void*)PSX_RAM(0x80128000))
// Shared by map preloads, BSX staging, and movie playback.
#define FIELD_LOAD_BUFFER ((void*)PSX_RAM(0x801B0000))
#define FIELD_LOAD_BUFFER_SIZE 0x4E000

u8* g_FieldModelDataEnd;
u32* g_FieldTilemapP;
FieldCamera* g_FieldCamera;
u32* g_FieldCameraP;
extern u32 g_FieldFileInfo[]; // sector and size of the three files of each map
extern Yamada g_WorldTexturesFile;
#ifdef RETAIL_AFTER_JP
DVECTOR g_FieldPlayerScreenPos; // only written
#endif

extern FieldRenderData g_FieldRenderData[2];
FieldTriggers* g_FieldTriggers;
FieldEncounters* g_FieldEncounters;
u32* g_FieldEncountersP;
extern volatile s16 g_FieldMovieLoaded; // 1 from the loading of a movie to its end
s32 g_CameraCenterX;
s32 g_CameraCenterY;
s16 g_CameraScrollX;
s16 g_CameraScrollY;
s16 g_CameraScrollEnabled;
extern s16 g_FieldSinCosTable[256][2]; // sine and cosine of a direction
extern u8 g_RandomTable[256];
extern u8 g_RainForce;
u8 g_KawaiBufferIndex[1];
u32* g_FieldWalkmeshP;
extern FieldRenderData* g_FieldCurrentRenderData;
extern u32 g_FieldKeyState;
s16 g_FieldPreloadMapId;
s8 g_KawaiPointLightState[16];
u8 g_PlayerSlipDisabled;
extern u8 g_EntityForSplitJoin;
extern SVECTOR* g_WalkmeshTriangles;
extern FieldWalkmeshAccess* g_WalkmeshAccesses;
extern DRAWENV g_SceneDrawEnvs[2];
extern DRAWENV g_BgLayer2StartEnvs[2];
extern DRAWENV g_BgLayer3StartEnvs[2];
extern DRAWENV g_BgLayer2EndEnvs[2];
extern DRAWENV g_BgLayer3EndEnvs[2];
extern s16 g_PosCursorX;
extern s16 g_PosCursorY;
extern s16 g_FieldMovieJustEnded;
extern u8 g_DebugActorTraced[MAX_ENTITIES];
u8 g_PosCursorDisabled;
u8 g_WindowReplaceBank[NUM_WINDOWS][NUM_WINDOW_PARAMS];
extern u16 g_WindowReplaceBankAddr[NUM_WINDOWS][NUM_WINDOW_PARAMS];

extern char g_FieldDebugActorLabel[8];
extern char g_FieldDebugWordLabel[8];
extern char g_DebugText[];
extern char g_DebugMessageBuffer[];

extern FieldFaceTextureHeader* g_FieldFaceTextureData;
// The offsets of the header count bytes from its start
#define FACE_TEXTURE(index)                                                                                            \
    (g_FieldFaceTextureData->bytes + g_FieldFaceTextureData->header.texturesOffset + (index) * FACE_TEXTURE_SIZE)
// The same for the palettes
#define FACE_PALETTE(index)                                                                                            \
    (g_FieldFaceTextureData->bytes + g_FieldFaceTextureData->header.palettesOffset + (index) * FACE_PALETTE_SIZE)
extern FieldSplashEntry* g_FieldKawaiSplashEntries;
extern u8* g_FieldModelLoadCursor;
extern u8 g_FieldSavedScriptIds[MAX_ENTITIES][NUM_SCRIPT_PRIORITIES];
extern s32 (*g_FieldOpcodes[256])(void);
extern char g_FieldDebugDigits[32];

// main
void SysFadeInitPoly(void);
void SysFadeCopyScreen(void);
void SysFadeUpdate(void);
void SysMenuAddItem(u16 item);
u16 SysMenuRemoveItem(u16 item);
u16 SysMenuSearchItem(s32 item);
void SysMenuRemoveMateria(s32 materia, u8 mode); // empty, like SysMenuSearchMateria
u8 SysMenuSearchMateria(s32 materia, u8 mode);
void SystemMenuAddPartyGold(u32 amount);
u32 SystemMenuRemovePartyGold(u32 amount);
s32 SystemMenuGetPartyGold(void);
void SystemMenuRemoveHpByPartyId(s32 partyId, s32 hp);
void SystemMenuRemoveMpByPartyId(s32 partyId, s32 mp);

// field_main.c
void StopFieldMapPreload(void);
void PreloadNextFieldMap(FieldEntity* player, FieldGateway* gateways);

// field_loop.c
s32 FieldMainLoop(void);
void FieldLoadMimToVram(s32 unused1, void* mimData);

// field_bg.c
void FieldBackgroundInitPackets(SPRT_16* sprite16, SPRT* sprite, FieldBgAnimEntry* animation, DR_MODE* drawMode);
void AddBackgroundToRender(FieldRenderData* renderData);
s32 FieldCalcWorldToScreenPos(SVECTOR* worldPos, SVECTOR* screenPos);
s32 FieldCalcLinearStep(s32 start, s32 target, s32 duration, s32 step);
s32 FieldCalcEaseInOut(s32 start, s32 target, s32 duration, s32 step);
void FieldBGScrollInit(void);
void FieldBGScrollUpdate(void);
void FieldBGShakeUpdate(FieldShakeData* data);
void FieldBGUpdateDrawenv(FieldRenderData* renderData);

// field_entity.c
s32 FieldEntityGetDirVectorY(u8 angle);
void FieldEntityInitPos(void);
void FieldEntityBgTriggerInit(FieldBgTrigger* triggers);
void FieldEntityLineClear(FieldLine* lines);
void FieldEntityLineInteract(FieldEntity* entity, FieldLine* lines);
void FieldEntityMovementUpdate(u32 keys);
void FieldEntityCheckTalk(void);
u8 FieldEntityDirByVec(VECTOR* start, VECTOR* target, s32* distance);

// field_camera.c
void FieldModelLoadAndInit(void);
void FieldModelsUpdateAndRender(FieldRenderData* renderData);
void DebugRunEveryLoop(void);
void FieldCameraAssign(void);
void FieldUpdateMovieStream(void);

// field_rain.c
void FieldRainInit(FieldRenderData* renderData);
void FieldRainUpdate(void);
void FieldRainAddToRender(OT_TYPE* ot, LINE_F2* rain, MATRIX* matrix, DR_MODE* rainDm);

#ifdef RETAIL_AFTER_JP
// field_arrow.c
void FieldArrowsInit(SPRT_16* arrows, DR_MODE* drawMode);
void FieldArrowsAddToRender(FieldRenderData* renderData, MATRIX* matrix, FieldGateway* gateways);
#endif

// field_battle.c
void FieldBattleCheck(void);

// field_kawai_char_model.c
void KawaiClearData(void);
s32 KawaiExecute(FieldModel* model, u8* params, s32 slot, MATRIX* matrix);
s32 KawaiLoadEyesMouthTexToVram(FieldModel* model, u8* params);
s32 KawaiAddColorToModel(FieldModel* model, u8* params);
s32 KawaiLightingApplyToModel(FieldModel* model, u8* params);

// field_event.c
void FieldEventInit(FieldState* fieldState, FieldEntity* fieldEntities, FieldScriptHeader* fieldScripts);
void FieldEventUpdate(OT_TYPE* ot);
void FieldEnablePartyModels(void);
u8 FieldEventRequestRun(s16 entityId, s16 priority, s16 scriptId);

// field_opcodes.c
void DebugUpdateActor(s16 pageId, s16 entityId);
void FieldDebugPrintValue(const char* str, s32 value, s32 digits);
void FieldEventClearAkaoStruct(void);

// field_dialog.c
void DebugPrintToFieldWindow(const char* str);
void FieldEventDebugError(const char* errmsg);
void DialogResetAll(void);
void DialogReset(s16 window);
s32 DialogClose(s16 window);
void DialogSetStyleAndFlags(s16 window, s16 style, s16 flags);
void DialogResetTextAll(void);
void DialogSetPosAndSize(s16 window, s16 x, s16 y, s16 width, s16 height);
void DialogMove(s16 window, s16 dx, s16 dy);
void DialogSetHeight(s16 window, s16 height);
// A nonzero result releases the waiting script. The message ID is read only when the window opens.
s32 DialogUpdateMessage(u8 window, u8 messageId);
s32 DialogUpdateAsk(u8 window, u8 messageId, u8 firstLine, u8 lastLine, s16* selectedLine);
s32 CopyDialogToMapName(s16 stringId);
void CopyDialogToCharName(s16 battleCharId, s16 stringId);

// field_debug.c
void FieldDebugInitBuffers(void);
void InitFieldDebugPages(void);
void FieldDebugPageInit(s16 pageId, s16 x, s16 y, s16 width, s16 height);
void FieldDebugPageSetPosSize(s16 pageId, s16 x, s16 y, s16 width, s16 height);
void FieldDebugPageResetStrings(s16 pageId);
void FieldDebugRenderPage(s16 pageId);
void FieldDebugRenderString(s16 pageId, s16 row, char* str, s32 x, s32 y);
s32 AddStrNextDebugRow(s16 pageId, const char* msg);
s32 SetStrToDebugRow(s16 pageId, s16 row, const char* str);
s32 SetDebugStrRowColor(s16 pageId, s16 row, u8 color);
void FieldDebugPageSetColor(s16 pageId, u8 r, u8 g, u8 b);
void FieldDebugStringCopy(char* dst, const char* src);
void FieldDebugStringConcat(char* dest, const char* src);
void FieldDebugStringHex1(s32 value, char* msgOut);
void FieldDebugStringHex2(s32 value, char* msgOut);
void FieldDebugStringHex4(s32 value, char* msgOut);
void FieldDebugIntToString(s32 value, char* msgOut);

typedef struct {
    s16 x;
    s16 y;
    u8 u;
    u8 v;
    u16 clut;
} FieldBgTile16;

typedef struct {
    FieldBgTile16 tile;
    u8 parameter;
    u8 state;
} FieldBgTile;

// The right and the bottom edge of the visible part of the layers, in their own coordinates
typedef struct FieldBgViewEnds {
    DVECTOR layer01;
    DVECTOR layer2;
    DVECTOR layer3;
} FieldBgViewEnds;

FieldBgViewEnds g_FieldBgViewEnds;
s16 g_CameraScrollCurrentStep;
s16 g_CameraScrollStartX;
s16 g_CameraScrollTargetX;
s16 g_CameraScrollStartY;
s16 g_CameraScrollTargetY;
s16 g_CameraScrollNumSteps;
FieldBgTile* g_FieldBgBigTiles;
u32* g_FieldModelsP;
u32* g_FieldTriggersP;
u32* g_FieldScriptsP;
u8 g_RandomTableStep;
u8 g_RandomTableIndex;
s8 g_DebugLastActor; // only written
u8 g_EncounterRandomIndex;
s16 g_PrevEncounterId;

// field_model.c
u8* FieldModelStructInit(FieldModelLoaderHeader* header, FieldModelData* modelData);
u8* FieldModelLoadGlobalModels(FieldModelLoaderHeader* header, FieldModelData* modelData, u8* buffer, s32 loadTextures);
u8* LoadLocalFieldModelAndInitAll(FieldModelLoaderHeader* header, FieldModelData* models, const u8* options,
                                  void* data);

// field_model_draw.s
void KawaiBuildBoneMatrices(FieldModel* model, MATRIX* camera, s32 animationId, s32 frame);
void KawaiDrawModel(FieldModel* model);
void KawaiDrawPart(FieldModelPart* part);

// field_model_scale.c
void KawaiScaleModel(FieldModel* model, s16 scale, s32 force);

#if defined(RETAIL_JP_INT) && !defined(WORLD_DIALOG)
// The field of the International version was compiled without the event debugger
#define NO_EVENT_DEBUGGER
#define g_DebugLevel 0
#define g_DebugActorFlags 0
#define DebugUpdateActor(page, entity)
#define DebugPrintOpcode(name, params)
#define FieldDebugPrintValue(text, value, digits)
#define FieldDebugStringCopy(to, from)
#define FieldDebugStringConcat(to, from)
#define FieldDebugStringHex2(value, to)
#define FieldDebugPageSetColor(page, r, g, b)
#define SetStrToDebugRow(page, row, text)
#endif

#endif
