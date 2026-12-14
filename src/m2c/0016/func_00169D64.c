#include "common.h"

s32 func_00162078(void *, void *, void *);
s32 func_00166380(void *, void *, void *);

s32 func_00169D64(void *self, void *a1, void *a2)
{
    s32 ret;

    if (func_00162078(self, a1, a2) & 0x8000) {
        ret = func_00166380((u8 *)self + 0x380, a1, a2) ? 0 : 0x8000;
    } else {
        ret = 0;
    }
    return ret;
}
