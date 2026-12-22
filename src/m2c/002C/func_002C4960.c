#include "common.h"
#include "m2c_macros.h"

s32 func_00547A20(void *, s128);                 /* extern */
extern void *D_00693A58;

s32 func_002C4960(s128 arg0) {
    if (D_00693A58 != NULL) {
        return func_00547A20(D_00693A58, arg0);
    }
    return -1;
}
