#include "common.h"
#include "m2c_macros.h"

M2C_UNK **operator_new(M2C_UNK);
extern M2C_UNK FortuneScene_vtable;

/* Makes the scene of the fortune telling; called when the player leaves an area for the screen "fortune". */
void *FortuneScene_create(void) {
    M2C_UNK **temp_v0;

    temp_v0 = operator_new(0xC);
    M2C_FIELD(temp_v0, s8 *, 4) = 0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &FortuneScene_vtable;
    return temp_v0;
}
