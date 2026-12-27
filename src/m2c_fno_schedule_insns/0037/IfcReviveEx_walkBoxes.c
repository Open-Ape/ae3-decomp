#include "common.h"

/* The inner range starts at offset 0x20 and advances in 32-byte steps. */
typedef struct {
    u8 pad[0x20];
    u8 *first;
    u8 *last;
} Block;

typedef struct {
    Block **first;
    Block **last;
} Blocks;

/* Goes through all boxes of all points without doing anything, probably a leftover of a test; called at the end of the
 * start. */
/* matching device: -fno-schedule-insns keeps the pointer copy after the spill. */
void IfcReviveEx_walkBoxes(Blocks **self)
{
    Block **it;
    for (it = (*self)->first; it != (*self)->last; ++it) {
        /* matching device: retain the iterator spill even though the loop body is empty. */
        u8 *volatile current = NULL;
        /* matching device: keep the block in t5 across the inner loop. */
        register Block *block asm("t5") = *it;
        /* matching device: t7 carries the next address into the loop. */
        register u8 *next asm("t7") = block->first;
        for (;;) {
            current = next;
            u8 *cursor = next;
            /* matching device: separate the comparison cursor from the next address. */
            __asm__("" : "+r"(cursor));
            if (cursor == block->last)
                break;
            next = cursor + 32;
        }
    }
}
