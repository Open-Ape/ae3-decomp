#include "asm.h"

/* Motion compensation in Sony's MPEG library: the 16 functions that make the prediction for a macroblock.

   A macroblock is a square of 16 * 16 pixels. It has 16 * 16 samples of brightness (luma) and, at half the resolution,
   8 * 8 samples of each of the two colour components Cb and Cr (chroma). It is predicted from a block of the same size
   in an earlier or later picture. A motion vector points to that block. It counts in half samples, so the block can lie
   between two columns, between two rows, or both, and each predicted sample is then the average of two or four
   samples. A macroblock can also be predicted twice, for example from an earlier and from a later picture; the second
   prediction is then averaged with the first. The three digits in a function's name say which of this it does:

     1..   it averages the result with the prediction that is already at the destination
     .1.   the block lies half a sample to the right
     ..1   the block lies half a row down

     000   a                              a   the sample at the whole position
     001   (a + c + 1) >> 1               b   the one to the right of a
     010   (a + b + 1) >> 1               c   the one below a
     011   (a + b + c + d + 2) >> 2       d   the one below b
     1..   (p + r + 1) >> 1               p   the earlier prediction; r is the result of 0..

   _rix_ is luma and _ri0_ is chroma; what the letters stand for is not known.

   All have the same form, void _rix_000(const MotionParams *params). _getRef0 (mpeg_predict_reference.c) fills in the
   structure and takes the function from one of two tables, Mpeg_LumaPredictors for luma and Mpeg_ChromaPredictors for chroma, with the
   three digits as the index. _doMC (mpeg_motion_compensation.c) calls it. One call makes all rows of a macroblock or,
   where each field or each half has a motion vector of its own, half of them.

   The source. A macroblock of a picture has one byte for each sample: 16 rows of 16 for luma, then 8 rows of 8 for Cb
   and 8 rows of 8 for Cr. The macroblocks of a picture are stored column by column, so the next one in memory is the
   one below. The block that a vector points to can lie across the edges between up to four macroblocks:

   - Left and right: every row is loaded from both macroblocks, through two pointers, and qfsrv takes the bytes that
     begin at `offset` out of the pair. mtsab sets how far qfsrv shifts.
   - Top and bottom: the loop over the rows runs for ROWS rows, up to the edge. Then the pointers skip the rest of the
     macroblock, and the loop runs a second time for the EXTRA_ROWS rows below, if there are any.

   The destination. Luma, Cb and Cr in the same order, but with a halfword for each sample, because the differences
   that mpeg_reconstruct.S adds are signed. A row of luma therefore takes two registers, columns 0 to 7 and 8 to 15.

   The registers, except in _rix_000 and _ri0_000, which say what is different:

     a1, a2   the current row in the left and in the right macroblock
     a3       rows still to do
     t3       whether the rows below the edge are still to do: a mask or, in the chroma functions with ..1, a flag
     t4       in the chroma functions with ..0: whether the Cr block is still to do, a mask as well
     t5       offset
     t6       destination
     t9       the rounding term in every halfword

     luma     t2, t7: the current row    t0, t1: the row above    v0, v1: the result
     chroma   t2: the result    t7: the row above

   The labels: 1 is the loop over the rows, 2 the edge between two macroblocks, 3 the start of a chroma block.

   The rows are counted with addi, which traps on overflow, where the compiler always takes addiu. The count cannot
   overflow. addi is what the assembler makes of `sub` with a constant, and probably that is what the authors
   wrote. */

/* MotionParams, the structure that a0 points to. */
#define DEST 0x00
#define OFFSET 0x04         /* the first column, counted from the left edge of the left macroblock */
#define ROWS 0x08           /* how many rows of the result need nothing from below the edge; can be 0 for ..1 */
#define EXTRA_ROWS 0x0C     /* the other rows; can be 0 */
#define STRIDE 0x10         /* bytes from one row to the next: one row, or two to take the rows of one field */
#define LEFT 0x14           /* the first row in the left macroblock */
#define RIGHT 0x18          /* the same row in the right macroblock */

