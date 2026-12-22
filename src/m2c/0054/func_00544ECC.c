#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002801EC();                    /* extern */
s32 func_00281870();                                /* extern */
s32 func_0028197C();                     /* extern */
M2C_UNK func_0035AB88();           /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK func_00544F58();                  /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006B04C0;
extern M2C_UNK D_006F9918;

void func_00544ECC(M2C_UNK **arg0) {
    u8 sp[0x20];
    s32 temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B04C0;
    if (M2C_FIELD(arg0, s32 *, 0x7C) != 0) {
        temp_s0 = func_00281870();
        func_0035AB88(sp, &D_006F9918);
        func_002801EC(func_0028197C(temp_s0, sp), M2C_FIELD(arg0, s32 *, 0x7C));
    }
    func_00544F58(arg0);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A2E98;
    func_0041A3B0(arg0);
}
