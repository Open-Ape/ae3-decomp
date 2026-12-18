#include "common.h"

/* matching device: keep the base register first in the indexed address. */
static inline void *indexed(void *base, u32 offset)
{
    void *p;
    __asm__("addu %0,%1,%2" : "=r"(p) : "r"(base), "r"(offset));
    return p;
}

void *func_0033FC64(void *, s32);
s32 func_003447B0(s32);
void **func_003447F0(s32 *, s32);
u8 func_00333260(void **, s128, s128, s32, u8);

u8 func_0033FAA0(u8 *self, s32 id, s128 a, s128 b, u8 flag)
{
    if (func_0033FC64(self, id))
        return 0;
    s32 index = func_003447B0(id);
    if (index == -1)
        return 0;
    s32 *base = *(s32 **)(*(u8 **)(self + 4) + 0x40);
    void **obj = func_003447F0(base, id);
    u8 ok = func_00333260(obj, a, b, 0, flag);
    void ***slot = indexed(base, (u32)index * 4);
    if (ok) {
        slot[257] = obj;
        return 1;
    }
    if (obj)
        (*(void (***)(void **))obj)[1](obj);
    return 0;
}
