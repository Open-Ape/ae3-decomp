#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0015FCD0(s32, s32);                    /* extern */
M2C_UNK func_00164DC8(s32 **, s32);                 /* extern */
extern s32 D_0063D56C;
extern s32 **D_0063D570;

void func_00168534(void *arg0) {
    s32 temp_v0;

    temp_v0 = func_001682EC(arg0);
    func_00164DC8(D_0063D570, temp_v0);
    func_0015FCD0(D_0063D56C, temp_v0);
}
