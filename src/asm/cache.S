#include "asm.h"

#define LINE_SIZE   64                  /* a line of the data cache */
#define LINE_SHIFT  6
#define LINE_MASK   0xFFFFFFC0          /* address of a byte -> address of its line */
#define GROUP       8                   /* lines per round of the main loop */
#define GROUP_SHIFT 3

/* Operation of the cache instruction: if the line with this address is in the data cache, write it back to memory in
   case it was changed, and drop it from the cache. */
#define DHWBIN 0x18

/* Does that for line number `n`, counted from t0. The EE wants a sync.l before and after such a cache instruction. This
   is the one before. It is also the one after the previous line, so only the last line of a loop needs another. */
    .macro  write_line n
    sync.l
    cache   DHWBIN, \n * LINE_SIZE(t0)
    .endm

/* void sceSifWriteBackDCache(void *start, int size): gets `size` bytes from `start` on out of the data cache. What was
   changed there is written to main memory, and the lines are dropped.

   What goes to the IOP or comes from it is moved by DMA, which works on main memory and passes the cache by. So this is
   called for a buffer that is about to be sent and, in spite of the name, also for one that is about to be filled: a
   line of it that stayed in the cache would hide the new data.

   All lines that hold a byte of the range are handled, also one that begins before it or ends behind it. First come the
   lines that do not fill a group of eight, one by one, then the groups. Nothing happens if `size` is 0 or negative. */
LEAF(sceSifWriteBackDCache)
    li      t9, LINE_MASK
    blez    a1, done
     addu   t2, a0, a1
    and     t0, a0, t9                  /* t0 = first line */
    addiu   t2, t2, -1
    and     t1, t2, t9                  /* t1 = last line */
    subu    t2, t1, t0
    srl     t3, t2, LINE_SHIFT
    addiu   t3, t3, 1                   /* t3 = number of lines */
    andi    t1, t3, GROUP - 1           /* t1 = lines outside the groups */
    beqz    t1, groups
     srl    t2, t3, GROUP_SHIFT         /* t2 = number of groups */

next_line:
    write_line 0
    sync.l
    nop                                 /* most likely because the EE can leave a loop of six instructions too early */
    addiu   t1, t1, -1
    bgtz    t1, next_line
     addiu  t0, t0, LINE_SIZE

groups:
    beqz    t2, done
next_group:                             /* the loop begins with the instruction in the delay slot */
     addiu  t2, t2, -1
    write_line 0
    write_line 1
    write_line 2
    write_line 3
    write_line 4
    write_line 5
    write_line 6
    write_line 7
    sync.l
    bgtz    t2, next_group
     addiu  t0, t0, GROUP * LINE_SIZE

done:
    jr      ra
     nop
    jr      ra                          /* cannot be reached; its delay slot would lie in the next function */
END(sceSifWriteBackDCache)
