# Drawing of the battle models
# hasm: signs of handwritten or hand-edited assembly (docs/hasm.md):
#   BattleModelAddPrims        trapping add/addi/sub (17), register saved below $sp (10), constant built in $at (4),
#                              address of a symbol from lui/ori (6)
#   BattleIsTriangleVisible    return through $at (4)
#   BattleIsQuadVisible        return through $at (4)
#   BattleModelFlipR11R21R31   no sign of its own, but stands among the others
#   BattleModelFlipR12R22R32   trapping add/addi/sub (3)
#   BattleModelFlipR13R23R33   trapping add/addi/sub (3)
#   BattleModelAddTexturePage  no sign of its own, but stands among the others
#   variable between the functions (2)
.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel BattleModelAddPrims
    sw         $s0, -0x4($sp)
    sw         $s1, -0x8($sp)
    sw         $s2, -0xC($sp)
    sw         $s3, -0x10($sp)
    sw         $s4, -0x14($sp)
    sw         $s5, -0x18($sp)
    sw         $s6, -0x1C($sp)
    sw         $ra, -0x20($sp)
    sw         $s7, -0x24($sp)
    sw         $fp, -0x28($sp)
    lui        $v0, %hi(g_BattleTrianglesTested)
    ori        $v0, $v0, %lo(g_BattleTrianglesTested)
    lhu        $s7, 0x0($v0)
    lhu        $fp, 0x2($v0)
    lw         $s0, 0x4($a0)
    lhu        $s1, 0x8($a0)
    lhu        $s2, 0xA($a0)
    lhu        $s3, 0xC($a0)
    lhu        $s4, 0xE($a0)
    lw         $a0, 0x0($a0)
    andi       $v0, $s0, 0x80
    bnez       $v0, .LBattleModelAddPrims_1
     nop
    addu       $v0, $s2, $zero
    sll        $v0, $v0, 8
    or         $s2, $s2, $v0
    sll        $v0, $v0, 8
    or         $s2, $s2, $v0
.LBattleModelAddPrims_1:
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
    addiu      $t0, $zero, -0x1
    andi       $v0, $s0, 0x1
    beqz       $v0, .LBattleModelAddPrims_2
     nop
    jal        BattleModelFlipR11R21R31
     xor       $s6, $s6, $t0
.LBattleModelAddPrims_2:
    andi       $v0, $s0, 0x2
    beqz       $v0, .LBattleModelAddPrims_3
     nop
    jal        BattleModelFlipR12R22R32
     xor       $s6, $s6, $t0
.LBattleModelAddPrims_3:
    andi       $v0, $s0, 0x4
    beqz       $v0, .LBattleModelAddPrims_4
     nop
    jal        BattleModelFlipR13R23R33
     xor       $s6, $s6, $t0
.LBattleModelAddPrims_4:
    lui        $at, %hi(.LBattleModelAddPrims_13)
    ori        $at, $at, %lo(.LBattleModelAddPrims_13)
    andi       $v0, $s0, 0x40
    bnez       $v0, .LBattleModelAddPrims_5
     nop
    lh         $v0, 0x2($a0)
    nop
    andi       $v0, $v0, 0x19F
    add        $s3, $v0, $s3
.LBattleModelAddPrims_5:
    lh         $t8, 0x0($a0)
    addiu      $a0, $a0, 0x4
    beqz       $t8, .LBattleModelAddPrims_14
     addu      $s7, $s7, $t8
    addiu      $t8, $t8, -0x1
    lh         $t4, 0x0($a0)
    lh         $t5, 0x2($a0)
    lh         $t6, 0x4($a0)
    addu       $t4, $s5, $t4
    addu       $t5, $s5, $t5
    addu       $t6, $s5, $t6
.LBattleModelAddPrims_6:
    lwc2       $0, 0x0($t4)
    lwc2       $1, 0x4($t4)
    lwc2       $2, 0x0($t5)
    lwc2       $3, 0x4($t5)
    lwc2       $4, 0x0($t6)
    lwc2       $5, 0x4($t6)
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
    bnez       $v0, .LBattleModelAddPrims_13
     nop
    andi       $v0, $s0, 0x20
    bnez       $v0, .LBattleModelAddPrims_7
     nop
    mfc2       $v0, $24
    nop
    beqz       $v0, .LBattleModelAddPrims_13
     xor       $v0, $v0, $s6
    bltz       $v0, .LBattleModelAddPrims_13
     nop
