# Drawing of the effect models, at its place on the retail discs. The code is the same as in the demos.
# hasm: signs of handwritten or hand-edited assembly (docs/hasm.md):
#   BattleModelAddPrimsMoved      trapping add/addi/sub (30), register saved below $sp (9), constant built in $at (2)
#   BattleMovedIsTriangleVisible  return through $at (4)
#   BattleMovedIsQuadVisible      return through $at (4)
.include "macro.inc"

# The module takes the addresses of two labels with lui and ori, which no relocation can express
.ifdef RETAIL_JP
.set MODULE_START, 0x800D8118
.else
.set MODULE_START, 0x800D7D3C
.endif

.set noat
.set noreorder

.section .text, "ax"

glabel BattleModelAddPrimsMoved
    sw         $s0, -0x4($sp)
    sw         $s1, -0x8($sp)
    sw         $s2, -0xC($sp)
    sw         $s3, -0x10($sp)
    sw         $s4, -0x14($sp)
    sw         $s5, -0x18($sp)
    sw         $s6, -0x1C($sp)
    sw         $s7, -0x20($sp)
    sw         $ra, -0x24($sp)
    lw         $s0, 0x4($a0)
    lhu        $s1, 0x8($a0)
    lhu        $s2, 0xA($a0)
    lhu        $s3, 0xC($a0)
    lhu        $s4, 0xE($a0)
    lw         $s7, 0x10($a0)
    lw         $a0, 0x0($a0)
    andi       $v0, $s0, 0x80
    bnez       $v0, .LBattleModelAddPrimsMoved_1
     nop
    addu       $v0, $s2, $zero
    sll        $v0, $v0, 8
    or         $s2, $s2, $v0
    sll        $v0, $v0, 8
    or         $s2, $s2, $v0
.LBattleModelAddPrimsMoved_1:
    sll        $s4, $s4, 16
    addiu      $v0, $zero, 0xE
    sub        $a2, $v0, $a2
    lw         $v0, 0x0($a0)
    addiu      $s5, $a0, 0x4
    addu       $a0, $s5, $v0
    andi       $v0, $s0, 0x8
    sll        $v0, $v0, 22
    or         $s2, $s2, $v0
    addu       $s6, $zero, $zero
    lui        $at, (MODULE_START + 0x2f8) >> 16 # address of .LBattleModelAddPrimsMoved_11
    ori        $at, $at, (MODULE_START + 0x2f8) & 0xFFFF
    andi       $v0, $s0, 0x40
    bnez       $v0, .LBattleModelAddPrimsMoved_2
     nop
    lh         $v0, 0x2($a0)
    nop
    andi       $v0, $v0, 0x19F
    add        $s3, $v0, $s3
.LBattleModelAddPrimsMoved_2:
    lh         $t8, 0x0($a0)
    addiu      $a0, $a0, 0x4
    beqz       $t8, .LBattleModelAddPrimsMoved_12
     addiu     $t8, $t8, -0x1
    lh         $t4, 0x0($a0)
    lh         $t5, 0x2($a0)
    lh         $t6, 0x4($a0)
    addu       $t4, $s5, $t4
    addu       $t5, $s5, $t5
    addu       $t6, $s5, $t6
.LBattleModelAddPrimsMoved_3:
    lw         $t0, 0x0($s7)
    lw         $t1, 0x4($s7)
    addiu      $s7, $s7, 0x8
    lw         $v0, 0x0($t4)
    lw         $v1, 0x4($t4)
    add        $v0, $v0, $t0
    add        $v1, $v1, $t1
    mtc2       $v0, $0
    mtc2       $v1, $1
    lw         $v0, 0x0($t5)
    lw         $v1, 0x4($t5)
    add        $v0, $v0, $t0
    add        $v1, $v1, $t1
    mtc2       $v0, $2
    mtc2       $v1, $3
    lw         $v0, 0x0($t6)
    lw         $v1, 0x4($t6)
    add        $v0, $v0, $t0
    add        $v1, $v1, $t1
    mtc2       $v0, $4
    mtc2       $v1, $5
    addiu      $a0, $a0, 0x10
    rtpt
    lh         $t4, 0x0($a0)
    lh         $t5, 0x2($a0)
    lh         $t6, 0x4($a0)
    addu       $t4, $s5, $t4
    addu       $t5, $s5, $t5
    addu       $t6, $s5, $t6
    cfc2       $v0, $31
    nclip
    lui        $v1, 0x6
    and        $v0, $v0, $v1
    bnez       $v0, .LBattleModelAddPrimsMoved_11
     nop
    andi       $v0, $s0, 0x20
    bnez       $v0, .LBattleModelAddPrimsMoved_4
     nop
    mfc2       $v0, $24
    nop
    beqz       $v0, .LBattleModelAddPrimsMoved_11
     xor       $v0, $v0, $s6
    bltz       $v0, .LBattleModelAddPrimsMoved_11
     nop