/* The parts of a macroblock: samples, which are also bytes in the source. */
#define LUMA (16 * 16)
#define CHROMA (8 * 8)
#define MACROBLOCK (LUMA + 2 * CHROMA)

/* The flags in t3 in the chroma functions with ..1. */
#define ROWS_BELOW 0x8000   /* the rows below the edge are still to do */
#define CR_BLOCK 0x0001     /* the Cr block is still to do */


/* The steps that the functions are put together from:

                                         luma                  chroma
           a row of samples              LUMA_ROW              CHROMA_16_COLUMNS, qfsrv, pextlb
     .1.   + the next column             LUMA_ROW_OF_PAIRS     the same, then CHROMA_NEXT_COLUMN, paddh
     ..1   + the row above               LUMA_ADD_ROW_ABOVE    CHROMA_ADD_ROW_ABOVE
           the average from the sum      LUMA_AVERAGE          psrlh
     1..   and the earlier prediction    LUMA_BLEND            CHROMA_BLEND, psrlh
           the rows below the edge       CROSS_EDGE            CROSS_EDGE, or CHROMA_CROSS_EDGE for ..1
           from Cb to Cr                                       CR_POINTERS

   Some macros have the instruction that counts the row in the middle, because that is its place in the original. Where
   a function takes a step in another order or in other registers, the step is written out. */

/* Loads the whole structure but the numbers of rows. */
.macro LOAD_ARGUMENTS stride, offset=t5, dest=t6, left=a1, right=a2
    lw      \dest, DEST(a0)
    lw      \left, LEFT(a0)
    lw      \right, RIGHT(a0)
    lw      \stride, STRIDE(a0)
    lw      \offset, OFFSET(a0)
.endm

/* 1 in every halfword: all bits set, then shifted down until one is left. */
.macro ONES reg
    pnor    \reg, zero, zero
    psrlh   \reg, \reg, 15
.endm

/* Both source pointers one row down. */
.macro NEXT_ROW stride
    addu    a1, a1, \stride
    addu    a2, a2, \stride
.endm

/* to = sum + 1 where sum is above 0. A sum of samples is never negative, so once halved this is the same as sum + 1
   everywhere. */
.macro ROUND_UP to, sum, tmp
    pcgth   \tmp, \sum, zero            /* all bits set where sum is above 0 */
    psrlh   \tmp, \tmp, 15              /* 1 there */
    paddh   \to, \sum, \tmp
.endm

/* At the edge: moves the pointers from the end of this block to the same block in the macroblock below, `skip` bytes
   on, and goes back to `loop` with EXTRA_ROWS as the count. `mask` is -1 the first time and 0 the second time, so the
   test fails if there are no such rows and also when they are done. */
.macro CROSS_EDGE loop, skip, mask=t3, tmp=t2, rows=a3, left=a1, right=a2
    addiu   \left, \left, \skip
    addiu   \right, \right, \skip
    lw      \rows, EXTRA_ROWS(a0)
    and     \tmp, \mask, \rows
    bnez    \tmp, \loop
     move   \mask, zero
.endm

/* t2, t7 = the 16 samples of a row, as halfwords. */
.macro LUMA_ROW
    lq      t2, 0(a1)
    lq      t7, 0(a2)
    qfsrv   v0, t7, t2
    pextlb  t2, zero, v0
    addi    a3, a3, -1
    pextub  t7, zero, v0
.endm

/* row = the 16 bytes that begin at `offset`, columns 0 to 15. next = the bytes after them; only the first of these is
   needed, column 16. */
.macro LUMA_32_COLUMNS left, right, row, next
    lq      \left, 0(a1)
    lq      \right, 0(a2)
    mtsab   t5, 0
    qfsrv   \row, \right, \left
    qfsrv   \next, \left, \right
