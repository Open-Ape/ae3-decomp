#include "common.h"
#include "m2c_macros.h"

void MessagePipe_destruct();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern M2C_UNK ChangeAreaEntity_vtable;
extern M2C_UNK Entity_vtable;

void ChangeAreaEntity_destruct(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &ChangeAreaEntity_vtable;
    MessagePipe_destruct((u8 *)arg0 + 0x1e8);
    EntitySwitches_destruct((u8 *)var_s0 + 0x1e4);
    *var_s0 = &Entity_vtable;
    return;
}
