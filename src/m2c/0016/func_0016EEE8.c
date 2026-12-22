#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK func_0049C148();                  /* extern */
M2C_UNK func_004A0410();                         /* extern */
M2C_UNK func_00626C70();                   /* extern */
M2C_UNK func_00626D48();              /* extern */

void func_0016EEE8(M2C_UNK ***arg0) {
    u8 sp[0x10];
    M2C_UNK **temp_s0;

    temp_s0 = *arg0;
    if (temp_s0 != NULL) {
        func_004A0410((u8 *)temp_s0 + 4);
        func_00626D48((u8 *)*temp_s0 - 0xC, sp);
        func_00626C70(sp);
        func_0049C148(temp_s0);
        func_0041A3B0(temp_s0);
    }
}
