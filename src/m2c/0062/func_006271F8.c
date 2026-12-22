#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00626D40();             /* extern */
void func_00627FC0();                 /* static */

void func_006271F8(void **arg0) {
    u8 sp[0x10];
    s32 temp_t6;
    void *temp_s0;

    temp_s0 = *arg0;
    func_00626D40(sp, arg0);
    temp_t6 = M2C_FIELD(temp_s0, s32 *, -4);
    M2C_FIELD(temp_s0, s32 *, -4) = (s32) (temp_t6 - 1);
    if (temp_t6 <= 0) {
        func_00627FC0(temp_s0 - 0xC, sp);
    }
}
