#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00255838();                            /* extern */
M2C_UNK func_0036EE10();                            /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern s32 D_006939C8;
extern M2C_UNK D_006A5AE8;
extern M2C_UNK D_006B04A0;

void func_00544B08(M2C_UNK **arg0) {
    *arg0 = &D_006B04A0;
    func_00255838();
    func_0036EE10();
    D_006939C8 = 0;
    *arg0 = &D_006A5AE8;
    func_0041A3B0(arg0);
}
