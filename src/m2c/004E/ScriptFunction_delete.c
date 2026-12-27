#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK ScriptFunction_vtable;

/* Destroys a function that scripts can call and frees it. */
void ScriptFunction_delete(M2C_UNK **arg0) {
    *arg0 = &ScriptFunction_vtable;
    operator_delete(arg0);
}
