#include "common.h"
#include "m2c_macros.h"

void func_00383210(s32);
void *_Znwj(u32);

void func_00383078(void *arg0, void *arg1, s32 arg2) {
    void *temp_v0;

    M2C_FIELD(arg0, s32 *, 4) = (s32) M2C_FIELD(arg1, s32 *, 0);
    M2C_FIELD(arg0, s32 *, 8) = (s32) M2C_FIELD(arg1, s32 *, 4);
    func_00383210(arg2);
    temp_v0 = _Znwj(8);
    M2C_FIELD(temp_v0, s32 *, 0) = 0x3E7;
    M2C_FIELD(arg0, void **, 0) = temp_v0;
    M2C_FIELD(temp_v0, f32 *, 4) = 999.0f;
}

void func_003830D4(void *arg0, void *arg1, s32 arg2) {
    void *temp_v0;

    M2C_FIELD(arg0, s32 *, 4) = (s32) M2C_FIELD(arg1, s32 *, 0);
    M2C_FIELD(arg0, s32 *, 8) = (s32) M2C_FIELD(arg1, s32 *, 4);
    func_00383210(arg2);
    temp_v0 = _Znwj(8);
    M2C_FIELD(temp_v0, s32 *, 0) = 0x3E7;
    M2C_FIELD(arg0, void **, 0) = temp_v0;
    M2C_FIELD(temp_v0, f32 *, 4) = 999.0f;
}