.LBattleModelAddPrims_7:
    mfc2       $t0, $12
    mfc2       $t1, $13
    mfc2       $t2, $14
    jal        BattleIsTriangleVisible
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
    sw         $t0, 0xC($a3)
    sh         $t1, 0x14($a3)
    sh         $t2, 0x1C($a3)
    lh         $t0, -0xA($a0)
    andi       $v0, $s0, 0x40
    beqz       $v0, .LBattleModelAddPrims_8
     nop
    srl        $v0, $t0, 8
    andi       $v0, $v0, 0x19F
    add        $v0, $v0, $s3
    sh         $v0, 0x16($a3)
    j          .LBattleModelAddPrims_9
     addu      $t1, $zero, $zero
.LBattleModelAddPrims_8:
    sh         $s3, 0x16($a3)
    andi       $v0, $s0, 0x100
    beqz       $v0, .LBattleModelAddPrims_9
     addu      $t1, $zero, $zero
    andi       $t1, $t0, 0xFF00
    sll        $t1, $t1, 16
.LBattleModelAddPrims_9:
    andi       $v0, $s0, 0x80
    beqz       $v0, .LBattleModelAddPrims_10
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
    bnez       $v1, .LBattleModelAddPrims_11
     andi      $v1, $s2, 0xFFFF
    beqz       $v1, .LBattleModelAddPrims_11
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
    j          .LBattleModelAddPrims_12
     nop
.LBattleModelAddPrims_10:
    lui        $v0, 0x2400
    or         $v0, $v0, $s2
.LBattleModelAddPrims_11:
    or         $v0, $v0, $t1
    sw         $v0, 0x4($a3)
.LBattleModelAddPrims_12:
    addiu      $a3, $a3, 0x20
    addiu      $fp, $fp, 0x1
.LBattleModelAddPrims_13:
    bnez       $t8, .LBattleModelAddPrims_6
     addi      $t8, $t8, -0x1
.LBattleModelAddPrims_14:
    lui        $at, %hi(.LBattleModelAddPrims_22)
    ori        $at, $at, %lo(.LBattleModelAddPrims_22)
    lw         $t8, 0x0($a0)
    addiu      $a0, $a0, 0x4
    beqz       $t8, .LBattleModelAddPrims_23
     addu      $s7, $s7, $t8
    addu       $s7, $s7, $t8
    addiu      $t8, $t8, -0x1
    lh         $t4, 0x0($a0)
    lh         $t5, 0x2($a0)
    lh         $t6, 0x4($a0)
    addu       $t4, $s5, $t4
    addu       $t5, $s5, $t5
    addu       $t6, $s5, $t6
.LBattleModelAddPrims_15:
    lwc2       $0, 0x0($t4)
    lwc2       $1, 0x4($t4)
    lwc2       $2, 0x0($t5)
    lwc2       $3, 0x4($t5)
    lwc2       $4, 0x0($t6)
    lwc2       $5, 0x4($t6)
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
    bnez       $v0, .LBattleModelAddPrims_22
     nop
    andi       $v0, $s0, 0x20
    bnez       $v0, .LBattleModelAddPrims_16
     nop
    mfc2       $v0, $24
    nop
    beqz       $v0, .LBattleModelAddPrims_16
     xor       $v0, $v0, $s6
    bltz       $v0, .LBattleModelAddPrims_22
     nop
.LBattleModelAddPrims_16:
    lh         $t7, -0xE($a0)
    mfc2       $t0, $12
    addu       $t7, $s5, $t7
    mfc2       $t1, $13
    lwc2       $0, 0x0($t7)
    lwc2       $1, 0x4($t7)
    mfc2       $t2, $14
    rtps
    mfc2       $t3, $14
    jal        BattleIsQuadVisible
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
    sw         $t0, 0xC($a3)
    sh         $t1, 0x14($a3)
    sh         $t2, 0x1C($a3)
    sh         $t3, 0x24($a3)
    lh         $t0, -0x2($a0)
    andi       $v0, $s0, 0x40
    beqz       $v0, .LBattleModelAddPrims_17
     nop
    srl        $v0, $t0, 8
    andi       $v0, $v0, 0x19F
    add        $v0, $v0, $s3
    sh         $v0, 0x16($a3)
    j          .LBattleModelAddPrims_18
     addu      $t1, $zero, $zero
