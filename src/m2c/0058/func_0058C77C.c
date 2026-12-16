#include "common.h"
#include "m2c_macros.h"
void func_0032143C(void *, s32);
extern f32 D_00635484;
extern M2C_UNK D_006B21E0;
extern M2C_UNK D_006B2200;
extern s128 D_0070BA70;

typedef struct { s32 first, second; } State;
extern const State D_0070BA80;

void func_0058C77C(void *arg0, void *arg1, s32 arg2, s128 arg3) {
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) D_0070BA70;
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) M2C_FIELD(arg1, s32 *, 4);
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, s8 *, 0x28) = 0;
    M2C_FIELD(arg0, s8 *, 0x29) = 0;
    M2C_FIELD(arg0, s8 *, 0x2A) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B21E0;
    M2C_FIELD(arg0, State *, 0x30) = D_0070BA80;
    M2C_FIELD(arg0, void **, 0x2C) = arg1;
    M2C_FIELD(arg0, s128 *, 0x40) = arg3;
    M2C_FIELD(arg0, s32 *, 0x58) = arg2;
    M2C_FIELD(arg0, s16 *, 0x60) = -1;
    M2C_FIELD(arg0, s16 *, 0x62) = -1;
    M2C_FIELD(arg0, s16 *, 0x64) = -1;
    M2C_FIELD(arg0, s16 *, 0x66) = -1;
    func_0032143C(arg0 + 0x68, 0x12C);
    M2C_FIELD(arg0, void **, 0x74) = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0x68) = &D_006B2200;
    M2C_FIELD(arg0, s32 *, 0x50) = (s32) (D_00635484 * 0.6f);
}
