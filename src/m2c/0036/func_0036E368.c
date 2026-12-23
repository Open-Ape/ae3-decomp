#include "common.h"

typedef struct Hdr {
    struct Hdr *next;
    s32 pad4;
    u32 size;
    s16 magic;
    u8 pad[0x80 - 0xE];
} Hdr;

extern Hdr *D_00744DB8;
extern Hdr *D_00744DB4;
extern s32 D_00698E38;

s32 DIntr(void);
s32 EIntr(void);
s32 func_0036E1C4(Hdr *);
s32 func_0036EE38(void);

void *func_0036E368(u32 nbytes)
{
    s32 r = DIntr();
    u32 nunits = ((nbytes + 0x7F) >> 7) + 1;
    Hdr *prevp = D_00744DB8;
    Hdr *p = prevp->next;

    for (;;) {
        if (p->size < nunits) {
            if (p == D_00744DB8) {
                if (r)
                    EIntr();
                func_0036EE38();
                return 0;
            }
        } else {
            if (p->size == nunits) {
                if (prevp != p)
                    prevp->next = p->next;
            } else {
                Hdr *q = p + nunits;
                *q = *p;
                prevp->next = q;
                q->size = p->size - nunits;
                p->size = nunits;
            }
            p->magic = -0x247;
            func_0036E1C4(p);
            D_00744DB8 = D_00744DB4;
            D_00698E38++;
            if (r)
                EIntr();
            return p + 1;
        }
        prevp = p;
        p = p->next;
    }
}
