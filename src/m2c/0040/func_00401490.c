#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_0074E440;

s32 func_00401490(s32 arg0) {
    if (arg0 >= 0) {
        return *((arg0 << 5) + &D_0074E440);
    }
    return 1;
}
