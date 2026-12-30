# Drawing routines of the motorcycle game. Four of them are never called: HighwayDrawBackdropGT3, HighwayDrawDepthGT3,
# HighwayProject3Points and HighwayCopyQuadUVs.
# Conventions, names and shared macros: src/retail/project.inc.
#
# The code lies between the initialized data of highway_vsync.c and that of highway.c, not with the rest of the code.
# hasm: signs of handwritten or hand-edited assembly (docs/hasm.md):
#   HighwayDrawModelTris     trapping add/addi/sub (5), load or GTE instruction in a delay slot (2),
#                            constant built in $at (2)
#   HighwayDrawBackdropTris  trapping add/addi/sub (3), constant built in $at (2)
#   HighwayDrawBackdropGT3   trapping add/addi/sub, constant built in $at (2)
#   HighwayDrawBackdropFT3   trapping add/addi/sub, load or GTE instruction in a delay slot, constant built in $at (2)
#   HighwayDrawDepthGT3      trapping add/addi/sub (2), load or GTE instruction in a delay slot (2),
#                            constant built in $at (2)
#   HighwayDrawDepthFT3      trapping add/addi/sub (2), load or GTE instruction in a delay slot (2),
#                            constant built in $at (2)
#   HighwayProject3Points    no sign of its own, but stands among the others
#   HighwayCopyQuadUVs       trapping add/addi/sub (4), load or GTE instruction in a delay slot
.include "macro.inc"
.include "src/retail/project.inc"

.set noat
.set noreorder
.text

# RideTexturedTriangle: three SVECTORs as in RideTriangle, a reserved word and the texture words of the packet
.equ TEXTRI_UV0_CLUT, 28
.equ TEXTRI_UV1_TPAGE, 32
.equ TEXTRI_UV2, 36

# POLY_FT3
.equ FT3_RGB0, 4
.equ FT3_XY0, 8
.equ FT3_UV0_CLUT, 12
.equ FT3_XY1, 16
.equ FT3_UV1_TPAGE, 20
.equ FT3_XY2, 24
.equ FT3_UV2, 28
.equ FT3_SIZE, 32

# POLY_GT3
.equ GT3_RGB0, 4
.equ GT3_XY0, 8
.equ GT3_UV0_CLUT, 12
.equ GT3_RGB1, 16
.equ GT3_XY1, 20
.equ GT3_UV1_TPAGE, 24
.equ GT3_RGB2, 28
.equ GT3_XY2, 32
.equ GT3_UV2, 36
.equ GT3_SIZE, 40

# Codes of half-transparent packets with a neutral grey
.equ FT3_COLOR, 0x26808080
.equ GT3_COLOR, 0x36808080

# Project the triangle at $a0. $t0 = NCLIP result.
.macro ProjectTexturedTriangle
    LoadTriangle
    rtpt
    nclip
    mfc2       $t0, MAC0
.endm

# Depth-cue the three colours, one after the other.
.macro CueColorsInTurn
    dpcs
    swc2       RGB2, G3_RGB2($a1)
    mtc2       $t3, IR0                     # factor of the second vertex
    lwc2       RGBC, TRI_C1($a0)
    nop
    nop
    dpcs
    swc2       RGB2, G3_RGB1($a1)
    mtc2       $t2, IR0                     # factor of the first vertex
    lwc2       RGBC, TRI_C0($a0)
    nop
    nop
    dpcs
    StoreFirstColor
.endm

# POLY_G3* HighwayDrawModelTris(RideModelDrawArgs* args)
# Models in the scene. Registers: see DrawModelTris.
glabel HighwayDrawModelTris
    DrawModelTris HighwayDrawModelTris, CueColorsInTurn
endlabel HighwayDrawModelTris

# POLY_G3* HighwayDrawBackdropTris(RideModelDrawArgs* args)
# The triangles of the backdrop keep their colours and all go to the slot in args->ot. Those seen from behind are left
# out.
#
# In:       $a0 = args. The model must have at least one triangle.
# Out:      $v0 = next free packet
# Clobbers: $at, $v1, $a0-$a3, $t0-$t7, GTE data registers
glabel HighwayDrawBackdropTris
    LoadModelDrawArgs
.LHighwayDrawBackdropTrisLoop:
    ProjectModelTriangle
    bltz       $t0, .LHighwayDrawBackdropTrisNext
     addu      $t7, $a2, $zero
    swc2       SXY0, G3_XY0($a1)
    swc2       SXY1, G3_XY1($a1)
    swc2       SXY2, G3_XY2($a1)
    lw         $t6, TRI_C2($a0)
    lw         $t5, TRI_C1($a0)
    lw         $t4, TRI_C0($a0)
    sw         $t6, G3_RGB2($a1)
    sw         $t5, G3_RGB1($a1)
    sw         $t4, G3_RGB0($a1)
    LinkGpuPacket
    addi       $a1, $a1, G3_SIZE