.endm

/* From these two: columns 1 to 16, as halfwords in the same registers. `one` is a register that holds 1. */
.macro LUMA_NEXT_COLUMN row, next, one
    mtsab   \one, 0
    qfsrv   \next, \next, \row
    pextlb  \row, zero, \next
    pextub  \next, zero, \next
.endm

/* t2, t7 = the 16 samples of a row, each plus the one to its right. */
.macro LUMA_ROW_OF_PAIRS one
    LUMA_32_COLUMNS t2, t7, v0, v1
    pextlb  t2, zero, v0
    addi    a3, a3, -1
    pextub  t7, zero, v0
    LUMA_NEXT_COLUMN v0, v1, \one
    paddh   t2, t2, v0
    paddh   t7, t7, v1
.endm

/* v0, v1 = the current row + the row above. The current row is the row above for the next one. */
.macro LUMA_ADD_ROW_ABOVE
    paddh   v0, t0, t2
    paddh   v1, t1, t7
    por     t0, t2, zero
    por     t1, t7, zero
.endm

/* v0, v1 = the sum in left, right as an average: of 2 samples with shift = 1 and t9 = 1, of 4 with 2 and 2. */
.macro LUMA_AVERAGE left, right, shift
    paddh   v0, \left, t9
    paddh   v1, \right, t9
    psrlh   v0, v0, \shift
    psrlh   v1, v1, \shift
.endm

/* v0, v1 = the average of v0, v1 and the earlier prediction. The left half is rounded with t9, which has to be 1, the
   right half with ROUND_UP; the result is the same. */
.macro LUMA_BLEND
    lq      t2, 0x00(t6)
    lq      t7, 0x10(t6)
    paddh   v0, v0, t2
    paddh   v1, v1, t7
    paddh   t2, v0, t9
    psrlh   v0, t2, 1
    ROUND_UP t2, v1, t2
    psrlh   v1, t2, 1
.endm

/* t0 = the 8 bytes of the left macroblock and the 8 of the right one. `qfsrv t0, t0, t0` then rotates them by
   `offset` bytes. That brings the 8 samples of the row into the low half, and the column after them next to it. */
.macro CHROMA_16_COLUMNS left=a1, right=a2
    ld      t0, 0(\left)
    ld      t1, 0(\right)
    pcpyld  t0, t1, t0
.endm

/* t0 = the 8 samples one column to the right, as halfwords. t8 holds 1. */
.macro CHROMA_NEXT_COLUMN
    mtsab   t8, 0
    qfsrv   t2, zero, t0
    pextlb  t0, zero, t2
.endm

/* t2 = the current row + the row above + the rounding term. The current row is the row above for the next one. */
.macro CHROMA_ADD_ROW_ABOVE
    paddh   t1, t2, t7
    por     t7, t2, zero
    paddh   t2, t1, t9
.endm

/* t2 = the sum of `row` and the earlier prediction, rounded up; the caller halves it. */
.macro CHROMA_BLEND row=t2
    lq      t0, 0(t6)
    paddh   t2, \row, t0
    ROUND_UP t2, t2, t1
.endm

/* CROSS_EDGE for the functions that have flags in t3 instead of a mask. */
.macro CHROMA_CROSS_EDGE loop
    psrah   t2, t3, 15                  /* ROWS_BELOW, the sign of the halfword, as a mask */
    addiu   a1, a1, MACROBLOCK - CHROMA
    lw      a3, EXTRA_ROWS(a0)
    addiu   a2, a2, MACROBLOCK - CHROMA
    and     t2, t2, a3
    bnez    t2, \loop
     andi   t3, t3, 0xFFFF & ~ROWS_BELOW
.endm

