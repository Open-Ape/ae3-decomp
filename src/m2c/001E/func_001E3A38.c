#include "common.h"
#include "m2c_macros.h"

void func_001E3A38(void *arg0) {
#ifdef VERSION_SCPS_15096
    M2C_FIELD(arg0, s8 *, 0xC8) = 1;
#else
    M2C_FIELD(arg0, s8 *, 0xA8) = 1;
#endif
}
