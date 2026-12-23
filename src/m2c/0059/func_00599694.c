#include "common.h"
#include "m2c_macros.h"

s32 func_0033F5BC(s32);
s32 func_005996F4(void *);
void func_005998A4(void *, f32);

s32 func_00599694(void *arg0) {
    s32 temp_s0;
    s32 next;

    temp_s0 = M2C_FIELD(arg0, s32 *, 0x20);
    func_005998A4(arg0, 1.0f);
    next = func_0033F5BC(temp_s0);
    if (next == 0) {
        return func_005996F4(arg0);
    }
    return next;
}
