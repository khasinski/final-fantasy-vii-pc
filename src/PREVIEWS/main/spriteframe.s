# Finds a frame of a sprite
# hasm: signs of handwritten or hand-edited assembly (docs/hasm.md):
#   SysGetSpriteFrame  no sign of its own, but stands among the others
#   variable between the functions (2)
.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

# The frame that was looked up last, kept among the code
.globl g_SpriteFrameHeader
g_SpriteFrameHeader:
    .word 0
.globl g_SpriteFrameParts
g_SpriteFrameParts:
    .word 0

# Looks up frame a1 of the animation a0: leaves its header and part list in the variables above and
# returns the number of parts.
glabel SysGetSpriteFrame
    lh         $v1, 0x2($a0)
    sll        $v0, $a1, 3
    sll        $v1, $v1, 2
    addu       $a2, $v0, $v1
    addu       $a2, $a2, $a0
    addiu      $a2, $a2, 0x4
    lh         $v0, 0x2($a2)
    nop
    sll        $v0, $v0, 2
    addu       $a3, $v0, $a0
    lw         $a3, 0x4($a3)
    nop
    addu       $a3, $a3, $a0
    lw         $v0, 0x0($a3)
    addiu      $a3, $a3, 0x4
    lui        $at, %hi(g_SpriteFrameHeader)
    sw         $a2, %lo(g_SpriteFrameHeader)($at)
    lui        $at, %hi(g_SpriteFrameParts)
    sw         $a3, %lo(g_SpriteFrameParts)($at)
    jr         $ra
     nop
endlabel SysGetSpriteFrame
