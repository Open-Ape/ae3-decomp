#include "common.h"

/* Heap block header (128 bytes), shared with the malloc func_0036E368 and the free func_0036E8B8. The name and file
 * fields are the ones func_0036E178 writes. */
typedef struct Header {
    struct Header *next;
    struct Header *prev;
    u32 size;
    u16 magic;
    u8 padE[0x40 - 0xE];
    char name[0x20];
    char *file;
    u8 pad64[0x80 - 0x64];
} Header;

extern Header *D_00744DB4;
extern Header *D_00744DB8;

s32 DIntr(void);
void func_0043FBF0(void);
void *func_0036E178(void *, char *, char *);
void *func_0036E368(u32);
void func_0036E8B8(void *);
void *memcpy(void *, const void *, u32);

/* Heap realloc (K&R-style allocator): give the tail back when shrinking, take units from a free block that directly
 * follows when growing, otherwise move the data to a new block. */
void *func_0036E4A0(void *ap, u32 nbytes)
{
    s32 intr = DIntr();
    Header *bp = (Header *)ap - 1;
    Header *p, *q, *follow;
    u32 nunits, total, rest;
    void *moved;

    if (!bp) {
        if (intr)
            func_0043FBF0();
        return 0;
    }
    if (nbytes == 0) {
        if (intr)
            func_0043FBF0();
        func_0036E8B8(ap);
        return 0;
    }
    nunits = ((nbytes + 0x7F) >> 7) + 1;
    if (((Header *)ap)[-1].size != nunits) {
        if (nunits < ((Header *)ap)[-1].size) {
            q = bp + nunits;
            q->size = ((Header *)ap)[-1].size - nunits;
            ((Header *)ap)[-1].size = nunits;
            q->magic = 0x7531;
            for (p = D_00744DB8; !(p < q && q < p->next); p = p->next)
                if (p >= p->next && (p < q || q < p->next))
                    break;
            if (q + q->size == p->next) {
                q->size += p->next->size;
                q->next = p->next->next;
                q->prev = p->next->prev;
            } else
                q->next = p->next;
            p->next = q;
            D_00744DB8 = D_00744DB4;
        } else {
            for (p = D_00744DB8; !(p < bp && bp < p->next); p = p->next)
                if (p >= p->next && (p < bp || bp < p->next))
                    break;
            follow = bp + bp->size;
            if (follow != p->next)
                goto move;
            total = bp->size + follow->size;
            if (total == nunits) {
                bp->size = nunits;
                p->next = follow->next;
            } else if (nunits < total) {
                rest = total - nunits;
                bp->size = nunits;
                q = bp + nunits;
                *q = *follow;
                p->next = q;
                q->size = rest;
            } else {
            move:
                moved = func_0036E368(nbytes);
                memcpy(moved, ap, bp->size * sizeof(Header) - sizeof(Header));
                func_0036E178(moved, bp->name, bp->file);
                func_0036E8B8(ap);
                ap = moved;
            }
        }
        D_00744DB8 = D_00744DB4;
    }
    if (intr)
        func_0043FBF0();
    return ap;
}
