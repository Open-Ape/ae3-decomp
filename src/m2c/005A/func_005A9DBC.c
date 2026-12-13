#include "common.h"
#include "m2c_macros.h"

typedef struct { s32 a, b; } P8_;
extern P8_ D_00710968;
s32 func_00351218(void *);

s32 func_005A9DBC(void *arg0) {
    s32 n = M2C_FIELD(arg0, s32 *, 0x34) - 1; M2C_FIELD(arg0, s32 *, 0x34) = n; if (n == 0) {
        P8_ *s = &D_00710968;
        s32 x = s->a;
        s32 y = s->b;
        M2C_FIELD(arg0, s32 *, 0x30) = y;
        M2C_FIELD(arg0, s32 *, 0x2c) = x;
        return func_00351218(arg0);
    }
    return 0;
}