.LBattleModelAddPrims_17:
    sh         $s3, 0x16($a3)
    andi       $v0, $s0, 0x100
    beqz       $v0, .LBattleModelAddPrims_18
     addu      $t1, $zero, $zero
    andi       $t1, $t0, 0xFF00
    sll        $t1, $t1, 16
.LBattleModelAddPrims_18:
    andi       $v0, $s0, 0x80
    beqz       $v0, .LBattleModelAddPrims_19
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
    bnez       $v1, .LBattleModelAddPrims_20
     andi      $v1, $s2, 0xFFFF
    beqz       $v1, .LBattleModelAddPrims_20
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
    j          .LBattleModelAddPrims_21
     nop
.LBattleModelAddPrims_19:
    lui        $v0, 0x2C00
    or         $v0, $v0, $s2
.LBattleModelAddPrims_20:
    or         $v0, $v0, $t1
    sw         $v0, 0x4($a3)
.LBattleModelAddPrims_21:
    addiu      $a3, $a3, 0x28
    addiu      $fp, $fp, 0x2
.LBattleModelAddPrims_22:
    bnez       $t8, .LBattleModelAddPrims_15
     addi      $t8, $t8, -0x1
.LBattleModelAddPrims_23:
    lui        $at, %hi(.LBattleModelAddPrims_28)
    ori        $at, $at, %lo(.LBattleModelAddPrims_28)
    lh         $t8, 0x0($a0)
    addiu      $a0, $a0, 0x4
    beqz       $t8, .LBattleModelAddPrims_29
     addu      $s7, $s7, $t8
    addiu      $t8, $t8, -0x1
    lh         $t4, 0x0($a0)
    lh         $t5, 0x2($a0)
    lh         $t6, 0x4($a0)
    addu       $t4, $s5, $t4
    addu       $t5, $s5, $t5
    addu       $t6, $s5, $t6
.LBattleModelAddPrims_24:
    lwc2       $0, 0x0($t4)
    lwc2       $1, 0x4($t4)
    lwc2       $2, 0x0($t5)
    lwc2       $3, 0x4($t5)
    lwc2       $4, 0x0($t6)
    lwc2       $5, 0x4($t6)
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
    bnez       $v0, .LBattleModelAddPrims_28
     nop
    andi       $v0, $s0, 0x20
    bnez       $v0, .LBattleModelAddPrims_25
     nop
    mfc2       $v0, $24
    nop
    beqz       $v0, .LBattleModelAddPrims_28
     xor       $v0, $v0, $s6
    bltz       $v0, .LBattleModelAddPrims_28
     nop
.LBattleModelAddPrims_25:
    mfc2       $t0, $12
    mfc2       $t1, $13
    mfc2       $t2, $14
    jal        BattleIsTriangleVisible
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
    lui        $v1, 0x600
    and        $t1, $t1, $v0
    or         $t1, $t1, $v1
    sw         $t1, 0x0($a3)
    and        $v0, $a3, $v0
    sw         $v0, 0x0($t0)
    andi       $v1, $s2, 0xFFFF
    beqz       $v1, .LBattleModelAddPrims_26
     nop
    lw         $v0, -0xC($a0)
    lwc2       $21, -0x8($a0)
    lwc2       $20, -0x4($a0)
    mtc2       $v0, $22
    mtc2       $v0, $6
    mtc2       $v1, $8
    nop
    nop
    dpct
    nop
    nop
    mfc2       $v0, $22
    swc2       $20, 0x14($a3)
    swc2       $21, 0xC($a3)
    srl        $v1, $s2, 16
    sll        $v1, $v1, 16
    or         $v0, $v0, $v1
    sw         $v0, 0x4($a3)
    j          .LBattleModelAddPrims_27
     nop
