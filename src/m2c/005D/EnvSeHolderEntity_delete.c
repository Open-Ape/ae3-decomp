#include "common.h"
#include "m2c_macros.h"

M2C_UNK EnvSeHolder_destruct();
void MessagePipe_destruct();
M2C_UNK operator_delete();
extern M2C_UNK Entity_vtable;
extern M2C_UNK EnvSeHolderEntity_vtable;

void EnvSeHolderEntity_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &EnvSeHolderEntity_vtable;
    MessagePipe_destruct((u8 *)arg0 + 0x88);
    EnvSeHolder_destruct((u8 *)var_s0 + 0x80);
    *var_s0 = &Entity_vtable;
    operator_delete(var_s0);
    return;
}
