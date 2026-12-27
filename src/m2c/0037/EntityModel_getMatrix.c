#include "common.h"
#include "m2c_macros.h"

/* Copies out the world matrix with which the model was last placed. */
void *EntityModel_getMatrix(void *arg0, void **arg1) {
    void *temp_t6;

    temp_t6 = *arg1;
    M2C_FIELD(arg0, s128 *, 0) = (s128) M2C_FIELD(temp_t6, s128 *, 0x10);
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(temp_t6, s128 *, 0x20);
    M2C_FIELD(arg0, s128 *, 0x20) = (s128) M2C_FIELD(temp_t6, s128 *, 0x30);
    M2C_FIELD(arg0, s128 *, 0x30) = (s128) M2C_FIELD(temp_t6, s128 *, 0x40);
    return arg0;
}