.LBattleModelAddPrimsMoved_4:
    mfc2       $t0, $12
    mfc2       $t1, $13
    mfc2       $t2, $14
    jal        BattleMovedIsTriangleVisible
     nop
    sw         $t0, 0x8($a3)
    sw         $t1, 0x10($a3)
    sw         $t2, 0x18($a3)
    avsz3
    mfc2       $t0, $7
    nop
    srav       $t0, $t0, $a2
    sll        $t0, $t0, 2
    addu       $t0, $t0, $a1
    lw         $t1, 0x0($t0)
    lui        $v0, 0xFF
    ori        $v0, $v0, 0xFFFF
    lui        $v1, 0x700
    and        $t1, $t1, $v0
    or         $t1, $t1, $v1
    sw         $t1, 0x0($a3)
    and        $v0, $a3, $v0
    sw         $v0, 0x0($t0)
    lw         $t0, -0x8($a0)
    lh         $t1, -0x4($a0)
    lh         $t2, -0x2($a0)
    add        $t0, $t0, $s4
    add        $t0, $t0, $s1
    add        $t1, $t1, $s1
    add        $t2, $t2, $s1
    andi       $v0, $s0, 0x200
    beqz       $v0, .LBattleModelAddPrimsMoved_5
     nop
    xori       $t0, $t0, 0xFF00
    xori       $t1, $t1, 0xFF00
    xori       $t2, $t2, 0xFF00
.LBattleModelAddPrimsMoved_5:
    sw         $t0, 0xC($a3)
    sh         $t1, 0x14($a3)
    sh         $t2, 0x1C($a3)
    lh         $t0, -0xA($a0)
    andi       $v0, $s0, 0x40
    beqz       $v0, .LBattleModelAddPrimsMoved_6
     nop
    srl        $v0, $t0, 8
    andi       $v0, $v0, 0x19F
    add        $v0, $v0, $s3
    sh         $v0, 0x16($a3)
    j          .LBattleModelAddPrimsMoved_7
     addu      $t1, $zero, $zero
.LBattleModelAddPrimsMoved_6:
    sh         $s3, 0x16($a3)
    andi       $v0, $s0, 0x100
    beqz       $v0, .LBattleModelAddPrimsMoved_7
     addu      $t1, $zero, $zero
    andi       $t1, $t0, 0xFF00
    sll        $t1, $t1, 16
.LBattleModelAddPrimsMoved_7:
    andi       $v0, $s0, 0x80
    beqz       $v0, .LBattleModelAddPrimsMoved_8
     nop
    lui        $v0, 0xFF00
    and        $v0, $s2, $v0
    lui        $v1, 0x2400
    or         $v0, $v0, $v1
    andi       $v1, $t0, 0xFF
    or         $v0, $v0, $v1
    sll        $v1, $v1, 8
    or         $v0, $v0, $v1
    sll        $v1, $v1, 8
    or         $v0, $v0, $v1
    andi       $v1, $s0, 0x10
    bnez       $v1, .LBattleModelAddPrimsMoved_9
     andi      $v1, $s2, 0xFFFF
    beqz       $v1, .LBattleModelAddPrimsMoved_9
     nop
    mtc2       $v1, $8
    mtc2       $v0, $6
    nop
    nop
    dpcs
    nop
    nop
    mfc2       $v0, $22
    srl        $v1, $s2, 16
    sll        $v1, $v1, 16
    or         $v0, $v0, $v1
    or         $v0, $v0, $t1
    sw         $v0, 0x4($a3)
    j          .LBattleModelAddPrimsMoved_10
     nop
