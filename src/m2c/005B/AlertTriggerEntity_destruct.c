#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK Entity_vtable;
extern M2C_UNK Trigger_vtable;

void AlertTriggerEntity_destruct(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0x80) = &Trigger_vtable;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Entity_vtable;
}
