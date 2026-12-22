#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B498();          /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);     /* extern */
extern void *D_00692720;
extern M2C_UNK D_006B0390;

void func_0054247C(void *arg0, void *arg1) {
    void *var_s0 = arg0;
    func_0020B498(arg0, arg1);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006B0390;
    func_0054240C((u8 *)var_s0 + 0xA0);
    M2C_FIELD(var_s0, s32 *, 0x13C) = 0;
    M2C_FIELD(var_s0, s32 *, 0x140) = 0;
    M2C_FIELD(var_s0, s32 *, 0x144) = 0;
    M2C_FIELD(var_s0, s32 *, 0x148) = 0;
    M2C_FIELD(var_s0, s32 *, 0x14C) = 0;
    M2C_FIELD(var_s0, s32 *, 0x130) = 0;
    M2C_FIELD(var_s0, s32 *, 0x134) = 0;
    D_00692720 = var_s0;
}
