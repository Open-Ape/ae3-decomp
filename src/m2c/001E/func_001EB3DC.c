#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004159F8();                   /* extern */
extern M2C_UNK D_006DBF60;

void *func_001EB3DC(void *arg0, void *arg1, u32 arg2) {
    void *temp_t6;

    if (arg2 >= (u32) ((s32) (M2C_FIELD(arg1, s32 *, 0x14) - M2C_FIELD(arg1, s32 *, 0x10)) >> 3)) {
        func_004159F8(&D_006DBF60);
    }
    temp_t6 = M2C_FIELD(arg1, s32 *, 0x10) + (arg2 * 8);
    M2C_FIELD(arg0, s32 *, 0) = (s32) M2C_FIELD(temp_t6, s32 *, 0);
    M2C_FIELD(arg0, s32 *, 4) = (s32) M2C_FIELD(temp_t6, s32 *, 4);
    return arg0;
}
