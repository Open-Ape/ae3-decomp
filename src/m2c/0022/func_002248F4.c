#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002A8C18(s32);                         /* extern */

void func_002248F4(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 4) >= 2) {
        func_002A8C18(arg0 + 0xC);
    }
}
