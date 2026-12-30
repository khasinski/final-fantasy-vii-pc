# Drawing of the terrain and the height of its triangles
# hasm: signs of handwritten or hand-edited assembly (docs/hasm.md):
#   WorldTransformVertices  zero loaded with ori (2), only $t registers, with $v0 and $v1 free
#   WorldProjectVertices    only $t registers, with $v0 and $v1 free
#   WorldDrawTriangles      jump written as bgez $zero, zero loaded with ori, only $t registers, with $v0 and $v1 free
#   WorldTriangleContains   jump written as bgez $zero
.include "macro.inc"

# The palettes of the textures. The code takes their address with lui and ori, which no relocation can express
.ifdef RETAIL_USA
.set PALETTES, 0x800BD148
.else
.ifdef RETAIL_JP
.set PALETTES, 0x800BCF88
.else
.ifdef RETAIL_JP_INT
.set PALETTES, 0x800BD118
.else
.set PALETTES, 0x800BD10C # the European releases
.endif
.endif
.endif

.set noat
.set noreorder

.section .text, "ax"

# Turns the vertices of a chunk and lowers the distant ones for the curved horizon
glabel WorldTransformVertices
    lui        $t7, 0x1F80
    lui        $t0, 0x1F80
    ori        $t7, $t7, 0x3D0
    mtc2       $zero, $9
    mtc2       $zero, $11
    ori        $t4, $zero, 0x0
.LWorldTransformVertices_1:
    lw         $t1, 0x0($a0)
    lw         $t2, 0x4($a0)
    mtc2       $t1, $0
    mtc2       $t2, $1
    sw         $t1, 0x0($t0)
    sw         $t2, 0x4($t0)
    rtps
    addiu      $a0, $a0, 0x8
    subu       $t4, $t4, $a1
    addiu      $t0, $t0, 0x8
    blez       $t4, .LWorldTransformVertices_3
     subu       $t3, $t0, $t7
    sll        $t6, $t6, 16
    srl        $t4, $t4, 6
    sra        $t6, $t6, 16
    nop
    addiu      $t6, $t6, -0xA0
    ori        $t1, $zero, 0x0
    bgez       $t6, .LWorldTransformVertices_2
     nop
    subu       $t6, $t1, $t6
    nop
.LWorldTransformVertices_2:
    srl        $t6, $t6, 5
    nop
    addu       $t4, $t4, $t6
    nop
    multu      $t4, $t4
    lh         $t5, -0xE($t0)
    mflo       $t4
    nop
    subu       $t5, $t5, $t4
    nop
    sh         $t5, -0xE($t0)
.LWorldTransformVertices_3:
    mfc2       $t4, $19
    mfc2       $t6, $14
    bltz       $t3, .LWorldTransformVertices_1
     sra        $t4, $t4, 2
    jr         $ra
     nop
endlabel WorldTransformVertices

# Projects the vertices in the scratchpad and marks the ones on the screen
glabel WorldProjectVertices
    lui        $t0, 0x1F80
    ori        $t1, $zero, 0x2A
.LWorldProjectVertices_1:
    lwc2       $0, 0x0($t0)
    lwc2       $1, 0x4($t0)
    lwc2       $2, 0x8($t0)
    lwc2       $3, 0xC($t0)
    lwc2       $4, 0x10($t0)
    lwc2       $5, 0x14($t0)
    addiu      $t1, $t1, -0x1
    andi       $t2, $t0, 0xFFFF
    rtpt
    beqz       $t2, .LWorldProjectVertices_2
     nop
    lw         $t2, -0x18($t0)
    lw         $t4, -0x10($t0)
    lw         $t5, -0x8($t0)
    addu       $t3, $t2, $zero
    andi       $t2, $t2, 0xFFFF
    srl        $t3, $t3, 16
    sltiu      $t2, $t2, 0x140
    sltiu      $t3, $t3, 0xF0
    sb         $t2, -0x12($t0)
    sb         $t3, -0x11($t0)
    addu       $t3, $t4, $zero
    andi       $t4, $t4, 0xFFFF
    srl        $t3, $t3, 16
    sltiu      $t4, $t4, 0x140
    sltiu      $t3, $t3, 0xF0
    sb         $t4, -0xA($t0)
    sb         $t3, -0x9($t0)
    addu       $t3, $t5, $zero
    andi       $t5, $t5, 0xFFFF
    srl        $t3, $t3, 16
    sltiu      $t5, $t5, 0x140
    sltiu      $t3, $t3, 0xF0
    sb         $t5, -0x2($t0)
    sb         $t3, -0x1($t0)
