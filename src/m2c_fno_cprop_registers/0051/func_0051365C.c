/* matching device: -Os -G0 -fno-cprop-registers preserves register allocation and scheduling. */
#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"

/* The range at 0x8C holds object pointers. The key occupies the next two quadwords. */
typedef s32 (*Method)(void *, s32);
s32 func_0051365C(void *self, void *key, s32 arg)
{
    /* matching device: hold the start in t7 for the empty-range check. */
    register void **start asm("t7") = M2C_FIELD(self, void ***, 0x8C);
    /* matching device: keep the initial end separate from the loop limit. */
    register void **end asm("t6") = M2C_FIELD(self, void ***, 0x90);
    void **cur;
    void **next;
    /* matching device: preserve the iterator's stack slot on each advance. */
    void **volatile slot;
    void **finish = end;
    slot = start;
    cur = start;
    if (start != end) {
        do {
            void *obj = *cur;
            s32 equal = 0;
            if (EQ128(M2C_FIELD(obj, u128 *, 0x10), M2C_FIELD(key, u128 *, 0)))
                equal = EQ128(M2C_FIELD(obj, u128 *, 0x20), M2C_FIELD(key, u128 *, 0x10)) != 0;
            if ((u8)equal)
                return M2C_FIELD(M2C_FIELD(obj, void **, 0), Method *, 0x10)(obj, arg);
            next = cur + 1;
            slot = next;
            cur = next;
        } while (next != finish);
    }
    return 0;
}
