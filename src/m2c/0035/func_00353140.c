#include "common.h"
#include "m2c_macros.h"

void func_005B1A4C(void *, s32, void *, f32);
void *_Znwj(M2C_UNK);                               /* extern */

void *func_00353140(s32 arg0, s32 arg1, void *arg2, void *arg3) {
    void *temp_v0;

    temp_v0 = _Znwj(0x70);
    func_005B1A4C(temp_v0, arg1, arg2, M2C_FIELD(arg3, f32 *, 0x20));
    return temp_v0;
}