.LHighwayDrawBackdropTrisNext:
    addi       $a0, $a0, TRI_SIZE
    addi       $v1, $v1, -1
    bne        $zero, $v1, .LHighwayDrawBackdropTrisLoop
     addu      $v0, $a1, $zero
    jr         $ra
     nop
endlabel HighwayDrawBackdropTris

# POLY_GT3* HighwayDrawBackdropGT3(RideTexturedTriangle* triangle, POLY_GT3* prim, OT_TYPE* ot)
# One textured triangle of the backdrop in the slot ot, unless it is seen from behind. Never called.
#
# In:       $a0 = triangle, $a1 = prim, $a2 = ot
# Out:      $v0 = next free packet, or prim when nothing was drawn
# Clobbers: $at, $a1, $t0-$t7, GTE data registers
glabel HighwayDrawBackdropGT3
    ProjectTexturedTriangle
    avsz3                                   # the depth is not used
    bltz       $t0, .LHighwayDrawBackdropGT3Return
     addu      $t7, $a2, $zero
    swc2       SXY0, GT3_XY0($a1)
    swc2       SXY1, GT3_XY1($a1)
    swc2       SXY2, GT3_XY2($a1)
    lui        $t0, GT3_COLOR >> 16
    ori        $t0, $t0, GT3_COLOR & 0xffff
    sw         $t0, GT3_RGB0($a1)
    sw         $t0, GT3_RGB1($a1)
    sw         $t0, GT3_RGB2($a1)
    lw         $t5, TEXTRI_UV0_CLUT($a0)
    lw         $t6, TEXTRI_UV1_TPAGE($a0)
    lw         $t4, TEXTRI_UV2($a0)
    sw         $t5, GT3_UV0_CLUT($a1)
    sw         $t6, GT3_UV1_TPAGE($a1)
    sw         $t4, GT3_UV2($a1)
    LinkGpuPacket
    addi       $a1, $a1, GT3_SIZE
.LHighwayDrawBackdropGT3Return:
    addu       $v0, $a1, $zero
    jr         $ra
     nop
endlabel HighwayDrawBackdropGT3

# POLY_FT3* HighwayDrawBackdropFT3(RideTexturedTriangle* triangle, POLY_FT3* prim, OT_TYPE* ot)
# The same with one colour for the triangle.
#
# In:       $a0 = triangle, $a1 = prim, $a2 = ot
# Out:      $v0 = next free packet, or prim when nothing was drawn
# Clobbers: $at, $a1, $t0-$t7, GTE data registers
glabel HighwayDrawBackdropFT3
    ProjectTexturedTriangle
    avsz3                                   # the depth is not used
    bltz       $t0, .LHighwayDrawBackdropFT3Return
     swc2      SXY0, FT3_XY0($a1)
    swc2       SXY1, FT3_XY1($a1)
    swc2       SXY2, FT3_XY2($a1)
    lui        $t0, FT3_COLOR >> 16
    ori        $t0, $t0, FT3_COLOR & 0xffff
    addu       $t7, $a2, $zero
    sw         $t0, FT3_RGB0($a1)
    lw         $t5, TEXTRI_UV0_CLUT($a0)
    lw         $t6, TEXTRI_UV1_TPAGE($a0)
    lw         $t4, TEXTRI_UV2($a0)
    sw         $t5, FT3_UV0_CLUT($a1)
    sw         $t6, FT3_UV1_TPAGE($a1)
    sw         $t4, FT3_UV2($a1)
    LinkGpuPacket
    addi       $a1, $a1, FT3_SIZE
.LHighwayDrawBackdropFT3Return:
    addu       $v0, $a1, $zero
    jr         $ra
     nop
endlabel HighwayDrawBackdropFT3

# POLY_GT3* HighwayDrawDepthGT3(RideTexturedTriangle* triangle, POLY_GT3* prim, OT_TYPE* ot)
# One textured triangle in the slot of its average depth, counted from ot. There is no limit for the depth.
# Never called.
#
# In:       $a0 = triangle, $a1 = prim, $a2 = ot
# Out:      $v0 = next free packet, or prim when nothing was drawn
# Clobbers: $at, $a1, $t0-$t3, $t5-$t7, GTE data registers
glabel HighwayDrawDepthGT3
    ProjectTexturedTriangle
    nop
    bltz       $t0, .LHighwayDrawDepthGT3Return
     avsz3
    mfc2       $t7, OTZ
    nop
    blez       $t7, .LHighwayDrawDepthGT3Return
     swc2      SXY0, GT3_XY0($a1)
    swc2       SXY1, GT3_XY1($a1)
    swc2       SXY2, GT3_XY2($a1)
    sll        $t7, $t7, OT_ENTRY_SHIFT
    add        $t7, $t7, $a2
    lui        $t6, GT3_COLOR >> 16
    ori        $t6, $t6, GT3_COLOR & 0xffff
    nop
    sw         $t6, GT3_RGB0($a1)
    sw         $t6, GT3_RGB1($a1)
    sw         $t6, GT3_RGB2($a1)
    lw         $t5, TEXTRI_UV0_CLUT($a0)
    lw         $t6, TEXTRI_UV1_TPAGE($a0)
    sw         $t5, GT3_UV0_CLUT($a1)
    sw         $t6, GT3_UV1_TPAGE($a1)
    lw         $t5, TEXTRI_UV2($a0)
    nop
    sw         $t5, GT3_UV2($a1)
    LinkGpuPacket
    addi       $a1, $a1, GT3_SIZE