.LBattleModelAddPrims_26:
    lw         $t0, -0xC($a0)
    lw         $t1, -0x8($a0)
    lw         $t2, -0x4($a0)
    or         $t0, $t0, $s2
    sw         $t0, 0x4($a3)
    sw         $t1, 0xC($a3)
    sw         $t2, 0x14($a3)
.LBattleModelAddPrims_27:
    addiu      $a3, $a3, 0x1C
    addiu      $fp, $fp, 0x1
.LBattleModelAddPrims_28:
    bnez       $t8, .LBattleModelAddPrims_24
     addi      $t8, $t8, -0x1
.LBattleModelAddPrims_29:
    lui        $at, %hi(.LBattleModelAddPrims_34)
    ori        $at, $at, %lo(.LBattleModelAddPrims_34)
    lw         $t8, 0x0($a0)
    addiu      $a0, $a0, 0x4
    beqz       $t8, .LBattleModelAddPrims_35
     addu      $s7, $s7, $t8
    addu       $s7, $s7, $t8
    addiu      $t8, $t8, -0x1
    lh         $t4, 0x0($a0)
    lh         $t5, 0x2($a0)
    lh         $t6, 0x4($a0)
    addu       $t4, $s5, $t4
    addu       $t5, $s5, $t5
    addu       $t6, $s5, $t6
.LBattleModelAddPrims_30:
    lwc2       $0, 0x0($t4)
    lwc2       $1, 0x4($t4)
    lwc2       $2, 0x0($t5)
    lwc2       $3, 0x4($t5)
    lwc2       $4, 0x0($t6)
    lwc2       $5, 0x4($t6)
    addiu      $a0, $a0, 0x18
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
    bnez       $v0, .LBattleModelAddPrims_34
     nop
    andi       $v0, $s0, 0x20
    bnez       $v0, .LBattleModelAddPrims_31
     nop
    mfc2       $v0, $24
    nop
    beqz       $v0, .LBattleModelAddPrims_31
     xor       $v0, $v0, $s6
    bltz       $v0, .LBattleModelAddPrims_34
     nop
.LBattleModelAddPrims_31:
    lh         $t7, -0x12($a0)
    mfc2       $t0, $12
    addu       $t7, $s5, $t7
    mfc2       $t1, $13
    lwc2       $0, 0x0($t7)
    lwc2       $1, 0x4($t7)
    mfc2       $t2, $14
    rtps
    mfc2       $t3, $14
    jal        BattleIsQuadVisible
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
    lui        $v1, 0x800
    and        $t1, $t1, $v0
    or         $t1, $t1, $v1
    sw         $t1, 0x0($a3)
    and        $v0, $a3, $v0
    sw         $v0, 0x0($t0)
    andi       $v1, $s2, 0xFFFF
    beqz       $v1, .LBattleModelAddPrims_32
     nop
    lw         $v0, -0x10($a0)
    lwc2       $21, -0xC($a0)
    lwc2       $20, -0x8($a0)
    mtc2       $v0, $22
    mtc2       $v0, $6
    mtc2       $v1, $8
    nop
    nop
    dpct
    nop
    nop
    mfc2       $v0, $22
    swc2       $20, 0x14($a3)
    swc2       $21, 0xC($a3)
    srl        $t0, $s2, 16
    sll        $t0, $t0, 16
    or         $v0, $v0, $t0
    sw         $v0, 0x4($a3)
    lwc2       $6, -0x4($a0)
    mtc2       $v1, $8
    nop
    nop
    dpcs
    nop
    nop
    swc2       $22, 0x1C($a3)
    j          .LBattleModelAddPrims_33
     nop
.LBattleModelAddPrims_32:
    lw         $v0, -0x10($a0)
    lw         $v1, -0xC($a0)
    lw         $t0, -0x8($a0)
    lw         $t1, -0x4($a0)
    or         $v0, $v0, $s2
    sw         $v0, 0x4($a3)
    sw         $v1, 0xC($a3)
    sw         $t0, 0x14($a3)
    sw         $t1, 0x1C($a3)
.LBattleModelAddPrims_33:
    addiu      $a3, $a3, 0x24
    addiu      $fp, $fp, 0x2
.LBattleModelAddPrims_34:
    bnez       $t8, .LBattleModelAddPrims_30
     addi      $t8, $t8, -0x1
