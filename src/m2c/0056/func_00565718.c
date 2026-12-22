#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */
M2C_UNK func_0030FFD0();             /* extern */
s32 func_0056577C(); /* static */

s32 func_00565718(void *arg0, s32 arg1) {
    s32 ret;
    s32 *p8 = (s32 *)((u8 *)arg0 + 8);

    if (*p8 == 0) {
        return 2;
    }
    ret = func_0056577C(p8, arg0, (u8 *)arg0 + 0x10, arg1);
    if (ret != 0) {
        func_0030FFD0(M2C_FIELD(arg0, M2C_UNK ***, 4), 0);
    }
    return ret;
}
