#include "common.h"

s32 func_0031B5E8(void *);

s32 func_00344E14(u8 *self) {
    u8 *a = *(u8 **)(self + 0x2E4);
    u8 *b = *(u8 **)(a + 4);
    u8 *c = *(u8 **)(b + 4);
    return func_0031B5E8(*(void **)(c + 8));
}