/* Sets the pointers to the Cr block, which follows the Cb block. Done after Cr as well, to no effect. */
.macro CR_POINTERS dest=t6, left=a1, right=a2
    lw      \dest, DEST(a0)
    lw      \left, LEFT(a0)
    lw      \right, RIGHT(a0)
    addiu   \dest, \dest, 2 * CHROMA
    addiu   \left, \left, CHROMA
    addiu   \right, \right, CHROMA
.endm


/* Luma, 000: the samples as they are, only widened to halfwords. The offset is in t0, and the mask in t7. */
LEAF(_rix_000)
    LOAD_ARGUMENTS stride=t4, offset=t0
    lw      a3, ROWS(a0)
    mtsab   t0, 0
    sll     t3, t4, 1                   /* the same step in the destination, which has two bytes for each sample */
    li      t7, -1
1:  lq      t0, 0(a1)
    lq      t1, 0(a2)
    addi    a3, a3, -1
    NEXT_ROW t4
    qfsrv   t2, t1, t0                  /* the 16 bytes that begin at `offset` */
    pextlb  t0, zero, t2                /* columns 0 to 7 */
    pextub  t1, zero, t2                /* columns 8 to 15 */
    sq      t0, 0x00(t6)
    sq      t1, 0x10(t6)
    bgtz    a3, 1b
     addu   t6, t6, t3
    CROSS_EDGE 1b, MACROBLOCK - LUMA, mask=t7
    jr      ra
     nop
END(_rix_000)

/* Chroma, 000: the same for 8 samples in a row, first for the Cb block and then for the Cr block.

   Here a1 is the destination, a2 and a3 are the current row in the left and in the right macroblock, and t7 counts the
   rows. t9 is the mask for the rows below the edge. t8 is the same for the Cr block: -1 while it is still to do. */
LEAF(_ri0_000)
    LOAD_ARGUMENTS stride=t5, offset=t4, dest=a1, left=a2, right=a3
    sll     t3, t5, 1
    mtsab   t4, 0
    li      t8, -1
3:  lw      t7, ROWS(a0)
    li      t9, -1
1:  CHROMA_16_COLUMNS left=a2, right=a3
    qfsrv   t1, t0, t0
    pextlb  t0, zero, t1
    sq      t0, 0(a1)
    addi    t7, t7, -1
    addu    a2, a2, t5
    addu    a1, a1, t3
    bgtz    t7, 1b
     addu   a3, a3, t5
    CROSS_EDGE 1b, MACROBLOCK - CHROMA, mask=t9, rows=t7, left=a2, right=a3
    CR_POINTERS dest=a1, left=a2, right=a3
    bnez    t8, 3b
     move   t8, zero
    jr      ra
     nop
END(_ri0_000)

/* Luma, 001: the average of each row and the one below it.

   A row is needed twice, so it stays in t0, t1 after its first use and is the row above for the next one. The first
   row is loaded before the loop and is not in the count, so the count can be 0. */
LEAF(_rix_001)
    LOAD_ARGUMENTS stride=t8
    lw      a3, ROWS(a0)
    ONES    t9
    lq      t0, 0(a1)                   /* the first row, to t0 and t1 */
    sll     t4, t8, 1
    lq      t1, 0(a2)
    mtsab   t5, 0
    qfsrv   t2, t1, t0
    pextlb  t0, zero, t2
    li      t3, -1
    beqz    a3, 2f                      /* the next one is already below the edge */
     pextub t1, zero, t2
1:  NEXT_ROW t8
    LUMA_ROW
    LUMA_ADD_ROW_ABOVE
    LUMA_AVERAGE v0, v1, 1
    sq      v0, 0x00(t6)
    sq      v1, 0x10(t6)
    bgtz    a3, 1b
     addu   t6, t6, t4
2:  CROSS_EDGE 1b, MACROBLOCK - LUMA
    jr      ra
     nop
END(_rix_001)

/* Chroma, 001: the same, with the row above in t7. All chroma functions with ..1 have two flags in t3 in place of the
   two masks that the others keep in two registers. */
