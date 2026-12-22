#include "common.h"
#include "m2c_macros.h"

extern s128 *(*D_006AF100)(void *, s128 *);
extern s128 *(*D_006AF178)(void *, s128 *);

void func_002464B0(void *arg0, s32 arg1, f32 fparg0, f32 fparg1) {
    M2C_FIELD(arg0, s32 *, 0x20) = arg1;
    M2C_FIELD(arg0, s32 *, 0x24) = 1;
    M2C_FIELD(arg0, f32 *, 0x28) = fparg0;
    M2C_FIELD(arg0, f32 *, 0x2C) = fparg1;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
}
