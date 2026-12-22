#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00415C28();                   /* extern */
extern M2C_UNK D_00728FD8;

void func_00625C70(void *arg0, s32 arg1) {
    if (M2C_FIELD(arg0, s32 *, 0xC0) != 0) {
        M2C_FIELD(arg0, s32 *, 0xC4) = arg1;
    } else {
        M2C_FIELD(arg0, s32 *, 0xC4) = (s32) (arg1 | 1);
    }
    if (M2C_FIELD(arg0, s32 *, 0xC4) & M2C_FIELD(arg0, s32 *, 0xBC)) {
        func_00415C28(&D_00728FD8);
    }
}
