#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);     /* extern */
s32 func_001C561C();                                /* extern */
s32 func_00246F88();                  /* extern */
M2C_UNK strcat();                 /* extern */
M2C_UNK strcpy();                 /* extern */
extern M2C_UNK D_006BA408;

s128 func_00105E5C(s32, const char *);

s128 func_0010FC30(s32 arg0, s32 arg1) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = func_00246F88(&D_006BA408, func_001C561C());
    strcpy(sp, arg0);
    strcat(sp, arg1);
    return func_00105E5C(temp_s0, sp);
}
