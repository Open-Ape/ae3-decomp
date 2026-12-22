#include "common.h"
#include "m2c_macros.h"

void func_0035EA90(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x34) != 0) {
        func_0035E638(M2C_FIELD(arg0, u32 *, 0x30), 1);
        func_0035E474(M2C_FIELD(arg0, u32 *, 0x30));
        M2C_FIELD(arg0, u8 *, 0x34) = 0U;
    }
}
