#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002840E8(M2C_UNK, f32);                /* extern */
extern f32 D_00635484;
extern void *D_006496F4;

void func_0026CF7C(f32 fparg0) {
    f32 temp_f12;

    temp_f12 = fparg0 * D_00635484;
    M2C_FIELD(D_006496F4, s32 *, 0x24) = 0;
    M2C_FIELD(D_006496F4, f32 *, 0x28) = (f32) (1.0f / temp_f12);
    func_002840E8(1, temp_f12);
    M2C_FIELD(D_006496F4, s32 *, 0) = 2;
}
