# Copies memory
# hasm: signs of handwritten or hand-edited assembly (docs/hasm.md):
#   SysMemCopy  load or GTE instruction in a delay slot
.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel SysMemCopy
    sltiu      $v0, $a2, 0x10
    bnez       $v0, .LSysMemCopy_2
     nop
.LSysMemCopy_1:
    lw         $t0, 0x0($a1)
    lw         $t1, 0x4($a1)
    lw         $t2, 0x8($a1)
    lw         $t3, 0xC($a1)
    addiu      $a1, $a1, 0x10
    sw         $t0, 0x0($a0)
    sw         $t1, 0x4($a0)
    sw         $t2, 0x8($a0)
    sw         $t3, 0xC($a0)
    addiu      $a2, $a2, -0x10
    sltiu      $v0, $a2, 0x10
    beqz       $v0, .LSysMemCopy_1
     addiu     $a0, $a0, 0x10
.LSysMemCopy_2:
    beqz       $a2, .LSysMemCopy_4
.LSysMemCopy_3:
     lb        $t0, 0x0($a1)
    addiu      $a1, $a1, 0x1
    sb         $t0, 0x0($a0)
    addiu      $a0, $a0, 0x1
    addiu      $a2, $a2, -0x1
    bnez       $a2, .LSysMemCopy_3
     nop
.LSysMemCopy_4:
    jr         $ra
     nop
endlabel SysMemCopy
