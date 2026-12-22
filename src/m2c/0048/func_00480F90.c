#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103DD8();                            /* extern */
s32 (***func_0015DCDC(s32, s32))(M2C_UNK);          /* extern */
M2C_UNK func_002801EC();                    /* extern */
s32 func_00281870();                                /* extern */
s32 func_0028197C();                  /* extern */
M2C_UNK func_0035AB88();        /* extern */
extern M2C_UNK D_006C0298;

void func_00480F90(void *arg0) {
    u8 sp[0x20];
    s32 temp_s1;
    s32 temp_s1_2;

    func_00103DD8(arg0);
    temp_s1 = func_00281870();
    func_0035AB88(sp, &D_006C0298);
    func_002801EC(func_0028197C(temp_s1, sp), M2C_FIELD(arg0, s32 *, 0x158));
    temp_s1_2 = func_00281870();
    func_0035AB88(sp, &D_006C0298);
    func_002801EC(func_0028197C(temp_s1_2, sp), M2C_FIELD(arg0, s32 *, 0x15C));
    M2C_FIELD(arg0, s32 *, 0x158) = 0;
    M2C_FIELD(arg0, s32 *, 0x15C) = 0;
}