LEAF(_ri0_001)
    LOAD_ARGUMENTS stride=t4
    ONES    t9
    li      t3, CR_BLOCK
    sll     t8, t4, 1
    mtsab   t5, 0
3:  lw      a3, ROWS(a0)
    CHROMA_16_COLUMNS
    qfsrv   t0, t0, t0
    ori     t3, t3, ROWS_BELOW
    beqz    a3, 2f
     pextlb t7, zero, t0                /* the first row */
1:  NEXT_ROW t4
    CHROMA_16_COLUMNS
    qfsrv   t0, t0, t0
    pextlb  t2, zero, t0
    addi    a3, a3, -1
    CHROMA_ADD_ROW_ABOVE
    psrlh   t2, t2, 1
    sq      t2, 0(t6)
    bgtz    a3, 1b
     addu   t6, t6, t8
2:  CHROMA_CROSS_EDGE 1b
    CR_POINTERS
    andi    t2, t3, CR_BLOCK
    bnez    t2, 3b
     andi   t3, t3, 0xFFFF & ~CR_BLOCK
    jr      ra
     nop
END(_ri0_001)

/* Luma, 010: the average of each sample and the one to its right. That takes two shifts for each row, by `offset` and
   then by 1 (t8), so mtsab is part of the loop. */
LEAF(_rix_010)
    LOAD_ARGUMENTS stride=t1
    lw      a3, ROWS(a0)
    ONES    t9
    li      t8, 1
    sll     t0, t1, 1
    li      t3, -1
1:  LUMA_ROW_OF_PAIRS one=t8
    LUMA_AVERAGE t2, t7, 1
    sq      v0, 0x00(t6)
    sq      v1, 0x10(t6)
    NEXT_ROW t1
    bgtz    a3, 1b
     addu   t6, t6, t0
    CROSS_EDGE 1b, MACROBLOCK - LUMA, tmp=t4
    jr      ra
     nop
END(_rix_010)

/* Chroma, 010: the same, for the Cb block and then for the Cr block. */
LEAF(_ri0_010)
    LOAD_ARGUMENTS stride=v1
    ONES    t9
    li      t8, 1
    li      t4, -1
    sll     v0, v1, 1
3:  lw      a3, ROWS(a0)
    li      t3, -1
1:  CHROMA_16_COLUMNS
    mtsab   t5, 0
    qfsrv   t0, t0, t0
    pextlb  t1, zero, t0                /* a */
    addi    a3, a3, -1
    NEXT_ROW v1
    CHROMA_NEXT_COLUMN                  /* b */
    paddh   t2, t1, t0
    paddh   t2, t2, t9
    psrlh   t2, t2, 1
    sq      t2, 0(t6)
    bgtz    a3, 1b
     addu   t6, t6, v0
    CROSS_EDGE 1b, MACROBLOCK - CHROMA
    CR_POINTERS
    bnez    t4, 3b
     move   t4, zero
    jr      ra
     nop
END(_ri0_010)

/* Luma, 011: the average of four samples. 010 and 001 together: every row is a row of sums a + b, and the sums of one
   row stay in t0, t1 for the next. */
LEAF(_rix_011)
    LOAD_ARGUMENTS stride=t4
    lw      a3, ROWS(a0)
    ONES    t9
    psllh   t9, t9, 1                   /* 2, for the average of four */
    li      t8, 1
    LUMA_32_COLUMNS t0, t1, t2, t7      /* the first row of sums, to t0 and t1 */
    pextlb  t0, zero, t2
    pextub  t1, zero, t2
    li      t3, -1
    LUMA_NEXT_COLUMN t2, t7, one=t8
    paddh   t0, t0, t2
    beqz    a3, 2f
     paddh  t1, t1, t7
