#include "common.h"
#include "m2c_macros.h"

void **entities_find_0020B150(s32);
M2C_UNK func_0023C3D8(s32, s32);
M2C_UNK func_0023C898(s32, f32);
f32 func_0023CAE8(s32, M2C_UNK);
M2C_UNK func_00268B04(void *, f32);
extern s128 D_007176B0;

s32 func_005D181C(s32 arg0, void *arg1) {
    f32 temp_f20;
    f32 temp_f21;
    s32 temp_s0;
    void **temp_v0;
    void *temp_s1;

    temp_v0 = entities_find_0020B150(arg0 + 0x70);
    temp_f21 = M2C_FIELD(M2C_FIELD(*temp_v0, void *(**)(void **, s128), 8)(temp_v0, D_007176B0), f32 *, 0x10);
    temp_s1 = M2C_FIELD(arg1, void **, 0x20);
    temp_s0 = M2C_FIELD(temp_s1, s32 *, 0xFC);
    if (temp_s0 != 0) {
        func_0023C3D8(temp_s0, arg0 + 0x50);
        temp_f20 = func_0023CAE8(temp_s0, 0) * temp_f21;
        func_0023C898(temp_s0, temp_f20);
        func_00268B04(temp_s1, temp_f20);
    }
    return 0;
}
