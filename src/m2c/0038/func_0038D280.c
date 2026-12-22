#include "common.h"
#include "m2c_macros.h"

void *func_0038E4E0();                /* extern */

void func_0038D280(M2C_UNK *arg0) {
    s32 i;
    for (i = 0; i < M2C_FIELD(*arg0, u8 *, 4); i++) {
        func_0038E4E0(arg0, i);
    }
}