.LWorldProjectVertices_2:
    swc2       $12, 0x0($t0)
    swc2       $17, 0x4($t0)
    swc2       $13, 0x8($t0)
    swc2       $18, 0xC($t0)
    swc2       $14, 0x10($t0)
    swc2       $19, 0x14($t0)
    bgtz       $t1, .LWorldProjectVertices_1
     addiu      $t0, $t0, 0x18
    jr         $ra
     nop
endlabel WorldProjectVertices

# Adds the visible triangles of a chunk to the ordering table
glabel WorldDrawTriangles
    addiu      $a1, $a1, -0xC
    lw         $t1, 0x0($a0)
.LWorldDrawTriangles_1:
    nop
    sll        $t1, $t1, 3
    lui        $t0, 0x1F80
    addu       $t4, $t1, $zero
    srl        $t1, $t1, 8
    andi       $t4, $t4, 0x3F8
    addu       $t5, $t1, $zero
    addu       $t7, $t0, $t4
    srl        $t1, $t1, 8
    lwc2       $12, 0x0($t7)
    andi       $t5, $t5, 0x3F8
    addu       $t6, $t1, $zero
    lw         $t1, 0x4($t7)
    addu       $t7, $t0, $t5
    andi       $t6, $t6, 0x3F8
    lwc2       $13, 0x0($t7)
    addu       $t8, $t0, $t6
    lw         $t2, 0x4($t7)
    lwc2       $14, 0x0($t8)
    lw         $t3, 0x4($t8)
    or         $t7, $t1, $t2
    andi       $t1, $t1, 0xFFFF
    or         $t7, $t7, $t3
    nclip
    srl        $t7, $t7, 16
    andi       $t2, $t2, 0xFFFF
    andi       $t0, $t7, 0xFF
    andi       $t8, $t7, 0xFF00
    beqz       $t0, .LWorldDrawTriangles_7
     andi       $t3, $t3, 0xFFFF
    beqz       $t8, .LWorldDrawTriangles_7
     subu       $t0, $t1, $t2
    mfc2       $t7, $24
    lui        $t8, %hi(g_WorldTrackLastTriangle)
    lw         $t8, %lo(g_WorldTrackLastTriangle)($t8)
    nop
    beqz       $t8, .LWorldDrawTriangles_2
     subu       $t8, $t8, $a0
    nop
    bnez       $t8, .LWorldDrawTriangles_2
     nop
    lui        $at, %hi(g_WorldTrackLastTriangle)
    sw         $zero, %lo(g_WorldTrackLastTriangle)($at)
.LWorldDrawTriangles_2:
    subu       $t8, $t1, $t3
    bltz       $t7, .LWorldDrawTriangles_7
     addu       $t4, $a2, $t4
    bltz       $t0, .LWorldDrawTriangles_3
     addu       $t5, $a2, $t5
    bltz       $t8, .LWorldDrawTriangles_4
     addu       $t6, $a2, $t6
    bgez       $zero, .LWorldDrawTriangles_4
     addu       $t3, $t1, $zero
.LWorldDrawTriangles_3:
    subu       $t8, $t2, $t3
    addu       $t6, $a2, $t6
    bltz       $t8, .LWorldDrawTriangles_4
     nop
    addu       $t3, $t2, $zero
.LWorldDrawTriangles_4:
    lwc2       $6, 0x4($a3)
    lwc2       $0, 0x0($t4)
    lwc2       $1, 0x4($t4)
    lwc2       $2, 0x0($t5)
    lwc2       $3, 0x4($t5)
    lui        $t0, %hi(g_WorldCenterDistance)
    lw         $t0, %lo(g_WorldCenterDistance)($t0)
    lwc2       $4, 0x0($t6)
    subu       $t0, $t3, $t0
    lwc2       $5, 0x4($t6)
    bgtz       $t0, .LWorldDrawTriangles_5
     ori        $t0, $zero, 0xA0
    mfc2       $t1, $12
    mfc2       $t6, $13
    mfc2       $t8, $14
    sll        $t1, $t1, 16
    sll        $t6, $t6, 16
    sll        $t8, $t8, 16
    sra        $t1, $t1, 16
    sra        $t6, $t6, 16
    sra        $t8, $t8, 16
    slt        $t4, $t1, $t0
    slt        $t5, $t0, $t1
    slt        $t2, $t6, $t0
    slt        $t7, $t0, $t6
    or         $t4, $t4, $t2
    or         $t5, $t5, $t7
    slt        $t2, $t8, $t0
    slt        $t7, $t0, $t8
    or         $t4, $t4, $t2
    or         $t5, $t5, $t7
    mfc2       $t1, $12
    and        $t4, $t4, $t5
    mfc2       $t6, $13
    beqz       $t4, .LWorldDrawTriangles_5
     ori        $t0, $zero, 0xA0
    mfc2       $t8, $14
    sra        $t1, $t1, 16
    sra        $t6, $t6, 16
    sra        $t8, $t8, 16
    slt        $t4, $t1, $t0
    slt        $t5, $t0, $t1
    slt        $t2, $t6, $t0
    slt        $t7, $t0, $t6
    or         $t4, $t4, $t2
    or         $t5, $t5, $t7
    slt        $t2, $t8, $t0
    slt        $t7, $t0, $t8
    or         $t4, $t4, $t2
    or         $t5, $t5, $t7
    nop
    and        $t4, $t4, $t5
    ori        $t0, $zero, 0x1
    beqz       $t4, .LWorldDrawTriangles_5
     nop
    lui        $at, %hi(g_WorldTiltInput)
    sw         $t0, %lo(g_WorldTiltInput)($at)
