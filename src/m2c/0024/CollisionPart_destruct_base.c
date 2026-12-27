#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(M2C_UNK **);

/* Frees the collision mesh of the part. */
void CollisionPart_destruct_base(void *arg0) {
    M2C_UNK **temp_s0;

    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x20);
    if (temp_s0 != NULL) {
        CollisionBody_destruct(temp_s0);
        operator_delete(temp_s0);
    }
}
