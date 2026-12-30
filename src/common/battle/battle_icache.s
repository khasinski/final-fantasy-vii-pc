# Pushes the old code out of the instruction cache by running through as much of it
# hasm: signs of handwritten or hand-edited assembly (docs/hasm.md):
#   BattleFlushInstructionCache  nop in a row (1,024)
.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel BattleFlushInstructionCache
    .rept 1024
    nop
    .endr
    jr         $ra
     nop
endlabel BattleFlushInstructionCache
