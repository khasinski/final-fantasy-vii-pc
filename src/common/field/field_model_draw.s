# Model renderer of the engine: field models with their bones. Retail WORLD, CHOCOBO and HIGHWAY contain the same code
# (see src/retail/kawai.inc).
#
# This was an assembly file: the output of the compiler for three functions, then scheduled by hand. The compiler left
# its multiplication by 0xAAAAAAAB for "/ 3", the rounding of a signed "/ 16" and 72 bytes of unused locals. Each
# routine has something that gcc 2.6.3 to 2.8.1 cannot emit (config/mips/mips.md and mips.h of its source), and that
# none of the C of the American release has in 802,328 instructions:
# - KawaiDrawModel: a stack frame of 60 bytes. MIPS_STACK_ALIGN makes it a multiple of 8.
# - KawaiDrawPart: loads in the delay slots of eight branches and jumps. The attribute "dslot" excludes loads.
# - KawaiBuildBoneMatrices: the trapping "sub". All patterns say "subu". Also, "ori/sll/ori" is spread over ten
#   instructions to load one address. In SAMPLER this function is still C, in field_model.c.
# Some GTE commands follow useful instructions, others the two "nop" of the SDK macros, in otherwise equal loops.
#
# hasm: signs of handwritten or hand-edited assembly (docs/hasm.md):
#   KawaiDrawModel          stack frame that is no multiple of 8 bytes
#   KawaiDrawPart           load or GTE instruction in a delay slot (8)
#   KawaiBuildBoneMatrices  trapping add/addi/sub
#
# Scratchpad:
#   0x1F800000  flags: 1 = the animation moves the bones, 2 = the model has a rotation and a position of its own
#   0x1F800000  KawaiDrawModel: product of the model and the bone matrix
#   0x1F800008  KawaiDrawPart: screen position (x | y << 16) and depth of each vertex, 8 bytes per vertex
#   0x1F80000C  KawaiBuildBoneMatrices: address of the animated translations of this frame,
#               then (0x1F800010) of the fixed ones
#   0x1F800020  KawaiBuildBoneMatrices: matrix of the model, followed by one matrix per bone
#
# GTE data registers: 0-5 = V0-V2, 7 = OTZ, 8-11 = IR0-IR3, 12-14 = SXY0-2, 17-19 = SZ1-3, 24-27 = MAC0-3.
# GTE control registers: 0-4 = rotation matrix, 5-7 = translation.
.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

# MATRIX.m of \matrix to the GTE.
.macro SetRotMatrix matrix
    lw         $t5, 0(\matrix)
    lw         $t6, 4(\matrix)
    ctc2       $t5, $0
    ctc2       $t6, $1
    lw         $t5, 8(\matrix)
    lw         $t6, 12(\matrix)
    lw         $t7, 16(\matrix)
    ctc2       $t5, $2
    ctc2       $t6, $3
    ctc2       $t7, $4
.endm

# MATRIX.t of \matrix to the GTE.
.macro SetTransMatrix matrix
    lw         $t5, 20(\matrix)
    lw         $t6, 24(\matrix)
    ctc2       $t5, $5
    lw         $t7, 28(\matrix)
    ctc2       $t6, $6
    ctc2       $t7, $7
.endm

# IR = rotation * column \column of the matrix in $t4.
.macro RotateColumn column
    lhu        $t5, 2 * \column($t4)
    lhu        $t6, 2 * \column + 6($t4)
    lhu        $t7, 2 * \column + 12($t4)
    mtc2       $t5, $9
    mtc2       $t6, $10
    mtc2       $t7, $11
    nop
    nop
    rtir12
.endm

# Column \column of the product in the scratchpad ($s4) = $v0, $a1, $s7.
.macro StoreColumn column
    sh         $v0, 2 * \column($s4)
    sh         $a1, 2 * \column + 6($s4)
    sh         $s7, 2 * \column + 12($s4)
.endm

.macro ReadIR x, y, z
    mfc2       \x, $9
    mfc2       \y, $10
    mfc2       \z, $11
.endm

# void KawaiDrawModel(FieldModel* model)
# Loads the matrix of each visible part and draws the part.
# $s2 = model, $s5 = its first word (visible, kawaiType, boneCount, partCount), $s1 = partMatrices, $s0 = part,
# $s6 = first word of the part (flags, boneIndex, ...), $s3 = part number, $s4 = scratchpad
glabel KawaiDrawModel
    addiu      $sp, $sp, -60
    sw         $s2, 32($sp)
    addu       $s2, $a0, $zero
    sw         $ra, 56($sp)
    sw         $s7, 52($sp)
    sw         $s6, 48($sp)
    sw         $s5, 44($sp)
    sw         $s4, 40($sp)
    sw         $s3, 36($sp)
    sw         $s1, 28($sp)
    sw         $s0, 24($sp)
    lw         $s5, 0($s2)
    nop
    andi       $v0, $s5, 0xFF
    beqz       $v0, .LPrepareReturn         # the model is hidden
     nop
    lhu        $v0, 24($s2)                 # partsOffset
    lw         $v1, 28($s2)                 # modelData
    nop
    addu       $a0, $v0, $v1
    srl        $v0, $s5, 24
    lw         $s1, 32($s2)
    beqz       $v0, .LPrepareReturn
     addu      $s3, $zero, $zero
    lui        $s4, 0x1F80
    addu       $s0, $a0, $zero
