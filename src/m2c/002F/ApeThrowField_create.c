#include "common.h"
#include "m2c_macros.h"

M2C_UNK **operator_new(M2C_UNK);
M2C_UNK ApeThrowField_construct(M2C_UNK **);

/* Makes the scene of the minigame Ape Throw; called when the game leaves a stage for it. */
M2C_UNK **ApeThrowField_create(void) {
    M2C_UNK **temp_v0;

    temp_v0 = operator_new(0x1C);
    ApeThrowField_construct(temp_v0);
    return temp_v0;
}
