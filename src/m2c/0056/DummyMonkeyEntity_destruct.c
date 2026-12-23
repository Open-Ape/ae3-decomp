#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityHandle_destruct();
M2C_UNK func_00275C90();
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK D_006A8A68;
extern M2C_UNK DummyMonkeyEntity_vtable;

void DummyMonkeyEntity_destruct(void *arg0) {
    void *var_s0;

    var_s0 = arg0;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &DummyMonkeyEntity_vtable;
    func_00275C90(arg0 + 0x110);
    EntityHandle_destruct(var_s0 + 0x100);
    M2C_FIELD(var_s0, M2C_UNK **, 0xC0) = &D_006A8A68;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &Entity_vtable;
    return;
}
