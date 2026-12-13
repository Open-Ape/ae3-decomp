#include "common.h"
#include "m2c_macros.h"
void *func_00359F44();
s32 func_00441F40();

void *func_0033A8E0(void *arg0, void *arg1)
{
    u8 sp[0x40];
    s32 temp_s0;
    void *temp_v0;

    temp_s0 = *M2C_FIELD(arg1, s32 **, 4);
    func_00441F40(sp);
    temp_v0 = func_00359F44(sp, temp_s0 + 0x80);
    M2C_FIELD(arg0, s128 *, 0) = (s128)M2C_FIELD(temp_v0, s128 *, 0);
    M2C_FIELD(arg0, s128 *, 0x10) = (s128)M2C_FIELD(temp_v0, s128 *, 0x10);
    M2C_FIELD(arg0, s128 *, 0x20) = (s128)M2C_FIELD(temp_v0, s128 *, 0x20);
    M2C_FIELD(arg0, s128 *, 0x30) = (s128)M2C_FIELD(temp_v0, s128 *, 0x30);
    return arg0;
}
