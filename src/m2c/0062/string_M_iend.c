#include "common.h"
#include "m2c_macros.h"

/* Gives the end of a string for use inside the string class, without making its text unshared. */
void *string_M_iend(void **arg0) {
    void *temp_v0;

    temp_v0 = *arg0;
    return temp_v0 + M2C_FIELD(temp_v0, s32 *, -0xC);
}
