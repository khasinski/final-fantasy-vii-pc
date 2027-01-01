# Model renderer of CHOCOBO and HIGHWAY: the code of the field engine. Two variables have another name.
#
# field_model_draw.s explains the routines, their registers and the scratchpad:
#   KawaiDrawModel          loads the matrix of each visible part and draws the part with KawaiDrawPart
#   KawaiBuildBoneMatrices  bone matrices of one animation frame
# kawai_model.h declares them for the C code.
#
# The evidence that it is written by hand is in field_model_draw.s, too.

# Ordering table, index of the frame buffer (0 or 1) and table of {sine, cosine}
.set g_FieldCurrentRenderData, g_KawaiOt
.set g_FieldSinCosTable, g_KawaiSinCos

.include "src/common/field/field_model_draw.s"