.LBattleModelAddPrimsMoved_8:
    lui        $v0, 0x2400
    or         $v0, $v0, $s2
.LBattleModelAddPrimsMoved_9:
    or         $v0, $v0, $t1
    sw         $v0, 0x4($a3)
.LBattleModelAddPrimsMoved_10:
    addiu      $a3, $a3, 0x20
.LBattleModelAddPrimsMoved_11:
    bnez       $t8, .LBattleModelAddPrimsMoved_3
     addi      $t8, $t8, -0x1
.LBattleModelAddPrimsMoved_12:
    lui        $at, (MODULE_START + 0x594) >> 16 # address of .LBattleModelAddPrimsMoved_21
    ori        $at, $at, (MODULE_START + 0x594) & 0xFFFF
    lw         $t8, 0x0($a0)
    addiu      $a0, $a0, 0x4
    beqz       $t8, .LBattleModelAddPrimsMoved_22
     addiu     $t8, $t8, -0x1
    lh         $t4, 0x0($a0)
    lh         $t5, 0x2($a0)
    lh         $t6, 0x4($a0)
    addu       $t4, $s5, $t4
    addu       $t5, $s5, $t5
    addu       $t6, $s5, $t6
.LBattleModelAddPrimsMoved_13:
    lw         $t0, 0x0($s7)
    lw         $t1, 0x4($s7)
    addi       $s7, $s7, 0x8
    lw         $v0, 0x0($t4)
    lw         $v1, 0x4($t4)
    add        $v0, $v0, $t0
    add        $v1, $v1, $t1
    mtc2       $v0, $0
    mtc2       $v1, $1
    lw         $v0, 0x0($t5)
    lw         $v1, 0x4($t5)
    add        $v0, $v0, $t0
    add        $v1, $v1, $t1
    mtc2       $v0, $2
    mtc2       $v1, $3
    lw         $v0, 0x0($t6)
    lw         $v1, 0x4($t6)
    add        $v0, $v0, $t0
    add        $v1, $v1, $t1
    mtc2       $v0, $4
    mtc2       $v1, $5
    addiu      $a0, $a0, 0x14
    rtpt
    lh         $t4, 0x0($a0)
    lh         $t5, 0x2($a0)
    lh         $t6, 0x4($a0)
    addu       $t4, $s5, $t4
    addu       $t5, $s5, $t5
    addu       $t6, $s5, $t6
    cfc2       $v0, $31
    nclip
    lui        $v1, 0x6
    and        $v0, $v0, $v1
    bnez       $v0, .LBattleModelAddPrimsMoved_21
     nop
    andi       $v0, $s0, 0x20
    bnez       $v0, .LBattleModelAddPrimsMoved_14
     nop
    mfc2       $v0, $24
    nop
    beqz       $v0, .LBattleModelAddPrimsMoved_14
     xor       $v0, $v0, $s6
    bltz       $v0, .LBattleModelAddPrimsMoved_21
     nop
.LBattleModelAddPrimsMoved_14:
    lh         $t7, -0xE($a0)
    nop
    addu       $t7, $s5, $t7
    lw         $v0, 0x0($t7)
    lw         $v1, 0x4($t7)
    add        $v0, $v0, $t0
    add        $v1, $v1, $t1
    mtc2       $v0, $0
    mtc2       $v1, $1
    mfc2       $t0, $12
    mfc2       $t1, $13
    mfc2       $t2, $14
    rtps
    mfc2       $t3, $14
    jal        BattleMovedIsQuadVisible
     nop
    sw         $t0, 0x8($a3)
    sw         $t1, 0x10($a3)
    sw         $t2, 0x18($a3)
    sw         $t3, 0x20($a3)
    avsz4
    mfc2       $t0, $7
    nop
    srav       $t0, $t0, $a2
    sll        $t0, $t0, 2
    addu       $t0, $t0, $a1
    lw         $t1, 0x0($t0)
    lui        $v0, 0xFF
    ori        $v0, $v0, 0xFFFF
    lui        $v1, 0x900
    and        $t1, $t1, $v0
    or         $t1, $t1, $v1
    sw         $t1, 0x0($a3)
    and        $v0, $a3, $v0
    sw         $v0, 0x0($t0)
    lw         $t0, -0xC($a0)
    lh         $t1, -0x8($a0)
    lh         $t2, -0x6($a0)
    lh         $t3, -0x4($a0)
    add        $t0, $t0, $s4
    add        $t0, $t0, $s1
    add        $t1, $t1, $s1
    add        $t2, $t2, $s1
    add        $t3, $t3, $s1
    andi       $v0, $s0, 0x200
    beqz       $v0, .LBattleModelAddPrimsMoved_15
     nop
    xori       $t0, $t0, 0xFF00
    xori       $t1, $t1, 0xFF00
    xori       $t2, $t2, 0xFF00
    xori       $t3, $t3, 0xFF00
