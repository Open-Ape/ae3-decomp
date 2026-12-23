#include "common.h"
#include "m2c_macros.h"

s32 func_00325DB8();
void *func_003347C8(s32);

void *func_0059A70C(void *arg0) {
    if (func_00325DB8(arg0) == 0) {
        return 0;
    }
    return func_003347C8(M2C_FIELD(arg0, s32 *, 0x20));
}
