#include "common.h"
#include "m2c_macros.h"

M2C_UNK Exit();

s32 _kill(s32 arg0, s32 arg1) {
    if (arg0 == 1) {
        Exit(arg1);
    }
    return 0;
}
