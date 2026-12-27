#include "common.h"
#include "m2c_macros.h"

extern s32 (*D_0072C610)(void *, s32, s32, s32);
extern void (*D_00746E40)();

s32 Sg2ExSt_setUserData(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x2DC) = arg1;
    return 0;
}
