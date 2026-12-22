#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
s32 func_0028A31C();                                /* extern */
s32 func_0028A508();                  /* extern */
void *func_0035AB88();             /* extern */
M2C_UNK sprintf(M2C_UNK *, M2C_UNK *, s32);         /* extern */
extern M2C_UNK D_00706148;

s128 *func_0030EC40(s128 *arg0, s32 arg1) {
    u8 sp[0x20];
    s128 temp_t7;

    sprintf(sp, &D_00706148, arg1);
    if (func_0028A508(func_0028A31C(), sp) >= 0) {
        func_0035AB88(arg0, sp);
    } else {
        temp_t7 = M2C_ERROR(/* unknown instruction: por $t7, $zero, $zero */);
        M2C_FIELD(arg0, s128 *, 0) = temp_t7;
        M2C_FIELD(arg0, s128 *, 0x10) = temp_t7;
    }
    return arg0;
}
