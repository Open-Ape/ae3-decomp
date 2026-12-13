#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00208260(M2C_UNK);                     /* extern */
M2C_UNK func_002C6170(void *, f32);                 /* extern */
M2C_UNK func_002C773C(void *, M2C_UNK, f32);        /* extern */
M2C_UNK func_002C8674();                            /* extern */
M2C_UNK func_002EA654(M2C_UNK);                     /* extern */
extern f32 D_00635488;

void func_002C86CC(void *arg0) {
    f32 temp_f1;

    if (M2C_FIELD(arg0, f32 *, 0x23C) == 0.0f) {
        func_00208260(2);
    }
    func_002C773C(arg0, 0x03030303, 0.3f);
    func_002C6170(arg0, M2C_FIELD(arg0, f32 *, 0x23C));
    func_002C8674();
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x23C) + D_00635488;
    M2C_FIELD(arg0, f32 *, 0x23C) = temp_f1;
    if (temp_f1 > 16.0f) {
        func_002EA654(0xA);
    }
}
