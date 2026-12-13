#include "common.h"
#include "m2c_macros.h"

f32 func_003318A0(void *, f32);
M2C_UNK func_00331948(void *);
void *func_00344D90(void *);
M2C_UNK func_0059E8D0(void *, M2C_UNK);
s32 func_003513D0(void);                                /* extern */

s32 func_0059E678(void *arg0) {
    void *temp_s0;
    void *temp_s2;

    temp_s0 = arg0 + 0x1E0;
    temp_s2 = M2C_FIELD(arg0, void **, 0x20);
    func_0059E8D0(arg0, 1);
    M2C_FIELD(arg0, f32 *, 0x200) = (f32) (M2C_FIELD(arg0, f32 *, 0x200) + M2C_FIELD(temp_s2, f32 *, 0x460));
    func_00331948(temp_s0);
    if (func_003318A0(temp_s0, M2C_FIELD(arg0, f32 *, 0x1E0)) < 1.0f) {
        M2C_FIELD(M2C_FIELD(M2C_FIELD(func_00344D90(temp_s2), void **, 8), void **, 0x148), f32 *, 0x34) = (f32) M2C_FIELD(arg0, f32 *, 0x1EC);
        return 0;
    }
    M2C_FIELD(M2C_FIELD(M2C_FIELD(func_00344D90(temp_s2), void **, 8), void **, 0x148), f32 *, 0x34) = 1.0f;
    M2C_FIELD(temp_s2, s32 *, 0x8B8) = 3;
    if (M2C_FIELD(arg0, f32 *, 0x200) >= 0.4f) {
        return func_003513D0();
    }
    return 0;
}
