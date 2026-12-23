#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();
M2C_UNK func_005DC8FC();
extern M2C_UNK *Entity_vtable;
extern M2C_UNK *GeneratorEntity_vtable;

void GeneratorEntity_delete(M2C_UNK *arg0) {
    M2C_UNK *var_s0;

    var_s0 = arg0;
    *var_s0 = &GeneratorEntity_vtable;
    func_005DC8FC((u8 *)arg0 + 0x5C);
    *var_s0 = &Entity_vtable;
    func_0041A3B0(var_s0);
    return;
}
