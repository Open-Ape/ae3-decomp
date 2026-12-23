#include "common.h"
#include "m2c_macros.h"

extern void *D_00647A5C;

void entities_setRunningKinds(s32 arg0) {
    M2C_FIELD(D_00647A5C, s32 *, 0x408) = arg0;
}