.LWorldDrawTriangles_5:
    swc2       $12, 0x8($a3)
    swc2       $13, 0x14($a3)
    swc2       $14, 0x20($a3)
    nct
    lui        $t0, %hi(g_WorldPaletteDistance)
    lw         $t0, %lo(g_WorldPaletteDistance)($t0)
    ori        $t6, $zero, 0x0
    beqz       $t0, .LWorldDrawTriangles_6
     addu       $t1, $t3, $zero
    nop
    subu       $t1, $t1, $t0
    nop
    blez       $t1, .LWorldDrawTriangles_6
     srl        $t1, $t1, 3
    nop
    andi       $t1, $t1, 0xFFC0
    nop
    addu       $t6, $t1, $zero
    addiu      $t1, $t1, -0x3C0
    nop
    blez       $t1, .LWorldDrawTriangles_6
     nop
    ori        $t6, $zero, 0x3C0
.LWorldDrawTriangles_6:
    lw         $t1, 0x8($a0)
    lw         $t0, 0x4($a0)
    lui        $t4, PALETTES >> 16
    srl        $t2, $t1, 14
    ori        $t4, $t4, PALETTES & 0xFFFF
    andi       $t2, $t2, 0x7FC
    addu       $t7, $t0, $zero
    addu       $t2, $t2, $t4
    andi       $t7, $t7, 0xFFFF
    lw         $t2, 0x0($t2)
    srl        $t0, $t0, 16
    addu       $t4, $t2, $zero
    srl        $t2, $t2, 16
    addu       $t4, $t4, $t6
    sll        $t2, $t2, 16
    sll        $t4, $t4, 16
    or         $t2, $t2, $t0
    sw         $t1, 0x24($a3)
    or         $t7, $t7, $t4
    sw         $t2, 0x18($a3)
    sw         $t7, 0xC($a3)
    srl        $t7, $t3, 2
    ori        $t4, $zero, 0xFFFC
    lui        $t2, %hi(g_WorldOt)
    lw         $t2, %lo(g_WorldOt)($t2)
    and        $t3, $t7, $t4
    lui        $t5, 0xFF00
    addu       $t3, $t3, $t2
    lw         $t2, 0x0($a3)
    lw         $t1, 0x0($t3)
    nor        $t6, $t5, $t5
    and        $t2, $t2, $t5
    and        $t7, $a3, $t6
    or         $t1, $t1, $t2
    sw         $t7, 0x0($t3)
    sw         $t1, 0x0($a3)
    swc2       $20, 0x4($a3)
    swc2       $21, 0x10($a3)
    swc2       $22, 0x1C($a3)
    addiu      $a3, $a3, 0x28
.LWorldDrawTriangles_7:
    subu       $t2, $a0, $a1
    lw         $t1, 0xC($a0)
    bltz       $t2, .LWorldDrawTriangles_1
     addiu      $a0, $a0, 0xC
    jr         $ra
     nop
endlabel WorldDrawTriangles

