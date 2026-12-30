#ifndef HOST_ENHANCEMENTS_H
#define HOST_ENHANCEMENTS_H

#include <common.h>

// Host-side enhancements hooked from the decompiled game modules.
// All functions are no-ops or return original PlayStation behavior when their settings are off.

// Graphics & presentation
s32 HostWidescreen(void);
void HostWidescreenSetScene(s32 active);
void HostWidescreenApplySetting(void);
void HostFieldWidescreenBounds(s32 bufferY, s32 left, s32 right);
void HostFieldWidescreenCommit(void);
void HostFieldWidescreenPreserve(s32 bufferY);
void HostResetWidescreenPicture(s32 bufferY);

// FMV lifecycle, upscaled frame replacement and skipping
void HostMovieStart(s32 disc, s32 movieId);
void HostMovieFrame(s32 pageY, u32 frameIndex);
void HostMovieEnd(void);
s32 HostMovieShouldSkip(u32 newlyPressedPad);

// Controls & input enhancements
s32 HostFieldShouldRun(s32 crossHeld);
s32 HostSkipIntro(void);

// Gameplay QoL
// Returns 0 (Normal), 1 (Half), 2 (Off).
s32 HostEncounterMode(void);
s32 HostSaveAnywhere(void);
void HostSetSummonActive(s32 active);

// Frame interpolation (60 Hz)
s32 HostInterpolationEnabled(void);
void HostInterpolationBeginFrame(void);
void HostInterpolationRegisterPair(const void* a, const void* b);
void HostInterpolationRegisterBgPair(const void* a, const void* b);
void HostInterpolationCamera(s32 x, s32 y);
void HostInterpolationPreparePresent(s32 nextY);
void HostInterpolationReset(void);

// HD font context (0 = field dialogue, 1 = menu)
s32 HostHdFontEnabled(void);
void HostHdFontBuildFromVram(const u16* vram, s32 vramStride, s32 pageX, s32 pageY, s32 clutX, s32 clutY);
void HostHdFontTagGlyph(void* ot, u32 ch);

// HD backgrounds (4x field tile atlases)
void HostHdBgLoadField(u32 fieldId);
void HostHdBgTagTile(void* ot, u32 cell);
void HostHdBgReset(void);

// Storage & diagnostics
const char* HostUserDataDir(void);
void HostInstallCrashHandler(void);

#endif
