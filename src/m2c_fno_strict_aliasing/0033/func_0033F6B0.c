/* matching device: -fno-strict-aliasing */
#include "common.h"
#include "m2c_macros.h"
void * _Znwj(u32);
void func_0032143C(void *, s32);
extern M2C_UNK D_006B3778;
extern M2C_UNK D_006B3798;
extern const s128 D_007110D0;
typedef struct { s32 a, b; } StatePair;
extern const StatePair D_007110E0;

void *func_0033F6B0(s32 arg0) {
    s32 var_s1;
    void *temp_v0;
    void *var_s0;

    var_s1 = arg0;
    temp_v0 = _Znwj(0x50);
    M2C_FIELD(temp_v0, s32 *, 0x20) = var_s1;
    M2C_FIELD(temp_v0, s32 *, 0x24) = 0;
    M2C_FIELD(temp_v0, s128 *, 0x10) = (s128) D_007110D0;
    var_s0 = temp_v0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006B3778;
    M2C_FIELD(temp_v0, StatePair *, 0x2C) = D_007110E0;

    M2C_FIELD(temp_v0, _Bool *, 0x28) = 0;
    M2C_FIELD(temp_v0, _Bool *, 0x29) = 0;
    M2C_FIELD(temp_v0, _Bool *, 0x2A) = 0;
    func_0032143C(temp_v0 + 0x34, 0x12C);
    M2C_FIELD(var_s0, void **, 0x40) = var_s0;
    M2C_FIELD(var_s0, M2C_UNK **, 0x34) = &D_006B3798;
    return var_s0;
}