.LPreparePart:
    lw         $s6, 0($s0)
    nop
    andi       $v0, $s6, 0xFF
    beqz       $v0, .LPrepareNextPart       # the part is hidden
     addiu     $v0, $zero, -1
    sll        $v1, $s5, 16
    sra        $v1, $v1, 24
    beq        $v1, $v0, .LPrepareAbsolute
     nop

# kawaiType != -1: the first matrix belongs to the model and the others are relative to it.
    SetRotMatrix $s1
    SetTransMatrix $s1
    sll        $v0, $s6, 16
    srl        $v0, $v0, 19                 # boneIndex * sizeof(MATRIX)
    addu       $t4, $s1, $v0
    RotateColumn 0
    ReadIR     $v0, $a1, $s7
    RotateColumn 1
    StoreColumn 0
    ReadIR     $v0, $a1, $s7
    RotateColumn 2
    StoreColumn 1
    ReadIR     $v0, $a1, $s7
    lhu        $t6, 24($t4)                 # the translation of the bone as V0
    lhu        $t5, 20($t4)
    sll        $t6, $t6, 16
    or         $t5, $t5, $t6
    mtc2       $t5, $0
    lwc2       $1, 28($t4)
    nop
    nop
    rtv0tr
    StoreColumn 2
    swc2       $9, 20($s4)
    swc2       $10, 24($s4)
    swc2       $11, 28($s4)
    SetRotMatrix $s4
    SetTransMatrix $s4
    j          .LPrepareDraw
     nop

# kawaiType == -1: the matrix of the bone is complete.
.LPrepareAbsolute:
    andi       $v0, $s6, 0xFF00
    sll        $v0, $v0, 16
    srl        $v0, $v0, 19
    addu       $v0, $s1, $v0
    SetRotMatrix $v0
    SetTransMatrix $v0
.LPrepareDraw:
    jal        KawaiDrawPart
     addu      $a0, $s0, $zero
.LPrepareNextPart:
    srl        $v0, $s5, 24
    addiu      $s3, $s3, 1
    sltu       $v0, $s3, $v0
    bnez       $v0, .LPreparePart
     addiu     $s0, $s0, 32
.LPrepareReturn:
    lw         $ra, 56($sp)
    lw         $s7, 52($sp)
    lw         $s6, 48($sp)
    lw         $s5, 44($sp)
    lw         $s4, 40($sp)
    lw         $s3, 36($sp)
    lw         $s2, 32($sp)
    lw         $s1, 28($sp)
    lw         $s0, 24($sp)
    addiu      $sp, $sp, 60
    jr         $ra
     nop
endlabel KawaiDrawModel

# Frame of the other two routines. The 72 bytes below the saved registers are never used.
.macro SaveRegistersButS7
    sw         $s6, 96($sp)
    sw         $s5, 92($sp)
    sw         $s4, 88($sp)
    sw         $s3, 84($sp)
    sw         $s2, 80($sp)
    sw         $s1, 76($sp)
    sw         $s0, 72($sp)
.endm

.macro RestoreRegistersAndReturn
    lw         $fp, 104($sp)
    lw         $s7, 100($sp)
    lw         $s6, 96($sp)
    lw         $s5, 92($sp)
    lw         $s4, 88($sp)
    lw         $s3, 84($sp)
    lw         $s2, 80($sp)
    lw         $s1, 76($sp)
    lw         $s0, 72($sp)
    addiu      $sp, $sp, 112
    jr         $ra
     nop
.endm

# Draws $s1 polygons of one type with four vertices. Their packets were prepared in advance; this code fills in the
# positions and links the visible ones.
# \size: bytes of a packet, \stride: bytes of a polygon in the model, \xy1-\xy3: offsets of the second to fourth
# position in the packet. $t8 runs along at \xy3 of the packet in $a2.
.macro DrawQuads type, size, stride, xy1, xy2, xy3
    addiu      $t8, $a2, \xy3
.LDraw\type:
    lw         $v1, 0($t0)                  # four vertex numbers
    nop
    andi       $v0, $v1, 0xFF
    sll        $v0, $v0, 3
    addu       $t9, $s0, $v0
    andi       $v0, $v1, 0xFF00
    srl        $v0, $v0, 5
    addu       $t3, $s0, $v0
    srl        $v0, $v1, 13
    andi       $v0, $v0, 0x7F8
    addu       $t2, $s0, $v0
    srl        $v1, $v1, 24
    sll        $v1, $v1, 3
    addu       $t1, $s0, $v1
    lw         $v0, 0($t9)
    lw         $v1, 0($t3)
    lw         $a0, 0($t2)
    mtc2       $v0, $12
    mtc2       $a0, $14
    mtc2       $v1, $13
.ifc \type, F4
    addiu      $t0, $t0, \stride
    addiu      $a3, $a3, 1
.else
    addiu      $a3, $a3, 1
    addiu      $t0, $t0, \stride
