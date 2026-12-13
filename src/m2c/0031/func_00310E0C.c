#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00566304(void *, void *, s128, M2C_UNK, f32);
void *_Znwj(M2C_UNK);                               /* extern */

void *func_00310E0C(void *arg0, s128 arg1) {
    void *temp_v0;

    temp_v0 = _Znwj(0x90);
    func_00566304(temp_v0, arg0, arg1, 0, 0.0f);
    return temp_v0;
}
