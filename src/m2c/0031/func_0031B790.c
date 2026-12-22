#include "common.h"
#include "m2c_macros.h"

s32 (***func_0032161C())(M2C_UNK);                  /* extern */
M2C_UNK func_0041A3D8(s32);                         /* extern */

void func_0031B790(void *arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 8);
    if (temp_t7 != 0) {
        func_0041A3D8(temp_t7);
    }
}
