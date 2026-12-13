#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0023C898(s32, f32);
f32 func_0023CAE8(s32, M2C_UNK);
f32 func_0037A6E4(void *);
M2C_UNK func_0037A738(void *, f32);
M2C_UNK func_0037A75C(void *, f32, f32);

void func_005FCD88(void *arg0) {
    s32 temp_s0;
    void *temp_s1;

    temp_s1 = arg0 + 0x40;
    func_0037A738(temp_s1, 1.0f);
    temp_s0 = M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), void **, 0x14), void **, 0x64C), s32 *, 0xFC);
    func_0037A75C(temp_s1, 0.0f, func_0023CAE8(temp_s0, 0));
    func_0023C898(temp_s0, func_0037A6E4(temp_s1));
}