.endif
    nclip
    lw         $s4, 0($a2)
    sw         $v0, 8 - \xy3($t8)
    sw         $v1, \xy1 - \xy3($t8)
    sw         $a0, \xy2 - \xy3($t8)
    and        $t6, $s4, $s6
    addiu      $t8, $t8, \size
    mfc2       $v0, $24
    nop
    bgtz       $v0, .LDraw\type\()Visible
     lw        $a1, 0($t1)
    j          .LDraw\type\()Next           # seen from behind: keep only the length in the tag
     sw        $t6, 0($a2)
.LDraw\type\()Visible:
    lw         $v1, 4($t9)
    sw         $a1, -\size($t8)
    lw         $s5, 4($t3)
    lw         $v0, 4($t2)
    lw         $a0, 4($t1)
    addu       $v1, $v1, $s5
    addu       $v1, $v1, $v0
    addu       $v0, $v1, $a0
    bgez       $v0, .LDraw\type\()Depth
     nop
    addiu      $v0, $v0, 15
.LDraw\type\()Depth:
    sra        $v0, $v0, 4                  # OT slot = sum of the four depths / 16
    sll        $v0, $v0, 2
    addu       $t4, $v0, $s2
    lw         $t5, 0($t4)
    nop
    and        $v0, $t5, $s3
    or         $v1, $t6, $v0
    sw         $v1, 0($a2)
    and        $a0, $a2, $s3
    and        $v1, $t5, $s6
    or         $v1, $v1, $a0
    sw         $v1, 0($t4)
.LDraw\type\()Next:
    sltu       $v0, $a3, $s1
    bnez       $v0, .LDraw\type
     addiu     $a2, $a2, \size
.endm

# The same for three vertices. The GTE averages the depths. \old: register for the old value of the OT slot.
.macro DrawTriangles type, size, stride, xy1, xy2, old=$t5
    addiu      $t8, $a2, \xy2
    lw         $t6, 0($t0)
.LDraw\type:
    nop
    andi       $v0, $t6, 0xFF
    sll        $v0, $v0, 3
    addu       $t3, $s0, $v0
    andi       $v0, $t6, 0xFF00
    srl        $v0, $v0, 5
    addu       $t2, $s0, $v0
    srl        $v1, $t6, 13
    andi       $v1, $v1, 0x7F8
    addu       $a1, $s0, $v1
    lw         $v0, 0($t3)
    lw         $v1, 0($t2)
    lw         $a0, 0($a1)
    mtc2       $v0, $12
    mtc2       $a0, $14
    mtc2       $v1, $13
    addiu      $a3, $a3, 1
    addiu      $t0, $t0, \stride
    nclip
    lw         $s4, 0($a2)
    sw         $v0, 8 - \xy2($t8)
    sw         $v1, \xy1 - \xy2($t8)
    sw         $a0, 0($t8)
    addiu      $t8, $t8, \size
    mfc2       $v0, $24
    nop
    bgtz       $v0, .LDraw\type\()Visible
     nop
    and        $v0, $s4, $s6                # seen from behind: keep only the length in the tag
    sw         $v0, 0($a2)
    j          .LDraw\type\()Next
     lw        $t6, 0($t0)
.LDraw\type\()Visible:
    lwc2       $17, 4($t3)
    lwc2       $18, 4($t2)
    lwc2       $19, 4($a1)
.ifc \type, GT3
    nop
    nop
    avsz3
    lw         $t6, 0($t0)
    and        $v1, $s4, $s6
    and        $s5, $a2, $s3
.else
    and        $v1, $s4, $s6
    and        $s5, $a2, $s3
    avsz3
    lw         $t6, 0($t0)
.endif
    mfc2       $v0, $7
    nop
    sll        $v0, $v0, 2
    addu       $t4, $v0, $s2
    lw         \old, 0($t4)
    nop
    and        $v0, \old, $s3
    or         $v1, $v1, $v0
    sw         $v1, 0($a2)
    and        $v0, \old, $s6
    or         $v0, $v0, $s5
    sw         $v0, 0($t4)
.LDraw\type\()Next:
    sltu       $v0, $a3, $s1
    bnez       $v0, .LDraw\type
     addiu     $a2, $a2, \size
.endm

# void KawaiDrawPart(FieldModelPart* part)
# Projects the vertices of the part, then adds its polygons to the ordering table, one type after the other.
# $s7 = part, $s0 = projected vertices, $t0 = data of the model, $a2 = packet, $s2 = ordering table, $a3 = counter,
# $s1 = number of polygons, $fp = four such numbers, $s6 = mask of the packet length, $s3 = mask of the address
glabel KawaiDrawPart
    addiu      $sp, $sp, -112
    sw         $s7, 100($sp)
    addu       $s7, $a0, $zero
    lui        $v1, 0xAAAA
    sw         $fp, 104($sp)
    SaveRegistersButS7
    lbu        $a2, 2($s7)                  # vertexCount
    ori        $v1, $v1, 0xAAAB
    multu      $a2, $v1
    lui        $s0, 0x1F80
    ori        $s0, $s0, 0x8
    addu       $a3, $zero, $zero
    lw         $v0, 24($s7)
    lui        $s2, %hi(g_FieldCurrentRenderData)
    lw         $s2, %lo(g_FieldCurrentRenderData)($s2)
    addiu      $t0, $v0, 4                  # the vertices follow the first word
    mfhi       $v0
    lui        $a1, 0x1F80
    ori        $a1, $a1, 0x8
    srl        $v0, $v0, 1                  # vertexCount / 3
    andi       $s1, $v0, 0xFF
    beqz       $s1, .LProjectRest
     nop
