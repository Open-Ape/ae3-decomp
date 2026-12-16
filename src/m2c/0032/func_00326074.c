#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void func_0032143C(void *, s32);
s128 func_003235C8(void);
extern M2C_UNK D_006B1C20;
extern M2C_UNK D_006B1C40;
typedef struct { s32 a, b; } StatePair;
extern const StatePair D_00709CE8;

void *func_00326074(s32 arg0) {
    void *temp_s0;

    temp_s0 = _Znwj(0x70);
    M2C_FIELD(temp_s0, s128 *, 0x10) = func_003235C8();
    M2C_FIELD(temp_s0, M2C_UNK **, 0) = &D_006B1C20;
    M2C_FIELD(temp_s0, s32 *, 0x20) = arg0;
    M2C_FIELD(temp_s0, StatePair *, 0x2C) = D_00709CE8;

    M2C_FIELD(temp_s0, s32 *, 0x24) = 0;
    M2C_FIELD(temp_s0, _Bool *, 0x28) = 0;
    M2C_FIELD(temp_s0, _Bool *, 0x29) = 0;
    M2C_FIELD(temp_s0, _Bool *, 0x2A) = 0;
    M2C_FIELD(temp_s0, s8 *, 0x34) = 0;
    M2C_FIELD(temp_s0, s8 *, 0x35) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x3C) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x40) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x44) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x48) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x4C) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x50) = 0;
    func_0032143C(temp_s0 + 0x54, 0x12C);
    M2C_FIELD(temp_s0, void **, 0x60) = temp_s0;
    M2C_FIELD(temp_s0, M2C_UNK **, 0x54) = &D_006B1C40;
    return temp_s0;
}
