#include "common.h"
#include "m2c_macros.h"

/* Copies the matrix of the player's place on the pole; the climbing state takes position and direction from it. */
void *BarPart_getMatrix(void *arg0, void *arg1) {
    M2C_FIELD(arg0, s128 *, 0) = (s128) M2C_FIELD(arg1, s128 *, 0x40);
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(arg1, s128 *, 0x50);
    M2C_FIELD(arg0, s128 *, 0x20) = (s128) M2C_FIELD(arg1, s128 *, 0x60);
    M2C_FIELD(arg0, s128 *, 0x30) = (s128) M2C_FIELD(arg1, s128 *, 0x70);
    return arg0;
}
