#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002B5248(void *);                      /* extern */

void func_00526FFC(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 5) != 0) {
        func_002B5248(arg0 + 0x28);
        func_002B5248(arg0 + 0x88);
        func_002B5248(arg0 + 0xE8);
        func_002B5248(arg0 + 0x148);
    }
}
