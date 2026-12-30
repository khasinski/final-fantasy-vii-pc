#ifndef CONDOR_ANIM_STEP_H
#define CONDOR_ANIM_STEP_H

#include "condor.h"

// A step of the script of a movement has the frame in the low byte and how long it stays in the high one, or is one of
// these two.
#define CONDOR_STEP_REPEAT 0xFFFE // starts the script again
#define CONDOR_STEP_END 0xFFFF
#define CONDOR_STEP_FLASH 0x80 // no frame, but the flash changes

// Goes on in the script of the movement and shows the frame it names.
static inline u16 CondorReadAnimStep(CondorUnit* unit, u8* data) {
    u16 step;
    s32 frame;
    s32 place;

    place = (u16)(unit->animScript + unit->animPos);
    step = *(u16*)(data + place);
    if (step == CONDOR_STEP_END) {
        unit->frameTimer = CONDOR_ANIM_OVER;
        CondorShowUnitFrame(unit);
        return 0;
    }
    if (step == CONDOR_STEP_REPEAT) {
        unit->animPos = 0;
        place = unit->animScript;
        step = *(u16*)(data + place);
    }
    frame = step & 0xFF;
    if (step & CONDOR_STEP_FLASH) {
        frame = 0;
    }
    unit->frame = frame;
    unit->frameTimer = step >> 8;
    if (!(step & CONDOR_STEP_FLASH)) {
        CondorShowUnitFrame(unit);
    }
    unit->animPos += 2;
    return step;
}

static inline void CondorStepAllUnitAnims(void) {
    CondorUnit* unit;
    s32 i;

    for (unit = g_CondorUnits, i = 0; i < CONDOR_FIGHTERS; i++, unit++) {
        if (unit->flags != 0) {
            CondorStepUnitAnim(unit);
        }
    }
}

#endif
