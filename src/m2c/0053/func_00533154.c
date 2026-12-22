#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002B4490(void *);                      /* extern */
M2C_UNK func_00319968(void *);                      /* extern */
M2C_UNK func_0053395C();                            /* extern */

void func_00533154(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x9C) != 0) {
        func_0053395C(arg0);
        func_002B4490(arg0);
        func_00319968(arg0 + 0x64);
        func_00319968(arg0 + 0x7C);
        M2C_FIELD(arg0, u8 *, 0x9C) = 0U;
    }
}
