#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK *D_00693A1C;

/* Shows or hides the status display, for example during the intro of a stage. */
void mgsStatus_setVisible(u8 value) {
    void *object = D_00693A1C;
    if (object != NULL) {
        if (value) M2C_FIELD(object, u32 *, 0x298) &= ~1U;
        else M2C_FIELD(object, u32 *, 0x298) |= 1;
    }
}
