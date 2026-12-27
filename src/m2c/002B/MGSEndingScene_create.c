#include "common.h"
#include "m2c_macros.h"

M2C_UNK **operator_new(M2C_UNK);
extern M2C_UNK MGSEndingScene_vtable;

/* Makes the ending of Mesal Gear Solid; used after the last area and after a real-time demo that names it as next scene. */
void *MGSEndingScene_create(void) {
    M2C_UNK **temp_v0;

    temp_v0 = operator_new(0x18);
    M2C_FIELD(temp_v0, s8 *, 4) = 0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &MGSEndingScene_vtable;
    return temp_v0;
}
