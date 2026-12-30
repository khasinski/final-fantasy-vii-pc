# Extracts LZSS data, all of it or a number of bytes at a time
# hasm: signs of handwritten or hand-edited assembly (docs/hasm.md):
#   SysCdromGetPackPointer      no sign of its own, but stands among the others
#   SysCdromSetLzsExtract       no sign of its own, but stands among the others
#   SysCdromContinueLzsExtract  $ra kept outside the stack
#   SysCdromSuspendLzsExtract   $ra kept outside the stack (2)
#   SysCdromLzsExtract          load or GTE instruction in a delay slot
#   variable between the functions (9)
.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

# State of the extraction, kept among the code
.globl g_LzsSrc
g_LzsSrc:
    .word 0
.globl g_LzsDst
g_LzsDst:
    .word 0
.globl g_LzsRemaining
g_LzsRemaining:
    .word 0
.globl g_LzsDstStart
g_LzsDstStart:
    .word 0
.globl g_LzsFlags
g_LzsFlags:
    .word 0
.globl g_LzsFlagBits
g_LzsFlagBits:
    .word 0
.globl g_LzsOffset
g_LzsOffset:
    .word 0
    .word 0
.globl g_LzsReturn
g_LzsReturn:
    .word 0
.globl g_LzsResume
g_LzsResume:
    .word 0

# Address of entry a1 of a pack: a table of offsets from its start.
glabel SysCdromGetPackPointer
    sll        $a1, $a1, 2
    addu       $v1, $a0, $a1
    lw         $v0, 0x0($v1)
    jr         $ra
     addu      $v0, $v0, $a0
endlabel SysCdromGetPackPointer

# Prepares the extraction of a0 to a1. SysCdromContinueLzsExtract then does the work, chunk by chunk.
glabel SysCdromSetLzsExtract
    lui        $v0, %hi(SysCdromLzsExtract)
    addiu      $v0, $v0, %lo(SysCdromLzsExtract)
    lui        $at, %hi(g_LzsSrc)
    sw         $a0, %lo(g_LzsSrc)($at)
    lui        $at, %hi(g_LzsDst)
    sw         $a1, %lo(g_LzsDst)($at)
    lui        $at, %hi(g_LzsDstStart)
    sw         $a1, %lo(g_LzsDstStart)($at)
    lui        $at, %hi(g_LzsResume)
    sw         $v0, %lo(g_LzsResume)($at)
    jr         $ra
     nop
endlabel SysCdromSetLzsExtract

# Extracts one more chunk of 0x4800 compressed bytes. Returns 1 when there is more to do and 0 at the end.
# The registers are restored and the extractor goes on from where it was suspended.
glabel SysCdromContinueLzsExtract
    lui        $v0, %hi(g_LzsResume)
    lw         $v0, %lo(g_LzsResume)($v0)
    lui        $t0, %hi(g_LzsSrc)
    lw         $t0, %lo(g_LzsSrc)($t0)
    lui        $t1, %hi(g_LzsDst)
    lw         $t1, %lo(g_LzsDst)($t1)
    lui        $t2, %hi(g_LzsRemaining)
    lw         $t2, %lo(g_LzsRemaining)($t2)
    lui        $t4, %hi(g_LzsDstStart)
    lw         $t4, %lo(g_LzsDstStart)($t4)
    lui        $t5, %hi(g_LzsFlags)
    lw         $t5, %lo(g_LzsFlags)($t5)
    lui        $t6, %hi(g_LzsFlagBits)
    lw         $t6, %lo(g_LzsFlagBits)($t6)
    ori        $t7, $zero, 0x4800
    lui        $a0, %hi(g_LzsOffset)
    lw         $a0, %lo(g_LzsOffset)($a0)
    lui        $at, %hi(g_LzsReturn)
    sw         $ra, %lo(g_LzsReturn)($at)
    jr         $v0
     nop
endlabel SysCdromContinueLzsExtract

