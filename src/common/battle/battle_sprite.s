# One sprite in space
# hasm: signs of handwritten or hand-edited assembly (docs/hasm.md):
#   BattleEffectSpriteAdd  trapping add/addi/sub (11)
.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel BattleEffectSpriteAdd
    lw         $t0, 0x0($a0)
    lw         $t9, 0x4($a0)
    lui        $v0, 0xFF
    and        $t1, $t9, $v0
    srl        $t1, $t1, 13
    lui        $v0, 0xFF00
    and        $t2, $t9, $v0
    srl        $t2, $t2, 5
    lui        $v0, 0x1FFF
    ori        $v0, $v0, 0x1FFF
    and        $t0, $t0, $v0
    sll        $t0, $t0, 3
    add        $t1, $t1, $t0
    add        $t3, $t1, $t2
    add        $t2, $t2, $t0
    mtc2       $t0, $0
    mtc2       $zero, $1
    mtc2       $t1, $2
    mtc2       $zero, $3
    mtc2       $t2, $4
    mtc2       $zero, $5
    rtpt
    cfc2       $v0, $7
    addiu      $v1, $zero, 0x10
    sub        $v1, $v1, $a2
    blez       $v0, .LBattleEffectSpriteAdd_3
     srav      $v0, $v0, $v1
    sll        $v0, $v0, 2
    add        $a1, $a1, $v0
    lw         $t0, 0x0($a1)
    lui        $v0, 0xFF
    ori        $v0, $v0, 0xFFFF
    lui        $v1, 0x900
    and        $t0, $t0, $v0
    or         $t0, $t0, $v1
    sw         $t0, 0x0($a3)
    and        $v0, $a3, $v0
    sw         $v0, 0x0($a1)
    mfc2       $t0, $12
    mfc2       $t1, $13
    mfc2       $t2, $14
    sub        $v0, $t0, $t1
    bnez       $v0, .LBattleEffectSpriteAdd_1
     nop
    addiu      $t1, $t1, 0x1
.LBattleEffectSpriteAdd_1:
    sub        $v0, $t0, $t2
    bnez       $v0, .LBattleEffectSpriteAdd_2
     lui       $v0, 0x1
    addu       $t2, $t2, $v0
.LBattleEffectSpriteAdd_2:
    sw         $t0, 0x8($a3)
    sw         $t1, 0x10($a3)
    sw         $t2, 0x18($a3)
    mtc2       $t3, $0
    mtc2       $zero, $1
    nop
    rtps
    nop
    swc2       $14, 0x20($a3)
    srl        $t0, $t9, 16
    andi       $t1, $t0, 0xFF
    andi       $t2, $t0, 0xFF00
    sh         $t9, 0xC($a3)
    add        $v0, $t9, $t1
    sh         $v0, 0x14($a3)
    add        $v0, $t9, $t2
    sh         $v0, 0x1C($a3)
    add        $v0, $t9, $t0
    sh         $v0, 0x24($a3)
    lw         $v0, 0x8($a0)
    lw         $v1, 0xC($a0)
    sw         $v0, 0x4($a3)
    sh         $v1, 0x16($a3)
    srl        $v1, $v1, 16
    sh         $v1, 0xE($a3)
    addi       $a3, $a3, 0x28
.LBattleEffectSpriteAdd_3:
    jr         $ra
     addu      $v0, $a3, $zero
endlabel BattleEffectSpriteAdd
