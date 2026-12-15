#include "common.h"

typedef void (*Callback)(void *, void *, u8 *, u8 *, u8 *);
extern Callback D_00720258[];

void func_003ABA60(void *self, u8 *base, int i)
{
    u8 *p = base + i * 16;
    Callback fn = D_00720258[i];
    fn(self, self, p, p + 0x30, p + 0x60);
}
