#include "common.h"
#include "m2c_macros.h"

s32 func_003439A0(void *, M2C_UNK);
s128 func_003451A0(void *);                         /* extern */
M2C_UNK func_00355A50(void *, s128, f32);           /* extern */

void func_003451C0(void *arg0, f32 fparg0) {
    if ((M2C_FIELD(arg0, u8 *, 0x47D) == 0) && (func_003439A0(arg0, 2) != 0)) {
        func_00355A50(arg0 + 0xE0, func_003451A0(arg0), fparg0);
    }
}
