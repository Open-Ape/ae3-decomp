#include "common.h"
#include "m2c_macros.h"

/* Copies out the place of the model: position, rotation, size and matrix; always true. */
s32 EntityModel_getPlace(void *arg0, void *arg1) {
    M2C_FIELD(arg1, s128 *, 0) = (s128) M2C_FIELD(arg0, s128 *, 0x60);
    M2C_FIELD(arg1, s128 *, 0x10) = (s128) M2C_FIELD(arg0, s128 *, 0x70);
    M2C_FIELD(arg1, s128 *, 0x20) = (s128) M2C_FIELD(arg0, s128 *, 0x80);
    M2C_FIELD(arg1, s128 *, 0x30) = (s128) M2C_FIELD(arg0, s128 *, 0x90);
    M2C_FIELD(arg1, s128 *, 0x40) = (s128) M2C_FIELD(arg0, s128 *, 0xA0);
    M2C_FIELD(arg1, s128 *, 0x50) = (s128) M2C_FIELD(arg0, s128 *, 0xB0);
    M2C_FIELD(arg1, s128 *, 0x60) = (s128) M2C_FIELD(arg0, s128 *, 0xC0);
    return 1;
}
