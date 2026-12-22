#include "common.h"
#include "m2c_macros.h"

s32 func_0033EA88();                                /* extern */
s32 func_0033EC34(void *);                          /* extern */
s32 func_0033ECA0(void *);                          /* extern */
s32 func_0033ECE4(void *, M2C_UNK);                 /* extern */

s32 func_0033F5BC(void *arg0) {
    if ((M2C_FIELD(arg0, s32 *, 0x840) ^ 0xF) != 0) {
        if (func_0033EA88(arg0) != 0) {
            return func_0033ECA0(arg0);
        }
        if (func_0033EC34(arg0) != 0) {
            return func_0033ECE4(arg0, 0);
        }
        return 0;
    }
    return 0;
}
