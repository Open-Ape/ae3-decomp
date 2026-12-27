#include "common.h"
#include "m2c_macros.h"

void MessagePipe_destruct();
M2C_UNK operator_delete();
extern M2C_UNK *Entity_vtable;
extern M2C_UNK Trigger_vtable;
extern M2C_UNK *FogHandlerEntity_vtable;

void FogHandlerEntity_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &FogHandlerEntity_vtable;
    MessagePipe_destruct((u8 *)arg0 + 0x348);
    M2C_FIELD(var_s0, M2C_UNK **, 0x58) = &Trigger_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &Entity_vtable;
    operator_delete(var_s0);
    return;
}
