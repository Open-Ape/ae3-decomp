#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK Entity_vtable;
extern M2C_UNK GeneratorEntity_vtable;

void GeneratorEntity_destruct(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &GeneratorEntity_vtable;
    GeneratorTrigger_destruct((u8 *)arg0 + 0x5c);
    *var_s0 = &Entity_vtable;
    return;
}
