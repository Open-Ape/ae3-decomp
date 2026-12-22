#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003256C4(s32, s32, s32);               /* extern */
void *func_0033F144(void *);                             /* extern */

void func_0033FC0C(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;

    temp_v0 = (s32)func_0033F144(M2C_FIELD(arg0, void **, 4));
    if (temp_v0 != 0) {
        func_003256C4(temp_v0, arg1, arg2);
    }
}
