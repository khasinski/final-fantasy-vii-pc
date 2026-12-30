#ifndef PORT_SETTINGS_H
#define PORT_SETTINGS_H

// What the player chooses in the options menu, and the file that keeps it.

typedef enum {
    SETTING_FULLSCREEN,
    SETTING_RESOLUTION,
    SETTING_ANTIALIASING,
    SETTING_PRECISION,
    SETTING_MODEL_FILTERING,
    SETTING_WIDESCREEN,
    SETTING_INTERPOLATION,
    SETTING_HD_FONT,
    SETTING_HD_BACKGROUNDS,
    SETTING_HD_MODELS,
    SETTING_DITHERING,
    SETTING_PIXELS,
    SETTING_VSYNC,
    SETTING_VOLUME,
    SETTING_BACKGROUND_SOUND,
    SETTING_SPEED,
    SETTING_FAST_FORWARD,
    SETTING_FAST_FORWARD_MODE,
    SETTING_AUTO_RUN,
    SETTING_RUN_THRESHOLD,
    SETTING_SKIP_INTRO,
    SETTING_SKIP_MOVIES,
    SETTING_ENCOUNTERS,
    SETTING_FAST_SUMMONS,
    SETTING_SAVE_ANYWHERE,
    SETTING_BACKGROUND_PAUSE,
    NUM_SETTINGS
} SettingId;

#define NUM_PAD_BUTTONS 16 // by the bit of the PlayStation pad
#define VOLUME_STEPS 20

typedef struct {
    const char* name; // in the file
    const char* label;
    const char* help;
    const char* const* choices; // NULL: a number
    int numChoices;
    int initial;
} SettingInfo;

extern const SettingInfo g_SettingInfos[NUM_SETTINGS];
extern const char* const g_PadButtonNames[NUM_PAD_BUTTONS];
extern int g_Settings[NUM_SETTINGS]; // the number of the choice

// Reads the file and keeps its place for SaveSettings. Before anything else changes the bindings.
void LoadSettings(void);
void SaveSettings(void);
// Hands one setting to PsyZ, all of them once the window exists.
void ApplySetting(SettingId id);
void ApplySettings(void);
void ResetSetting(SettingId id);
void ResetBindings(void);
// Swaps with the button that has the key already. 0 = the key cannot be used.
int BindKey(int button, int scancode);
int BindPad(int button, int binding);
int FastForwardKey(void);
int FastForwardPad(void);
int BindFastForwardKey(int scancode);
int BindFastForwardPad(int binding);
int FastForwardActive(void);
void SetFastForwardActive(int active);
const char* PadBindingName(int binding);
int FastForwardSpeed(void);
void HostEnablePortableMode(void);

#endif
