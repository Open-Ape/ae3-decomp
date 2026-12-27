#include "common.h"
#include "m2c_macros.h"

void *operator_new();
M2C_UNK Reference_set();
extern M2C_UNK MGSCodecScene_vtable;

/* Makes the scene of a radio call, which plays before the first area and when the player moves on to the next one. */
void *MGSCodecScene_create(void) {
    void *temp_v0;

    temp_v0 = operator_new(0x50);
    M2C_FIELD(temp_v0, s8 *, 4) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x10) = 0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &MGSCodecScene_vtable;
    Reference_set(temp_v0 + 0x14, 0);
    return temp_v0;
}
