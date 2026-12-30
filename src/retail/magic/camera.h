#ifndef RETAIL_MAGIC_CAMERA_H
#define RETAIL_MAGIC_CAMERA_H

#include <common.h>
#include <battle/battle.h>
#include "summon_camera.h"

// Camera-specific view of the 32-byte battle effect slot.
typedef struct {
    s16 startFrame;
    s16 started; // 0 until the two paths are cleared
    SVECTOR pos; // not used
    s16* script;
    MATRIX* scene; // NULL: the script uses the places of the battle
    s16 actor;     // stands for actor 0 of the script
    u8 pad16[10];
} HOST_SLOT MagicCameraEffect;

extern MagicCameraEffect g_BattleEffectSlots[];
void MagicGetCameraAnchor(s32 actor, s32 part, MATRIX* scene, SVECTOR* pos);
void MagicUpdateCamera(void);

#endif
