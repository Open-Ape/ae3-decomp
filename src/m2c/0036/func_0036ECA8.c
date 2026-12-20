#include "common.h"

/* Each free-list unit spans 128 bytes, with a size in units at offset 8. */
typedef struct Header {
    struct Header *next;
    u32 pad4;
    s32 size;
    u8 pad[0x74];
} Header;
extern Header *D_00744DB8;
s32 DIntr(void);
s32 func_0043FBF0(void);
s32 func_0036EC30(void);

s32 func_0036ECA8(void *ap)
{
    s32 intr = DIntr();
    Header *bp = (Header *)ap - 1;
    Header *p;
    s32 n;
    s32 r;

    for (p = D_00744DB8; !(bp > p && bp < p->next); p = p->next)
        if (p >= p->next && (bp > p || bp < p->next))
            break;

    /* matching device: keep the original length in t4 while forming the merged length. */
    register s32 length asm("t4") = bp->size;
    n = length;
    if (bp + length == p->next)
        n += p->next->size;

    if (intr)
        func_0043FBF0();
    n = (n << 7) - 128;
    r = func_0036EC30();
    return r < n ? n : r;
}
