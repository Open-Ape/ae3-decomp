#include "common.h"
#include "m2c_macros.h"

M2C_UNK PathSequencePlayer_destruct();
M2C_UNK operator_delete();
extern M2C_UNK monkey_Process_vtable;
extern M2C_UNK monkey_SequenceProcess_vtable;

void monkey_SequenceProcess_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &monkey_SequenceProcess_vtable;
    PathSequencePlayer_destruct((u8 *)arg0 + 0x30);
    *var_s0 = &monkey_Process_vtable;
    operator_delete(var_s0);
    return;
}
