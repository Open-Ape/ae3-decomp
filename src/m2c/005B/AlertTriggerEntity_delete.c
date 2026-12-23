#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();
extern M2C_UNK Entity_vtable;
extern M2C_UNK D_006A8A68;

void AlertTriggerEntity_delete(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0x80) = &D_006A8A68;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Entity_vtable;
    func_0041A3B0(arg0);
    return;
}
