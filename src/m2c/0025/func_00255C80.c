#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK ScriptFunction_vtable;

void func_00255C80(void *arg0, void *arg1) {
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &ScriptFunction_vtable;
    M2C_FIELD(arg0, s128 *, 0x20) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
}
