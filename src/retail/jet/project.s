# Drawing routines of the roller coaster. They follow the initialized data on the disc: the source probably had
# no .text, so that the assembler left them in the data section. Code from the C compiler never lands there.
# Conventions, names and shared macros: src/retail/project.inc.
#
# hasm: signs of handwritten or hand-edited assembly (docs/hasm.md):
#   JetProjectBox       trapping add/addi/sub (4)
#   JetProject3Points   no sign of its own, but stands among the others
#   JetDrawModelTris    trapping add/addi/sub (5), load or GTE instruction in a delay slot (2),
#                       constant built in $at (2)
#   JetDrawModelTrisUI  trapping add/addi/sub (5), load or GTE instruction in a delay slot (2),
#                       constant built in $at (2)
#   JetDrawTriangle     trapping add/addi/sub (3), load or GTE instruction in a delay slot (2),
#                       constant built in $at (2)
#   JetDrawTrackQuad    trapping add/addi/sub (3), load or GTE instruction in a delay slot, constant built in $at (2)
.include "macro.inc"
.include "src/retail/project.inc"

.set noat
.set noreorder
.text

.equ TRACK_MAX_OTZ, 4000                    # triangles of the background and the track

# POLY_FT4
.equ FT4_RGB0, 4
.equ FT4_CODE, 7
.equ FT4_XY0, 8
.equ FT4_UV0_CLUT, 12
.equ FT4_XY1, 16
.equ FT4_UV1_TPAGE, 20
.equ FT4_XY2, 24
.equ FT4_UV2, 28
.equ FT4_XY3, 32
.equ FT4_UV3, 36
.equ FT4_SIZE, 40
.equ FT4_GPU_CODE, 0x2c

# Texture of the track, 32 x 32 texels from the corner of the page
.equ TRACK_CLUT, 0x7801
.equ TRACK_TPAGE, 0x2c
.equ TRACK_GREY, 0x808080

# void JetProjectBox(SVECTOR* points, u_long* screen)
# Screen positions of the eight points of a hit box. Three RTPTs project nine points; the position of the last one is
# not stored. JetObject only sets the first six points.
#
# In:       $a0 = points, $a1 = screen
# Clobbers: $a0, $a1, $t0, $t1, GTE data registers
glabel JetProjectBox
.rept 2
    ProjectThreePoints
    ori        $t0, $zero, 3 * SVECTOR_SIZE
    ori        $t1, $zero, 3 * 4
    add        $a0, $a0, $t0
    add        $a1, $a1, $t1
.endr
    ProjectThreePoints 2
    jr         $ra
     nop
endlabel JetProjectBox

# void JetProject3Points(SVECTOR* points, u_long* screen)
# In:       $a0 = points, $a1 = screen
# Clobbers: GTE data registers
glabel JetProject3Points
    ProjectThreePoints
    jr         $ra
     nop
endlabel JetProject3Points

# Depth-cue the three colours. The stores of one result stand between the inputs of the next.
.macro CueColorsInterleaved
    nop
    dpcs
    mtc2       $t3, IR0                     # factor of the second vertex
    lwc2       RGBC, TRI_C1($a0)
    swc2       RGB2, G3_RGB2($a1)
    nop
    dpcs
    mtc2       $t2, IR0                     # factor of the first vertex
    lwc2       RGBC, TRI_C0($a0)
    swc2       RGB2, G3_RGB1($a1)
    nop
    dpcs
    StoreFirstColor
.endm

# POLY_G3* JetDrawModelTris(RideModelDrawArgs* args)
# Models of the scene and the cart. Registers: see DrawModelTris.
glabel JetDrawModelTris
    DrawModelTris JetDrawModelTris, CueColorsInterleaved
endlabel JetDrawModelTris

# POLY_G3* JetDrawModelTrisUI(RideModelDrawArgs* args)
# Models of the display. They use the small hudOt and divide the average depth by 16.
glabel JetDrawModelTrisUI
    DrawModelTris JetDrawModelTrisUI, CueColorsInterleaved, 4
endlabel JetDrawModelTrisUI

