#include "common.h"
#include "m2c_macros.h"

M2C_UNK Camera_destruct_base();
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK TankSubjectiveCamera_vtable;

/* Destructs the camera of the inside view of the tank and frees its memory. */
void TankSubjectiveCamera_delete(M2C_UNK **arg0) {
    *arg0 = &TankSubjectiveCamera_vtable;
    Camera_destruct_base(arg0);
    operator_delete(arg0);
}
