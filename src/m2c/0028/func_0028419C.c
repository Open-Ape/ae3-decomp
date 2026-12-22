#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK **D_00649DC0;

void func_0028419C(void) {
#ifdef VERSION_SCPS_15096
    M2C_FIELD(D_00649DC0, s8 *, 0x368) = 1;
#else
    M2C_FIELD(D_00649DC0, s8 *, 0x378) = 1;
#endif
}
