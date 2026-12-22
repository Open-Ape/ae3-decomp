#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0018B5E8();          /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
extern f32 D_00635488;

s32 func_0017E088(void *arg0, M2C_UNK *arg1) {
    f32 temp_f1;

    temp_f1 = M2C_FIELD(arg0, f32 *, 0xC) - D_00635488;
    M2C_FIELD(arg0, f32 *, 0xC) = temp_f1;
    if (temp_f1 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0xC) = (f32) M2C_FIELD(arg0, f32 *, 8);
        M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) - 1);
        func_0018B5E8(arg1, 2);
    }
    return 0;
}