.LBattleModelAddPrims_35:
    lui        $v0, %hi(g_BattleTrianglesTested)
    ori        $v0, $v0, %lo(g_BattleTrianglesTested)
    sh         $s7, 0x0($v0)
    sh         $fp, 0x2($v0)
    lw         $fp, -0x28($sp)
    lw         $s7, -0x24($sp)
    lw         $ra, -0x20($sp)
    lw         $s6, -0x1C($sp)
    lw         $s5, -0x18($sp)
    lw         $s4, -0x14($sp)
    lw         $s3, -0x10($sp)
    lw         $s2, -0xC($sp)
    lw         $s1, -0x8($sp)
    lw         $s0, -0x4($sp)
    jr         $ra
     addu      $v0, $a3, $zero
endlabel BattleModelAddPrims

glabel BattleIsTriangleVisible
    sll        $v0, $t0, 16
    bltz       $v0, .LBattleIsTriangleVisible_1
     lui       $v1, 0x140
    slt        $v0, $v0, $v1
    bnez       $v0, .LBattleIsTriangleVisible_2
     sll       $v0, $t1, 16
    slt        $v0, $v0, $v1
    bnez       $v0, .LBattleIsTriangleVisible_2
     sll       $v0, $t2, 16
    slt        $v0, $v0, $v1
    bnez       $v0, .LBattleIsTriangleVisible_2
     nop
    jr         $at
     nop
.LBattleIsTriangleVisible_1:
    sll        $v0, $t1, 16
    bgez       $v0, .LBattleIsTriangleVisible_2
     sll       $v0, $t2, 16
    bgez       $v0, .LBattleIsTriangleVisible_2
     nop
    jr         $at
     nop
.LBattleIsTriangleVisible_2:
    bltz       $t0, .LBattleIsTriangleVisible_3
     lui       $v1, 0xA6
    slt        $v0, $t0, $v1
    bnez       $v0, .LBattleIsTriangleVisible_4
     slt       $v0, $t1, $v1
    bnez       $v0, .LBattleIsTriangleVisible_4
     slt       $v0, $t2, $v1
    bnez       $v0, .LBattleIsTriangleVisible_4
     nop
    jr         $at
     nop
.LBattleIsTriangleVisible_3:
    bgez       $t1, .LBattleIsTriangleVisible_4
     nop
    bgez       $t2, .LBattleIsTriangleVisible_4
     nop
    jr         $at
     nop
.LBattleIsTriangleVisible_4:
    jr         $ra
     nop
endlabel BattleIsTriangleVisible

glabel BattleIsQuadVisible
    sll        $v0, $t0, 16
    bltz       $v0, .LBattleIsQuadVisible_1
     lui       $v1, 0x140
    slt        $v0, $v0, $v1
    bnez       $v0, .LBattleIsQuadVisible_2
     sll       $v0, $t1, 16
    slt        $v0, $v0, $v1
    bnez       $v0, .LBattleIsQuadVisible_2
     sll       $v0, $t2, 16
    slt        $v0, $v0, $v1
    bnez       $v0, .LBattleIsQuadVisible_2
     sll       $v0, $t3, 16
    slt        $v0, $v0, $v1
    bnez       $v0, .LBattleIsQuadVisible_2
     nop
    jr         $at
     nop
.LBattleIsQuadVisible_1:
    sll        $v0, $t1, 16
    bgez       $v0, .LBattleIsQuadVisible_2
     sll       $v0, $t2, 16
    bgez       $v0, .LBattleIsQuadVisible_2
     sll       $v0, $t3, 16
    bgez       $v0, .LBattleIsQuadVisible_2
     nop
    jr         $at
     nop
.LBattleIsQuadVisible_2:
    bltz       $t0, .LBattleIsQuadVisible_3
     lui       $v1, 0xA6
    slt        $v0, $t0, $v1
    bnez       $v0, .LBattleIsQuadVisible_4
     slt       $v0, $t1, $v1
    bnez       $v0, .LBattleIsQuadVisible_4
     slt       $v0, $t2, $v1
    bnez       $v0, .LBattleIsQuadVisible_4
     slt       $v0, $t3, $v1
    bnez       $v0, .LBattleIsQuadVisible_4
     nop
    jr         $at
     nop
