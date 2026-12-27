#include "common.h"
#include "m2c_macros.h"

/* Hands over a new transform (position, rotation, scale, matrix), which becomes valid when the next frame begins. */
void BufferedPosture_set(void *arg0, void *arg1) {
    M2C_FIELD(arg0, s128 *, 0x80) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(arg0, s128 *, 0x90) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    M2C_FIELD(arg0, s128 *, 0xA0) = (s128) M2C_FIELD(arg1, s128 *, 0x20);
    M2C_FIELD(arg0, s128 *, 0xB0) = (s128) M2C_FIELD(arg1, s128 *, 0x30);
    M2C_FIELD(arg0, s128 *, 0xC0) = (s128) M2C_FIELD(arg1, s128 *, 0x40);
    M2C_FIELD(arg0, s128 *, 0xD0) = (s128) M2C_FIELD(arg1, s128 *, 0x50);
    M2C_FIELD(arg0, s128 *, 0xE0) = (s128) M2C_FIELD(arg1, s128 *, 0x60);
}