1:  NEXT_ROW t4
    LUMA_ROW_OF_PAIRS one=t8
    LUMA_ADD_ROW_ABOVE
    LUMA_AVERAGE v0, v1, 2
    sq      v0, 0x00(t6)
    sll     t2, t4, 1
    sq      v1, 0x10(t6)
    bgtz    a3, 1b
     addu   t6, t6, t2
2:  CROSS_EDGE 1b, MACROBLOCK - LUMA
    jr      ra
     nop
END(_rix_011)

/* Chroma, 011: the same. The left pointer moves on right after its row is loaded, the right one only at the start of
   the loop, so from one row to the next the left one is a row ahead. */
LEAF(_ri0_011)
    LOAD_ARGUMENTS stride=t4
    ONES    t9
    psllh   t9, t9, 1
    li      t8, 1
    li      t3, CR_BLOCK
3:  lw      a3, ROWS(a0)
    CHROMA_16_COLUMNS
    mtsab   t5, 0
    qfsrv   t0, t0, t0
    pextlb  t1, zero, t0
    addu    a1, a1, t4
    ori     t3, t3, ROWS_BELOW
    CHROMA_NEXT_COLUMN
    beqz    a3, 2f
     paddh  t7, t1, t0                  /* the first row of sums */
1:  addu    a2, a2, t4
    CHROMA_16_COLUMNS
    mtsab   t5, 0
    qfsrv   t0, t0, t0
    pextlb  t1, zero, t0
    addi    a3, a3, -1
    addu    a1, a1, t4
    CHROMA_NEXT_COLUMN
    paddh   t2, t1, t0                  /* a + b */
    CHROMA_ADD_ROW_ABOVE
    sll     t0, t4, 1
    psrlh   t2, t2, 2
    sq      t2, 0(t6)
    bgtz    a3, 1b
     addu   t6, t6, t0
2:  CHROMA_CROSS_EDGE 1b
    CR_POINTERS
    andi    t2, t3, CR_BLOCK
    bnez    t2, 3b
     andi   t3, t3, 0xFFFF & ~CR_BLOCK
    jr      ra
     nop
END(_ri0_011)

/* Luma, 100: 000, averaged with the earlier prediction. The rounding term is made again for every row. */
LEAF(_rix_100)
    LOAD_ARGUMENTS stride=t1
    lw      a3, ROWS(a0)
    sll     t0, t1, 1
    li      t3, -1
    mtsab   t5, 0
1:  lq      t2, 0(a1)
    lq      t7, 0(a2)
    qfsrv   v0, t7, t2
    pextlb  t2, zero, v0
    pextub  t7, zero, v0
    lq      v0, 0x00(t6)                /* the earlier prediction */
    lq      v1, 0x10(t6)
    paddh   v0, v0, t2
    paddh   v1, v1, t7
    ONES    t9                          /* LUMA_BLEND, with t9 for both halves */
    paddh   t2, v0, t9
    psrlh   v0, t2, 1
    paddh   t2, v1, t9
    psrlh   v1, t2, 1
    sq      v0, 0x00(t6)
    sq      v1, 0x10(t6)
    addi    a3, a3, -1
    addu    a1, a1, t1
    addu    t6, t6, t0
    bgtz    a3, 1b
     addu   a2, a2, t1
    CROSS_EDGE 1b, MACROBLOCK - LUMA, tmp=t4
    jr      ra
     nop
END(_rix_100)

/* Chroma, 100: the same, but without a rounding term in t9: CHROMA_BLEND makes it from the sum. */
LEAF(_ri0_100)
    LOAD_ARGUMENTS stride=v1
    li      t4, -1
    sll     v0, v1, 1
    mtsab   t5, 0
3:  lw      a3, ROWS(a0)
    li      t3, -1
1:  CHROMA_16_COLUMNS
    qfsrv   t0, t0, t0
    pextlb  t1, zero, t0
    addi    a3, a3, -1
    NEXT_ROW v1
    CHROMA_BLEND row=t1
    psrlh   t2, t2, 1
    sq      t2, 0(t6)
    bgtz    a3, 1b
     addu   t6, t6, v0
    CROSS_EDGE 1b, MACROBLOCK - CHROMA
    CR_POINTERS
    bnez    t4, 3b
     move   t4, zero
    jr      ra
     nop
