#include "common.h"
#include "m2c_macros.h"

void func_00115804(void *, s128, s32);

void func_00115884(void *arg0, s128 arg1) {
    func_00115804(arg0, arg1, M2C_FIELD(arg0, s32 *, 0x40));
}
