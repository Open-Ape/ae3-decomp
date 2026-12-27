#include "common.h"
#include "m2c_macros.h"

M2C_UNK PackDirectory_destruct(M2C_UNK **);
M2C_UNK operator_delete(M2C_UNK **);

/* Removes the small hero models that were loaded for a real-time demo. */
void DemoHeroModels_destruct(M2C_UNK **arg0) {
    M2C_UNK **temp_s0;
    M2C_UNK **temp_s0_2;

    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0);
    if (temp_s0 != NULL) {
        PackDirectory_destruct(temp_s0);
        operator_delete(temp_s0);
    }
    temp_s0_2 = M2C_FIELD(arg0, M2C_UNK ***, 4);
    if (temp_s0_2 != NULL) {
        PackDirectory_destruct(temp_s0_2);
        operator_delete(temp_s0_2);
    }
}