.LHighwayDrawDepthGT3Return:
    addu       $v0, $a1, $zero
    jr         $ra
     nop
endlabel HighwayDrawDepthGT3

# POLY_FT3* HighwayDrawDepthFT3(RideTexturedTriangle* triangle, POLY_FT3* prim, OT_TYPE* ot)
# The same with one colour for the triangle.
#
# In:       $a0 = triangle, $a1 = prim, $a2 = ot
# Out:      $v0 = next free packet, or prim when nothing was drawn
# Clobbers: $at, $a1, $t0-$t3, $t5-$t7, GTE data registers
glabel HighwayDrawDepthFT3
    ProjectTexturedTriangle
    nop
    bltz       $t0, .LHighwayDrawDepthFT3Return
     avsz3
    mfc2       $t7, OTZ
    lui        $t6, FT3_COLOR >> 16
    ori        $t6, $t6, FT3_COLOR & 0xffff
    blez       $t7, .LHighwayDrawDepthFT3Return
     swc2      SXY0, FT3_XY0($a1)
    swc2       SXY1, FT3_XY1($a1)
    swc2       SXY2, FT3_XY2($a1)
    sll        $t7, $t7, OT_ENTRY_SHIFT
    add        $t7, $t7, $a2
    sw         $t6, FT3_RGB0($a1)
    lw         $t5, TEXTRI_UV0_CLUT($a0)
    lw         $t6, TEXTRI_UV1_TPAGE($a0)
    sw         $t5, FT3_UV0_CLUT($a1)
    sw         $t6, FT3_UV1_TPAGE($a1)
    lw         $t5, TEXTRI_UV2($a0)
    nop
    sw         $t5, FT3_UV2($a1)
    LinkGpuPacket
    addi       $a1, $a1, FT3_SIZE
.LHighwayDrawDepthFT3Return:
    addu       $v0, $a1, $zero
    jr         $ra
     nop
endlabel HighwayDrawDepthFT3

# void HighwayProject3Points(SVECTOR* points, u_long* screen)
# Never called.
#
# In:       $a0 = points, $a1 = screen
# Clobbers: GTE data registers
glabel HighwayProject3Points
    ProjectThreePoints
    jr         $ra
     nop
endlabel HighwayProject3Points

# $v0 = the larger one of \current and $t1. Changes $t2.
.macro KeepLarger current=$v0
    sub        $t2, $t1, \current
    bltz       $t2, .LKeepLarger\@
     nop
    addu       $v0, $t1, $zero
.LKeepLarger\@:
.endm

# Copy four texture words to a POLY_FT4 if none of four values is above 4096. These are probably the depths of its
# corners, in a table with 64 bytes per row. Never called.
#
# In:       $a0 = table with the values at 16, 20, 80 and 84, $a1 = texture words, $a3 = packet. $a2 is not used.
# Out:      $v0 = the largest value
# Clobbers: $t0-$t3
.equ QUAD_VALUES, 16
.equ QUAD_VALUES_ROW, 64
.equ QUAD_MAX_VALUE, 4096
.equ FT4_UV0_CLUT, 12
.equ FT4_UV1_TPAGE, 20
.equ FT4_UV2, 28
.equ FT4_UV3, 36
glabel HighwayCopyQuadUVs
    lw         $t0, QUAD_VALUES($a0)
    lw         $t1, QUAD_VALUES + 4($a0)
    addu       $v0, $t0, $zero
    KeepLarger $t0
    lw         $t1, QUAD_VALUES_ROW + QUAD_VALUES($a0)
    nop
    KeepLarger
    lw         $t1, QUAD_VALUES_ROW + QUAD_VALUES + 4($a0)
    ori        $t3, $zero, QUAD_MAX_VALUE
    KeepLarger
    sub        $t3, $t3, $v0
    bltz       $t3, .LHighwayCopyQuadUVsReturn
     lw        $t0, 0($a1)
    lw         $t1, 4($a1)
    lw         $t2, 8($a1)
    lw         $t3, 12($a1)
    sw         $t0, FT4_UV0_CLUT($a3)
    sw         $t1, FT4_UV1_TPAGE($a3)
    sw         $t2, FT4_UV2($a3)
    sw         $t3, FT4_UV3($a3)
.LHighwayCopyQuadUVsReturn:
    jr         $ra
     nop
endlabel HighwayCopyQuadUVs
