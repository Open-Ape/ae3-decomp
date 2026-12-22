#include "common.h"
#include "m2c_macros.h"

s32 (***func_0032161C())(M2C_UNK);                  /* extern */
M2C_UNK **func_0041B800();                   /* extern */
M2C_UNK func_0057F4D0();          /* extern */

void func_0031C238(M2C_UNK ***arg0) {
    u8 sp[0x10];
    M2C_UNK **temp_v0;

    temp_v0 = func_0041B800(4);
    func_0057F4D0(temp_v0, sp);
    *arg0 = temp_v0;
}