.LBattleModelAddPrimsMoved_15:
    sw         $t0, 0xC($a3)
    sh         $t1, 0x14($a3)
    sh         $t2, 0x1C($a3)
    sh         $t3, 0x24($a3)
    lh         $t0, -0x2($a0)
    andi       $v0, $s0, 0x40
    beqz       $v0, .LBattleModelAddPrimsMoved_16
     nop
    srl        $v0, $t0, 8
    andi       $v0, $v0, 0x19F
    add        $v0, $v0, $s3
    sh         $v0, 0x16($a3)
    j          .LBattleModelAddPrimsMoved_17
     addu      $t1, $zero, $zero
.LBattleModelAddPrimsMoved_16:
    sh         $s3, 0x16($a3)
    andi       $v0, $s0, 0x100
    beqz       $v0, .LBattleModelAddPrimsMoved_17
     addu      $t1, $zero, $zero
    andi       $t1, $t0, 0xFF00
    sll        $t1, $t1, 16
.LBattleModelAddPrimsMoved_17:
    andi       $v0, $s0, 0x80
    beqz       $v0, .LBattleModelAddPrimsMoved_18
     nop
    lui        $v0, 0xFF00
    and        $v0, $s2, $v0
    lui        $v1, 0x2C00
    or         $v0, $v0, $v1
    andi       $v1, $t0, 0xFF
    or         $v0, $v0, $v1
    sll        $v1, $v1, 8
    or         $v0, $v0, $v1
    sll        $v1, $v1, 8
    or         $v0, $v0, $v1
    andi       $v1, $s0, 0x10
    bnez       $v1, .LBattleModelAddPrimsMoved_19
     andi      $v1, $s2, 0xFFFF
    beqz       $v1, .LBattleModelAddPrimsMoved_19
     nop
    mtc2       $v1, $8
    mtc2       $v0, $6
    nop
    nop
    dpcs
    nop
    nop
    mfc2       $v0, $22
    srl        $v1, $s1, 16
    sll        $v1, $v1, 16
    or         $v0, $v0, $v1
    or         $v0, $v0, $t1
    sw         $v0, 0x4($a3)
    j          .LBattleModelAddPrimsMoved_20
     nop
.LBattleModelAddPrimsMoved_18:
    lui        $v0, 0x2C00
    or         $v0, $v0, $s2
.LBattleModelAddPrimsMoved_19:
    or         $v0, $v0, $t1
    sw         $v0, 0x4($a3)
.LBattleModelAddPrimsMoved_20:
    addiu      $a3, $a3, 0x28
.LBattleModelAddPrimsMoved_21:
    bnez       $t8, .LBattleModelAddPrimsMoved_13
     addi      $t8, $t8, -0x1
.LBattleModelAddPrimsMoved_22:
    lw         $ra, -0x24($sp)
    lw         $s7, -0x20($sp)
    lw         $s6, -0x1C($sp)
    lw         $s5, -0x18($sp)
    lw         $s4, -0x14($sp)
    lw         $s3, -0x10($sp)
    lw         $s2, -0xC($sp)
    lw         $s1, -0x8($sp)
    lw         $s0, -0x4($sp)
    jr         $ra
     addu      $v0, $a3, $zero
endlabel BattleModelAddPrimsMoved

