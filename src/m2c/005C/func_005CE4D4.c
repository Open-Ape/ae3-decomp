#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0037D6B8();                      /* extern */
M2C_UNK func_00381D38();                      /* extern */
M2C_UNK func_0041A3B0();                   /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006B4810;

void func_005CE4D4(void *arg0) {
    void *var_s0;

    var_s0 = arg0;
    *(void **)var_s0 = &D_006B4810;
    func_0037D6B8((u8 *)arg0 + 0x1E8);
    func_00381D38((u8 *)var_s0 + 0x1E4);
    *(void **)var_s0 = &D_006A2E98;
    func_0041A3B0(var_s0);
    return;
}
