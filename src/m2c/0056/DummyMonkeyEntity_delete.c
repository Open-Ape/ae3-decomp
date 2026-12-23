#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityHandle_destruct(void *);
M2C_UNK func_00275C90(void *);
M2C_UNK func_0041A3B0(void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK D_006A8A68;
extern M2C_UNK DummyMonkeyEntity_vtable;

void DummyMonkeyEntity_delete(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &DummyMonkeyEntity_vtable;
    func_00275C90(arg0 + 0x110);
    EntityHandle_destruct(arg0 + 0x100);
    M2C_FIELD(arg0, M2C_UNK **, 0xC0) = &D_006A8A68;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Entity_vtable;
    func_0041A3B0(arg0);
}
