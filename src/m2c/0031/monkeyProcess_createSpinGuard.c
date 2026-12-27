#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
void *operator_new();
extern M2C_UNK monkey_SpinGuardProcess_vtable;

void *monkeyProcess_createSpinGuard(s32 arg0, s32 arg1) {
    s32 var_s0;
    s32 var_s1;
    void *temp_v0;

    var_s0 = arg0;
    var_s1 = arg1;
    temp_v0 = operator_new(0x40);
    M2C_FIELD(temp_v0, s32 *, 4) = var_s0;
    M2C_FIELD(temp_v0, s32 *, 8) = var_s1;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &monkey_SpinGuardProcess_vtable;
    M2C_FIELD(temp_v0, s32 *, 0x30) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x34) = 0;
    return temp_v0;
}