.LProjectThree:
    lwc2       $0, 0($t0)
    lwc2       $1, 4($t0)
    lwc2       $2, 8($t0)
    lwc2       $3, 12($t0)
    lwc2       $4, 16($t0)
    lwc2       $5, 20($t0)
    nop
    nop
    rtpt
    addiu      $t0, $t0, 24
    addiu      $a3, $a3, 1
    swc2       $12, 0($a1)
    swc2       $13, 8($a1)
    swc2       $14, 16($a1)
    swc2       $17, 4($a1)
    swc2       $18, 12($a1)
    swc2       $19, 20($a1)
    sltu       $v0, $a3, $s1
    bnez       $v0, .LProjectThree
     addiu     $a1, $a1, 24
# One or two vertices are left when the number is no multiple of 3.
.LProjectRest:
    sll        $v1, $s1, 1
    addu       $a3, $v1, $s1
    sltu       $v0, $a3, $a2
    beqz       $v0, .LProjectDone
     sll       $v0, $a3, 3                  # not used
.LProjectOne:
    lwc2       $0, 0($t0)
    lwc2       $1, 4($t0)
    nop
    nop
    rtps
    addiu      $t0, $t0, 8
    addiu      $a3, $a3, 1
    swc2       $14, 0($a1)
    swc2       $19, 4($a1)
    sltu       $v0, $a3, $a2
    bnez       $v0, .LProjectOne
     addiu     $a1, $a1, 8

# There are two sets of packets, one for each frame buffer.
.LProjectDone:
    lui        $v0, %hi(g_KawaiBufferIndex)
    lbu        $v0, %lo(g_KawaiBufferIndex)($v0)
    lw         $a2, 28($s7)                 # packets
    beqz       $v0, .LDrawPolygons
     addu      $a3, $zero, $zero
    lhu        $v0, 22($s7)                 # packetBufferSize
    nop
    addu       $a2, $a2, $v0
.LDrawPolygons:
    lw         $fp, 4($s7)                  # numbers of GT4, GT3, FT4 and FT3
    lui        $s6, 0xFF00
    lui        $s3, 0xFF
    ori        $s3, $s3, 0xFFFF
    andi       $s1, $fp, 0xFF
    beqz       $s1, .LDrawGT4Done
     andi      $v0, $fp, 0xFF00
    DrawQuads  GT4, 52, 24, 20, 32, 44
    andi       $v0, $fp, 0xFF00
.LDrawGT4Done:
    srl        $s1, $v0, 8
    beqz       $s1, .LDrawGT3Done
     addu      $a3, $zero, $zero
    DrawTriangles GT3, 40, 20, 20, 32
.LDrawGT3Done:
    srl        $v0, $fp, 16
    andi       $s1, $v0, 0xFF
    beqz       $s1, .LDrawFT4Done
     addu      $a3, $zero, $zero
    DrawQuads  FT4, 40, 12, 16, 24, 32
.LDrawFT4Done:
    srl        $s1, $fp, 24
    beqz       $s1, .LDrawFT3Done
     addu      $a3, $zero, $zero
    DrawTriangles FT3, 32, 12, 16, 24
.LDrawFT3Done:
    lw         $fp, 8($s7)                  # numbers of F3, F4, G3 and G4
    nop
    andi       $s1, $fp, 0xFF
    beqz       $s1, .LDrawF3Done
     addu      $a3, $zero, $zero
    DrawTriangles F3, 20, 8, 12, 16
.LDrawF3Done:
    andi       $v0, $fp, 0xFF00
    srl        $s1, $v0, 8
    beqz       $s1, .LDrawF4Done
     addu      $a3, $zero, $zero
    DrawQuads  F4, 24, 8, 12, 16, 20
.LDrawF4Done:
    srl        $v0, $fp, 16
    andi       $s1, $v0, 0xFF
    beqz       $s1, .LDrawG3Done
     addu      $a3, $zero, $zero
    DrawTriangles G3, 28, 16, 16, 24, $a0
.LDrawG3Done:
    srl        $s1, $fp, 24
    beqz       $s1, .LDrawG4Done
     addu      $a3, $zero, $zero
    DrawQuads  G4, 36, 20, 16, 24, 32
.LDrawG4Done:
    RestoreRegistersAndReturn
endlabel KawaiDrawPart

