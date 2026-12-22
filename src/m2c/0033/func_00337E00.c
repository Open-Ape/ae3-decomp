#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00165220(void *);                      /* extern */
M2C_UNK func_0033905C(s32, M2C_UNK);                /* extern */

void func_00337E00(void *arg0) {
    s32 temp_t7;

    func_00165220(arg0 + 0x88);
    func_00165220(arg0 + 0x8C);
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x80);
    if (temp_t7 != 0) {
        func_0033905C(temp_t7, 0);
    }
}
