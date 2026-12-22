#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */
M2C_UNK func_0038D9CC(s32, M2C_UNK);                /* extern */
M2C_UNK func_0038F028(s32, s32, f32);               /* extern */

void func_002D5314(s32 arg0, s32 arg1, void *arg2) {
    s32 temp_t7;
    s32 temp_t7_2;

    func_0038F028(arg1, M2C_FIELD(arg2, s32 *, 0), (f32) M2C_FIELD(arg2, s32 *, 8));
    temp_t7 = M2C_FIELD(arg2, s32 *, 8) + 1;
    M2C_FIELD(arg2, s32 *, 8) = temp_t7;
    if (temp_t7 >= 0x78) {
        M2C_FIELD(arg2, s32 *, 8) = 0;
    }
    func_0038F028(arg1, M2C_FIELD(arg2, s32 *, 0x10), (f32) M2C_FIELD(arg2, s32 *, 0x18));
    temp_t7_2 = M2C_FIELD(arg2, s32 *, 0x18) + 1;
    M2C_FIELD(arg2, s32 *, 0x18) = temp_t7_2;
    if (temp_t7_2 >= 0x78) {
        M2C_FIELD(arg2, s32 *, 0x18) = 0x78;
    }
    func_0038D9CC(arg1, 8);
}
