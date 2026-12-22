#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002705AC();                            /* extern */
M2C_UNK func_00283EA8();                            /* extern */
extern u8 D_00647930;

void func_00208928(void) {
    if (D_00647930 != 0) {
        func_002705AC();
        func_00283EA8();
    }
}
