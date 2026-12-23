#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK Entity_vtable;
extern M2C_UNK D_006A8A68;

void AlertTriggerEntity_destruct(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0x80) = &D_006A8A68;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Entity_vtable;
}