END(_ri0_100)

/* Luma, 101: 001, averaged with the earlier prediction. */
LEAF(_rix_101)
    LOAD_ARGUMENTS stride=t4
    lw      a3, ROWS(a0)
    ONES    t9
    lq      t0, 0(a1)
    lq      t1, 0(a2)
    mtsab   t5, 0
    qfsrv   t2, t1, t0
    sll     t8, t4, 1
    pextlb  t0, zero, t2
    li      t3, -1
    beqz    a3, 2f
     pextub t1, zero, t2
1:  NEXT_ROW t4
    LUMA_ROW
    LUMA_ADD_ROW_ABOVE
    LUMA_AVERAGE v0, v1, 1
    LUMA_BLEND
    sq      v0, 0x00(t6)
    sq      v1, 0x10(t6)
    bgtz    a3, 1b
     addu   t6, t6, t8
2:  CROSS_EDGE 1b, MACROBLOCK - LUMA
    jr      ra
     nop
END(_rix_101)

/* Chroma, 101: the same. */
LEAF(_ri0_101)
    LOAD_ARGUMENTS stride=t4
    ONES    t9
    li      t3, CR_BLOCK
    sll     t8, t4, 1
    mtsab   t5, 0
3:  lw      a3, ROWS(a0)
    CHROMA_16_COLUMNS
    qfsrv   t0, t0, t0
    ori     t3, t3, ROWS_BELOW
    beqz    a3, 2f
     pextlb t7, zero, t0
1:  NEXT_ROW t4
    CHROMA_16_COLUMNS
    qfsrv   t0, t0, t0
    pextlb  t2, zero, t0
    addi    a3, a3, -1
    CHROMA_ADD_ROW_ABOVE
    psrlh   t2, t2, 1
    CHROMA_BLEND
    psrlh   t2, t2, 1
    sq      t2, 0(t6)
    bgtz    a3, 1b
     addu   t6, t6, t8
2:  CHROMA_CROSS_EDGE 1b
    CR_POINTERS
    andi    t2, t3, CR_BLOCK
    bnez    t2, 3b
     andi   t3, t3, 0xFFFF & ~CR_BLOCK
    jr      ra
     nop
END(_ri0_101)

/* Luma, 110: 010, averaged with the earlier prediction. */
LEAF(_rix_110)
    LOAD_ARGUMENTS stride=t1
    lw      a3, ROWS(a0)
    ONES    t9
    li      t8, 1
    sll     t0, t1, 1
    li      t3, -1
1:  LUMA_ROW_OF_PAIRS one=t8
    LUMA_AVERAGE t2, t7, 1
    LUMA_BLEND
    sq      v0, 0x00(t6)
    sq      v1, 0x10(t6)
    NEXT_ROW t1
    bgtz    a3, 1b
     addu   t6, t6, t0
    CROSS_EDGE 1b, MACROBLOCK - LUMA, tmp=t4
    jr      ra
     nop
END(_rix_110)

/* Chroma, 110: the same. */
LEAF(_ri0_110)
    LOAD_ARGUMENTS stride=v1
    ONES    t9
    li      t8, 1
    li      t4, -1
    sll     v0, v1, 1
3:  lw      a3, ROWS(a0)
    li      t3, -1
1:  CHROMA_16_COLUMNS
    mtsab   t5, 0
    qfsrv   t0, t0, t0
    pextlb  t1, zero, t0
    addi    a3, a3, -1
    NEXT_ROW v1
    CHROMA_NEXT_COLUMN
    paddh   t2, t1, t0
    paddh   t2, t2, t9
    psrlh   t2, t2, 1
    CHROMA_BLEND
    psrlh   t2, t2, 1
    sq      t2, 0(t6)
    bgtz    a3, 1b
     addu   t6, t6, v0
    CROSS_EDGE 1b, MACROBLOCK - CHROMA
    CR_POINTERS
    bnez    t4, 3b
     move   t4, zero
    jr      ra
     nop
