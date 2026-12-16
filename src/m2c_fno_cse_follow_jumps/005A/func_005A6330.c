/* matching device: -fno-cse-follow-jumps preserves the instruction order. */
#include "common.h"

extern f32 *D_00697CF4;
int func_00350988(void);
f32 func_00345160(void *);

f32 func_005A6330(u8 *p)
{
    s32 k = func_00350988();
    s32 idx = 0;
    if (k == 3) {
        idx = 2;
    } else if (k == 6) {
        idx = (func_00345160(*(void **)(p + 0x20)) >= 0.98f) ? 2 : 0;
        idx = idx ? 4 : 0;
    }
    return D_00697CF4[idx];
}
