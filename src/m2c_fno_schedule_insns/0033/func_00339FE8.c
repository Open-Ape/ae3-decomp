/* matching device: -fno-schedule-insns for retail instruction order */
#include "common.h"
#include "m2c_macros.h"
void *_Znwj(unsigned);
extern M2C_UNK D_006A31C0;

void func_00339FE8(void *arg0) {
    M2C_UNK **temp_v0;

    M2C_FIELD(arg0, s32 *, 0) = 0;
    /* matching device: use the saved object pointer for the second clear */
    register void *self asm("$16") = arg0;
    asm("" : "+r"(self));
    M2C_FIELD(self, s32 *, 4) = 0;
    temp_v0 = _Znwj(0x40);
    M2C_FIELD(temp_v0, s32 *, 0x30) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x34) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x24) = 1;
    M2C_FIELD(temp_v0, f32 *, 0x2C) = 1.0f;
    M2C_FIELD(temp_v0, s128 *, 0x10) = (s128)0;
    M2C_FIELD(temp_v0, f32 *, 0x28) = 1.0f;
    M2C_FIELD(self, M2C_UNK ***, 8) = temp_v0;
    M2C_FIELD(self, _Bool *, 0x20) = 1;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006A31C0;
    M2C_FIELD(self, s32 *, 0x30) = 0;
    M2C_FIELD(self, s32 *, 0xC) = 0;
    M2C_FIELD(self, s32 *, 0x24) = -1;
    M2C_FIELD(self, _Bool *, 0x10) = 1;
    /* matching device: reserve t7 across this operation */
    __asm__ volatile ("" ::: "$15");
    M2C_FIELD(self, s32 *, 0x14) = 0;
    M2C_FIELD(self, s32 *, 0x28) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x20) = 0;
    M2C_FIELD(self, f32 *, 0x2C) = 100.0f;
    M2C_FIELD(temp_v0, s32 *, 0x38) = 0;
}
