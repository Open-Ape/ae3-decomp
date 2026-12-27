#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
void ****operator_new();
extern void **monkey_CapturedProcess_vtable;

void *monkeyProcess_createCaptured(s32 arg0, s32 arg1, void *arg2) {
    s32 var_s1;
    s32 var_s2;
    void ****temp_v0;
    void *var_s0;

    var_s1 = arg0;
    var_s0 = arg2;
    var_s2 = arg1;
    temp_v0 = operator_new(0x60);
    M2C_FIELD(temp_v0, s32 *, 4) = var_s1;
    M2C_FIELD(temp_v0, s128 *, 0x10) = (s128) M2C_FIELD(var_s0, s128 *, 0);
    M2C_FIELD(temp_v0, s32 *, 0x54) = 0;
    M2C_FIELD(temp_v0, void ****, 0) = &monkey_CapturedProcess_vtable;
    M2C_FIELD(temp_v0, s32 *, 0x50) = var_s2;
    M2C_FIELD(temp_v0, s128 *, 0x20) = (s128) M2C_FIELD(var_s0, s128 *, 0x10);
    M2C_FIELD(temp_v0, s128 *, 0x30) = (s128) M2C_FIELD(var_s0, s128 *, 0x20);
    M2C_FIELD(temp_v0, s128 *, 0x40) = (s128) M2C_FIELD(var_s0, s128 *, 0x30);
    return temp_v0;
}
