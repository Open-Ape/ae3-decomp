#include "common.h"
#include "m2c_macros.h"

M2C_UNK *operator_new(M2C_UNK);
M2C_UNK PlayerGripData_construct(M2C_UNK *);
extern M2C_UNK PlayerGrip_vtable;

/* Sets up the part of the player for things to hang on; nobody calls this copy. */
void PlayerGrip_construct(void *arg0) {
    M2C_UNK *temp_v0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &PlayerGrip_vtable;
    temp_v0 = operator_new(0xA0);
    PlayerGripData_construct(temp_v0);
    M2C_FIELD(arg0, M2C_UNK **, 4) = temp_v0;
}
