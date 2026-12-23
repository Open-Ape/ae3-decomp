#include "common.h"
#include "m2c_macros.h"

void func_0037D6B8();
M2C_UNK func_0041A3B0();
extern M2C_UNK *Entity_vtable;
extern M2C_UNK D_006A8A68;
extern M2C_UNK *FogHandlerEntity_vtable;

void FogHandlerEntity_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &FogHandlerEntity_vtable;
    func_0037D6B8((u8 *)arg0 + 0x348);
    M2C_FIELD(var_s0, M2C_UNK **, 0x58) = &D_006A8A68;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &Entity_vtable;
    func_0041A3B0(var_s0);
    return;
}
