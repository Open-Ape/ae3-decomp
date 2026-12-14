#include "common.h"
#include "m2c_macros.h"
s32 func_00256490();
s32 func_00268AA4();
u8 func_00275ED4();
void func_00441F40();

void *func_00277DA8(void *arg0, void *arg1, s32 arg2) {
    u8 sp[0x40];
    void *temp_t6;

    if ((M2C_FIELD(arg1, u8 *, 0x176) != 0) && (func_00275ED4(arg1, 1) == 0)) {
        temp_t6 = M2C_FIELD(arg1, void **, 0x1C);
        M2C_FIELD(arg0, s128 *, 0) = (s128) M2C_FIELD(temp_t6, s128 *, 0x50);
        M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(temp_t6, s128 *, 0x60);
        M2C_FIELD(arg0, s128 *, 0x20) = (s128) M2C_FIELD(temp_t6, s128 *, 0x70);
        M2C_FIELD(arg0, s128 *, 0x30) = (s128) M2C_FIELD(temp_t6, s128 *, 0x80);
    } else {
        func_00441F40(sp);
        func_00256490(func_00268AA4(M2C_FIELD(arg1, void **, 0x1C)), arg2, sp);
        M2C_FIELD(arg0, s128 *, 0) = (*(s128 *)(sp + 0));
        M2C_FIELD(arg0, s128 *, 0x10) = (*(s128 *)(sp + 16));
        M2C_FIELD(arg0, s128 *, 0x20) = (*(s128 *)(sp + 32));
        M2C_FIELD(arg0, s128 *, 0x30) = (*(s128 *)(sp + 48));
    }
    return arg0;
}
