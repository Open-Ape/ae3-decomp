#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003C96F0();
M2C_UNK func_003F6310();
s32 func_003FBF90();
extern s32 D_00697D68;

void func_0035F464(void) {
    D_00697D68 += 1;
    if (func_003FBF90() == 0) {
        func_003F6310();
        func_003C96F0();
    }
}
