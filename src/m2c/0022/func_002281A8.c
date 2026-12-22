#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0022980C();                      /* extern */
M2C_UNK func_002A8D84();                      /* extern */
M2C_UNK *func_003704E8();                        /* extern */
s32 func_0037052C();                             /* extern */
M2C_UNK func_0041A3B0();                      /* extern */

void func_002281A8(void *arg0) {
    void *temp_s0;

    if (func_0037052C(M2C_FIELD(arg0, s32 *, 0x210)) & 0xFF) {
        func_001F0268(func_003704E8(M2C_FIELD(arg0, s32 *, 0x210)));
    }
    func_002A8D84(arg0 + 0xC);
    M2C_FIELD(arg0, s32 *, 4) = 0;
    func_00223160(arg0);
    temp_s0 = M2C_FIELD(arg0, void **, 0x21C);
    if (temp_s0 != NULL) {
        func_0022980C(temp_s0);
        func_0041A3B0(temp_s0);
    }
}
