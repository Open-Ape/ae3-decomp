#include "common.h"
#include "m2c_macros.h"

void func_0010CD9C(void *arg0) {
    void (**vt)(void *) = *(void (***)(void *))arg0;
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    vt[1](arg0);
}
