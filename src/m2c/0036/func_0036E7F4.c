#include "common.h"

/* Heap free into the last block (K&R-style allocator, same Header as func_0036E8B8 / func_0036E368):
 * walk to the block whose next is D_00744DB4, then either grow it (bp directly follows it) or append bp. */

typedef struct Header {
    struct Header *next;
    struct Header *prev;
    u32 size;
    s16 magic;
    u8 padE[0x80 - 0xE];
} Header;

extern Header *D_00744DB4;
extern Header *D_00744DB8;
extern s32 D_00744DBC;
s32 DIntr(void);
s32 EIntr(void);

void func_0036E7F4(void *ap)
{
    s32 intr = DIntr();
    Header *bp = (Header *)ap - 1;
    Header *p;

    D_00744DBC = 0;
    p = D_00744DB8->next;
    while (p->next != D_00744DB4)
        p = p->next;
    if (p + p->size == bp) {
        p->size += bp->size;
    } else {
        p->next = bp;
        bp->next = D_00744DB4;
        bp->prev = p;
        bp->magic = 0x7531;
    }
    if (intr)
        EIntr();
}
