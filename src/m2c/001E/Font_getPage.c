#include "common.h"
#include "m2c_macros.h"

M2C_UNK std_throw_out_of_range();
extern M2C_UNK D_006DBF60;

/* Gives the packed data of a page of a font by its number; a wrong number is an error. */
void *Font_getPage(void *arg0, void *arg1, u32 arg2) {
    void *temp_t6;

    if (arg2 >= (u32) ((s32) (M2C_FIELD(arg1, s32 *, 0x14) - M2C_FIELD(arg1, s32 *, 0x10)) >> 3)) {
        std_throw_out_of_range(&D_006DBF60);
    }
    temp_t6 = M2C_FIELD(arg1, s32 *, 0x10) + (arg2 * 8);
    M2C_FIELD(arg0, s32 *, 0) = (s32) M2C_FIELD(temp_t6, s32 *, 0);
    M2C_FIELD(arg0, s32 *, 4) = (s32) M2C_FIELD(temp_t6, s32 *, 4);
    return arg0;
}
