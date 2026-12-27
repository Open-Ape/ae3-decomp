#include "common.h"
#include "m2c_macros.h"

/* Stores a matrix in the data of the part; nobody calls it. */
void PlayerGrip_setMatrix(void *arg0, void *arg1) {
    void *temp_t6;

    temp_t6 = M2C_FIELD(arg0, void **, 4);
    M2C_FIELD(temp_t6, s128 *, 0x10) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(temp_t6, s128 *, 0x20) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    M2C_FIELD(temp_t6, s128 *, 0x30) = (s128) M2C_FIELD(arg1, s128 *, 0x20);
    M2C_FIELD(temp_t6, s128 *, 0x40) = (s128) M2C_FIELD(arg1, s128 *, 0x30);
}
