#include "common.h"
#include "m2c_macros.h"

s32 func_00246370();                                /* extern */
M2C_UNK func_002464B0(s32, s32, f32, f32);          /* extern */
f32 func_0026FA78(M2C_UNK *, f32);                  /* extern */
s32 func_0029157C();                                /* extern */
M2C_UNK func_002916D4(s32, f32);                    /* extern */
extern M2C_UNK D_00649910;

void func_0034675C(void *arg0, f32 fparg0) {
    s32 temp_s0;
    s32 temp_s0_2;

    temp_s0 = func_0029157C();
    func_002916D4(temp_s0, func_0026FA78(&D_00649910, fparg0));
    temp_s0_2 = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x2E4), void **, 4), s32 *, 8);
    func_002464B0(temp_s0_2, func_00246370(), 1.0f, 1.0f);
}
