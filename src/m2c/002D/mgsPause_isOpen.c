#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK **D_00693D24;

/* Tells whether the pause menu of Mesal Gear Solid is open or about to open. */
s32 mgsPause_isOpen(void) {
    return *D_00693D24 != NULL;
}
