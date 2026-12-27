#include "common.h"
#include "m2c_macros.h"

void MessagePipe_destruct();
extern M2C_UNK *Entity_vtable;
extern M2C_UNK Trigger_vtable;
extern M2C_UNK *FogHandlerEntity_vtable;

void FogHandlerEntity_destruct(void *arg0) {
    void *var_s0;

    var_s0 = arg0;
    M2C_FIELD(var_s0, M2C_UNK ***, 0) = &FogHandlerEntity_vtable;
    MessagePipe_destruct(arg0 + 0x348);
    M2C_FIELD(var_s0, M2C_UNK **, 0x58) = &Trigger_vtable;
    M2C_FIELD(var_s0, M2C_UNK ***, 0) = &Entity_vtable;
    return;
}
