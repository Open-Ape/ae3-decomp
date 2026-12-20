#include "common.h"

/* The loop visits four pointers beginning at byte 0x3C. */
extern "C" s32 func_0024F294(void *, u8);

extern "C" bool func_00252170(u8 *self, u8 flag)
{
    bool any = false;
    s32 count = 0;
    /* matching device: -fno-strength-reduce keeps the scaled index in the loop. */
    for (s32 i = 0; i < 4; ++i) {
        void *entry = *(void **)(self + (i << 2) + 0x3C);
        if (entry) {
            any |= func_0024F294(entry, flag);
            ++count;
        }
    }
    if (!count)
        any = true;
    return any;
}
