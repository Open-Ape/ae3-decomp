#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00627718();                    /* extern */

s32 *func_005B47D0(s32 *first, s32 *last, s32 *result) {
    s32 n;
    for (n = last - first; n > 0; --n) {
        func_00627718(result, first);
        ++first;
        ++result;
    }
    return result;
}
