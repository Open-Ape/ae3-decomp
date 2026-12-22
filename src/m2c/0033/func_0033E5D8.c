#include "common.h"
#include "m2c_macros.h"

void *func_0033CD88(s32, M2C_UNK);                /* extern */
M2C_UNK func_0033E304(s32);                         /* extern */
M2C_UNK func_0033E60C();                            /* extern */

void *func_0033E5D8(s32 arg0) {
    func_0033E60C(arg0);
    func_0033E304(arg0);
    return func_0033CD88(arg0, 8);
}
