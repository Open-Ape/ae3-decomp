#include "common.h"
#include "m2c_macros.h"

struct Name;
M2C_UNK func_0036EDE8(s32);
M2C_UNK RemoveIntcHandler(M2C_UNK, s32);
extern s32 D_00696FC0;
extern s32 D_00696FC4;

void func_0031A474(void) {
    RemoveIntcHandler(3, D_00696FC4);
    func_0036EDE8(D_00696FC0);
}