# void KawaiBuildBoneMatrices(FieldModel* model, MATRIX* matrix, s32 animationId, s32 frame)
# Builds the bone matrices of one animation frame in the scratchpad and copies those of the bones that carry a part
# to model->partMatrices.
#
# The rotation of a bone is Ry * Rx * Rz. With s/c = sine/cosine of the three angles its columns are
#   X: cz * (cy, 0, -sy) + sz * (sx * sy, cx, sx * cy)
#   Y: cz * (sx * sy, cx, sx * cy) - sz * (cy, 0, -sy)
#   Z: (cx * sy, -sx, cx * cy)
# and each of them is then rotated by the parent (rtir12). gpf12/gpf0 multiply by IR0, gpl0 also adds the last result.
#
# $s7 = model, $fp = matrix of the model, $t9 = table of {sine, cosine}, $s6 = frameCount, $s4 = boneCount,
# $t8 = angles of this frame, $s5 = entry of the bone in the animation (8 bytes): flags, angles x/y/z,
# translation x/y/z. A flag 1/2/4 turns an angle, 0x10/0x20/0x40 a translation into the number of an animated track
# with one value per frame.
glabel KawaiBuildBoneMatrices
    addiu      $sp, $sp, -112
    sw         $s7, 100($sp)
    addu       $s7, $a0, $zero
    addu       $t3, $a2, $zero
    addu       $t0, $a3, $zero
    sw         $fp, 104($sp)
    SaveRegistersButS7
    lbu        $v0, 0($s7)                  # the model is hidden
    nop
    beq        $v0, $zero, .LMatricesReturn
     nop
    addu       $t4, $a1, $zero
    SetRotMatrix $t4
    addu       $t4, $a1, $zero
    SetTransMatrix $t4
    lui        $fp, 0x1F80
    lw         $v0, 0($fp)
    lui        $t9, %hi(g_FieldSinCosTable)
    addiu      $t9, $t9, %lo(g_FieldSinCosTable)
    andi       $v0, $v0, 0x2
    beq        $v0, $zero, .LMatricesCopyRoot
     ori       $fp, $fp, 0x20

# Flag 2: position of the model as V0, moved by the caller's matrix.
    lhu        $t6, 12($s7)
    lhu        $t5, 8($s7)
    sll        $t6, $t6, 16
    or         $t5, $t5, $t6
    mtc2       $t5, $0
    lwc2       $1, 16($s7)
    nop
    nop
    rtv0tr

# Sines and cosines of rotationX/Y/Z. $s0 = cx, $t2 = sx, $a3 = cy, $v1 = sy, $s2 = cz, $s1 = sz.
    lw         $t4, 4($s7)
    nop
    sll        $v0, $t4, 16
    srl        $v0, $v0, 24
    swc2       $9, 20($fp)
    swc2       $10, 24($fp)
    swc2       $11, 28($fp)
    sll        $v0, $v0, 2
    sll        $v1, $t4, 8
    srl        $v1, $v1, 24
    addu       $v0, $v0, $t9
    sll        $v1, $v1, 2
    addu       $v1, $v1, $t9
    lw         $t1, 0($v0)
    srl        $v0, $t4, 24
    lw         $a2, 0($v1)
    sll        $v0, $v0, 2
    addu       $v0, $v0, $t9
    lw         $a1, 0($v0)
    srl        $v0, $t1, 16
    addu       $s0, $v0, $zero
    addu       $t2, $t1, $zero
    srl        $a3, $a2, 16
    addu       $v1, $a2, $zero
    sra        $v0, $t1, 16
    subu       $v0, $zero, $v0
    srl        $s2, $a1, 16
    addu       $s1, $a1, $zero

# The models stand upright along Y and the field along Z: Y and Z are swapped against the bones
# below. Column Y = -(cx * sy, -sx, cx * cy)
    mtc2       $v0, $8
    andi       $v1, $v1, 0xFFFF
    mtc2       $v1, $9
    andi       $a3, $a3, 0xFFFF
    mtc2       $a3, $10
    ori        $s4, $zero, 0x1F80
    sll        $s4, $s4, 16
    gpf12
    mfc2       $t5, $25
    nop
    andi       $t5, $t5, 0xFFFF
    mtc2       $t5, $9
    andi       $t6, $t2, 0xFFFF
    mtc2       $t6, $10
    mfc2       $t7, $26
    nop
    andi       $t7, $t7, 0xFFFF
    mtc2       $t7, $11
    ori        $s4, $s4, 0x22
    nop
    rtir12
    ReadIR     $t5, $t6, $t7

# $t1 = sx * sy, $t2 = sx * cy
    mtc2       $t2, $8
    mtc2       $v1, $9
    mtc2       $a3, $10
    sh         $t5, 0($s4)
    sh         $t6, 6($s4)
    gpf12
    sh         $t7, 12($s4)
    mfc2       $t1, $25
    nop
    andi       $t1, $t1, 0xFFFF
    mfc2       $t2, $26
    nop
    andi       $t2, $t2, 0xFFFF

# Column X
    mtc2       $s1, $8
    mtc2       $t1, $9
    mtc2       $s0, $10
    mtc2       $t2, $11
    subu       $a0, $zero, $a2
    andi       $t7, $a0, 0xFFFF
    gpf0
    mtc2       $s2, $8
    mtc2       $a3, $9
    mtc2       $zero, $10
    mtc2       $t7, $11
    nop
    nop
    gpl0
    mfc2       $t5, $25
    mfc2       $t6, $26
    mfc2       $t7, $27
    sra        $t5, $t5, 12
    andi       $t5, $t5, 0xFFFF
    mtc2       $t5, $9
    sra        $t6, $t6, 12
    andi       $t6, $t6, 0xFFFF
    mtc2       $t6, $10
    sra        $t7, $t7, 12
    andi       $t7, $t7, 0xFFFF
    mtc2       $t7, $11
    nop
    nop
    rtir12
    ReadIR     $t5, $t6, $t7

