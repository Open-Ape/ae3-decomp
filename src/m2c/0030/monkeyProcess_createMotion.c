#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
extern M2C_UNK monkey_MotionProcess_vtable;

void *monkeyProcess_createMotion(s32 arg0, void *arg1, f32 fparg0, f32 fparg1) {
    void *temp_v0;

    temp_v0 = _Znwj(0x60);
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &monkey_MotionProcess_vtable;
    M2C_FIELD(temp_v0, s32 *, 4) = arg0;
    M2C_FIELD(temp_v0, s128 *, 0x10) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(temp_v0, f32 *, 0x30) = fparg0;
    M2C_FIELD(temp_v0, f32 *, 0x34) = fparg1;
    M2C_FIELD(temp_v0, s32 *, 0x38) = 0;
    M2C_FIELD(temp_v0, s128 *, 0x20) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    return temp_v0;
}
