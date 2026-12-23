#include "common.h"
#include "m2c_macros.h"

void *func_00280190();
s32 func_00281870();
s32 func_00281994();
M2C_UNK func_0035AB88();
extern M2C_UNK D_006C7F40;

void func_001317A4(s32 arg0, u8 arg1) {
    u8 sp[0x20];
    s32 temp_s1;

    temp_s1 = func_00281994(func_00281870());
    func_0035AB88(sp, &D_006C7F40);
    M2C_FIELD(func_00280190(temp_s1, sp), s8 *, 0x30) = arg1;
}
