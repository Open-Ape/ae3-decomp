#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK PathSequencePlayer_destruct();
extern M2C_UNK monkey_Process_vtable;
extern M2C_UNK monkey_SequenceProcess_vtable;

void monkey_SequenceProcess_destruct(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &monkey_SequenceProcess_vtable;
    PathSequencePlayer_destruct((u8 *)arg0 + 0x30);
    *var_s0 = &monkey_Process_vtable;
    return;
}
