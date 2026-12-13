#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00331948(void *);                         /* extern */
M2C_UNK func_0033C498(s32);                         /* extern */
void *func_00344D90(void *);                        /* extern */
M2C_UNK func_0035669C(void *);                      /* extern */
extern f32 D_00697000;

void func_003450AC(void *arg0) {
    f32 *var_s2;
    f32 var_f20;
    s32 temp_t7;
    void *var_s1;
    void *var_s0;

    var_s0 = arg0;
    var_s1 = var_s0 + 0x7D4;
    var_s2 = &D_00697000;
    var_f20 = M2C_FIELD(arg0, f32 *, 0x7E0);
    var_f20 -= 0.8f;
    var_f20 *= 0.2f;
    func_0035669C(arg0 + 0x10);
    M2C_FIELD(func_00344D90(var_s0), f32 *, 0xC) = (f32) (D_00697000 * var_f20);
    func_0033C498(M2C_FIELD(var_s0, s32 *, 0x2E4));
    func_00331948(var_s1);
    temp_t7 = M2C_FIELD(var_s0, s32 *, 0x7D0) - 1;
    M2C_FIELD(var_s0, s32 *, 0x7D0) = temp_t7;
    if (temp_t7 == 0) {
        M2C_FIELD(func_00344D90(var_s0), f32 *, 0xC) = (f32) D_00697000;
    }
}