glabel BattleMovedIsTriangleVisible
    sll        $v0, $t0, 16
    bltz       $v0, .LBattleMovedIsTriangleVisible_1
     lui       $v1, 0x140
    slt        $v0, $v0, $v1
    bnez       $v0, .LBattleMovedIsTriangleVisible_2
     sll       $v0, $t1, 16
    slt        $v0, $v0, $v1
    bnez       $v0, .LBattleMovedIsTriangleVisible_2
     sll       $v0, $t2, 16
    slt        $v0, $v0, $v1
    bnez       $v0, .LBattleMovedIsTriangleVisible_2
     nop
    jr         $at
     nop
.LBattleMovedIsTriangleVisible_1:
    sll        $v0, $t1, 16
    bgez       $v0, .LBattleMovedIsTriangleVisible_2
     sll       $v0, $t2, 16
    bgez       $v0, .LBattleMovedIsTriangleVisible_2
     nop
    jr         $at
     nop
.LBattleMovedIsTriangleVisible_2:
    bltz       $t0, .LBattleMovedIsTriangleVisible_3
     lui       $v1, 0xA6
    slt        $v0, $t0, $v1
    bnez       $v0, .LBattleMovedIsTriangleVisible_4
     slt       $v0, $t1, $v1
    bnez       $v0, .LBattleMovedIsTriangleVisible_4
     slt       $v0, $t2, $v1
    bnez       $v0, .LBattleMovedIsTriangleVisible_4
     nop
    jr         $at
     nop
.LBattleMovedIsTriangleVisible_3:
    bgez       $t1, .LBattleMovedIsTriangleVisible_4
     nop
    bgez       $t2, .LBattleMovedIsTriangleVisible_4
     nop
    jr         $at
     nop
.LBattleMovedIsTriangleVisible_4:
    jr         $ra
     nop
endlabel BattleMovedIsTriangleVisible

glabel BattleMovedIsQuadVisible
    sll        $v0, $t0, 16
    bltz       $v0, .LBattleMovedIsQuadVisible_1
     lui       $v1, 0x140
    slt        $v0, $v0, $v1
    bnez       $v0, .LBattleMovedIsQuadVisible_2
     sll       $v0, $t1, 16
    slt        $v0, $v0, $v1
    bnez       $v0, .LBattleMovedIsQuadVisible_2
     sll       $v0, $t2, 16
    slt        $v0, $v0, $v1
    bnez       $v0, .LBattleMovedIsQuadVisible_2
     sll       $v0, $t3, 16
    slt        $v0, $v0, $v1
    bnez       $v0, .LBattleMovedIsQuadVisible_2
     nop
    jr         $at
     nop
.LBattleMovedIsQuadVisible_1:
    sll        $v0, $t1, 16
    bgez       $v0, .LBattleMovedIsQuadVisible_2
     sll       $v0, $t2, 16
    bgez       $v0, .LBattleMovedIsQuadVisible_2
     sll       $v0, $t3, 16
    bgez       $v0, .LBattleMovedIsQuadVisible_2
     nop
    jr         $at
     nop
.LBattleMovedIsQuadVisible_2:
    bltz       $t0, .LBattleMovedIsQuadVisible_3
     lui       $v1, 0xA6
    slt        $v0, $t0, $v1
    bnez       $v0, .LBattleMovedIsQuadVisible_4
     slt       $v0, $t1, $v1
    bnez       $v0, .LBattleMovedIsQuadVisible_4
     slt       $v0, $t2, $v1
    bnez       $v0, .LBattleMovedIsQuadVisible_4
     slt       $v0, $t3, $v1
    bnez       $v0, .LBattleMovedIsQuadVisible_4
     nop
    jr         $at
     nop
.LBattleMovedIsQuadVisible_3:
    bgez       $t1, .LBattleMovedIsQuadVisible_4
     nop
    bgez       $t2, .LBattleMovedIsQuadVisible_4
     nop
    bgez       $t3, .LBattleMovedIsQuadVisible_4
     nop
    jr         $at
     nop
.LBattleMovedIsQuadVisible_4:
    jr         $ra
     nop
endlabel BattleMovedIsQuadVisible
