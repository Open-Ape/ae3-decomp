#include "common.h"

/* Layouts inferred from the count load and the two allocation results. */
struct State {
    u8 pad[0xC];
    s32 count;
};

struct Buffer {
    u8 pad[0x44];
    void *first;
    void *second;
};

extern struct State *D_006A59F8;
extern char D_006C3FB0[], D_006C3FD0[], D_006C3FE0[];
s32 func_0036EDAC(s32 size, void *, void *);
void func_00115008(u8 *);

void func_00114F08(struct Buffer *self)
{
    /* matching device: retain the short entry loop with -fno-schedule-insns. */
    u32 n = 0;
    do {
        n--;
    } while (n != (u32)-1);

    char *saved;
    /* matching device: set up the allocation name in a1 before forming both file pointers. */
    register char *name asm("a1") = D_006C3FD0;
    char *file = D_006C3FB0;
    s32 bytes = D_006A59F8->count * 0x18;

    /* matching device: keep the high half in a saved register and add the low half twice.
       The memory operand supplies the second address without reading the string. */
    asm("la %0,%1" : "=r"(saved) : "m"(D_006C3FB0[0])
        : "t0", "t1", "t2", "t3", "t4", "t5", "t6", "a3", "v0", "v1");
    self->first = (void *)func_0036EDAC(bytes, name, file);
    s32 count = D_006A59F8->count;
    self->second = (void *)func_0036EDAC(count, D_006C3FE0, saved);
    func_00115008((u8 *)self);
}
