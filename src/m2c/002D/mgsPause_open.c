#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK **D_00693D24;

/* Asks for the pause menu of Mesal Gear Solid; it opens at the next update. */
void mgsPause_open(void) {
    M2C_FIELD(D_00693D24, s32 *, 4) = 0;
    M2C_FIELD(D_00693D24, M2C_UNK **, 0) = (M2C_UNK *)1;
}
