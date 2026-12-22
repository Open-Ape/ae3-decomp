#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001E8378(); /* extern */
M2C_UNK func_0024DA28();                   /* extern */
M2C_UNK func_0024DAC0();              /* extern */
M2C_UNK *func_0024DC84();       /* extern */
s32 func_0024DC9C();            /* extern */
M2C_UNK func_00252B3C(); /* extern */
M2C_UNK func_00252BC4(); /* extern */
s32 func_00252C18();                             /* extern */
s32 func_00252E1C();                                /* extern */
extern M2C_UNK D_006DBC18;
extern M2C_UNK D_006DBC38;
extern M2C_UNK D_006DBC50;
extern M2C_UNK D_006DBC58;

void func_001E9820(void) {
    u8 sp[0x10];
    M2C_UNK *temp_s1;
    s32 temp_v0;

    temp_v0 = func_00252E1C();
    func_00252B3C(temp_v0, &D_006DBC38, func_00252C18(temp_v0), 0);
    func_0024DA28(sp);
    func_00252BC4(temp_v0, sp, &D_006DBC18, &D_006DBC50);
    temp_s1 = func_0024DC84(sp, &D_006DBC58);
    func_001E8378(temp_s1, func_0024DC9C(sp, &D_006DBC58), &D_006DBC58, 2);
    func_0024DAC0(sp);
}
