#include "common.h"
#include "m2c_macros.h"

void EnvSe_restart(void *);

/* Turns a sound of the surroundings on or off; turning it on starts its interval and its count again. */
void EnvSe_setOn(void *p, u8 on)
{
    u8 state = M2C_FIELD(p, u8 *, 0x60);
    if (state == 0) {
        if (on) {
            M2C_FIELD(p, u8 *, 0x60) = 1;
            EnvSe_restart(p);
        }
    } else if (state == 1 && !on) {
        M2C_FIELD(p, u8 *, 0x60) = 0;
    }
}
