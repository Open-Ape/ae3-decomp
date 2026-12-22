#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0041B800();                    /* extern */
M2C_UNK func_0050ECB0();          /* extern */
M2C_UNK func_0050F624(); /* extern */
void func_0050F644(void *, void *);           /* extern */
void func_0050F654(void *);                      /* extern */

void func_0025F04C(M2C_UNK **arg0) {
    u8 sp[0x10];
    M2C_UNK *temp_v0;
    M2C_UNK *temp_v0_2;

    temp_v0 = func_0041B800(0x38);
    func_0050ECB0(temp_v0, 0x200);
    func_0050F624((u8 *)temp_v0 + 0x24, 0x40, 0);
    temp_v0_2 = func_0041B800(0xC);
    func_0050F644(temp_v0_2, sp);
    func_0050F654(sp);
    M2C_FIELD(temp_v0, void **, 0x34) = temp_v0_2;
    *arg0 = temp_v0;
}
