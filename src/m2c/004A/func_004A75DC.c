#include "common.h"
#include "m2c_macros.h"

extern s32 D_0063DA98;

void func_004A75DC(void **arg0) {
    M2C_FIELD(*arg0, void (**)(), 0x48)();
    D_0063DA98 -= 1;
}
