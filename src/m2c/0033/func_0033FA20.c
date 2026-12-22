#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00325544(s32);                         /* extern */
void *func_0033F144(void *);                             /* extern */

void func_0033FA20(void *arg0) {
    s32 temp_v0;

    temp_v0 = (s32)func_0033F144(M2C_FIELD(arg0, void **, 4));
    if (temp_v0 != 0) {
        func_00325544(temp_v0);
    }
}