# Column Z = cz * (sx * sy, cx, sx * cy) - sz * (cy, 0, -sy)
    mtc2       $s2, $8
    mtc2       $t1, $9
    mtc2       $s0, $10
    mtc2       $t2, $11
    sh         $t5, 0($fp)
    sh         $t6, 6($fp)
    gpf0
    sh         $t7, 12($fp)
    sll        $v0, $a1, 16
    sra        $v0, $v0, 16
    subu       $v0, $zero, $v0
    mtc2       $v0, $8
    mtc2       $a3, $9
    mtc2       $zero, $10
    andi       $t7, $a0, 0xFFFF
    mtc2       $t7, $11
    nop
    nop
    gpl0
    mfc2       $t5, $25
    mfc2       $t6, $26
    mfc2       $t7, $27
    sra        $t5, $t5, 12
    andi       $t5, $t5, 0xFFFF
    mtc2       $t5, $9
    sra        $t6, $t6, 12
    andi       $t6, $t6, 0xFFFF
    mtc2       $t6, $10
    sra        $t7, $t7, 12
    andi       $t7, $t7, 0xFFFF
    mtc2       $t7, $11
    nop
    nop
    rtir12
    ReadIR     $t5, $t6, $t7
    sh         $t5, 4($fp)
    sh         $t6, 10($fp)
    sh         $t7, 16($fp)
    j          .LMatricesFindAnimation
     nop

# The caller's matrix is already complete.
.LMatricesCopyRoot:
    lw         $v0, 0($a1)
    lw         $a0, 4($a1)
    sw         $v0, 0($fp)
    sw         $a0, 4($fp)
    lw         $v0, 8($a1)
    lw         $a0, 12($a1)
    sw         $v0, 8($fp)
    sw         $a0, 12($fp)
    lw         $v0, 16($a1)
    lw         $a0, 20($a1)
    sw         $v0, 16($fp)
    sw         $a0, 20($fp)
    lw         $v0, 24($a1)
    lw         $a0, 28($a1)
    sw         $v0, 24($fp)
    sw         $a0, 28($fp)

# Entry of the animation: 16 bytes at modelData + animationOffset.
.LMatricesFindAnimation:
    lhu        $a0, 26($s7)
    lw         $v0, 28($s7)
    addu       $s3, $zero, $zero
    addu       $a0, $a0, $v0
    sll        $v0, $t3, 4
    addu       $a0, $a0, $v0
    lw         $a1, 12($a0)                 # data
    lhu        $v0, 6($a0)                  # translationOffset
    sll        $v1, $t0, 1
    addu       $v0, $v0, $a1
    addu       $v0, $v0, $v1
    sw         $v0, -20($fp)                # address of the animated translations
    lw         $v1, 8($a0)                  # staticTranslationsOffset, rotationOffset
    nop
    srl        $v0, $v1, 16
    andi       $v1, $v1, 0xFFFF
    addu       $v1, $v1, $a1
    addu       $v0, $v0, $a1
    addu       $t8, $v0, $t0
    sw         $v1, -16($fp)                # address of the fixed translations
    lbu        $s4, 2($s7)
    lhu        $s6, 0($a0)
    beq        $s4, $zero, .LMatricesReturn
     addiu     $a2, $a1, 4
    addu       $s5, $a2, $zero

# $t0 = matrix of the bone, $t2 = matrix of its parent (-1: the model), $t3 = copy for the part or NULL.
.LMatricesBone:
    sll        $v0, $s3, 2
    lw         $v1, 28($s7)
    sll        $t1, $s3, 5
    addu       $a2, $v0, $v1
    addiu      $v1, $t1, 32
    lw         $t4, 0($a2)
    addu       $t0, $fp, $v1
    sll        $v0, $t4, 8
    sra        $v0, $v0, 24
    sra        $v1, $t4, 24
    sll        $v0, $v0, 5
    addiu      $v0, $v0, 32
    beq        $v1, $zero, .LMatricesNoPart
     addu      $t2, $fp, $v0
    lw         $v0, 32($s7)
    j          .LMatricesLoadParent
     addu      $t3, $t1, $v0
.LMatricesNoPart:
    addu       $t3, $zero, $zero
.LMatricesLoadParent:
    sll        $v0, $t4, 16
    sra        $v0, $v0, 16
    sw         $v0, 28($t0)                 # length of the bone, along Z
    SetRotMatrix $t2
    SetTransMatrix $t2

