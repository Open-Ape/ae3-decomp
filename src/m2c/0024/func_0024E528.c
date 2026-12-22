#include "common.h"
#include "m2c_macros.h"

void free(s32);                                  /* extern */
M2C_UNK func_00509990();           /* extern */

s32 func_0024E528(void *arg0) {
    s32 p;
    func_00509990(M2C_FIELD(arg0, s32 *, 0xC), M2C_FIELD(arg0, s32 *, 0x10), 0);
    p = M2C_FIELD(arg0, s32 *, 0xC);
    if (((M2C_FIELD(arg0, s32 *, 0x14) - p) >> 2) != 0) {
        free(p);
    }
}
