#include "common.h"
#include "m2c_macros.h"

s32 (***func_0015DCDC(void *, s32))(M2C_UNK);       /* extern */
M2C_UNK func_0015F49C();          /* extern */
M2C_UNK func_0016EE20();                   /* extern */
M2C_UNK *func_0041B800();                    /* extern */
M2C_UNK func_0049CF2C();                      /* extern */
M2C_UNK func_0049CF34();           /* extern */
extern void **(***D_0063D564)(M2C_UNK);
extern M2C_UNK *D_0063D588;

void func_0015F87C(M2C_UNK *arg0) {
    u8 sp[0x10];
    M2C_UNK *temp_v0;
    M2C_UNK *temp_v0_2;

    temp_v0 = func_0041B800(0xC);
    func_0016EE20(temp_v0);
    func_0016EE20((u8 *)temp_v0 + 4);
    func_0049CF34((u8 *)temp_v0 + 8, sp);
    func_0049CF2C(sp);
    *arg0 = temp_v0;
    temp_v0_2 = func_0041B800(0x100);
    func_0015F49C(temp_v0_2, 0);
    D_0063D588 = temp_v0_2;
}
