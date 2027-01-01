# Names and macros shared by the projection routines of HIGHWAY and JET (highway/project.s, jet/project.s).
#
# The routines were written in assembly. The heads of both files list the signs of it, docs/hasm.md explains them. Most
# commands of the GTE also lack the two "nop" that the SDK macros put in front of them.
#
# HighwayProject3Points and JetProject3Points have none of these signs: C with inline GTE macros gives the same 56
# bytes. Only their place shows that they belong to the assembly: both files lie in the data section, where a compiler
# puts no code, and these two stand between the other routines.
#
# Register use, unless a header says otherwise:
#   $a0 = model data, $a1 = packet, $a2 = ordering table or one slot of it, $v0 = result, the next free packet.
#   $t7 = slot of the packet, $t0 = NCLIP result (negative: seen from behind).
# The packets were initialized in advance, so that the length in their tags is already right.
#
# LinkGpuPacket cuts $a1 to 24 bits. The following packets and the result are therefore addresses without the segment
# 0x80000000, which reach the same memory.

# GTE data registers
.equ VXY0, $0
.equ VZ0, $1
.equ VXY1, $2
.equ VZ1, $3
.equ VXY2, $4
.equ VZ2, $5
.equ RGBC, $6                               # colour to be depth-cued, the top byte is the packet code
.equ OTZ, $7                                # average depth
.equ IR0, $8                                # depth-cueing factor of the last projected vertex
.equ SXY0, $12
.equ SXY1, $13
.equ SXY2, $14
.equ RGB2, $22                              # result of the last DPCS
.equ MAC0, $24

.equ SVECTOR_SIZE, 8
.equ SVECTOR_VZ, 4

# RideTriangle: SVECTOR v0, v1, v2; CVECTOR c0, c1, c2
.equ TRI_V0, 0
.equ TRI_V1, 8
.equ TRI_V2, 16
.equ TRI_C0, 24
.equ TRI_C1, 28
.equ TRI_C2, 32
.equ TRI_SIZE, 36

# RideModelDrawArgs and RideModel
.equ ARGS_TRIS, 0
.equ ARGS_PRIM, 4
.equ ARGS_OT, 8
.equ ARGS_MODEL, 12
.equ MODEL_TRI_COUNT, 4

# POLY_G3
.equ G3_RGB0, 4
.equ G3_XY0, 8
.equ G3_RGB1, 12
.equ G3_XY1, 16
.equ G3_RGB2, 20
.equ G3_XY2, 24
.equ G3_SIZE, 28

.equ OT_ENTRY_SHIFT, 2
.equ MODEL_MAX_OTZ, 4096

# Load three SVECTORs into V0, V1 and V2.
.macro LoadTriangle
    lwc2       VXY0, TRI_V0($a0)
    lwc2       VZ0, TRI_V0 + SVECTOR_VZ($a0)
    lwc2       VXY1, TRI_V1($a0)
    lwc2       VZ1, TRI_V1 + SVECTOR_VZ($a0)
    lwc2       VXY2, TRI_V2($a0)
    lwc2       VZ2, TRI_V2 + SVECTOR_VZ($a0)
.endm

# Screen positions of the three SVECTORs at $a0. The first \count of them go to the words at $a1.
.macro ProjectThreePoints count=3
    LoadTriangle
    nop
    nop
    rtpt
    swc2       SXY0, 0($a1)
    swc2       SXY1, 4($a1)
.if \count == 3
    swc2       SXY2, 8($a1)
.endif
.endm

# Project one vertex at \offset.
.macro ProjectVertex offset
    lwc2       VXY0, \offset($a0)
    lwc2       VZ0, \offset + SVECTOR_VZ($a0)
    rtps
.endm

# Project the triangle at $a0. $t2 and $t3 = depth-cueing factors of the first two vertices, IR0 has the third;
# RTPT would keep only the last one. $t0 = NCLIP result.
.macro ProjectModelTriangle
    ProjectVertex TRI_V0
    mfc2       $t2, IR0
    ProjectVertex TRI_V1
    mfc2       $t3, IR0
    ProjectVertex TRI_V2
    nclip
    mfc2       $t0, MAC0
    nop
.endm

# Unpack the RideModelDrawArgs at $a0 into $a0-$a2. $v1 = number of triangles, $a3 = model.
.macro LoadModelDrawArgs
    lw         $a3, ARGS_MODEL($a0)
    lw         $a2, ARGS_OT($a0)
    lw         $a1, ARGS_PRIM($a0)
    lw         $a0, ARGS_TRIS($a0)
    lh         $v1, MODEL_TRI_COUNT($a3)
    nop
.endm

# The last DPCS result with the packet code is the first colour of the POLY_G3. The byte is overwritten at once.
.macro StoreFirstColor
    mfc2       $t6, RGB2
    nop
    sb         $t6, G3_RGB0($a1)
    sw         $t6, G3_RGB0($a1)
.endm

# Put the packet at $a1 in front of the others in the slot at $t7. The top bytes of both words stay: the length of the
# packet and that of the slot. Changes $at, $t0-$t3 and cuts $a1 to 24 bits.
.macro LinkGpuPacket
    lw         $t1, 0($t7)
    lw         $t0, 0($a1)
    addu       $t3, $t1, $zero
    # tag = length of the packet | old address of the slot
    lui        $at, 0xff00
    and        $t0, $t0, $at
    lui        $at, 0xff
    ori        $at, $at, 0xffff
    and        $t1, $t1, $at
    or         $t2, $t0, $t1
    sw         $t2, 0($a1)
    # slot = its old top byte | address of the packet
    lui        $at, 0xff
    ori        $at, $at, 0xffff
    and        $a1, $a1, $at
    lui        $at, 0xff00
    and        $t3, $t3, $at
    or         $t2, $a1, $t3
    sw         $t2, 0($t7)
.endm

# Body of a function POLY_G3* \function(RideModelDrawArgs* args): draw the triangles of a model with depth-cued vertex
# colours, each in the OT slot of its average depth / 2^\otShift. Triangles seen from behind and those whose slot is
# not in 1..MODEL_MAX_OTZ are left out.
#
# \cueColors: macro that turns the colours at $a0 into those of the packet at $a1. RGBC already holds the third one.
#
# In:       $a0 = args. The model must have at least one triangle.
# Out:      $v0 = next free packet
# Clobbers: $at, $v1, $a0-$a3, $t0-$t3, $t6, $t7, GTE data registers
.macro DrawModelTris function, cueColors, otShift=0
    LoadModelDrawArgs
.L\function\()Loop:
    ProjectModelTriangle
    bltz       $t0, .L\function\()Next
     avsz3
    mfc2       $t7, OTZ
    nop
.if \otShift
    srl        $t7, $t7, \otShift
    nop
.endif
    blez       $t7, .L\function\()Next
     addu      $t0, $t7, $zero
    addi       $t0, $t0, -MODEL_MAX_OTZ
    bgtz       $t0, .L\function\()Next
     swc2      SXY0, G3_XY0($a1)
    swc2       SXY1, G3_XY1($a1)
    swc2       SXY2, G3_XY2($a1)
    lwc2       RGBC, TRI_C2($a0)
    sll        $t7, $t7, OT_ENTRY_SHIFT
    add        $t7, $t7, $a2
    \cueColors
    LinkGpuPacket
    addi       $a1, $a1, G3_SIZE
.L\function\()Next:
    addi       $a0, $a0, TRI_SIZE
    addi       $v1, $v1, -1
    bne        $zero, $v1, .L\function\()Loop
     addu      $v0, $a1, $zero
    jr         $ra
     nop
.endm
