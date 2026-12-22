#include "common.h"
#include "m2c_macros.h"

s32 func_002819EC(void *arg0) {
    s32 v = M2C_FIELD(arg0, s32 *, 4);
    M2C_FIELD(arg0, s32 *, 4) = v + 2;
    return v;
}
