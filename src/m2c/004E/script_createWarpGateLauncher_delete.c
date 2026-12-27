#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK ScriptFunction_vtable;

void script_createWarpGateLauncher_delete(M2C_UNK **arg0) {
    *arg0 = &ScriptFunction_vtable;
    operator_delete(arg0);
}
