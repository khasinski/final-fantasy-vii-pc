#include <host/engine.h>
#include <game.h>
#include <savevars.h>

#ifdef _WIN32
#define FF7_ENGINE_EXPORT __declspec(dllexport)
#else
#define FF7_ENGINE_EXPORT __attribute__((visibility("default")))
#endif

extern void GameMain(void);
extern void PluginOverlayInit(void);
extern s32 PluginOverlayLoadMain(const u8* image, u32 size);
extern void PluginOverlayLoaded(void* memory, u32 size, u32 sectors);
extern const HostModule* PluginOverlayGet(u32 address);
extern s32 Unzip(u8* src, u8* dst);
extern s32 HostDiscChange(s32 number);
extern u8 g_MenuColors[];
extern s32 g_WorldBattleParams;

static const FF7GameEngine s_Engine = {
    FF7_VERSION_NAME,
    GameMain,
    PluginOverlayInit,
    PluginOverlayLoadMain,
    PluginOverlayLoaded,
    PluginOverlayGet,
    Unzip,
    HostDiscChange,
    g_MenuColors,
    &g_WorldBattleParams,
    &Savemap.memory_bank_4[BANK4_DISC_NUMBER],
};

FF7_ENGINE_EXPORT const FF7GameEngine* FF7GetGameEngine(void) { return &s_Engine; }
