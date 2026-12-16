#include "common.h"
#include "m2c_macros.h"

void func_0032143C(void *, s32);
extern M2C_UNK D_006B1F20;
extern M2C_UNK D_006B1F40;
extern s128 D_0070ACA0;

typedef struct { s32 first, second; } State;
extern const State D_0070ACB0;

void func_00587D60(void *arg0, void *arg1) {
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) D_0070ACA0;
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) M2C_FIELD(arg1, s32 *, 4);
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, _Bool *, 0x28) = 0;
    M2C_FIELD(arg0, _Bool *, 0x29) = 0;
    M2C_FIELD(arg0, _Bool *, 0x2A) = 0;
    M2C_FIELD(arg0, void **, 0x2C) = arg1;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1F20;
    M2C_FIELD(arg0, s16 *, 0x42) = -1;
    M2C_FIELD(arg0, s128 *, 0x50) = 0;
    M2C_FIELD(arg0, State *, 0x30) = D_0070ACB0;
    M2C_FIELD(arg0, s16 *, 0x44) = -1;
    M2C_FIELD(arg0, s32 *, 0x60) = 0;
    func_0032143C(arg0 + 0x70, 0x65);
    M2C_FIELD(arg0, M2C_UNK **, 0x70) = &D_006B1F40;
}
