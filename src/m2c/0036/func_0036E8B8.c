#include "common.h"

typedef struct Header {
    struct Header *next;
    s32 pad4;
    u32 size;
    u16 magic;
    u8 padE[0x80 - 0xE];
} Header;

extern Header *D_00744DB4;
extern Header *D_00744DB8;
extern s32 D_00698E3C;
s32 DIntr(void);
s32 EIntr(void);
s32 func_0036E22C(Header *);

void func_0036E8B8(void *ap)
{
    s32 intr = DIntr();
    Header *bp = (Header *)ap - 1;
    Header *p;

    if (ap) {
        *(u16 *)((u8 *)ap - 0x74) = 0x7531;
        func_0036E22C(bp);
        for (p = D_00744DB8; !(p < bp && bp < p->next); p = p->next)
            if (p >= p->next && (p < bp || bp < p->next))
                break;
        if (bp + bp->size == p->next) {
            bp->size += p->next->size;
            bp->next = p->next->next;
        } else
            bp->next = p->next;
        if (p + p->size == bp) {
            p->size += bp->size;
            p->next = bp->next;
        } else
            p->next = bp;
        D_00744DB8 = D_00744DB4;
        D_00698E3C++;
    }
    if (intr)
        EIntr();
}