# Three angles. The GTE multiplies the track numbers by the number of frames.
    lw         $a0, 0($s5)
    nop
    sll        $a2, $a0, 16
    srl        $a2, $a2, 24
    sll        $v1, $a0, 8
    srl        $v1, $v1, 24
    srl        $t2, $a0, 24
    andi       $v0, $v1, 0xFF
    mtc2       $s6, $8
    mtc2       $a2, $9
    mtc2       $v0, $10
    mtc2       $t2, $11
    nop
    nop
    gpf0
    andi       $v0, $a0, 0x1
    beq        $v0, $zero, .LMatricesAngleY
     andi      $v0, $a0, 0x2
    mfc2       $v0, $25
    nop
    addu       $v0, $t8, $v0
    lbu        $a2, 0($v0)
    andi       $v0, $a0, 0x2
.LMatricesAngleY:
    beq        $v0, $zero, .LMatricesAngleZ
     andi      $v0, $a0, 0x4
    mfc2       $v0, $26
    nop
    addu       $v0, $t8, $v0
    lbu        $v1, 0($v0)
    andi       $v0, $a0, 0x4
.LMatricesAngleZ:
    beq        $v0, $zero, .LMatricesAngles
     sll       $v0, $a2, 2
    mfc2       $v0, $27
    nop
    addu       $v0, $t8, $v0
    lbu        $t2, 0($v0)
    sll        $v0, $a2, 2

# $s0 = cx, $t2 = sx, $a3 = cy, $v1 = sy, $s2 = cz, $s1 = sz. The copy for the part ($t3) is written in
# between, one value at a time.
.LMatricesAngles:
    addu       $v0, $v0, $t9
    lw         $t1, 0($v0)
    sll        $v0, $v1, 2
    addu       $v0, $v0, $t9
    lw         $a2, 0($v0)
    sll        $v0, $t2, 2
    addu       $v0, $v0, $t9
    lw         $a1, 0($v0)
    srl        $s0, $t1, 16
    addu       $t2, $t1, $zero
    srl        $a3, $a2, 16
    addu       $v1, $a2, $zero
    srl        $s2, $a1, 16

# Column Z
    mtc2       $s0, $8
    andi       $t5, $v1, 0xFFFF
    mtc2       $t5, $9
    mtc2       $a3, $10
    addu       $s1, $a1, $zero
    subu       $v0, $zero, $t1
    gpf12
    mfc2       $t5, $25
    nop
    andi       $t5, $t5, 0xFFFF
    mtc2       $t5, $9
    andi       $t6, $v0, 0xFFFF
    mtc2       $t6, $10
    mfc2       $t7, $26
    nop
    andi       $t7, $t7, 0xFFFF
    mtc2       $t7, $11
    nop
    nop
    rtir12
    sw         $zero, 20($t0)
    sw         $zero, 24($t0)
    ReadIR     $t5, $t6, $t7
    mtc2       $t2, $8
    andi       $t4, $v1, 0xFFFF
    mtc2       $t4, $9
    mtc2       $a3, $10
    sh         $t5, 4($t0)
    sh         $t6, 10($t0)
    gpf12
    beq        $t3, $zero, .LMatricesCopiedZ0
     sh        $t7, 16($t0)
    sh         $t5, 4($t3)
.LMatricesCopiedZ0:

# $t1 = sx * sy, $t2 = sx * cy. Column X
    mfc2       $t1, $25
    nop
    andi       $t1, $t1, 0xFFFF
    mfc2       $t2, $26
    nop
    andi       $t2, $t2, 0xFFFF
    mtc2       $s1, $8
    mtc2       $t1, $9
    mtc2       $s0, $10
    mtc2       $t2, $11
    nop
    nop
    gpf0
    beq        $t3, $zero, .LMatricesCopiedZ1
     nop
    nop
    sh         $t6, 10($t3)
.LMatricesCopiedZ1:
    mtc2       $s2, $8
    mtc2       $a3, $9
    mtc2       $zero, $10
    subu       $v0, $zero, $a2
    andi       $v0, $v0, 0xFFFF
    mtc2       $v0, $11
    nop
    nop
    gpl0
    beq        $t3, $zero, .LMatricesCopiedZ2
     nop
    nop
    sh         $t7, 16($t3)
.LMatricesCopiedZ2:
    mfc2       $t5, $25
    nop
    sra        $t5, $t5, 12
    andi       $t5, $t5, 0xFFFF
    mtc2       $t5, $9
    mfc2       $t6, $26
    nop
    sra        $t6, $t6, 12
    andi       $t6, $t6, 0xFFFF
    mtc2       $t6, $10
    mfc2       $t7, $27
    nop
    sra        $t7, $t7, 12
    andi       $t7, $t7, 0xFFFF
    mtc2       $t7, $11
    nop
    nop
    rtir12
    ReadIR     $t5, $t6, $t7

# Column Y
    mtc2       $s2, $8
    mtc2       $t1, $9
    mtc2       $s0, $10
    mtc2       $t2, $11
    sh         $t5, 0($t0)
    sh         $t6, 6($t0)
    gpf0
    sh         $t7, 12($t0)
    beq        $t3, $zero, .LMatricesCopiedX0
     nop
    nop
    sh         $t5, 0($t3)
