#ifndef KAWAI_H
#define KAWAI_H

// Effects of the KAWAI opcode, in the order of g_KawaiHandlers.
typedef enum {
    KAWAI_NONE = -1,
    KAWAI_EYES_MOUTH,
    KAWAI_TRANSPARENCY,
    KAWAI_COLOR,
    KAWAI_CUSTOM_LIGHT,
    KAWAI_COLOR_BELOW_LEVEL,
    KAWAI_LIGHTING,
    KAWAI_COLOR_FADE,
    KAWAI_CUSTOM_LIGHTING,
    KAWAI_COLOR_FADE_BELOW_LEVEL,
    KAWAI_SPLASH,
    KAWAI_PART_ATTRIBUTE,
    KAWAI_COLOR_GRADIENT,
    KAWAI_CLIP_PLANE,
    KAWAI_POINT_LIGHT,
} KawaiType;

// Last parameter of KAWAI_COLOR, KAWAI_COLOR_FADE and KawaiAddColorToModel: also the packets in no ordering table.
#define KAWAI_COLOR_ALL 1

// Last parameter of the KAWAI effects that go through the parts of a model, kept in the scratchpad for them.
#define KAWAI_PART_FLAGS (*(s32*)getScratchAddr(128))

// What the bone transforms apply besides the rotation of the bones, taken from the first word of the scratchpad.
#define KAWAI_MOVE_BONES 1  // the translations of the animation
#define KAWAI_PLACE_MODEL 2 // the rotation and the position of the model

#endif