# POLY_G3* JetDrawTriangle(RideTriangle* triangle, POLY_G3* prim, OT_TYPE* ot, RideTriangle* sameTriangle)
# One triangle of the background with depth-cued colours, visible up to a depth of TRACK_MAX_OTZ.
#
# In:       $a0 = triangle, $a1 = prim, $a2 = ot. $a3 is not used.
# Out:      $v0 = next free packet, or prim when nothing was drawn
# Clobbers: $at, $a1, $t0-$t3, $t6, $t7, GTE data registers
glabel JetDrawTriangle
    ProjectModelTriangle
    bltz       $t0, .LJetDrawTriangleReturn
     avsz3
    mfc2       $t7, OTZ
    nop
    blez       $t7, .LJetDrawTriangleReturn
     addu      $t6, $t7, $zero
    addi       $t6, $t6, -TRACK_MAX_OTZ
    bgtz       $t6, .LJetDrawTriangleReturn
     swc2      SXY0, G3_XY0($a1)
    swc2       SXY1, G3_XY1($a1)
    swc2       SXY2, G3_XY2($a1)
    lwc2       RGBC, TRI_C2($a0)
    sll        $t7, $t7, OT_ENTRY_SHIFT
    add        $t7, $t7, $a2
    dpcs
    lwc2       RGBC, TRI_C1($a0)
    swc2       RGB2, G3_RGB2($a1)
    mtc2       $t3, IR0
    dpcs
    lwc2       RGBC, TRI_C0($a0)
    swc2       RGB2, G3_RGB1($a1)
    mtc2       $t2, IR0
    dpcs
    StoreFirstColor
    LinkGpuPacket
    addi       $a1, $a1, G3_SIZE
.LJetDrawTriangleReturn:
    addu       $v0, $a1, $zero
    jr         $ra
     nop
endlabel JetDrawTriangle

# POLY_FT4* JetDrawTrackQuad(SVECTOR* left, POLY_FT4* prim, OT_TYPE* ot, SVECTOR* right)
# One piece of the track between left[0], right[1], left[8] and right[9]: a grey that fades with the depth of the
# fourth corner, always with the same texture. Both sides are drawn. The first three corners give the OT slot.
#
# In:       $a0 = left, $a1 = prim, $a2 = ot, $a3 = right
# Out:      $v0 = next free packet, or prim when nothing was drawn
# Clobbers: $at, $a1, $t0-$t3, $t5-$t7, GTE data registers
glabel JetDrawTrackQuad
    lwc2       VXY0, 0 * SVECTOR_SIZE($a0)
    lwc2       VZ0, 0 * SVECTOR_SIZE + SVECTOR_VZ($a0)
    lwc2       VXY1, 1 * SVECTOR_SIZE($a3)
    lwc2       VZ1, 1 * SVECTOR_SIZE + SVECTOR_VZ($a3)
    lwc2       VXY2, 8 * SVECTOR_SIZE($a0)
    lwc2       VZ2, 8 * SVECTOR_SIZE + SVECTOR_VZ($a0)
    rtpt
    avsz3
    mfc2       $t7, OTZ
    nop
    blez       $t7, .LJetDrawTrackQuadReturn
     addu      $t6, $t7, $zero
    addi       $t6, $t6, -TRACK_MAX_OTZ
    bgtz       $t6, .LJetDrawTrackQuadReturn
     swc2      SXY0, FT4_XY0($a1)
    swc2       SXY1, FT4_XY1($a1)
    swc2       SXY2, FT4_XY2($a1)
    lwc2       VXY0, 9 * SVECTOR_SIZE($a3)
    lwc2       VZ0, 9 * SVECTOR_SIZE + SVECTOR_VZ($a3)
    rtps
    swc2       SXY2, FT4_XY3($a1)

    # Colour. DPCS copies the empty top byte of the grey, so the packet code is stored after it.
    ori        $t6, $zero, FT4_GPU_CODE
    lui        $t5, TRACK_GREY >> 16
    ori        $t5, $t5, TRACK_GREY & 0xffff
    mtc2       $t5, RGBC
    sll        $t7, $t7, OT_ENTRY_SHIFT
    add        $t7, $t7, $a2
    dpcs
    swc2       RGB2, FT4_RGB0($a1)
    sb         $t6, FT4_CODE($a1)

    # Texture coordinates (0, 0), (31, 0), (0, 31) and (31, 31), written as v << 8 | u
    lui        $t5, TRACK_CLUT
    lui        $t6, TRACK_TPAGE
    ori        $t6, $t6, 0x001f
    sw         $t5, FT4_UV0_CLUT($a1)
    sw         $t6, FT4_UV1_TPAGE($a1)
    ori        $t5, $zero, 0x1f00
    ori        $t6, $zero, 0x1f1f
    sw         $t5, FT4_UV2($a1)
    sw         $t6, FT4_UV3($a1)
    LinkGpuPacket
    addi       $a1, $a1, FT4_SIZE
.LJetDrawTrackQuadReturn:
    addu       $v0, $a1, $zero
    jr         $ra
    # The disc ends at jr. Its empty delay slot lies beyond the file.
endlabel JetDrawTrackQuad