.LMatricesCopiedX0:
    mtc2       $s1, $8
    sll        $a3, $a3, 16
    sra        $a3, $a3, 16
    sub        $v0, $zero, $a3
    andi       $v0, $v0, 0xFFFF
    mtc2       $v0, $9
    mtc2       $zero, $10
    andi       $t4, $v1, 0xFFFF
    mtc2       $t4, $11
    nop
    nop
    gpl0
    beq        $t3, $zero, .LMatricesCopiedX1
     addiu     $v1, $t0, 2
    sh         $t6, 6($t3)
.LMatricesCopiedX1:
    mfc2       $t5, $25
    nop
    sra        $t5, $t5, 12
    andi       $t5, $t5, 0xFFFF
    mtc2       $t5, $9
    mfc2       $t6, $26
    nop
    sra        $t6, $t6, 12
    andi       $t6, $t6, 0xFFFF
    mtc2       $t6, $10
    mfc2       $t4, $27
    nop
    sra        $t4, $t4, 12
    andi       $t4, $t4, 0xFFFF
    mtc2       $t4, $11
    nop
    nop
    rtir12
    beq        $t3, $zero, .LMatricesCopiedX2
     nop
    nop
    sh         $t7, 12($t3)
.LMatricesCopiedX2:
    ReadIR     $t5, $t6, $t7

# Flag 1: the position of the bone in its parent comes from the animation. $v1 is the length of the bone, $a2 has
# the numbers of x, y and z. 0xFF is no translation.
    lw         $v0, -32($fp)
    nop
    andi       $v0, $v0, 0x1
    beq        $v0, $zero, .LMatricesTranslate
     andi      $v0, $a0, 0x40
    mtc2       $s6, $8
    lw         $a2, 4($s5)
    lui        $t4, 0xFF
    beq        $v0, $zero, .LMatricesFixedZ
     and       $v1, $a2, $t4
    srl        $v0, $v1, 16
    mtc2       $v0, $9
    lw         $v1, 28($t0)
    nop
    gpf0
    lw         $t4, -20($fp)
    mfc2       $v0, $25
    j          .LMatricesAddZ
     sll       $v0, $v0, 1
.LMatricesFixedZ:
    beq        $v1, $t4, .LMatricesTranslationX
     srl       $v0, $v1, 15
    lw         $t4, -16($fp)
    lw         $v1, 28($t0)
.LMatricesAddZ:
    addu       $v0, $v0, $t4
    lh         $v0, 0($v0)
    nop
    addu       $v0, $v0, $v1
    sw         $v0, 28($t0)
.LMatricesTranslationX:
    andi       $v0, $a0, 0x10
    beq        $v0, $zero, .LMatricesFixedX
     andi      $v1, $a2, 0xFF
    mtc2       $v1, $9
    lw         $t4, -20($fp)
    nop
    gpf0
    mfc2       $v0, $25
    j          .LMatricesSetX
     sll       $v0, $v0, 1
.LMatricesFixedX:
    ori        $v0, $zero, 0xFF
    beq        $v1, $v0, .LMatricesTranslationY
     sll       $v0, $v1, 1
    lw         $t4, -16($fp)
.LMatricesSetX:
    nop
    addu       $v0, $v0, $t4
    lh         $v0, 0($v0)
    nop
    sw         $v0, 20($t0)
.LMatricesTranslationY:
    andi       $v0, $a0, 0x20
    beq        $v0, $zero, .LMatricesFixedY
     andi      $v1, $a2, 0xFF00
    srl        $v0, $v1, 8
    mtc2       $v0, $9
    lw         $t4, -20($fp)
    nop
    gpf0
    mfc2       $v0, $25
    j          .LMatricesSetY
     sll       $v0, $v0, 1
.LMatricesFixedY:
    ori        $v0, $zero, 0xFF00
    beq        $v1, $v0, .LMatricesTranslate
     srl       $v0, $v1, 7
    lw         $t4, -16($fp)
.LMatricesSetY:
    nop
    addu       $v0, $v0, $t4
    lh         $v0, 0($v0)
    nop
    sw         $v0, 24($t0)

# Position of the bone in the parent as V0.
.LMatricesTranslate:
    lhu        $t4, 24($t0)
    lhu        $v1, 20($t0)
    sll        $t4, $t4, 16
    or         $v1, $v1, $t4
    mtc2       $v1, $0
    lwc2       $1, 28($t0)
    sh         $t5, 2($t0)
    sh         $t6, 8($t0)
    rtv0tr
    sh         $t7, 14($t0)
    beq        $t3, $zero, .LMatricesCopiedRotation
     nop
    nop
    sh         $t5, 2($t3)
    sh         $t6, 8($t3)
    sh         $t7, 14($t3)
.LMatricesCopiedRotation:
    swc2       $9, 20($t0)
    swc2       $10, 24($t0)
    swc2       $11, 28($t0)
    beq        $t3, $zero, .LMatricesNextBone
     addiu     $s3, $s3, 1
    swc2       $9, 20($t3)
    swc2       $10, 24($t3)
    swc2       $11, 28($t3)
.LMatricesNextBone:
    slt        $v0, $s3, $s4
    bne        $v0, $zero, .LMatricesBone
     addiu     $s5, $s5, 8
.LMatricesReturn:
    RestoreRegistersAndReturn
endlabel KawaiBuildBoneMatrices
