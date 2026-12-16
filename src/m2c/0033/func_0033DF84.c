#include "common.h"
#include "m2c_macros.h"
void * _Znwj(u32);
void func_0032143C(void *, s32);
extern M2C_UNK D_006B34B0;
extern M2C_UNK D_006B34D0;
extern const s128 D_007104B0;
typedef struct { s32 a, b; } StatePair;
extern const StatePair D_007105E8;

void *func_0033DF84(s32 arg0) {
    s32 var_s1;
    void *temp_v0;
    void *var_s0;

    var_s1 = arg0;
    temp_v0 = _Znwj(0x60);
    M2C_FIELD(temp_v0, s32 *, 0x20) = var_s1;
    M2C_FIELD(temp_v0, s32 *, 0x24) = 0;
    M2C_FIELD(temp_v0, s128 *, 0x10) = (s128) D_007104B0;
    var_s0 = temp_v0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006B34B0;
    M2C_FIELD(temp_v0, StatePair *, 0x2C) = D_007105E8;

    M2C_FIELD(temp_v0, _Bool *, 0x28) = 0;
    M2C_FIELD(temp_v0, _Bool *, 0x29) = 0;
    M2C_FIELD(temp_v0, _Bool *, 0x2A) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x34) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x38) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x3C) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x40) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x44) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x48) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x4C) = 0;
    func_0032143C(temp_v0 + 0x50, 0x65);
    M2C_FIELD(var_s0, void **, 0x5C) = var_s0;
    M2C_FIELD(var_s0, M2C_UNK **, 0x50) = &D_006B34D0;
    return var_s0;
}