# Called by the extractor at the end of a chunk: saves its registers and returns to the caller of
# SysCdromContinueLzsExtract.
glabel SysCdromSuspendLzsExtract
    lui        $at, %hi(g_LzsResume)
    sw         $ra, %lo(g_LzsResume)($at)
    lui        $ra, %hi(g_LzsReturn)
    lw         $ra, %lo(g_LzsReturn)($ra)
    lui        $at, %hi(g_LzsSrc)
    sw         $t0, %lo(g_LzsSrc)($at)
    lui        $at, %hi(g_LzsDst)
    sw         $t1, %lo(g_LzsDst)($at)
    lui        $at, %hi(g_LzsRemaining)
    sw         $t2, %lo(g_LzsRemaining)($at)
    lui        $at, %hi(g_LzsDstStart)
    sw         $t4, %lo(g_LzsDstStart)($at)
    lui        $at, %hi(g_LzsFlags)
    sw         $t5, %lo(g_LzsFlags)($at)
    lui        $at, %hi(g_LzsFlagBits)
    sw         $t6, %lo(g_LzsFlagBits)($at)
    lui        $at, %hi(g_LzsOffset)
    sw         $a0, %lo(g_LzsOffset)($at)
    jr         $ra
     ori       $v0, $zero, 0x1
endlabel SysCdromSuspendLzsExtract

# The extractor. t0: source, t1: destination, t2: bytes left, t4: start of the destination,
# t5: flags, t6: flag bits left, t7: bytes left in this chunk
glabel SysCdromLzsExtract
    lw         $t2, 0x0($t0)
    addiu      $t0, $t0, 0x4
    addiu      $t7, $t7, -0x4
    addu       $t6, $zero, $zero
.LnextFlag:
    bnez       $t6, .LtestFlag
     nop
    ori        $t6, $zero, 0x8
    lbu        $t5, 0x0($t0)
    addiu      $t0, $t0, 0x1
    addiu      $t2, $t2, -0x1
    beqz       $t2, .LextractEnd
     addiu     $t7, $t7, -0x1
    bnez       $t7, .LtestFlag
     nop
    jal        SysCdromSuspendLzsExtract
     nop
.LtestFlag:
    andi       $v0, $t5, 0x1
    beqz       $v0, .LreadReference
     nop
    lbu        $v0, 0x0($t0)
    addiu      $t0, $t0, 0x1
    sb         $v0, 0x0($t1)
    addiu      $t1, $t1, 0x1
    addiu      $t2, $t2, -0x1
    beqz       $t2, .LextractEnd
     addiu     $t7, $t7, -0x1
    bnez       $t7, .LshiftFlags
     nop
    jal        SysCdromSuspendLzsExtract
     nop
    j          .LshiftFlags
.LreadReference:
     lbu       $a0, 0x0($t0)
    addiu      $t0, $t0, 0x1
    addiu      $t7, $t7, -0x1
    bnez       $t7, .LreadLength
     nop
    jal        SysCdromSuspendLzsExtract
     nop
.LreadLength:
    lbu        $a1, 0x0($t0)
    addiu      $t0, $t0, 0x1
    andi       $v0, $a1, 0xF0
    sll        $v0, $v0, 4
    or         $a0, $a0, $v0
    andi       $v0, $a1, 0xF
    addu       $t3, $t1, $v0
    addiu      $t3, $t3, 0x3
    addiu      $v0, $a0, -0xFEE
    subu       $v1, $t1, $t4
    subu       $v0, $v1, $v0
    andi       $v0, $v0, 0xFFF
    subu       $a3, $t1, $v0
.LfillZeros:
    sltu       $v0, $a3, $t4
    beqz       $v0, .LcopyReference
     nop
    sb         $zero, 0x0($t1)
    addiu      $t1, $t1, 0x1
    j          .LfillZeros
     addiu     $a3, $a3, 0x1
.LcopyReference:
    sltu       $v0, $t1, $t3
    beqz       $v0, .LreferenceDone
     nop
    lbu        $v0, 0x0($a3)
    addiu      $a3, $a3, 0x1
    sb         $v0, 0x0($t1)
    j          .LcopyReference
     addiu     $t1, $t1, 0x1
.LreferenceDone:
    addiu      $t2, $t2, -0x2
    beqz       $t2, .LextractEnd
     addiu     $t7, $t7, -0x1
    bgtz       $t7, .LshiftFlags
     nop
    jal        SysCdromSuspendLzsExtract
     nop
.LshiftFlags:
    sra        $t5, $t5, 1
    addiu      $t6, $t6, -0x1
    j          .LnextFlag
     nop
.LextractEnd:
    jr         $ra
     addu      $v0, $zero, $zero
endlabel SysCdromLzsExtract
