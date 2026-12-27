#include "common.h"
#include "m2c_macros.h"

void MessagePipe_destruct();
M2C_UNK EntitySwitches_destruct();
M2C_UNK operator_delete();
extern M2C_UNK Entity_vtable;
extern M2C_UNK ChangeAreaEntity_vtable;

void ChangeAreaEntity_delete(void *arg0) {
    void *var_s0;

    var_s0 = arg0;
    *(void **)var_s0 = &ChangeAreaEntity_vtable;
    MessagePipe_destruct((u8 *)arg0 + 0x1E8);
    EntitySwitches_destruct((u8 *)var_s0 + 0x1E4);
    *(void **)var_s0 = &Entity_vtable;
    operator_delete(var_s0);
    return;
}