# Tells whether a point is inside of a triangle, and the height there
glabel WorldTriangleContains
    lw         $t2, 0x0($a0)
    lui        $t7, 0x1F80
    sll        $t2, $t2, 3
    ori        $t6, $zero, 0x3F8
    addu       $t0, $t2, $zero
    srl        $t2, $t2, 8
    and        $t0, $t0, $t6
    addu       $t1, $t2, $zero
    addu       $t0, $t0, $t7
    srl        $t2, $t2, 8
    and        $t1, $t1, $t6
    and        $t2, $t2, $t6
    addu       $t1, $t1, $t7
    addu       $t2, $t2, $t7
    ctc2       $zero, $2
    mtc2       $zero, $10
    lh         $t3, 0x0($t1)
    lh         $t4, 0x0($t0)
    lh         $t5, 0x4($t1)
    lh         $t6, 0x4($t0)
    subu       $t3, $t3, $t4
    subu       $t5, $t5, $t6
    ctc2       $t3, $0
    ctc2       $t5, $4
    lh         $t3, 0x4($a1)
    lh         $t4, 0x4($t0)
    lh         $t5, 0x0($a1)
    lh         $t6, 0x0($t0)
    subu       $t3, $t3, $t4
    subu       $t5, $t5, $t6
    mtc2       $t3, $11
    mtc2       $t5, $9
    lh         $t3, 0x0($t2)
    lh         $t4, 0x0($t1)
    op0
    lh         $t5, 0x4($t2)
    mfc2       $t7, $26
    lh         $t6, 0x4($t1)
    bgtz       $t7, .LWorldTriangleContains_3
     subu       $t3, $t3, $t4
    subu       $t5, $t5, $t6
    ctc2       $t3, $0
    ctc2       $t5, $4
    lh         $t3, 0x4($a1)
    lh         $t4, 0x4($t1)
    lh         $t5, 0x0($a1)
    lh         $t6, 0x0($t1)
    subu       $t3, $t3, $t4
    subu       $t5, $t5, $t6
    mtc2       $t3, $11
    mtc2       $t5, $9
    lh         $t3, 0x0($t0)
    lh         $t4, 0x0($t2)
    op0
    lh         $t5, 0x4($t0)
    mfc2       $t7, $26
    lh         $t6, 0x4($t2)
    bgtz       $t7, .LWorldTriangleContains_3
     subu       $t3, $t3, $t4
    subu       $t5, $t5, $t6
    ctc2       $t3, $0
    ctc2       $t5, $4
    lh         $t3, 0x4($a1)
    lh         $t4, 0x4($t2)
    lh         $t5, 0x0($a1)
    lh         $t6, 0x0($t2)
    subu       $t3, $t3, $t4
    subu       $t5, $t5, $t6
    mtc2       $t3, $11
    mtc2       $t5, $9
    nop
    nop
    op0
    mfc2       $t3, $26
    nop
    bgtz       $t3, .LWorldTriangleContains_3
     nop
    lh         $t3, 0x0($t1)
    lh         $t4, 0x0($t0)
    lh         $t5, 0x2($t1)
    lh         $t6, 0x2($t0)
    subu       $t3, $t3, $t4
    subu       $t5, $t5, $t6
    ctc2       $t3, $0
    ctc2       $t5, $2
    lh         $t3, 0x0($t2)
    lh         $t5, 0x2($t2)
    subu       $t3, $t3, $t4
    subu       $t5, $t5, $t6
    mtc2       $t3, $9
    mtc2       $t5, $10
    lh         $t3, 0x4($t1)
    lh         $t4, 0x4($t0)
    lh         $t5, 0x4($t2)
    subu       $t3, $t3, $t4
    subu       $t5, $t5, $t4
    ctc2       $t3, $4
    mtc2       $t5, $11
    nop
    nop
    op0
    nop
    mfc2       $t3, $26
    nop
    sra        $t3, $t3, 8
    beqz       $t3, .LWorldTriangleContains_1
     nop
    lh         $t4, 0x2($t0)
    nop
    mult       $t3, $t4
    mfc2       $t4, $25
    nop
    sra        $t4, $t4, 8
    lh         $t5, 0x0($t0)
    mflo       $t7
    lh         $t6, 0x0($a1)
    nop
    subu       $t5, $t5, $t6
    mult       $t4, $t5
    nop
    mfc2       $t4, $27
    nop
    sra        $t4, $t4, 8
    lh         $t5, 0x4($t0)
    mflo       $t2
    lh         $t6, 0x4($a1)
    nop
    subu       $t5, $t5, $t6
    nop
    mult       $t4, $t5
    addu       $t7, $t7, $t2
    mflo       $t2
    nop
    addu       $t7, $t7, $t2
    nop
    div        $zero, $t7, $t3
    bgez       $zero, .LWorldTriangleContains_2
     nop
.LWorldTriangleContains_1:
    lh         $t3, 0x2($t0)
    lh         $t4, 0x2($t1)
    lh         $t5, 0x2($t2)
    addu       $t3, $t3, $t4
    addu       $t3, $t3, $t5
    ori        $t4, $zero, 0x3
    div        $zero, $t3, $t4
.LWorldTriangleContains_2:
    mflo       $t7
    sw         $t7, 0x0($a2)
    ori        $v0, $zero, 0x1
    jr         $ra
     nop
.LWorldTriangleContains_3:
    addu       $v0, $zero, $zero
    jr         $ra
     nop
endlabel WorldTriangleContains
