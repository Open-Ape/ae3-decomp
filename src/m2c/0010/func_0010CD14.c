#include "common.h"
#include "m2c_macros.h"

void func_0010CD14(void **arg0) {
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    M2C_FIELD(*arg0, void (**)(void *), 0x0)(arg0);
}
