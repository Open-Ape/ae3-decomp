#include "common.h"
#include "m2c_macros.h"

s32 func_0028A31C();                                /* extern */
M2C_UNK func_0028A7E8(s32, s32, M2C_UNK);           /* extern */
s32 (***func_0032161C())(M2C_UNK);                  /* extern */
M2C_UNK func_0036EDE8(s32);                         /* extern */

void func_0031AC14(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0) != 0) {
        func_0028A7E8(func_0028A31C(), M2C_FIELD(arg0, s32 *, 4), 0);
        M2C_FIELD(arg0, s32 *, 4) = -1;
        func_0036EDE8(M2C_FIELD(arg0, s32 *, 0));
        M2C_FIELD(arg0, s32 *, 0) = 0;
    }
}
