#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
s128 *operator_new();
extern M2C_UNK monkey_LeapProcess_vtable;

void *monkeyProcess_createLeap(void *arg0, void *arg1) {
    s128 *temp_v0;
    s32 var_s0;
    s32 var_s1;

    var_s0 = (s32)arg0;
    var_s1 = (s32)arg1;
    temp_v0 = operator_new(0x18);
    M2C_FIELD(temp_v0, s32 *, 4) = var_s0;
    M2C_FIELD(temp_v0, s32 *, 0x10) = var_s1;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &monkey_LeapProcess_vtable;
    M2C_FIELD(temp_v0, s32 *, 8) = 0;
    M2C_FIELD(temp_v0, s32 *, 0xC) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x14) = 0;
    return temp_v0;
}
