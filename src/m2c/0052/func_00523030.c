#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0036D7FC(void *);                      /* extern */
M2C_UNK func_0036EDE8(s32);                         /* extern */

void func_00523030(void *arg0) {
    s32 temp_t7;
    s32 temp_t7_2;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0);
    if (temp_t7 != 0) {
        func_0036EDE8(temp_t7);
        M2C_FIELD(arg0, s32 *, 0) = 0;
    }
    temp_t7_2 = M2C_FIELD(arg0, s32 *, 8);
    if (temp_t7_2 != 0) {
        func_0036EDE8(temp_t7_2);
        M2C_FIELD(arg0, s32 *, 8) = 0;
    }
    func_0036D7FC(arg0 + 0x10);
    func_0036D7FC(arg0 + 0x14);
}
