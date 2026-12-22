#include "common.h"
#include "m2c_macros.h"

typedef struct E5D4 { s32 a; void *p; s32 c; s32 d; } E5D4;
s64 func_0028A5D4(E5D4 ***arg0, s32 arg1) {
    E5D4 *e = **arg0;
    e += arg1;
    return (s64) (M2C_FIELD(e->p, s64 *, 0x18) << 0x14) >> 0x34;
}
