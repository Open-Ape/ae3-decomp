#include "common.h"
#include "m2c_macros.h"

extern void *D_00693D28;

void func_002EA63C(s32 arg0) {
    if (D_00693D28 != NULL) {
#ifdef VERSION_SCPS_15096
        M2C_FIELD(D_00693D28, s32 *, 0x76C) = arg0;
#else
        M2C_FIELD(D_00693D28, s32 *, 0x774) = arg0;
#endif
    }
}
