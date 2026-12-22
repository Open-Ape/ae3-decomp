#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0024DA28();                   /* extern */
M2C_UNK func_0024DAC0();              /* extern */
M2C_UNK *func_0024DC84();       /* extern */
s32 func_0024DC9C();            /* extern */
M2C_UNK func_00252BC4(); /* extern */
s32 func_00252E1C();                                /* extern */
extern M2C_UNK D_006DBC10;
extern M2C_UNK D_006DBD10;
extern M2C_UNK D_006DBD20;

void func_001E9DFC(void) {
    u8 sp[0x10];
    M2C_UNK *temp_s1;
    s32 temp_s0;

    temp_s0 = func_00252E1C();
    func_0024DA28(sp);
    func_00252BC4(temp_s0, sp, &D_006DBD10, &D_006DBC10);
    func_0024DC84(sp, &D_006DBD20);
    temp_s1 = func_0024DC84(sp, &D_006DBD20);
    func_001E825C(temp_s1, func_0024DC9C(sp, &D_006DBD20), &D_006DBD20, 2);
    func_0024DAC0(sp);
}
