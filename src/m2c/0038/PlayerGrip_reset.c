#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(M2C_UNK *);
M2C_UNK *operator_new(M2C_UNK);
M2C_UNK PlayerGripData_construct(M2C_UNK *);

/* Forgets all hangers or ropes and starts with an empty list; called when the player object is destroyed. */
void PlayerGrip_reset(void *arg0) {
    M2C_UNK *temp_t7;
    M2C_UNK *temp_v0;

    temp_t7 = M2C_FIELD(arg0, M2C_UNK **, 4);
    if (temp_t7 != NULL) {
        operator_delete(temp_t7);
    }
    temp_v0 = operator_new(0xA0);
    PlayerGripData_construct(temp_v0);
    M2C_FIELD(arg0, M2C_UNK **, 4) = temp_v0;
}
