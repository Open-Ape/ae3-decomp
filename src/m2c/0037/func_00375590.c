#include "common.h"
#include "m2c_macros.h"

void func_003755E0(void *);

void func_00375590(void *p, u8 on)
{
    u8 state = M2C_FIELD(p, u8 *, 0x60);
    if (state == 0) {
        if (on) {
            M2C_FIELD(p, u8 *, 0x60) = 1;
            func_003755E0(p);
        }
    } else if (state == 1 && !on) {
        M2C_FIELD(p, u8 *, 0x60) = 0;
    }
}
