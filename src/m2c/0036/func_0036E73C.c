#include "common.h"

/* Inferred heap header shared with func_0036E7F4. */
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
s32 func_0043FBF0(void);

void *func_0036E73C(u32 bytes)
{
    s32 intr = DIntr();
    u32 units = ((bytes + 0x7FU) >> 7) + 1;
    Header *p = D_00744DB8->next;
    while (p->next != D_00744DB4)
        p = p->next;
    if (p->size < units) {
        D_00744DBC = 0;
        if (intr)
            func_0043FBF0();
        return 0;
    }
    p->size -= units;
    p += p->size;
    p->size = units;
    p->magic = -0x247;
    D_00744DBC = (s32)p;
    if (intr)
        func_0043FBF0();
    return p + 1;
}
