#ifndef RETAIL_MAGIC_DRAW_MODEL_H
#define RETAIL_MAGIC_DRAW_MODEL_H

#include "effect.h"

// What an effect does before BattleModelAddPrims. No do { } while (0) around the macros: it changes the code of most
// effects, so do not use them as the body of an if without braces.

// Sets the turn, the place and the size of a model.
#define PLACE_MODEL(rot, mat, scale, place, size)                                                                      \
    RotMatrix(&rot, &mat);                                                                                             \
    mat.t[0] = place.vx;                                                                                               \
    mat.t[1] = place.vy;                                                                                               \
    mat.t[2] = place.vz;                                                                                               \
    scale.vx = scale.vy = scale.vz = size;                                                                             \
    ScaleMatrix(&mat, &scale);                                                                                         \
    CompMatrix(&g_BattleWorldView.m, &mat, &mat);                                                                      \
    SetRotMatrix(&mat);                                                                                                \
    SetTransMatrix(&mat)

// Describes a model that is drawn at once, mostly SCRATCH_MODEL. The level is the brightness, with MODEL_DEPTH_CUE how
// much of the far colour the model takes on.
#define SET_MODEL_DESC(desc, data, renderFlags, level, blend, palette)                                                 \
    (desc)->model = data;                                                                                              \
    (desc)->flags = renderFlags;                                                                                       \
    (desc)->uvOffset = 0;                                                                                              \
    (desc)->color = level;                                                                                             \
    (desc)->tpage = blend;                                                                                             \
    (desc)->clut = palette

#endif
