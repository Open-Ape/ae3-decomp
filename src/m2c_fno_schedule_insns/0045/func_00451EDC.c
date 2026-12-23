/* matching device: -fno-schedule-insns for instruction scheduling and register allocation. */
#include "common.h"
#include "m2c_macros.h"

void *_Znwj(M2C_UNK);
void EntityHandle_copy_construct();
void EntityHandle_destruct();
extern M2C_UNK D_006A3AE8;

void *func_00451EDC(void *arg0) {
    u8 sp[0x10] __attribute__((aligned(16)));
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_s3;
    s32 temp_s4;
    void *temp_s0;

    temp_s0 = _Znwj(0x20);
    EntityHandle_copy_construct(sp, arg0 + 8);
    temp_s4 = M2C_FIELD(arg0, s32 *, 0x18);
    M2C_FIELD(temp_s0, void **, 4) = M2C_FIELD(arg0, void **, 4);
    temp_s2 = M2C_FIELD(arg0, s32 *, 0x10);
    temp_s3 = M2C_FIELD(arg0, s32 *, 0x1C);
    temp_s1 = M2C_FIELD(arg0, s32 *, 0x14);
    M2C_FIELD(temp_s0, M2C_UNK **, 0) = &D_006A3AE8;
    EntityHandle_copy_construct(temp_s0 + 8, sp);
    M2C_FIELD(temp_s0, s32 *, 0x10) = temp_s2;
    M2C_FIELD(temp_s0, s32 *, 0x14) = temp_s1;
    M2C_FIELD(temp_s0, s32 *, 0x18) = temp_s4;
    M2C_FIELD(temp_s0, s32 *, 0x1C) = temp_s3;
    EntityHandle_destruct(sp);
    return temp_s0;
}
