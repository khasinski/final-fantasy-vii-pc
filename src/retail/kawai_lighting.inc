#include "kawai_model.h"
#include <gte.h>

// The scaling of a model is the code of the field engine.
#include "../common/field/field_model_scale.c"

// So is the operation that adds a colour. These modules use it to light a model.
#include "../common/field/field_kawai_add_color.inc"
