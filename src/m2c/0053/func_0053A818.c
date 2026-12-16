#include "common.h"
#include "m2c_macros.h"
s32 func_0038BEE0();
s32 func_0038BEF8();
extern M2C_UNK D_006925C8;

s32 func_0053A818(s32 base, s32 start, s32 direction) {
    s32 count;
    s32 forward;
    s32 offset;
    s32 index;

    count = 0;
    forward = direction & 0xFF;
    if (forward != 0) {
        index = func_0038BEE0(&D_006925C8, start, 1, 6, 0);
    } else {
        index = func_0038BEF8(&D_006925C8, start, 1, 0, 6);
    }
    offset = index * 4;
    while (M2C_FIELD((offset + base), s32 *, 0x30) != 2) {
        if (forward != 0) {
            index = func_0038BEE0(&D_006925C8, index, 1, 6, 0);
        } else {
            index = func_0038BEF8(&D_006925C8, index, 1, 0, 6);
        }
        offset = index * 4;
        count += 1;
    }
    return count + 1;
}
