#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
s32 func_005608D0(void *arg0, void *arg1, s32 *arg2, s32 arg3); /* static */

s32 func_00560888(void *arg0, s32 arg1) {
    if (M2C_FIELD(arg0, s32 *, 0x18) != 0) {
        if (M2C_FIELD(arg0, s32 *, 0x1C) != 0) {
            return func_005608D0(arg0 + 8, arg0, arg0 + 0x10, arg1);
        }
        return 0;
    }
    return 0;
}
