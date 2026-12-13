#include "common.h"
#include "m2c_macros.h"

f32 func_00377CB8(f32);
f32 func_0037B960(void *, f32);
M2C_UNK func_0037C0D8(s32);
f32 func_005E07BC(void *);
M2C_UNK func_005E1358(void *, f32, f32);            /* extern */
extern M2C_UNK D_00718B08;
extern M2C_UNK D_00718C40;

void func_005E0F6C(void *arg0) {
    f32 temp_f20;

    func_0037C0D8((s32) &D_00718B08);
    temp_f20 = func_005E07BC(M2C_FIELD(arg0, void **, 0x14));
    func_005E1358(M2C_FIELD(arg0, void **, 0x14), func_00377CB8(temp_f20 + func_0037B960(&D_00718C40, 0.0f)), 0.01f);
}
