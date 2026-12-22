#include "common.h"
#include "m2c_macros.h"

s128 func_0020BC18();                               /* static */
s128 func_0020BC24();                               /* static */

void func_00209BA0(void *arg0, void *arg1) {
    M2C_FIELD(arg0, s128 *, 0x30) = func_0020BC18();
    M2C_FIELD(arg0, s128 *, 0x40) = func_0020BC24();
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg1, f32 *, 0x80);
}
