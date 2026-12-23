#include "asm.h"

/* The last step of motion compensation in Sony's MPEG library: writing a finished macroblock into the picture. _doMC
   (mpeg_motion_compensation.c) calls one of these two functions for each macroblock, after the functions in
   mpeg_motion.S have made its prediction, if it has one:

     _copyAddRefImage   prediction + decoded differences
     _copyRefImage      one of the two alone: the decoded samples of an intra macroblock, or a prediction for which no
                        differences were coded

   The picture has a byte for each sample. The decoded data and the prediction have a signed halfword, because a
   difference can be negative and a sum can leave the range of a sample; the result is limited to 0 ... 255. All three
   hold the samples in the same order, 256 of luma, 64 of Cb, 64 of Cr, so the loops need not tell them apart.

   Both loops count with addi, which traps on overflow, where the compiler always takes addiu. The count cannot
   overflow. addi is what the assembler makes of `sub` with a constant, and probably that is what the authors
   wrote. */

#define MACROBLOCK 384      /* samples: 16 * 16 of luma, 8 * 8 of Cb, 8 * 8 of Cr */
#define CHUNK 64            /* samples in one round of the loops: 8 quadwords of halfwords give 4 of bytes */
#define SAMPLE_MAX 255

/* Limits the eight halfwords in `reg` to 0 ... SAMPLE_MAX. v1 has SAMPLE_MAX in every halfword. */
.macro CLAMP reg
    pminh   \reg, \reg, v1
    pmaxh   \reg, \reg, zero
.endm

/* void _copyAddRefImage(void *output, const void *prediction, const void *differences): adds the differences to the
   prediction and stores the macroblock at `output`. All three addresses are multiples of 16.

   t0 to t7 take the 64 sums. The prediction goes through t9, a quadword at a time; after the first, each one is
   loaded a few instructions before its add, while the sums before it are still being limited. */
LEAF(_copyAddRefImage)
    li      v0, MACROBLOCK / 16             /* quadwords to write */
    la      t2, sample_max
    lq      v1, 0(t2)
1:  lq      t0, 0x00(a2)
    addi    v0, v0, -(CHUNK / 16)
    lq      t1, 0x10(a2)
    lq      t2, 0x20(a2)
    lq      t3, 0x30(a2)
    lq      t4, 0x40(a2)
    lq      t5, 0x50(a2)
    lq      t6, 0x60(a2)
    lq      t7, 0x70(a2)
    lq      t9, 0x00(a1)
    paddh   t0, t0, t9
    lq      t9, 0x10(a1)
    CLAMP   t0
    paddh   t1, t1, t9
    lq      t9, 0x20(a1)
    CLAMP   t1
    ppacb   t1, t1, t0                      /* the low bytes of 16 halfwords: samples 0 to 15 */
    paddh   t2, t2, t9
    pminh   t2, t2, v1
    lq      t9, 0x30(a1)
    pmaxh   t2, t2, zero
    paddh   t3, t3, t9
    lq      t9, 0x40(a1)
    CLAMP   t3
    ppacb   t3, t3, t2                      /* 16 to 31 */
    paddh   t4, t4, t9
    lq      t9, 0x50(a1)
    CLAMP   t4
    paddh   t5, t5, t9
    lq      t9, 0x60(a1)
    CLAMP   t5
    ppacb   t5, t5, t4                      /* 32 to 47 */
    paddh   t6, t6, t9
    lq      t9, 0x70(a1)
    CLAMP   t6
    sq      t1, 0x00(a0)
    paddh   t7, t7, t9
    CLAMP   t7
    ppacb   t7, t7, t6                      /* 48 to 63 */
    sq      t3, 0x10(a0)
    sq      t5, 0x20(a0)
    sq      t7, 0x30(a0)
    addiu   a1, a1, 2 * CHUNK
    addiu   a0, a0, CHUNK
    bnez    v0, 1b
     addiu  a2, a2, 2 * CHUNK
    jr      ra
     nop
END(_copyAddRefImage)

/* void _copyRefImage(void *output, const void *samples): stores a macroblock of signed halfwords at `output`, limited
   to the range of a sample. Both addresses are multiples of 16.

   The upper limit for both functions, sample_max, lies in the code between the loop and the return, and nothing jumps
   over it. When the loop ends, the processor runs through these 16 bytes. Taken as instructions they are four shifts
   (dsra32) that put their result in register zero, so they do nothing. A likely reason for the odd place: the function
   was a block of assembly in a C file, with the constant at its end, and the compiler put the return after it. */
LEAF(_copyRefImage)
    li      v0, MACROBLOCK / 16             /* quadwords to write */
    la      t2, sample_max
    lq      v1, 0(t2)
1:  lq      t0, 0x00(a1)
    addi    v0, v0, -(CHUNK / 16)
    move    t9, a1
    addiu   a1, a1, 2 * CHUNK
    lq      t1, 0x10(t9)
    lq      t2, 0x20(t9)
    lq      t3, 0x30(t9)
    lq      t4, 0x40(t9)
    lq      t5, 0x50(t9)
    lq      t6, 0x60(t9)
    lq      t7, 0x70(t9)
    CLAMP   t0
    CLAMP   t1
    ppacb   t1, t1, t0
    CLAMP   t2
    CLAMP   t3
    ppacb   t3, t3, t2
    CLAMP   t4
    CLAMP   t5
    ppacb   t5, t5, t4
    CLAMP   t6
    CLAMP   t7
    ppacb   t7, t7, t6
    sq      t1, 0x00(a0)
    sq      t3, 0x10(a0)
    sq      t5, 0x20(a0)
    sq      t7, 0x30(a0)
    bnez    v0, 1b
     addiu  a0, a0, CHUNK
    nop                         /* lq needs sample_max at a multiple of 16; the function begins 8 bytes after one */
sample_max:
    .rept   8
    .half   SAMPLE_MAX
    .endr
    jr      ra
     nop
END(_copyRefImage)