END(_ri0_110)

/* Luma, 111: 011, averaged with the earlier prediction. Here t4 holds the 1 for the next column.

   The original has a mistake here. The two averages need different rounding terms, 2 and 1, and share t9 for them. It
   is set to 2 before the loop and to 1 inside, but never back to 2. So from the second row on, the average of four
   samples is (a + b + c + d + 1) >> 2, which is 1 too low when the sum divided by 4 has the remainder 2. The chroma
   function below makes the 1 in another register (ROUND_UP) and is right in every row. */
LEAF(_rix_111)
    LOAD_ARGUMENTS stride=t8
    lw      a3, ROWS(a0)
    ONES    t9
    psllh   t9, t9, 1
    li      t4, 1
    LUMA_32_COLUMNS t0, t1, t2, t7
    pextlb  t0, zero, t2
    pextub  t1, zero, t2
    li      t3, -1
    LUMA_NEXT_COLUMN t2, t7, one=t4
    paddh   t0, t0, t2
    beqz    a3, 2f
     paddh  t1, t1, t7
1:  NEXT_ROW t8
    LUMA_ROW_OF_PAIRS one=t4
    LUMA_ADD_ROW_ABOVE
    LUMA_AVERAGE v0, v1, 2              /* needs t9 = 2, which is so only in the first row */
    lq      t2, 0x00(t6)
    lq      t7, 0x10(t6)
    paddh   v0, v0, t2
    paddh   v1, v1, t7
    ONES    t9                          /* as in _rix_100, but here the 2 is lost */
    paddh   t2, v0, t9
    psrlh   v0, t2, 1
    paddh   t2, v1, t9
    psrlh   v1, t2, 1
    sq      v0, 0x00(t6)
    sll     t2, t8, 1
    sq      v1, 0x10(t6)
    bgtz    a3, 1b
     addu   t6, t6, t2
2:  CROSS_EDGE 1b, MACROBLOCK - LUMA
    jr      ra
     nop
END(_rix_111)

/* Chroma, 111: 011, averaged with the earlier prediction. */
LEAF(_ri0_111)
    LOAD_ARGUMENTS stride=t4
    ONES    t9
    psllh   t9, t9, 1
    li      t8, 1
    li      t3, CR_BLOCK
3:  lw      a3, ROWS(a0)
    CHROMA_16_COLUMNS
    mtsab   t5, 0
    qfsrv   t0, t0, t0
    pextlb  t1, zero, t0
    addu    a1, a1, t4
    ori     t3, t3, ROWS_BELOW
    CHROMA_NEXT_COLUMN
    beqz    a3, 2f
     paddh  t7, t1, t0
1:  addu    a2, a2, t4
    CHROMA_16_COLUMNS
    mtsab   t5, 0
    qfsrv   t0, t0, t0
    pextlb  t1, zero, t0
    addi    a3, a3, -1
    addu    a1, a1, t4
    CHROMA_NEXT_COLUMN
    paddh   t2, t1, t0
    CHROMA_ADD_ROW_ABOVE
    psrlh   t2, t2, 2
    CHROMA_BLEND
    sll     t0, t4, 1
    psrlh   t2, t2, 1
    sq      t2, 0(t6)
    bgtz    a3, 1b
     addu   t6, t6, t0
2:  CHROMA_CROSS_EDGE 1b
    CR_POINTERS
    andi    t2, t3, CR_BLOCK
    bnez    t2, 3b
     andi   t3, t3, 0xFFFF & ~CR_BLOCK
    jr      ra
     nop
END(_ri0_111)
