#include "common.h"
#include "m2c_macros.h"

M2C_UNK **operator_new(M2C_UNK);
M2C_UNK ApeFistField_construct(M2C_UNK **);

/* Makes the scene of the minigame Ape Fist; called when the game leaves a stage for it. */
M2C_UNK **ApeFistField_create(void) {
    M2C_UNK **temp_v0;

    temp_v0 = operator_new(0x1C);
    ApeFistField_construct(temp_v0);
    return temp_v0;
}
