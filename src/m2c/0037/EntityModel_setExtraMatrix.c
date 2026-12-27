#include "common.h"
#include "m2c_macros.h"

/* Sets one of the four extra matrices with which an object moves its model on top of the place; false if the index is
 * 4 or more. */
s32 EntityModel_setExtraMatrix(s32 *arg0, void *arg1, s32 arg2) {
    void *temp_t6;

    if (arg2 < 4) {
        temp_t6 = (arg2 << 6) + *arg0;
        M2C_FIELD(temp_t6, s128 *, 0xA0) = (s128) M2C_FIELD(arg1, s128 *, 0);
        M2C_FIELD(temp_t6, s128 *, 0xB0) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
        M2C_FIELD(temp_t6, s128 *, 0xC0) = (s128) M2C_FIELD(arg1, s128 *, 0x20);
        M2C_FIELD(temp_t6, s128 *, 0xD0) = (s128) M2C_FIELD(arg1, s128 *, 0x30);
        return 1;
    }
    return 0;
}