.LBattleIsQuadVisible_3:
    bgez       $t1, .LBattleIsQuadVisible_4
     nop
    bgez       $t2, .LBattleIsQuadVisible_4
     nop
    bgez       $t3, .LBattleIsQuadVisible_4
     nop
    jr         $at
     nop
.LBattleIsQuadVisible_4:
    jr         $ra
     nop
endlabel BattleIsQuadVisible

# Negates the first column of the GTE rotation matrix (R11, R21, R31).
glabel BattleModelFlipR11R21R31
    cfc2       $v0, $0
    nop
    andi       $v1, $v0, 0xFFFF
    beqz       $v1, .LBattleModelFlipR11R21R31_1
     xori      $v0, $v0, 0xFFFF
    addiu      $v0, $v0, 0x1
    ctc2       $v0, $0
.LBattleModelFlipR11R21R31_1:
    cfc2       $v0, $1
    nop
    lui        $v1, 0xFFFF
    xor        $v0, $v0, $v1
    lui        $v1, 0x1
    addu       $v0, $v0, $v1
    ctc2       $v0, $1
    cfc2       $v0, $3
    nop
    andi       $v1, $v0, 0xFFFF
    beqz       $v1, .LBattleModelFlipR11R21R31_2
     xori      $v0, $v0, 0xFFFF
    addiu      $v0, $v0, 0x1
    ctc2       $v0, $3
.LBattleModelFlipR11R21R31_2:
    jr         $ra
     nop
endlabel BattleModelFlipR11R21R31

# Negates the second column (R12, R22, R32).
glabel BattleModelFlipR12R22R32
    cfc2       $v0, $0
    lui        $v1, 0xFFFF
    xor        $v0, $v0, $v1
    lui        $v1, 0x1
    add        $v0, $v0, $v1
    ctc2       $v0, $0
    cfc2       $v0, $2
    nop
    andi       $v1, $v0, 0xFFFF
    beqz       $v1, .LBattleModelFlipR12R22R32_1
     xori      $v0, $v0, 0xFFFF
    addi       $v0, $v0, 0x1
    ctc2       $v0, $2
.LBattleModelFlipR12R22R32_1:
    cfc2       $v0, $3
    lui        $v1, 0xFFFF
    xor        $v0, $v0, $v1
    lui        $v1, 0x1
    add        $v0, $v0, $v1
    ctc2       $v0, $3
    jr         $ra
     nop
endlabel BattleModelFlipR12R22R32

# Negates the third column (R13, R23, R33).
glabel BattleModelFlipR13R23R33
    cfc2       $v0, $1
    nop
    andi       $v1, $v0, 0xFFFF
    beqz       $v1, .LBattleModelFlipR13R23R33_1
     xori      $v0, $v0, 0xFFFF
    addi       $v0, $v0, 0x1
    ctc2       $v0, $1
.LBattleModelFlipR13R23R33_1:
    cfc2       $v0, $2
    lui        $v1, 0xFFFF
    xor        $v0, $v0, $v1
    lui        $v1, 0x1
    add        $v0, $v0, $v1
    ctc2       $v0, $2
    cfc2       $v0, $4
    nop
    andi       $v1, $v0, 0xFFFF
    beqz       $v1, .LBattleModelFlipR13R23R33_2
     xori      $v0, $v0, 0xFFFF
    addi       $v0, $v0, 0x1
    ctc2       $v0, $4
.LBattleModelFlipR13R23R33_2:
    jr         $ra
     nop
endlabel BattleModelFlipR13R23R33

glabel BattleModelAddTexturePage
    lw         $v0, 0x0($a0)
    addiu      $a0, $a0, 0x4
    addu       $a0, $a0, $v0
    lh         $v0, 0x2($a0)
    nop
    addu       $v0, $a1, $v0
    sh         $v0, 0x2($a0)
    jr         $ra
     nop
endlabel BattleModelAddTexturePage

# Counted by BattleModelAddPrims and kept among the code: the triangles it was given and those that passed the
# clipping. A quad counts as two. Only effects reset them.
.globl g_BattleTrianglesTested
g_BattleTrianglesTested:
    .half 0
.globl g_BattleTrianglesDrawn
g_BattleTrianglesDrawn:
    .half 0
