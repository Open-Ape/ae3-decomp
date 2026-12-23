#include "common.h"
#include "m2c_macros.h"

s32 func_00325DB8();
void *func_0032A00C(s32);

void *func_00592FFC(void *arg0) {
    if (func_00325DB8(arg0) == 0) {
        return 0;
    }
    return func_0032A00C(M2C_FIELD(arg0, s32 *, 0x168));
}
