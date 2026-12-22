#include "common.h"
#include "m2c_macros.h"

s32 *func_00101584();                            /* extern */
s32 *func_0044E280();                            /* extern */
M2C_UNK func_00515B70();      /* extern */

s32 *func_00101584();
s32 *func_0044E280();

static inline s32 *alloc_00101584(s32 n) {
    s32 *p = func_00101584(n);
    if (p == NULL) p = func_0044E280(n);
    return p;
}

s32 func_00516178(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 *p;

    if (arg1 != 0) {
        p = alloc_00101584(arg1 * 16);
    } else {
        p = 0;
    }
    func_00515B70(arg2, arg3, p, 0);
    return (s32) p;
}
