#include "common.h"
#include "m2c_macros.h"

/* Takes over the eye and the target that the last step computed, if there are new ones. */
void CarCamera_update(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x98) != 0) {
        M2C_FIELD(arg0, u8 *, 0x98) = 0U;
        s128 a = M2C_FIELD(arg0, s128 *, 0xA0);
        s128 b = M2C_FIELD(arg0, s128 *, 0xB0);
        M2C_FIELD(arg0, s128 *, 0x40) = b;
        M2C_FIELD(arg0, s128 *, 0x30) = a;
    }
}
