#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00378678(s32);                         /* extern */
M2C_UNK func_006059EC(void *);                      /* extern */

void func_00603228(void *arg0) {
    s32 temp_t7;
    s32 temp_t7_2;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x648);
    if (temp_t7 != 0) {
        func_00378678(temp_t7);
    }
    temp_t7_2 = M2C_FIELD(arg0, s32 *, 0x644);
    if (temp_t7_2 != 0) {
        func_00378678(temp_t7_2);
    }
    func_006059EC(arg0);
}
